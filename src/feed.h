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

enum { ID_SIZE = 8 };

struct train {
    char route[ID_SIZE];
    char stop[ID_SIZE];
    bool is_stopped;
};

/**
 * Read the train in ENTITY into TRAIN. Returns false if the feed is broken.
 *
 * An entity without a vehicle is fine. It leaves TRAIN empty and not stopped.
 */
bool read_train(struct reader *entity, struct train *train);

#endif
