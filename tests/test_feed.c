#include "feed.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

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

static void test_read_field_splits_bytes_and_numbers(void)
{
    const uint8_t bytes[] = {
        0x3a, 0x04, 'L', '2', '7', 'S', 0x20, 0x01,
    };
    struct reader reader = { .bytes = bytes, .length = sizeof bytes };

    struct feed_field stop;
    assert(read_field(&reader, &stop));
    assert(stop.field_number == 7);
    assert(stop.contents.length == 4);
    assert(stop.contents.position == 0);
    assert(memcmp(stop.contents.bytes, "L27S", 4) == 0);
    assert(reader.position == 6);

    struct feed_field status;
    assert(read_field(&reader, &status));
    assert(status.field_number == 4);
    assert(status.value == 1);
    assert(reader.position == 8);
}

static void test_read_field_fails_when_bytes_are_missing(void)
{
    const uint8_t bytes[] = { 0x3a, 0x04, 'L', '2', '7', 'S' };
    for (size_t length = 0; length < sizeof bytes; length++) {
        struct reader reader = { .bytes = bytes, .length = length };
        struct feed_field field;
        assert(!read_field(&reader, &field));
    }

    /* Adding this length to the position wraps around to 0. */
    const uint8_t huge[] = {
        0x3a, 0xf5, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x01, 'L',
    };
    struct reader reader = { .bytes = huge, .length = sizeof huge };
    struct feed_field field;
    assert(!read_field(&reader, &field));
}

static void test_read_field_fails_on_other_kinds(void)
{
    const uint8_t kinds[] = { 1, 3, 4, 5, 6, 7 };
    for (size_t i = 0; i < sizeof kinds; i++) {
        const uint8_t bytes[] = { 0x38 + kinds[i], 1, 1, 1, 1, 1, 1, 1, 1 };
        struct reader reader = { .bytes = bytes, .length = sizeof bytes };
        struct feed_field field;
        assert(!read_field(&reader, &field));
    }
}

/* Real entities, saved on 2026-12-29. */
static const uint8_t stopped_train[] = {
    0x0a, 0x01, 0x32, 0x10, 0x00, 0x22, 0x4a, 0x0a, 0x36, 0x0a, 0x0b, 0x30,
    0x37, 0x37, 0x37, 0x35, 0x30, 0x5f, 0x4c, 0x2e, 0x2e, 0x53, 0x2a, 0x01,
    0x4c, 0x30, 0x00, 0x1a, 0x08, 0x32, 0x30, 0x32, 0x36, 0x31, 0x32, 0x32,
    0x39, 0x20, 0x00, 0xca, 0x3e, 0x15, 0x0a, 0x0f, 0x30, 0x4c, 0x20, 0x31,
    0x32, 0x35, 0x37, 0x2b, 0x38, 0x41, 0x56, 0x2f, 0x52, 0x50, 0x59, 0x10,
    0x01, 0x18, 0x03, 0x18, 0x15, 0x3a, 0x04, 0x4c, 0x32, 0x37, 0x53, 0x20,
    0x01, 0x28, 0xb9, 0xfa, 0xcf, 0xd9, 0x06, 0x30, 0x00
};
static const uint8_t moving_train[] = {
    0x0a, 0x01, 0x34, 0x10, 0x00, 0x22, 0x4a, 0x0a, 0x36, 0x0a, 0x0b, 0x30,
    0x37, 0x37, 0x38, 0x35, 0x30, 0x5f, 0x4c, 0x2e, 0x2e, 0x4e, 0x2a, 0x01,
    0x4c, 0x30, 0x00, 0x1a, 0x08, 0x32, 0x30, 0x32, 0x36, 0x31, 0x32, 0x32,
    0x39, 0x20, 0x00, 0xca, 0x3e, 0x15, 0x0a, 0x0f, 0x30, 0x4c, 0x20, 0x31,
    0x32, 0x35, 0x38, 0x2b, 0x52, 0x50, 0x59, 0x2f, 0x38, 0x41, 0x56, 0x10,
    0x01, 0x18, 0x01, 0x18, 0x16, 0x3a, 0x04, 0x4c, 0x30, 0x32, 0x4e, 0x20,
    0x02, 0x28, 0xc3, 0xfa, 0xcf, 0xd9, 0x06, 0x30, 0x00
};
static const uint8_t train_without_status[] = {
    0x0a, 0x06, 0x30, 0x30, 0x30, 0x33, 0x37, 0x35, 0x22, 0x40, 0x0a, 0x30,
    0x0a, 0x0b, 0x30, 0x37, 0x39, 0x31, 0x30, 0x30, 0x5f, 0x37, 0x2e, 0x2e,
    0x4e, 0x1a, 0x08, 0x32, 0x30, 0x32, 0x36, 0x31, 0x32, 0x32, 0x39, 0x2a,
    0x01, 0x37, 0xca, 0x3e, 0x13, 0x0a, 0x0f, 0x30, 0x37, 0x20, 0x31, 0x33,
    0x31, 0x31, 0x20, 0x33, 0x34, 0x48, 0x2f, 0x4d, 0x53, 0x54, 0x10, 0x01,
    0x18, 0x0e, 0x28, 0xd6, 0xfa, 0xcf, 0xd9, 0x06, 0x3a, 0x04, 0x37, 0x30,
    0x39, 0x4e
};
static const uint8_t no_vehicle[] = {
    0x0a, 0x07, 0x30, 0x30, 0x30, 0x30, 0x30, 0x31, 0x41, 0x1a, 0x3f, 0x0a,
    0x3d, 0x0a, 0x0e, 0x30, 0x36, 0x39, 0x30, 0x30, 0x30, 0x5f, 0x41, 0x2e,
    0x2e, 0x4e, 0x35, 0x35, 0x52, 0x12, 0x08, 0x31, 0x31, 0x3a, 0x33, 0x30,
    0x3a, 0x30, 0x30, 0x1a, 0x08, 0x32, 0x30, 0x32, 0x36, 0x31, 0x32, 0x32,
    0x39, 0x2a, 0x01, 0x41, 0xca, 0x3e, 0x13, 0x0a, 0x0f, 0x31, 0x41, 0x20,
    0x31, 0x31, 0x33, 0x30, 0x20, 0x46, 0x41, 0x52, 0x2f, 0x32, 0x30, 0x37,
    0x10, 0x01
};

