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

/**
 * feed_field must only set either VALUE or CONTENTS, never both.
 */
struct feed_field {
    uint64_t field_number;
    uint64_t value;
    struct reader contents;
};

bool read_field(struct reader *reader, struct feed_field *feed_field);

#endif
