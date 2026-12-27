#include "draw.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "map.h"

static struct color dim(struct color color)
{
    return (struct color){
        .red = color.red / 2,
        .green = color.green / 2,
        .blue = color.blue / 2,
    };
}

static void print_line_part(const char *part, struct color color)
{
    printf("\x1b[38;2;%d;%d;%dm%s\x1b[0m", color.red, color.green, color.blue,
        part);
}

void draw_service(const struct service *service, const bool *lights)
{
    for (size_t i = 0; i < service->station_count; i++) {
        if (i > 0) {
            print_line_part("──", dim(service->color));
        }
        struct color color = lights[i] ? service->color : dim(service->color);
        print_line_part("■", color);
    }
    printf("\n");
}
