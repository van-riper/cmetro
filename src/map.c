#include "map.h"

struct bounds map_bounds(const struct service *services, int count)
{
    struct bounds bounds = {
        .lowest_x = services[0].stations[0].x,
        .lowest_y = services[0].stations[0].y,
        .highest_x = services[0].stations[0].x,
        .highest_y = services[0].stations[0].y,
    };

    for (int i = 0; i < count; i++) {
        for (size_t j = 0; j < services[i].station_count; j++) {
            struct station station = services[i].stations[j];

            if (station.x < bounds.lowest_x) {
                bounds.lowest_x = station.x;
            }
            if (station.y < bounds.lowest_y) {
                bounds.lowest_y = station.y;
            }
            if (station.x > bounds.highest_x) {
                bounds.highest_x = station.x;
            }
            if (station.y > bounds.highest_y) {
                bounds.highest_y = station.y;
            }
        }
    }

    int count_x = bounds.highest_x - bounds.lowest_x + 1; // Inclusive count
    int count_y = bounds.highest_y - bounds.lowest_y + 1;
    bounds.needed_columns = count_x;
    bounds.needed_rows = (count_y + 1) / 2; // Round up before integer division
    return bounds;
}
