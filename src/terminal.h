#ifndef CMETRO_TERMINAL_H
#define CMETRO_TERMINAL_H

#include <stdbool.h>

/* Both functions return false and set errno on failure. */
bool terminal_open(void);
bool terminal_size(int *columns, int *rows);

/*
 * Asks the terminal for its background color. Returns false if it is dark, or
 * if the terminal doesn't say. Call this after terminal_open.
 */
bool terminal_is_light(void);

/* The next print starts at the top left, over what is already there. */
void terminal_home(void);

void terminal_clear(void);

/* Writes TEXT over the bottom row, cut to fit the terminal's width. */
void terminal_notice(const char *text);

/* Runs on normal exit too. Calling it twice is safe. */
void terminal_close(void);

#endif
