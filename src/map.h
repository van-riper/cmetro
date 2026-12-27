#ifndef CMETRO_MAP_H
#define CMETRO_MAP_H

#include <stddef.h>

struct station {
    const char *name;
};

struct service {
    const char *name;
    size_t station_count;
    const struct station *stations;
};

const struct service *get_service(void);

void print_service(const struct service *service);

#endif
