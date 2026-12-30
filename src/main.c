#include "buffer.h"
#include "draw.h"
#include "feed.h"
#include "map.h"
#include "terminal.h"

#include <errno.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

enum { FEED_ENTITY = 2 };

static volatile sig_atomic_t should_quit;

// Called when a signal arrives, so it only sets the should_quit flag
static void handle_quit(int signal_number)
{
    (void)signal_number;
    should_quit = 1;
}

static bool read_file(const char *path, struct buffer *buffer)
{
    FILE *file = fopen(path, "rb"); // "rb" means read bytes.
    if (file == NULL) {
        fprintf(stderr, "cmetro: %s: %s\n", path, strerror(errno));
        return false;
    }

    uint8_t chunk[4096];
    size_t count;
    while ((count = fread(chunk, 1, sizeof chunk, file)) > 0) {
        if (!buffer_append(buffer, chunk, count)) {
            fprintf(stderr, "cmetro: out of memory\n");
            fclose(file);
            return false;
        }
    }

    if (ferror(file)) {
        fprintf(stderr, "cmetro: failed to read %s\n", path);
        fclose(file);
        return false;
    }

    fclose(file);
    return true;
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
    const struct service *services, const struct buffer *buffer)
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
            fprintf(stderr, "cmetro: the transit feed was cut short\n");
            return false;
        }
        if (feed_field.field_number == FEED_ENTITY) {
            if (!read_train(&feed_field.contents, &train)) {
                fprintf(stderr, "cmetro: unable to read transit feed\n");
                return false;
            }
            if (train.is_stopped) {
                light_train(lights, services, &train);
            }
        }
    }
    return true;
}

static bool light_file(bool lights[][MAX_STATIONS],
    const struct service *services, const char *path)
{
    struct buffer buffer = { 0 };
    if (!read_file(path, &buffer)) {
        buffer_destroy(&buffer); // May still partially be on the heap
        return false;
    }

    if (!light_feed(lights, services, &buffer)) {
        buffer_destroy(&buffer);
        return false;
    }

    buffer_destroy(&buffer);
    return true;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "usage: cmetro FILE...\n");
        return 1;
    }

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

    bool lights[SERVICE_COUNT][MAX_STATIONS] = { 0 };

    for (int i = 1; i < argc; i++) {
        if (!light_file(lights, services, argv[i])) {
            return 1;
        }
    }

    struct grid *grid = grid_create(columns, rows * 2);
    if (grid == NULL) {
        fprintf(stderr, "cmetro: out of memory\n");
        return 1;
    }

    grid_shift(grid, &bounds);

    for (int i = 0; i < SERVICE_COUNT; i++) {
        draw_service(grid, &services[i], lights[i]);
    }

    struct sigaction action = { .sa_handler = handle_quit };
    sigaction(SIGINT, &action, NULL);
    sigaction(SIGTERM, &action, NULL);
    sigaction(SIGHUP, &action, NULL);

    if (!terminal_open()) {
        fprintf(stderr, "cmetro: failed to open terminal: %s\n",
            strerror(errno));
        grid_destroy(grid);
        return 1;
    }

    grid_print(grid);
    while (!should_quit) {
        sleep(1);
    }

    terminal_close();
    grid_destroy(grid);
    return 0;
}
