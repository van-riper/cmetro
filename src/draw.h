#ifndef CMETRO_DRAW_H
#define CMETRO_DRAW_H

#include <stdbool.h>
#include "map.h"

struct grid {
    int width;
    int height;
    int shift_x;
    int shift_y;
    struct color *pixels;
};

struct grid *grid_create(int width, int height);

void grid_shift(struct grid *grid, const struct bounds *bounds);

void grid_set(struct grid *grid, int x, int y, struct color color);

void grid_print(const struct grid *grid);

void grid_destroy(struct grid *grid);

void draw_service(struct grid *grid, const struct service *service,
    const bool *lights);

#endif
