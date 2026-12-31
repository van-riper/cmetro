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

enum { SECONDS_BETWEEN_FEEDS = 1 };
enum { ERROR_SIZE = 512 };
enum { FEED_ENTITY = 2 };

static const char version[] = "0.1.0";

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

// Replaces the lights of one feed's services and leaves the rest alone.
// ERROR is empty afterwards unless the feed failed
static bool update_feed(bool lights[][MAX_STATIONS],
    const struct service *services, int feed, char *error)
{
    for (int i = 0; i < SERVICE_COUNT; i++) {
        if (services[i].feed == feed) {
            memset(lights[i], 0, sizeof lights[i]);
        }
    }
    error[0] = '\0';
    return light_url(lights, services, get_feed_urls()[feed], error);
}

// Returns NULL if every feed works
static const char *find_error(char errors[][ERROR_SIZE])
{
    for (int i = 0; i < FEED_COUNT; i++) {
        if (errors[i][0] != '\0') {
            return errors[i];
        }
    }
    return NULL;
}

static bool is_too_small(const struct bounds *bounds, int columns, int rows)
{
    return bounds->needed_columns > columns || bounds->needed_rows > rows;
}

static void draw_map(struct grid *grid, const struct service *services,
    bool lights[][MAX_STATIONS], const struct theme *theme)
{
    grid_fill(grid, theme->water);
    const struct area *land = get_land();
    for (int i = 0; i < AREA_COUNT; i++) {
        draw_area(grid, &land[i], theme->land);
    }
    for (int i = 0; i < SERVICE_COUNT; i++) {
        draw_service(grid, &services[i], lights[i], theme);
    }
    terminal_home();
    grid_print(grid);
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        printf("cmetro %s\n", version);
        return 0;
    }

    const struct theme *theme = NULL;
    if (!read_arguments(argc, argv, &theme)) {
        fprintf(stderr, "usage: cmetro [--theme light|dark | --version]\n");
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
    char errors[FEED_COUNT][ERROR_SIZE] = { 0 };

    // Load every feed first, so the map starts full
    for (int i = 0; i < FEED_COUNT; i++) {
        if (!update_feed(lights, services, i, errors[i])) {
            fprintf(stderr, "cmetro: %s\n", errors[i]);
            fetch_close();
            return 1;
        }
    }

    struct grid *grid = grid_create(columns, rows * 2);
    if (grid == NULL) {
        fprintf(stderr, "cmetro: out of memory\n");
        fetch_close();
        return 1;
    }

    grid_center(grid, &bounds);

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
    int next_feed = 0;
    bool has_room = true;

    // Main loop
    while (!should_quit) {

        // Make sure terminal size hasn't changed, resize otherwise
        if (terminal_size(&new_columns, &new_rows)
            && (new_columns != columns || new_rows != rows)) {
            columns = new_columns;
            rows = new_rows;
            if (!is_too_small(&bounds, columns, rows)) {
                has_room = grid_resize(grid, columns, rows * 2);
                if (!has_room) {
                    break;
                }
                grid_center(grid, &bounds);
            }
        }

        // Draw the map and handle feed errors unless the terminal is too small
        if (is_too_small(&bounds, columns, rows)) {
            terminal_clear();
            terminal_notice("the terminal is too small");
        } else {
            draw_map(grid, services, lights, theme);
            const char *error = find_error(errors);
            if (error != NULL) {
                terminal_notice(error);
            }
        }

        // Ctrl+C may have arrived while drawing, and sleep would still wait
        if (should_quit) {
            break;
        }
        sleep(SECONDS_BETWEEN_FEEDS);

        // Update one feed at a time, so the map changes in small steps
        update_feed(lights, services, next_feed, errors[next_feed]);
        next_feed = (next_feed + 1) % FEED_COUNT;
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
