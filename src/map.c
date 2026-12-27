#include "map.h"

static const struct station stations[] = {
    { .name = "8 Av" },
    { .name = "6 Av" },
    { .name = "Union Sq" },
    { .name = "3 Av" },
    { .name = "1 Av" },
    { .name = "Bedford Av" },
    { .name = "Lorimer St" },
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
