#include <stdbool.h>
#include "draw.h"
#include "map.h"

int main(void)
{
    bool lights[7] = { [1] = true, [3] = true, [6] = true };

    draw_service(get_service(), lights);
    return 0;
}
