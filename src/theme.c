#include "theme.h"

const struct theme dark_theme = {
    .background = { .red = 24, .green = 26, .blue = 31 },
    .tint = { .red = 255, .green = 255, .blue = 255 },
    .tint_percent = 10,
    .unlit_percent = 55,
    .track_percent = 15,
};

const struct theme light_theme = {
    .background = { .red = 250, .green = 249, .blue = 246 },
    .tint = { .red = 0, .green = 0, .blue = 0 },
    .tint_percent = 15,
    .unlit_percent = 62,
    .track_percent = 20,
};
