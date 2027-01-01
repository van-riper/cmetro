#include "draw.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* Makes any heap request over 64 MB return NULL instead of stopping. */
const char *__asan_default_options(void)
{
    return "allocator_may_return_null=1:max_allocation_size_mb=64";
}

static void test_grid_without_room_is_null(void)
{
    /* The leak checker can miss one lost block, so lose several. */
    for (int i = 0; i < 10; i++) {
        assert(grid_create(10000, 10000) == NULL);
    }
}

static void test_grid_set_colors_one_pixel(void)
{
    const struct {
        int x;
        int y;
        int index;
    } cases[] = {
        { 0, 0, 0 },
        { 108, 0, 108 },
        { 0, 1, 109 },
        { 5, 3, 332 },
        { 108, 29, 3269 },
    };
    const struct color color = { .red = 1, .green = 2, .blue = 3 };

    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        struct grid *grid = grid_create(109, 30);
        assert(grid != NULL);
        grid_set(grid, cases[i].x, cases[i].y, color);
        for (int j = 0; j < 109 * 30; j++) {
            bool is_set = j == cases[i].index;
            assert(grid->pixels[j].red == (is_set ? 1 : 0));
            assert(grid->pixels[j].green == (is_set ? 2 : 0));
            assert(grid->pixels[j].blue == (is_set ? 3 : 0));
        }
        grid_destroy(grid);
    }
}

static void test_grid_resize_makes_a_black_grid(void)
{
    const struct color color = { .red = 1, .green = 2, .blue = 3 };
    const struct {
        int width;
        int height;
    } sizes[] = { { 7, 4 }, { 3, 10 } };

    for (size_t i = 0; i < sizeof sizes / sizeof sizes[0]; i++) {
        int width = sizes[i].width;
        int height = sizes[i].height;
        struct grid *grid = grid_create(5, 6);
        assert(grid != NULL);
        for (int j = 0; j < 5 * 6; j++) {
            grid->pixels[j] = color;
        }

        assert(grid_resize(grid, width, height));
        assert(grid->width == width);
        assert(grid->height == height);
        for (int j = 0; j < width * height; j++) {
            assert(grid->pixels[j].red == 0);
            assert(grid->pixels[j].green == 0);
            assert(grid->pixels[j].blue == 0);
        }

        grid_set(grid, width - 1, height - 1, color);
        assert(grid->pixels[width * height - 1].red == 1);
        grid_destroy(grid);
    }
}

static void test_grid_resize_without_room_keeps_the_grid(void)
{
    struct grid *grid = grid_create(5, 6);
    assert(grid != NULL);
    grid_set(grid, 4, 5, (struct color){ .red = 1 });

    assert(!grid_resize(grid, 10000, 10000));
    assert(grid->width == 5);
    assert(grid->height == 6);
    assert(grid->pixels[29].red == 1);
    grid_destroy(grid);
}

static void test_grid_print_stacks_two_pixels(void)
{
    struct grid *grid = grid_create(1, 4);
    assert(grid != NULL);
    for (int y = 0; y < 4; y++) {
        grid_set(grid, 0, y, (struct color){ .red = (uint8_t)(y + 1) });
    }

    FILE *file = tmpfile();
    assert(file != NULL);
    int original = dup(STDOUT_FILENO);
    assert(original != -1);
    assert(dup2(fileno(file), STDOUT_FILENO) != -1);
    grid_print(grid, NULL, 0, (struct color){ 0 });
    assert(dup2(original, STDOUT_FILENO) != -1);
    close(original);
    grid_destroy(grid);

    char output[256];
    rewind(file);
    size_t length = fread(output, 1, sizeof output - 1, file);
    output[length] = '\0';
    fclose(file);
    assert(output[0] != '\n');
    assert(strcmp(output,
        "\x1b[38;2;1;0;0m\x1b[48;2;2;0;0m▀\x1b[0m\n"
        "\x1b[38;2;3;0;0m\x1b[48;2;4;0;0m▀\x1b[0m") == 0);
}

int main(void)
{
    test_grid_set_colors_one_pixel();
    test_grid_resize_makes_a_black_grid();
    test_grid_resize_without_room_keeps_the_grid();
    test_grid_print_stacks_two_pixels();
    test_grid_without_room_is_null();
    return 0;
}
