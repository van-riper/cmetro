#include "feed.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

/* The byte before each number and the one after it belong to other fields. */
static const struct {
    uint8_t bytes[12];
    size_t count;
    uint64_t value;
} numbers[] = {
    { { 0xff, 0x00, 0x01 }, 1, 0 },
    { { 0xff, 0x7f, 0x01 }, 1, 127 },
    { { 0xff, 0xac, 0x02, 0x01 }, 2, 300 },
    { { 0xff, 0xd6, 0xfa, 0xcf, 0xd9, 0x06, 0x01 }, 5, 1798569302 },
    { { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x01,
        0x01 }, 10, UINT64_MAX },
};

enum { NUMBER_COUNT = sizeof numbers / sizeof numbers[0] };

static void test_read_varint_gives_value_and_moves_past_it(void)
{
    for (int i = 0; i < NUMBER_COUNT; i++) {
        struct reader reader = {
            .bytes = numbers[i].bytes,
            .length = sizeof numbers[i].bytes,
            .position = 1,
        };
        uint64_t value = 42;
        assert(read_varint(&reader, &value));
        assert(value == numbers[i].value);
        assert(reader.position == 1 + numbers[i].count);
    }
}

static void test_read_varint_fails_when_cut_short(void)
{
    /* The missing bytes are still there, just past the length. */
    for (int i = 0; i < NUMBER_COUNT; i++) {
        for (size_t kept = 0; kept < numbers[i].count; kept++) {
            struct reader reader = {
                .bytes = numbers[i].bytes,
                .length = 1 + kept,
                .position = 1,
            };
            uint64_t value;
            assert(!read_varint(&reader, &value));
        }
    }
}

static void test_read_varint_fails_when_too_long(void)
{
    const uint8_t bytes[] = {
        0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
        0x00,
    };
    struct reader reader = { .bytes = bytes, .length = sizeof bytes };
    uint64_t value;
    assert(!read_varint(&reader, &value));
}

int main(void)
{
    test_read_varint_gives_value_and_moves_past_it();
    test_read_varint_fails_when_cut_short();
    test_read_varint_fails_when_too_long();
    return 0;
}
