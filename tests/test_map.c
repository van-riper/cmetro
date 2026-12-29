#include "map.h"

#include <assert.h>

static void test_map_bounds_covers_every_service(void)
{
    const struct station across[] = {
        { .x = 20, .y = 9 },
        { .x = 40, .y = 6 },
    };
    const struct station down[] = {
        { .x = 25, .y = 12 },
        { .x = 15, .y = 30 },
    };
    const struct service services[] = {
        { .station_count = 2, .stations = across },
        { .station_count = 2, .stations = down },
    };

    struct bounds bounds = map_bounds(services, 2);
    assert(bounds.lowest_x == 15);
    assert(bounds.highest_x == 40);
    assert(bounds.lowest_y == 6);
    assert(bounds.highest_y == 30);
    assert(bounds.needed_columns == 26);
    assert(bounds.needed_rows == 13);
}

int main(void)
{
    test_map_bounds_covers_every_service();
    return 0;
}
