#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include "draw.h"
#include "map.h"
#include "terminal.h"

int main(void)
{
    int rows;
    int columns;
    if (!terminal_size(&rows, &columns)) {
        fprintf(stderr, "cmetro: could not read the terminal size\n");
        return 1;
    }

    const struct service *services = get_services();

    struct bounds bounds = map_bounds(services, SERVICE_COUNT);
    if (bounds.needed_columns > columns || bounds.needed_rows > rows) {
        fprintf(stderr, "cmetro: the terminal must be at least %dx%d\n",
            bounds.needed_columns, bounds.needed_rows);
        return 1;
    }

    struct grid *grid = grid_create(columns, rows * 2);
    if (grid == NULL) {
        fprintf(stderr, "cmetro: out of memory\n");
        return 1;
    }

    grid_shift(grid, &bounds);

    bool lights[SERVICE_COUNT][MAX_STATIONS] = {
        [0] = { [1] = true, [3] = true, [6] = true, [8] = true },
        [1] = { [0] = true, [2] = true },
    };

    for (int i = 0; i < SERVICE_COUNT; i++) {
        draw_service(grid, &services[i], lights[i]);
    }

    grid_print(grid);
    sleep(5);

    grid_destroy(grid);
    return 0;
}
