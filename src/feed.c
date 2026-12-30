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
