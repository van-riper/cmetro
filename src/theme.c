#include "theme.h"

const struct theme dark_theme = {
    .water = { .red = 5, .green = 11, .blue = 24 },
    .land = { .red = 24, .green = 26, .blue = 31 },
    .border = { .red = 13, .green = 17, .blue = 27 },
    .label = { .red = 110, .green = 116, .blue = 128 },
    .tint = { .red = 255, .green = 255, .blue = 255 },
    .tint_percent = 10,
    .unlit_percent = 30,
    .track_percent = 15,
};

const struct theme light_theme = {
    .water = { .red = 203, .green = 216, .blue = 236 },
    .land = { .red = 250, .green = 249, .blue = 246 },
    .border = { .red = 226, .green = 230, .blue = 236 },
    .label = { .red = 128, .green = 132, .blue = 142 },
    .tint = { .red = 0, .green = 0, .blue = 0 },
    .tint_percent = 15,
    .unlit_percent = 35,
    .track_percent = 20,
};
