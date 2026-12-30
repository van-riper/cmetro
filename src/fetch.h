#ifndef CMETRO_FETCH_H
#define CMETRO_FETCH_H

#include "buffer.h"

#include <signal.h>
#include <stdbool.h>

/*
 * Call fetch_open once before the first download, and fetch_close after the
 * last one.
 */
bool fetch_open(void);
void fetch_close(void);

/*
 * SHOULD_CANCEL is the address of a flag. While it isn't 0, every download
 * fails within about a second. The flag must last until fetch_close.
 */
void fetch_cancel_when(volatile sig_atomic_t *should_cancel);

/*
 * Downloads URL and appends its bytes to BUFFER. Returns false on failure, and
 * fetch_error says why. BUFFER may hold part of the download then.
 *
 * The caller owns BUFFER and destroys it either way.
 */
bool fetch(const char *url, struct buffer *buffer);

/* Belongs to fetch.c, so do not free it. The next fetch overwrites it. */
const char *fetch_error(void);

#endif
