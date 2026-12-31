#include "draw.h"
#include "fetch.h"
#include "lights.h"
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

static bool is_too_small(const struct bounds *bounds, int columns, int rows)
{
    return bounds->needed_columns > columns || bounds->needed_rows > rows;
}

static void draw_map(struct grid *grid, const struct service *services,
    const struct lights *lights, const struct theme *theme)
{
    grid_fill(grid, theme->water);
    const struct area *land = get_land();
    for (int i = 0; i < AREA_COUNT; i++) {
        draw_area(grid, &land[i], theme->land);
    }
    for (int i = 0; i < SERVICE_COUNT; i++) {
        draw_service(grid, &services[i], lights->is_lit[i], theme);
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

    struct lights lights = { 0 };

    // Load every feed first, so the map starts full
    for (int i = 0; i < FEED_COUNT; i++) {
        if (!lights_update(&lights, i)) {
            fprintf(stderr, "cmetro: %s\n", lights.errors[i]);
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
            draw_map(grid, services, &lights, theme);
            const char *error = lights_error(&lights);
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
        lights_update(&lights, next_feed);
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
