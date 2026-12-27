#include <stdio.h>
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
    .color = { .red = 0, .green = 0, .blue = 255 },
    .station_count = sizeof stations / sizeof stations[0],
    .stations = stations,
};

const struct service *get_service(void)
{
    return &service_L;
}

void print_service(const struct service *service)
{
    printf("stations in service %s:\n", service->name);
    for (size_t i = 0; i < service->station_count; i++) {
        printf("- %s\n", service->stations[i].name);
    }
    printf("total count: %zu\n", service->station_count);
}
