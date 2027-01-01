#ifndef CMETRO_DRAW_H
#define CMETRO_DRAW_H

#include <stdbool.h>
#include "map.h"
#include "theme.h"

struct grid {
    int width;
    int height;
    int shift_x;
    int shift_y;
    struct color *pixels;
};

struct grid *grid_create(int width, int height);

void grid_center(struct grid *grid, const struct bounds *bounds);

/**
 * Give GRID a new size and make every pixel black. Returns false if out of
 * memory, and GRID keeps its old size and pixels.
 *
 * Call grid_center afterwards to center the map again.
 */
bool grid_resize(struct grid *grid, int width, int height);

void grid_set(struct grid *grid, int x, int y, struct color color);

void grid_fill(struct grid *grid, struct color color);

/**
 * Print two rows of pixels per line of text. A label replaces the cells from
 * its position rightward, on the color of each cell's top pixel. Its text
 * must be ASCII.
 */
void grid_print(const struct grid *grid, const struct label *labels,
    size_t label_count, struct color text_color);

void grid_destroy(struct grid *grid);

// Skips any part of SHAPE that is outside the grid
void draw_shape(struct grid *grid, const struct shape *shape,
    struct color color);

void draw_service(struct grid *grid, const struct service *service,
    const bool *lights, const struct theme *theme);

#endif
