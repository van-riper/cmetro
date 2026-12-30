#include "buffer.h"
#include "draw.h"
#include "feed.h"
#include "fetch.h"
#include "map.h"
#include "terminal.h"

#include <errno.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

enum { REFRESH_RATE_SECONDS = 10 };

enum { FEED_ENTITY = 2 };

static volatile sig_atomic_t should_quit;

// Called when a signal arrives, so it only sets the should_quit flag
static void handle_quit(int signal_number)
{
    (void)signal_number;
    should_quit = 1;
}

static void light_train(bool lights[][MAX_STATIONS],
    const struct service *services, const struct train *train)
{
    // Check every service, since the A has one entry for each branch
    for (int i = 0; i < SERVICE_COUNT; i++) {
        if (!service_runs_route(&services[i], train->route)) {
            continue;
        }
        int station = find_station(&services[i], train->stop);
        if (station >= 0) {
            lights[i][station] = true;
        }
    }
}

static bool light_feed(bool lights[][MAX_STATIONS],
    const struct service *services, const struct buffer *buffer,
    const char *url)
{
    struct reader reader = {
        .bytes = buffer->address,
        .length = buffer->length,
        .position = 0,
    };
    struct feed_field feed_field;
    struct train train;
    while (reader.position < reader.length) {
        if (!read_field(&reader, &feed_field)) {
            fprintf(stderr, "cmetro: %s: the feed was cut short\n", url);
            return false;
        }
        if (feed_field.field_number == FEED_ENTITY) {
            if (!read_train(&feed_field.contents, &train)) {
                fprintf(stderr, "cmetro: %s: could not read a train\n", url);
                return false;
            }
            if (train.is_stopped) {
                light_train(lights, services, &train);
            }
        }
    }
    return true;
}

static bool light_url(bool lights[][MAX_STATIONS],
    const struct service *services, const char *url)
{
    struct buffer buffer = { 0 };
    if (!fetch(url, &buffer)) {
        fprintf(stderr, "cmetro: %s: %s\n", url, fetch_error());
        buffer_destroy(&buffer); // May still partially be on the heap
        return false;
    }

    if (!light_feed(lights, services, &buffer, url)) {
        buffer_destroy(&buffer);
        return false;
    }

    buffer_destroy(&buffer);
    return true;
}

static bool light_all_feeds(bool lights[][MAX_STATIONS],
    const struct service *services)
{
    const char *const *urls = get_feed_urls();
    for (int i = 0; i < FEED_COUNT; i++) {
        if (!light_url(lights, services, urls[i])) {
            return false;
        }
    }
    return true;
}

int main(void)
{
    int columns, rows;
    if (!terminal_size(&columns, &rows)) {
        fprintf(stderr, "cmetro: could not read the terminal size\n");
        return 1;
    }

    const struct service *services = get_services();

    struct bounds bounds = map_bounds(services, SERVICE_COUNT);
    if (bounds.needed_columns > columns || bounds.needed_rows > rows) {
        fprintf(stderr, "cmetro: the terminal must be at least %dx%d\n",
            bounds.needed_columns, bounds.needed_rows);
        return 1;
    }

    if (!fetch_open()) {
        fprintf(stderr, "cmetro: could not set up downloads\n");
        return 1;
    }

    bool lights[SERVICE_COUNT][MAX_STATIONS] = { 0 };

    if (!light_all_feeds(lights, services)) {
        fetch_close();
        return 1;
    }

    struct grid *grid = grid_create(columns, rows * 2);
    if (grid == NULL) {
        fprintf(stderr, "cmetro: out of memory\n");
        fetch_close();
        return 1;
    }

    grid_shift(grid, &bounds);

    struct sigaction action = { .sa_handler = handle_quit };
    sigaction(SIGINT, &action, NULL);
    sigaction(SIGTERM, &action, NULL);
    sigaction(SIGHUP, &action, NULL);

    if (!terminal_open()) {
        fprintf(stderr, "cmetro: failed to open terminal: %s\n",
            strerror(errno));
        grid_destroy(grid);
        fetch_close();
        return 1;
    }

    // Main loop
    do {
        for (int i = 0; i < SERVICE_COUNT; i++) {
            draw_service(grid, &services[i], lights[i]);
        }
        terminal_home();
        grid_print(grid);
        sleep(REFRESH_RATE_SECONDS);
        memset(lights, 0, sizeof lights);
    } while (!should_quit && light_all_feeds(lights, services));

    terminal_close();
    grid_destroy(grid);
    fetch_close();
    return 0;
}
