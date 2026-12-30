#include "buffer.h"
#include "draw.h"
#include "feed.h"
#include "fetch.h"
#include "map.h"
#include "terminal.h"
#include "theme.h"

#include <errno.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

enum { REFRESH_RATE_SECONDS = 10 };
enum { ERROR_SIZE = 512 };
enum { FEED_ENTITY = 2 };

static volatile sig_atomic_t should_quit;

// Called when a signal arrives, so it only sets the should_quit flag
static void handle_quit(int signal_number)
{
    (void)signal_number;
    should_quit = 1;
}

// Leaves THEME alone if there are no arguments
static bool read_arguments(int argc, char **argv, const struct theme **theme)
{
    if (argc == 1) {
        return true;
    }
    if (argc != 3 || strcmp(argv[1], "--theme") != 0) {
        return false;
    }
    if (strcmp(argv[2], "light") == 0) {
        *theme = &light_theme;
        return true;
    }
    if (strcmp(argv[2], "dark") == 0) {
        *theme = &dark_theme;
        return true;
    }
    return false;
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
    const char *url, char *error)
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
            snprintf(error, ERROR_SIZE, "%s: the feed was cut short", url);
            return false;
        }
        if (feed_field.field_number == FEED_ENTITY) {
            if (!read_train(&feed_field.contents, &train)) {
                snprintf(error, ERROR_SIZE, "%s: could not read a train", url);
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
    const struct service *services, const char *url, char *error)
{
    struct buffer buffer = { 0 };
    if (!fetch(url, &buffer)) {
        snprintf(error, ERROR_SIZE, "%s: %s", url, fetch_error());
        buffer_destroy(&buffer); // May still partially be on the heap
        return false;
    }

    if (!light_feed(lights, services, &buffer, url, error)) {
        buffer_destroy(&buffer);
        return false;
    }

    buffer_destroy(&buffer);
    return true;
}

static bool light_all_feeds(bool lights[][MAX_STATIONS],
    const struct service *services, char *error)
{
    bool is_live = true;
    const char *const *urls = get_feed_urls();
    for (int i = 0; i < FEED_COUNT; i++) {
        if (!light_url(lights, services, urls[i], error)) {
            is_live = false;
        }
    }
    return is_live;
}

static bool is_too_small(const struct bounds *bounds, int columns, int rows)
{
    return bounds->needed_columns > columns || bounds->needed_rows > rows;
}

static void draw_map(struct grid *grid, const struct service *services,
    bool lights[][MAX_STATIONS], const struct theme *theme)
{
    grid_fill(grid, theme->background);
    for (int i = 0; i < SERVICE_COUNT; i++) {
        draw_service(grid, &services[i], lights[i], theme);
    }
    terminal_home();
    grid_print(grid);
}

int main(int argc, char **argv)
{
    const struct theme *theme = NULL;
    if (!read_arguments(argc, argv, &theme)) {
        fprintf(stderr, "usage: cmetro [--theme light|dark]\n");
        return 1;
    }

    int columns, rows;
    if (!terminal_size(&columns, &rows)) {
        fprintf(stderr, "cmetro: could not read the terminal size\n");
        return 1;
    }

    const struct service *services = get_services();

    struct bounds bounds = map_bounds(services, SERVICE_COUNT);
    if (is_too_small(&bounds, columns, rows)) {
        fprintf(stderr, "cmetro: the terminal must be at least %dx%d\n",
            bounds.needed_columns, bounds.needed_rows);
        return 1;
    }

    if (!fetch_open()) {
        fprintf(stderr, "cmetro: could not set up downloads\n");
        return 1;
    }
    fetch_cancel_when(&should_quit);

    bool lights[SERVICE_COUNT][MAX_STATIONS] = { 0 };
    char error[ERROR_SIZE];

    if (!light_all_feeds(lights, services, error)) {
        fprintf(stderr, "cmetro: %s\n", error);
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

    if (theme == NULL) {
        theme = terminal_is_light() ? &light_theme : &dark_theme;
    }

    int new_columns, new_rows;
    int seconds = 0;
    bool should_draw = true;
    bool has_room = true;
    bool is_live = true;

    // Main loop
    while (!should_quit) {

        // Make sure terminal size hasn't changed, resize otherwise
        if (terminal_size(&new_columns, &new_rows)
            && (new_columns != columns || new_rows != rows)) {
            columns = new_columns;
            rows = new_rows;
            should_draw = true;
            if (!is_too_small(&bounds, columns, rows)) {
                has_room = grid_resize(grid, columns, rows * 2);
                if (!has_room) {
                    break;
                }
                grid_shift(grid, &bounds);
            }
        }

        // Draw the map and handle feed errors unless the terminal is too small
        if (should_draw) {
            if (is_too_small(&bounds, columns, rows)) {
                terminal_clear();
                terminal_notice("the terminal is too small");
            } else {
                draw_map(grid, services, lights, theme);
                if (!is_live) {
                    terminal_notice(error);
                }
            }
            should_draw = false;
        }

        sleep(1);
        seconds++;

        // Reset and redraw train lights after REFRESH_RATE_SECONDS has elapsed
        if (seconds >= REFRESH_RATE_SECONDS) {
            memset(lights, 0, sizeof lights);
            is_live = light_all_feeds(lights, services, error);
            should_draw = true;
            seconds = 0;
        }
    }

    terminal_close();
    grid_destroy(grid);
    fetch_close();

    if (!has_room) {
        fprintf(stderr, "cmetro: out of memory\n");
        return 1;
    }

    return 0;
}
