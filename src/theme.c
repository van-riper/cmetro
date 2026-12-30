#include "theme.h"

const struct theme dark_theme = {
    .water = { .red = 5, .green = 11, .blue = 24 },
    .land = { .red = 24, .green = 26, .blue = 31 },
    .tint = { .red = 255, .green = 255, .blue = 255 },
    .tint_percent = 10,
    .unlit_percent = 55,
    .track_percent = 15,
};

const struct theme light_theme = {
    .water = { .red = 214, .green = 218, .blue = 220 },
    .land = { .red = 250, .green = 249, .blue = 246 },
    .tint = { .red = 0, .green = 0, .blue = 0 },
    .tint_percent = 15,
    .unlit_percent = 62,
    .track_percent = 20,
};
