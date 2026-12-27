#include <stddef.h>
#include <stdio.h>

struct station {
    const char *name;
};

struct service {
    const char *name;
    size_t station_count;
    const struct station *stations;
};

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
    .station_count = sizeof stations / sizeof stations[0],
    .stations = stations,
};

static void print_service(const struct service *service)
{
    printf("stations in service %s:\n", service->name);
    for (size_t i = 0; i < service->station_count; i++) {
        printf("- %s\n", service->stations[i].name);
    }
    printf("total count: %zu\n", service->station_count);
}

int main(void)
{
    print_service(&service_L);
    return 0;
}
