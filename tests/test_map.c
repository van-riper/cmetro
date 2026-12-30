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

static void test_service_runs_its_route_and_the_express(void)
{
    const struct service six = { .name = "6" };
    const struct service f = { .name = "F" };

    assert(service_runs_route(&six, "6"));
    assert(service_runs_route(&six, "6X"));
    assert(!service_runs_route(&f, "FS"));
    assert(!service_runs_route(&six, "L"));
}

static void test_find_station_counts_corners(void)
{
    const struct station stations[] = {
        { .id = "L10" },
        { .is_corner = true },
        { .id = "L11" },
    };
    const struct service service = {
        .station_count = 3,
        .stations = stations,
    };

    assert(find_station(&service, "L10N") == 0);
    assert(find_station(&service, "L11N") == 2);
    assert(find_station(&service, "L11S") == 2);
    assert(find_station(&service, "H19N") == -1);
}

int main(void)
{
    test_map_bounds_covers_every_service();
    test_service_runs_its_route_and_the_express();
    test_find_station_counts_corners();
    return 0;
}
