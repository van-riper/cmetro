#include "draw.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "map.h"

static const struct color track_color = { .red = 40, .green = 40, .blue = 40 };

static struct color dim(struct color color)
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
        return NULL;
    }
    grid->width = width;
    grid->height = height;
    grid->pixels = calloc(width * height, sizeof grid->pixels[0]);
    if (grid->pixels == NULL) {
        free(grid);
        return NULL;
    }
    return grid;
}

static int grid_index(const struct grid *grid, int x, int y)
{
    assert(x >= 0 && x < grid->width);
    assert(y >= 0 && y < grid->height);

    return x + (y * grid->width);
}

void grid_set(struct grid *grid, int x, int y, struct color color)
{
    grid->pixels[grid_index(grid, x, y)] = color;
}

static void print_top_bottom_pixels(struct color top, struct color bottom)
{
    printf("\x1b[38;2;%d;%d;%dm\x1b[48;2;%d;%d;%dm▀\x1b[0m", top.red, top.green,
        top.blue, bottom.red, bottom.green, bottom.blue);
}

void grid_print(const struct grid *grid)
{
    for (int y = 0; y < grid->height; y += 2) {
        if (y > 0) {
            printf("\n");
        }

        for (int x = 0; x < grid->width; x++) {
            const struct color color_top = grid->pixels[grid_index(grid, x, y)];
            const struct color color_bottom =
                grid->pixels[grid_index(grid, x, y + 1)];

            print_top_bottom_pixels(color_top, color_bottom);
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
    return 0;
}

static void draw_track(struct grid *grid, const struct station *from,
    const struct station *to)
{
    assert(from->x == to->x || from->y == to->y);

    int step_x = track_step(from->x, to->x);
    int step_y = track_step(from->y, to->y);

    int x = from->x + step_x;
    int y = from->y + step_y;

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
            draw_track(grid, &service->stations[i - 1], station);

            if (station->is_corner) {
                grid_set(grid, station->x, station->y, track_color);
                continue;
            }
        }

        struct color color = lights[i] ? service->color : dim(service->color);
        grid_set(grid, station->x, station->y, color);
    }
}
