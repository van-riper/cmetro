#include "draw.h"

#include <assert.h>
#include <stddef.h>

/* Makes any heap request over 64 MB return NULL instead of stopping. */
const char *__asan_default_options(void)
{
    return "allocator_may_return_null=1:max_allocation_size_mb=64";
}

static void test_grid_starts_black(void)
{
    struct grid *grid = grid_create(100, 80);
    assert(grid != NULL);
    assert(grid->width == 100);
    assert(grid->height == 80);
    for (int i = 0; i < 100 * 80; i++) {
        assert(grid->pixels[i].red == 0);
        assert(grid->pixels[i].green == 0);
        assert(grid->pixels[i].blue == 0);
    }
    grid->pixels[100 * 80 - 1].blue = 255;
    grid_destroy(grid);
}

static void test_grid_without_room_is_null(void)
{
    /* The leak checker can miss one lost block, so lose several. */
    for (int i = 0; i < 10; i++) {
        assert(grid_create(10000, 10000) == NULL);
    }
}

int main(void)
{
    test_grid_starts_black();
    test_grid_without_room_is_null();
    return 0;
}
