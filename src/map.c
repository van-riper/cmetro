#include "map.h"

static const struct station stations[] = {
    { .name = "8 Av", .x = 4, .y = 10 },
    { .name = "6 Av", .x = 10, .y = 10 },
    { .name = "Union Sq", .x = 16, .y = 10 },
    { .name = "3 Av", .x = 22, .y = 10 },
    { .name = "1 Av", .x = 28, .y = 10 },
    { .name = "Bedford Av", .x = 34, .y = 10 },
    { .name = "Lorimer St", .x = 40, .y = 10 },
    { .x = 46, .y = 10, .is_corner = true },
    { .name = "Graham Av", .x = 46, .y = 16 },
    { .name = "Grand St", .x = 46, .y = 22 },
};

static const struct service service_L = {
    .name = "L",
    .color = { .red = 167, .green = 169, .blue = 172 },
    .station_count = sizeof stations / sizeof stations[0],
    .stations = stations,
};

const struct service *get_service(void)
{
    return &service_L;
}