static bool read_bytes(const uint8_t *bytes, size_t length,
    struct train *train)
{
    struct reader entity = { .bytes = bytes, .length = length };
    return read_train(&entity, train);
}

static void test_read_train_finds_stopped_trains(void)
{
    /* One struct for all three, so nothing may carry over. */
    struct train train;
    assert(read_bytes(stopped_train, sizeof stopped_train, &train));
    assert(strcmp(train.route, "L") == 0);
    assert(strcmp(train.stop, "L27S") == 0);
    assert(train.is_stopped);

    assert(read_bytes(moving_train, sizeof moving_train, &train));
    assert(strcmp(train.stop, "L02N") == 0);
    assert(!train.is_stopped);

    assert(read_bytes(stopped_train, sizeof stopped_train, &train));
    assert(read_bytes(train_without_status, sizeof train_without_status,
        &train));
    assert(strcmp(train.route, "7") == 0);
    assert(strcmp(train.stop, "709N") == 0);
    assert(!train.is_stopped);

    assert(read_bytes(stopped_train, sizeof stopped_train, &train));
    assert(read_bytes(no_vehicle, sizeof no_vehicle, &train));
    assert(!train.is_stopped);
}

static void test_read_train_is_never_stopped_when_cut_short(void)
{
    for (size_t length = 1; length < sizeof stopped_train; length++) {
        /* A block of the exact size, so a read past the end is reported. */
        uint8_t *bytes = malloc(length);
        assert(bytes != NULL);
        memcpy(bytes, stopped_train, length);

        struct train train;
        assert(!read_bytes(bytes, length, &train) || !train.is_stopped);
        free(bytes);
    }
}

static void test_read_train_survives_bad_stops(void)
{
    struct train train;
    const uint8_t longest[] = {
        0x22, 0x09, 0x3a, 0x07, 'A', 'B', 'C', 'D', 'E', 'F', 'G'
    };
    assert(read_bytes(longest, sizeof longest, &train));
    assert(strcmp(train.stop, "ABCDEFG") == 0);

    const uint8_t too_long[] = {
        0x22, 0x0a, 0x3a, 0x08, 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'
    };
    assert(!read_bytes(too_long, sizeof too_long, &train));

    /* Field 7 is a number here, right after a field that holds text. */
    const uint8_t number[] = {
        0x22, 0x0a, 0x32, 0x04, 'J', 'U', 'N', 'K', 0x38, 0x05, 0x20, 0x01
    };
    assert(!read_bytes(number, sizeof number, &train)
        || strcmp(train.stop, "") == 0);
}

int main(void)
{
    test_read_varint_gives_value_and_moves_past_it();
    test_read_varint_fails_when_cut_short();
    test_read_varint_fails_when_too_long();
    test_read_field_splits_bytes_and_numbers();
    test_read_field_fails_when_bytes_are_missing();
    test_read_field_fails_on_other_kinds();
    test_read_train_finds_stopped_trains();
    test_read_train_is_never_stopped_when_cut_short();
    test_read_train_survives_bad_stops();
    return 0;
}
