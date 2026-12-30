#ifndef CMETRO_TERMINAL_H
#define CMETRO_TERMINAL_H

#include <stdbool.h>

/* These two return false and set errno on failure. */
bool terminal_open(void);
bool terminal_size(int *columns, int *rows);

/*
 * Waits up to MILLISECONDS for a key and returns it. Returns 0 if there was
 * none. A signal such as Ctrl+C ends the wait early.
 */
char terminal_key(int milliseconds);

/* Runs on normal exit too. Calling it twice is safe. */
void terminal_close(void);

#endif
