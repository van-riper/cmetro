#ifndef CMETRO_FETCH_H
#define CMETRO_FETCH_H

#include "buffer.h"

#include <stdbool.h>

/*
 * Call fetch_open once before the first download, and fetch_close after the
 * last one.
 */
bool fetch_open(void);
void fetch_close(void);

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
