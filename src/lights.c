#include "lights.h"

#include "buffer.h"
#include "feed.h"
#include "fetch.h"

#include <stdio.h>
#include <string.h>

enum { FEED_ENTITY = 2 };

static void light_train(struct lights *lights, const struct train *train)
{
    const struct service *services = get_services();

    // Check every service, since the A has one entry for each branch
    for (int i = 0; i < SERVICE_COUNT; i++) {
        if (!service_runs_route(&services[i], train->route)) {
            continue;
        }
        int station = find_station(&services[i], train->stop);
        if (station >= 0) {
            lights->is_lit[i][station] = true;
        }
    }
}

static bool light_feed(struct lights *lights, int feed,
    const struct buffer *buffer)
{
    struct train train;
    struct feed_field feed_field;
    const char *url = get_feed_urls()[feed];

    struct reader reader = {
        .bytes = buffer->address,
        .length = buffer->length,
        .position = 0,
    };

    while (reader.position < reader.length) {
        if (!read_field(&reader, &feed_field)) {
            snprintf(lights->errors[feed], ERROR_SIZE,
                "%s: the feed was cut short", url);
            return false;
        }
        if (feed_field.field_number == FEED_ENTITY) {
            if (!read_train(&feed_field.contents, &train)) {
                snprintf(lights->errors[feed], ERROR_SIZE,
                    "%s: could not read a train", url);
                return false;
            }
            if (train.is_stopped) {
                light_train(lights, &train);
            }
        }
    }
    return true;
}

static bool light_url(struct lights *lights, int feed)
{
    const char *url = get_feed_urls()[feed];
    struct buffer buffer = { 0 };

    if (!fetch(url, &buffer)) {
        snprintf(lights->errors[feed], ERROR_SIZE, "%s: %s", url,
            fetch_error());
        buffer_destroy(&buffer); // May still partially be on the heap
        return false;
    }

    if (!light_feed(lights, feed, &buffer)) {
        buffer_destroy(&buffer);
        return false;
    }

    buffer_destroy(&buffer);
    return true;
}

bool lights_update(struct lights *lights, int feed)
{
    const struct service *services = get_services();

    for (int i = 0; i < SERVICE_COUNT; i++) {
        if (services[i].feed == feed) {
            memset(lights->is_lit[i], 0, sizeof lights->is_lit[i]);
        }
    }

    lights->errors[feed][0] = '\0';
    return light_url(lights, feed);
}

bool lights_load_all(struct lights *lights)
{
    for (int i = 0; i < FEED_COUNT; i++) {
        if (!lights_update(lights, i)) {
            return false;
        }
    }
    return true;
}

const char *lights_error(const struct lights *lights)
{
    for (int i = 0; i < FEED_COUNT; i++) {
        if (lights->errors[i][0] != '\0') {
            return lights->errors[i];
        }
    }
    return NULL;
}
