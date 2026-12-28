#include "draw.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "map.h"

static struct color dim(struct color color)
{
    return (struct color){
        .red = color.red / 2,
        .green = color.green / 2,
        .blue = color.blue / 2,
    };
}

static void print_line_part(const char *part, struct color color)
{
    printf("\x1b[38;2;%d;%d;%dm%s\x1b[0m", color.red, color.green, color.blue,
        part);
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

void grid_set(struct grid *grid, int x, int y, struct color color)
{
    assert(x >= 0 && x < grid->width);
    assert(y >= 0 && y < grid->height);

    int index = x + (y * grid->width);
    grid->pixels[index] = color;
}

void grid_destroy(struct grid *grid)
{
    free(grid->pixels);
    free(grid);
}

void draw_service(const struct service *service, const bool *lights)
{
    for (size_t i = 0; i < service->station_count; i++) {
        if (i > 0) {
            print_line_part("──", dim(service->color));
        }
        struct color color = lights[i] ? service->color : dim(service->color);
        print_line_part("■", color);
    }
    printf("\n");
}
