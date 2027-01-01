#ifndef CMETRO_THEME_H
#define CMETRO_THEME_H

#include "map.h"

/* Percents say how far to move from the first color to the second. */
struct theme {
    struct color water;
    struct color land;
    struct color border;
    struct color label;
    struct color tint;
    int tint_percent;  /* service color to tint: a lit station */
    int unlit_percent; /* land to lit color: an empty station */
    int track_percent; /* land to lit color: a track */
};

extern const struct theme dark_theme;
extern const struct theme light_theme;

#endif
