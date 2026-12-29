#ifndef CMETRO_BUFFER_H
#define CMETRO_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct buffer {
    uint8_t *address;
    size_t length;
    size_t capacity;
};

/**
 * Append COUNT number of BYTES to BUFFER. Returns false if out of memory.
 *
 * Create an empty buffer like so: `struct buffer buffer = { 0 };`
 */
bool buffer_append(struct buffer *buffer, const void *bytes, size_t count);

void buffer_destroy(struct buffer *buffer);

#endif
