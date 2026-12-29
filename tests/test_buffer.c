#include "buffer.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Makes any heap request over 64 MB return NULL instead of stopping. */
const char *__asan_default_options(void)
{
    return "allocator_may_return_null=1:max_allocation_size_mb=64";
}

static void test_append_keeps_every_byte(void)
{
    static uint8_t expected[100000];
    for (size_t i = 0; i < sizeof expected; i++) {
        expected[i] = (uint8_t)(i % 251);
    }

    /* The first two fill 4096 bytes exactly. 20000 needs several doublings. */
    const size_t counts[] = { 1, 4095, 1, 20000, 300, 4096 };
    const size_t count_total = sizeof counts / sizeof counts[0];

    struct buffer buffer = { 0 };
    size_t used = 0;
    for (size_t i = 0; used < sizeof expected; i++) {
        size_t count = counts[i % count_total];
        if (count > sizeof expected - used) {
            count = sizeof expected - used;
        }
        assert(buffer_append(&buffer, expected + used, count));
        used += count;
        assert(buffer.length == used);
        assert(buffer.capacity >= used);
        assert(memcmp(buffer.address, expected, used) == 0);
    }
    buffer_destroy(&buffer);
}

static void test_append_without_room_keeps_old_bytes(void)
{
    const uint8_t bytes[] = { 10, 20, 30 };
    struct buffer buffer = { 0 };
    assert(buffer_append(&buffer, bytes, sizeof bytes));
    size_t capacity = buffer.capacity;

    const size_t too_many = (size_t)128 * 1024 * 1024;
    assert(!buffer_append(&buffer, bytes, too_many));
    assert(buffer.length == sizeof bytes);
    assert(buffer.capacity == capacity);
    assert(buffer.address != NULL);
    assert(memcmp(buffer.address, bytes, sizeof bytes) == 0);
    buffer_destroy(&buffer);
}

int main(void)
{
    test_append_keeps_every_byte();
    test_append_without_room_keeps_old_bytes();
    return 0;
}
