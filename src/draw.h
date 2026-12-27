#ifndef CMETRO_DRAW_H
#define CMETRO_DRAW_H

#include <stdbool.h>
#include "map.h"

void draw_service(const struct service *service, const bool *lights);

#endif
