#ifndef CMETRO_FEED_H
#define CMETRO_FEED_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct reader {
    const uint8_t *bytes;
    size_t length;
    size_t position;
};

bool read_varint(struct reader *reader, uint64_t *value);

#endif
