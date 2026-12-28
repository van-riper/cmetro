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

    struct grid *grid = grid_create(columns, rows * 2);
    if (grid == NULL) {
        fprintf(stderr, "cmetro: out of memory\n");
        return 1;
    }

    bool lights[10] = { [1] = true, [3] = true, [6] = true, [8] = true };
    draw_service(grid, get_service(), lights);

    grid_print(grid);
    sleep(5);

    grid_destroy(grid);
    return 0;
}
