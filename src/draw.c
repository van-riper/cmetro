#include "draw.h"
#include <stddef.h>
#include <stdio.h>
#include "map.h"

void draw_service(const struct service *service)
{
    for (size_t i = 0; i < service->station_count; i++) {
        if (i > 0) {
            printf("\x1b[38;2;%d;%d;%dm──\x1b[0m", service->color.red,
                service->color.green, service->color.blue);
        }
        printf("\x1b[38;2;%d;%d;%dm■\x1b[0m", service->color.red,
            service->color.green, service->color.blue);
    }
    printf("\n");
}
