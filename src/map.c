#include "map.h"

static const struct station stations_L[] = {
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

static const struct station stations_G[] = {
    { .name = "Greenpoint Av", .x = 43, .y = 2 },
    { .name = "Nassau Av", .x = 43, .y = 6 },
    { .name = "Metropolitan Av", .x = 43, .y = 12 },
    { .name = "Broadway", .x = 43, .y = 18 },
};

static const struct service services[SERVICE_COUNT] = {
    {
        .name = "L",
        .color = { .red = 167, .green = 169, .blue = 172 },
        .station_count = sizeof stations_L / sizeof stations_L[0],
        .stations = stations_L,
    },
    {
        .name = "G",
        .color = { .red = 108, .green = 190, .blue = 69 },
        .station_count = sizeof stations_G / sizeof stations_G[0],
        .stations = stations_G,
    },
};

const struct service *get_services(void)
{
    return services;
}
