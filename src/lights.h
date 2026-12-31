#ifndef CMETRO_LIGHTS_H
#define CMETRO_LIGHTS_H

#include "map.h"

#include <stdbool.h>

enum { ERROR_SIZE = 512 };

struct lights {
    bool is_lit[SERVICE_COUNT][MAX_STATIONS];
    char errors[FEED_COUNT][ERROR_SIZE];
};

/**
 * Replaces the lights of one feed's services and leaves the rest alone.
 * Returns false if the feed failed, and lights_error then gives the reason
 */
bool lights_update(struct lights *lights, int feed);

/**
 * Returns the first failed feed's error, or NULL if every feed works
 */
const char *lights_error(const struct lights *lights);

#endif
