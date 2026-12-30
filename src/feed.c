#include "feed.h"

// Each message numbers its own fields.
enum { ENTITY_VEHICLE = 4 };
enum { VEHICLE_TRIP = 1, VEHICLE_STATUS = 4, VEHICLE_STOP = 7 };
enum { TRIP_ROUTE = 5 };

enum { STATUS_STOPPED = 1 };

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
    *feed_field = (struct feed_field){ 0 };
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

static bool copy_id(char *id, const struct reader *contents)
{
    if (contents->length >= ID_SIZE) {
        return false;
    }
    for (size_t i = 0; i < contents->length; i++) {
        id[i] = (char)contents->bytes[i];
    }
    id[contents->length] = '\0';
    return true;
}

static bool read_trip(struct reader *trip, struct train *train)
{
    while (trip->position < trip->length) {
        struct feed_field field;
        if (!read_field(trip, &field)) {
            return false;
        }

        if (field.field_number == TRIP_ROUTE) {
            if (!copy_id(train->route, &field.contents)) {
                return false;
            }
        }
    }
    return true;
}

static bool read_vehicle(struct reader *vehicle, struct train *train)
{
    while (vehicle->position < vehicle->length) {
        struct feed_field field;
        if (!read_field(vehicle, &field)) {
            return false;
        }

        if (field.field_number == VEHICLE_TRIP) {
            if (!read_trip(&field.contents, train)) {
                return false;
            }
        } else if (field.field_number == VEHICLE_STATUS) {
            bool is_stopped = field.value == STATUS_STOPPED;
            if (is_stopped != train->is_stopped) {
                train->is_stopped = is_stopped;
            }
        } else if (field.field_number == VEHICLE_STOP) {
            if (!copy_id(train->stop, &field.contents)) {
                return false;
            }
        }
    }
    return true;
}

bool read_train(struct reader *entity, struct train *train)
{
    *train = (struct train){ 0 };

    while (entity->position < entity->length) {
        struct feed_field field;
        if (!read_field(entity, &field)) {
            return false;
        }

        if (field.field_number == ENTITY_VEHICLE) {
            if (!read_vehicle(&field.contents, train)) {
                return false;
            }
        }
    }
    return true;
}
