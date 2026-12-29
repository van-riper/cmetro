#include "map.h"

#define BLUE { .red = 0, .green = 98, .blue = 207 }

/*
 * Stations that share a street share a y, and gaps leave room for services
 * that aren't here yet. Tracks that run up and down use an even x, and tracks
 * that run across use an even y. Stations sit on the odd numbers between, so
 * a crossing never covers one.
 */

static const struct station stations_A[] = {
    { .name = "Inwood-207 St", .x = 10, .y = 1 },
    { .name = "Dyckman St", .x = 10, .y = 3 },
    { .name = "190 St", .x = 10, .y = 5 },
    { .name = "181 St", .x = 10, .y = 7 },
    { .name = "175 St", .x = 10, .y = 9 },
    { .name = "168 St", .x = 10, .y = 11 },
    { .name = "145 St", .x = 10, .y = 17 },
    { .name = "125 St", .x = 10, .y = 21 },
    { .name = "59 St-Columbus Circle", .x = 10, .y = 39 },
    { .name = "42 St-Port Authority", .x = 10, .y = 47 },
    { .name = "34 St-Penn Station", .x = 10, .y = 49 },
    { .name = "14 St", .x = 10, .y = 57 },
    { .name = "W 4 St", .x = 10, .y = 61 },
    { .name = "Canal St", .x = 10, .y = 65 },
    { .name = "Chambers St", .x = 10, .y = 67 },
    { .name = "Fulton St", .x = 10, .y = 69 },
    { .name = "High St", .x = 10, .y = 75 },
    { .name = "Jay St-MetroTech", .x = 10, .y = 77 },
    { .name = "Hoyt-Schermerhorn Sts", .x = 10, .y = 79 },
    { .x = 10, .y = 84, .is_corner = true },
    { .name = "Nostrand Av", .x = 27, .y = 84 },
    { .name = "Utica Av", .x = 31, .y = 84 },
    { .name = "Broadway Junction", .x = 37, .y = 84 },
    { .name = "Euclid Av", .x = 45, .y = 84 },
    { .name = "Grant Av", .x = 47, .y = 84 },
    { .name = "80 St", .x = 49, .y = 84 },
    { .name = "88 St", .x = 51, .y = 84 },
    { .name = "Rockaway Blvd", .x = 53, .y = 84 },
    { .x = 54, .y = 84, .is_corner = true },
    { .name = "Aqueduct Racetrack", .x = 54, .y = 87 },
    { .name = "Aqueduct-N Conduit Av", .x = 54, .y = 89 },
    { .name = "Howard Beach-JFK Airport", .x = 54, .y = 91 },
    { .name = "Broad Channel", .x = 54, .y = 93 },
    { .x = 54, .y = 96, .is_corner = true },
    { .name = "Beach 67 St", .x = 57, .y = 96 },
    { .name = "Beach 60 St", .x = 59, .y = 96 },
    { .name = "Beach 44 St", .x = 61, .y = 96 },
    { .name = "Beach 36 St", .x = 63, .y = 96 },
    { .name = "Beach 25 St", .x = 65, .y = 96 },
    { .name = "Far Rockaway-Mott Av", .x = 67, .y = 96 },
};

/* The A splits at Rockaway Blvd, so both of its tables have that station. */
static const struct station stations_A_Lefferts[] = {
    { .name = "Rockaway Blvd", .x = 53, .y = 84 },
    { .name = "104 St", .x = 55, .y = 84 },
    { .name = "111 St", .x = 57, .y = 84 },
    { .name = "Ozone Park-Lefferts Blvd", .x = 59, .y = 84 },
};

