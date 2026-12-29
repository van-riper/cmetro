#include "buffer.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

bool buffer_append(struct buffer *buffer, const void *bytes, size_t count)
{
    size_t capacity = buffer->capacity;
    if (capacity == 0) {
        capacity = 4096; // Default starting size
    }
    while (buffer->length + count > capacity) {
        capacity *= 2;
    }

    if (buffer->capacity < capacity) {
        uint8_t *new_address = realloc(buffer->address, capacity);
        if (new_address == NULL) {
            return false;
        }
        buffer->address = new_address;
        buffer->capacity = capacity;
    }

    memcpy(&buffer->address[buffer->length], bytes, count);
    buffer->length += count;
    return true;
}

void buffer_destroy(struct buffer *buffer)
{
    free(buffer->address);
}
