#ifndef CMETRO_MAP_H
#define CMETRO_MAP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct color {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};

struct station {
    const char *name;
    int x;
    int y;
    bool is_corner;
};

struct service {
    const char *name;
    struct color color;
    size_t station_count;
    const struct station *stations;
};

enum { SERVICE_COUNT = 26, MAX_STATIONS = 60 };

const struct service *get_services(void);

#endif
