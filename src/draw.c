#include "draw.h"

#include "map.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static const struct color track_color = { .red = 40, .green = 40, .blue = 40 };

static struct color dim_color(struct color color)
{
    return (struct color){
        .red = color.red / 2,
        .green = color.green / 2,
        .blue = color.blue / 2,
    };
}

struct grid *grid_create(int width, int height)
{
    struct grid *grid = malloc(sizeof *grid);
    if (grid == NULL) {
        return NULL; // Return early if out of memory
    }

    grid->width = width;
    grid->height = height;
    grid->shift_x = 0;
    grid->shift_y = 0;

    grid->pixels = calloc(width * height, sizeof grid->pixels[0]);
    if (grid->pixels == NULL) {
        free(grid);
        return NULL; // Ditto
    }

    return grid;
}

void grid_shift(struct grid *grid, const struct bounds *bounds)
{
    int margin_x = (grid->width - bounds->needed_columns) / 2;
    int margin_y = (grid->height - (bounds->needed_rows * 2)) / 2;
    grid->shift_x = margin_x - bounds->lowest_x;
    grid->shift_y = margin_y - bounds->lowest_y;
}

bool grid_resize(struct grid *grid, int width, int height)
{
    struct color *pixels = calloc(width * height, sizeof grid->pixels[0]);
    if (pixels == NULL) {
        return false;
    }

    free(grid->pixels);
    grid->width = width;
    grid->height = height;
    grid->pixels = pixels;
    return true;
}

static int grid_index(const struct grid *grid, int x, int y)
{
    // (x, y) must be within the terminal's dimensions
    assert(x >= 0 && x < grid->width);
    assert(y >= 0 && y < grid->height);

    // Each row is width pixels long, so skip y full rows, then x pixels
    return x + (y * grid->width);
}

void grid_set(struct grid *grid, int x, int y, struct color color)
{
    int index = grid_index(grid, x + grid->shift_x, y + grid->shift_y);
    grid->pixels[index] = color;
}

static void print_pixel(struct color top, struct color bottom)
{
    // Foreground color fills the top half of the cell,
    // and background color fills the bottom half
    printf("\x1b[38;2;%d;%d;%dm", top.red, top.green, top.blue);
    printf("\x1b[48;2;%d;%d;%dm", bottom.red, bottom.green, bottom.blue);
    printf("▀\x1b[0m");
}

void grid_print(const struct grid *grid)
{
    for (int y = 0; y < grid->height; y += 2) {
        if (y > 0) {
            printf("\n");
        }

        for (int x = 0; x < grid->width; x++) {
            int fg_index = grid_index(grid, x, y);
            int bg_index = grid_index(grid, x, y + 1);

            const struct color color_top = grid->pixels[fg_index];
            const struct color color_bottom = grid->pixels[bg_index];

            print_pixel(color_top, color_bottom);
        }
    }
    fflush(stdout);
}

void grid_destroy(struct grid *grid)
{
    free(grid->pixels);
    free(grid);
}

static int track_step(int from, int to)
{
    if (to > from) {
        return 1;
    }
    if (to < from) {
        return -1;
    }
    return 0; // if to == from, i.e. orthogonal on this axis
}

static void draw_track(struct grid *grid, const struct station *from,
    const struct station *to)
{
    // The source station must be orthogonal to the destination station
    assert(from->x == to->x || from->y == to->y);

    int step_x = track_step(from->x, to->x);
    int step_y = track_step(from->y, to->y);

    int x = from->x + step_x;
    int y = from->y + step_y;

    // One step is 0, so this moves in a straight line. It stops before the
    // destination, since draw_service colors that pixel
    while (x != to->x || y != to->y) {
        grid_set(grid, x, y, track_color);
        x += step_x;
        y += step_y;
    }
}

void draw_service(struct grid *grid, const struct service *service,
    const bool *lights)
{
    for (size_t i = 0; i < service->station_count; i++) {
        const struct station *station = &service->stations[i];

        if (i > 0) {
            const struct station *prev_station = &service->stations[i - 1];

            draw_track(grid, prev_station, station);

            if (station->is_corner) {
                grid_set(grid, station->x, station->y, track_color);
                continue;
            }
        }

        struct color color;
        if (lights[i]) {
            color = service->color;
        } else {
            color = dim_color(service->color);
        }

        grid_set(grid, station->x, station->y, color);
    }
}