static const struct station stations_C[] = {
    { .name = "168 St", .x = 12, .y = 11 },
    { .name = "163 St-Amsterdam Av", .x = 12, .y = 13 },
    { .name = "155 St", .x = 12, .y = 15 },
    { .name = "145 St", .x = 12, .y = 17 },
    { .name = "135 St", .x = 12, .y = 19 },
    { .name = "125 St", .x = 12, .y = 21 },
    { .name = "116 St", .x = 12, .y = 23 },
    { .name = "Cathedral Pkwy-110 St", .x = 12, .y = 25 },
    { .name = "103 St", .x = 12, .y = 27 },
    { .name = "96 St", .x = 12, .y = 29 },
    { .name = "86 St", .x = 12, .y = 31 },
    { .name = "81 St", .x = 12, .y = 33 },
    { .name = "72 St", .x = 12, .y = 35 },
    { .name = "59 St-Columbus Circle", .x = 12, .y = 39 },
    { .name = "50 St", .x = 12, .y = 45 },
    { .name = "42 St-Port Authority", .x = 12, .y = 47 },
    { .name = "34 St-Penn Station", .x = 12, .y = 49 },
    { .name = "23 St", .x = 12, .y = 53 },
    { .name = "14 St", .x = 12, .y = 57 },
    { .name = "W 4 St", .x = 12, .y = 61 },
    { .name = "Spring St", .x = 12, .y = 63 },
    { .name = "Canal St", .x = 12, .y = 65 },
    { .name = "Chambers St", .x = 12, .y = 67 },
    { .name = "Fulton St", .x = 12, .y = 69 },
    { .name = "High St", .x = 12, .y = 75 },
    { .name = "Jay St-MetroTech", .x = 12, .y = 77 },
    { .name = "Hoyt-Schermerhorn Sts", .x = 12, .y = 79 },
    { .x = 12, .y = 82, .is_corner = true },
    { .name = "Lafayette Av", .x = 21, .y = 82 },
    { .name = "Clinton-Washington Avs", .x = 23, .y = 82 },
    { .name = "Franklin Av", .x = 25, .y = 82 },
    { .name = "Nostrand Av", .x = 27, .y = 82 },
    { .name = "Kingston-Throop Avs", .x = 29, .y = 82 },
    { .name = "Utica Av", .x = 31, .y = 82 },
    { .name = "Ralph Av", .x = 33, .y = 82 },
    { .name = "Rockaway Av", .x = 35, .y = 82 },
    { .name = "Broadway Junction", .x = 37, .y = 82 },
    { .name = "Liberty Av", .x = 39, .y = 82 },
    { .name = "Van Siclen Av", .x = 41, .y = 82 },
    { .name = "Shepherd Av", .x = 43, .y = 82 },
    { .name = "Euclid Av", .x = 45, .y = 82 },
};

static const struct station stations_E[] = {
    { .name = "Jamaica Center", .x = 89, .y = 42 },
    { .name = "Sutphin Blvd-Archer Av", .x = 87, .y = 42 },
    { .name = "Jamaica-Van Wyck", .x = 85, .y = 42 },
    { .name = "Kew Gardens-Union Tpke", .x = 81, .y = 42 },
    { .name = "Forest Hills-71 Av", .x = 77, .y = 42 },
    { .name = "Jackson Hts-Roosevelt Av", .x = 65, .y = 42 },
    { .name = "Queens Plaza", .x = 53, .y = 42 },
    { .name = "Court Sq-23 St", .x = 51, .y = 42 },
    { .name = "Lexington Av/53 St", .x = 43, .y = 42 },
    { .name = "5 Av/53 St", .x = 35, .y = 42 },
    { .name = "7 Av", .x = 17, .y = 42 },
    { .x = 14, .y = 42, .is_corner = true },
    { .name = "50 St", .x = 14, .y = 45 },
    { .name = "42 St-Port Authority", .x = 14, .y = 47 },
    { .name = "34 St-Penn Station", .x = 14, .y = 49 },
    { .name = "23 St", .x = 14, .y = 53 },
    { .name = "14 St", .x = 14, .y = 57 },
    { .name = "W 4 St", .x = 14, .y = 61 },
    { .name = "Spring St", .x = 14, .y = 63 },
    { .name = "Canal St", .x = 14, .y = 65 },
    { .name = "World Trade Center", .x = 14, .y = 67 },
};

static const struct service services[SERVICE_COUNT] = {
    {
        .name = "A",
        .color = BLUE,
        .station_count = sizeof stations_A / sizeof stations_A[0],
        .stations = stations_A,
    },
    {
        .name = "A",
        .color = BLUE,
        .station_count =
            sizeof stations_A_Lefferts / sizeof stations_A_Lefferts[0],
        .stations = stations_A_Lefferts,
    },
    {
        .name = "C",
        .color = BLUE,
        .station_count = sizeof stations_C / sizeof stations_C[0],
        .stations = stations_C,
    },
    {
        .name = "E",
        .color = BLUE,
        .station_count = sizeof stations_E / sizeof stations_E[0],
        .stations = stations_E,
    },
};

const struct service *get_services(void)
{
    return &services[0];
}
