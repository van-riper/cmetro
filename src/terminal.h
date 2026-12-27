#ifndef CMETRO_TERMINAL_H
#define CMETRO_TERMINAL_H

#include <stdbool.h>

/* Both functions return false and set errno on failure. */
bool terminal_open(void);
bool terminal_size(int *rows, int *columns);

/* Runs on normal exit too. Calling it twice is safe. */
void terminal_close(void);

#endif
