#ifndef CMETRO_MAP_H
#define CMETRO_MAP_H

#include <stddef.h>
#include <stdint.h>

struct color {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};

struct station {
    const char *name;
};

struct service {
    const char *name;
    struct color color;
    size_t station_count;
    const struct station *stations;
};

const struct service *get_service(void);

void print_service(const struct service *service);

#endif
