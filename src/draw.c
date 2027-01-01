#include "draw.h"

#include "map.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t mix_channel(uint8_t from, uint8_t to, int percent)
{
    return (uint8_t)(from + (to - from) * percent / 100);
}

// 0 percent gives FROM, and 100 percent gives TO
static struct color mix_color(struct color from, struct color to, int percent)
{
    return (struct color){
        .red = mix_channel(from.red, to.red, percent),
        .green = mix_channel(from.green, to.green, percent),
        .blue = mix_channel(from.blue, to.blue, percent),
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

void grid_center(struct grid *grid, const struct bounds *bounds)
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

void grid_fill(struct grid *grid, struct color color)
{
    for (int i = 0; i < grid->width * grid->height; i++) {
        grid->pixels[i] = color;
    }
}

static void print_pixel(struct color top, struct color bottom)
{
    // Foreground color fills the top half of the cell,
    // and background color fills the bottom half
    printf("\x1b[38;2;%d;%d;%dm", top.red, top.green, top.blue);
    printf("\x1b[48;2;%d;%d;%dm", bottom.red, bottom.green, bottom.blue);
    printf("▀\x1b[0m");
}

static void print_letter(char letter, struct color text,
    struct color background)
{
    printf("\x1b[38;2;%d;%d;%dm", text.red, text.green, text.blue);
    printf("\x1b[48;2;%d;%d;%dm", background.red, background.green,
        background.blue);
    printf("%c\x1b[0m", letter);
}

// Returns '\0' if no label covers the cell
static char letter_at(const struct grid *grid, const struct label *labels,
    size_t label_count, int column, int row)
{
    for (size_t i = 0; i < label_count; i++) {
        int offset = column - (labels[i].x + grid->shift_x);

        if ((labels[i].y + grid->shift_y) / 2 == row && offset >= 0
            && (size_t)offset < strlen(labels[i].text)) {
            return labels[i].text[offset];
        }
    }
    return '\0';
}

void grid_print(const struct grid *grid, const struct label *labels,
    size_t label_count, struct color text_color)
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

            char letter = letter_at(grid, labels, label_count, x, y / 2);
            if (letter == '\0') {
                print_pixel(color_top, color_bottom);
            } else {
                print_letter(letter, text_color, color_top);
            }
        }
    }
    fflush(stdout);
}

void grid_destroy(struct grid *grid)
{
    free(grid->pixels);
    free(grid);
}

// Looks left from the middle of the pixel and counts the edges on the way. An
// odd count means the pixel is inside
static bool shape_contains(const struct shape *shape, int x, int y)
{
    // Doubled, so the middle of a pixel is a whole number
    int middle_x = 2 * x + 1;
    int middle_y = 2 * y + 1;
    bool is_inside = false;

    for (size_t i = 0; i < shape->point_count; i++) {
        struct point from = shape->points[i];
        struct point to = shape->points[(i + 1) % shape->point_count];

        if ((2 * from.y > middle_y) == (2 * to.y > middle_y)) {
            continue; // The edge is entirely above or below the pixel
        }
        int edge_x = 2 * from.x
                     + (middle_y - 2 * from.y) * (to.x - from.x)
                           / (to.y - from.y);
        if (edge_x <= middle_x) {
            is_inside = !is_inside;
        }
    }
    return is_inside;
}

void draw_shape(struct grid *grid, const struct shape *shape,
    struct color color)
{
    for (int row = 0; row < grid->height; row++) {
        for (int column = 0; column < grid->width; column++) {
            int x = column - grid->shift_x;
            int y = row - grid->shift_y;

            if (shape_contains(shape, x, y)) {
                grid_set(grid, x, y, color);
            }
        }
    }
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
    const struct station *to, struct color color)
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
        grid_set(grid, x, y, color);
        x += step_x;
        y += step_y;
    }
}

void draw_service(struct grid *grid, const struct service *service,
    const bool *lights, const struct theme *theme)
{
    struct color lit_color =
        mix_color(service->color, theme->tint, theme->tint_percent);
    struct color unlit_color =
        mix_color(theme->land, lit_color, theme->unlit_percent);
    struct color track_color =
        mix_color(theme->land, lit_color, theme->track_percent);

    for (size_t i = 0; i < service->station_count; i++) {
        const struct station *station = &service->stations[i];

        if (i > 0) {
            const struct station *prev_station = &service->stations[i - 1];

            draw_track(grid, prev_station, station, track_color);

            if (station->is_corner) {
                grid_set(grid, station->x, station->y, track_color);
                continue;
            }
        }

        grid_set(grid, station->x, station->y,
            lights[i] ? lit_color : unlit_color);
    }
}
