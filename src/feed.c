#include "feed.h"

bool read_varint(struct reader *reader, uint64_t *value)
{
    uint64_t total = 0;

    for (int shift = 0; shift <= 63; shift += 7) {
        if (reader->position >= reader->length) {
            return false;
        }

        uint8_t byte = reader->bytes[reader->position];
        reader->position++;

        uint64_t small = byte & 0x7f;
        total |= small << shift;

        if ((byte & 0x80) == 0) {
            *value = total;
            return true;
        }
    }
    return false;
}

bool read_field(struct reader *reader, struct feed_field *feed_field)
{
    uint64_t kind, label, value;

    if (!read_varint(reader, &label)) {
        return false;
    }
    feed_field->field_number = label / 8;
    kind = label % 8;

    if (!read_varint(reader, &value)) {
        return false;
    }

    if (kind == 0) {
        feed_field->value = value;
        return true;
    }
    if (kind != 2) {
        return false;
    }
    if (value > reader->length - reader->position) {
        return false;
    }

    feed_field->contents.bytes = &reader->bytes[reader->position];
    feed_field->contents.length = value;
    feed_field->contents.position = 0;
    reader->position += value;

    return true;
}
