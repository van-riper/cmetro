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
    const char *id;
    int x;
    int y;
    bool is_corner;
};

struct service {
    const char *name;
    int feed; // Index in get_feed_urls
    struct color color;
    size_t station_count;
    const struct station *stations;
};

struct point {
    int x;
    int y;
};

struct label {
    const char *text;
    int x;
    int y;
};

// An outline to fill in, with its corners in order. The last joins the first
struct shape {
    bool is_border;
    size_t point_count;
    const struct point *points;
};

enum {
    SERVICE_COUNT = 26,
    MAX_STATIONS = 60,
    FEED_COUNT = 7,
    SHAPE_COUNT = 6,
    LABEL_COUNT = 4,
};

const struct service *get_services(void);

const struct shape *get_shapes(void);

const struct label *get_labels(void);

struct bounds {
    int lowest_x;
    int lowest_y;
    int highest_x;
    int highest_y;
    int needed_columns;
    int needed_rows;
};

struct bounds map_bounds(const struct service *services, int count);

bool service_runs_route(const struct service *service, const char *route);

/**
 * Find the station where STOP is, such as L11 for L11S. Returns its index in
 * the service's stations, or -1 if the service doesn't stop there.
 *
 * Corners count in the index, so it also works for the service's lights.
 */
int find_station(const struct service *service, const char *stop);

const char *const *get_feed_urls(void);

#endif
