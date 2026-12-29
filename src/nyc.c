#include "map.h"

#define BLUE { .red = 0, .green = 98, .blue = 207 }

/*
 * Stations that share a street share an x, and gaps leave room for services
 * that aren't here yet. Tracks that run up and down use an even x, and tracks
 * that run across use an even y. Stations sit on the odd numbers between, so
 * a crossing never covers one.
 */

static const struct station stations_A[] = {
    { .name = "Inwood-207 St", .x = 95, .y = 10 },
    { .name = "Dyckman St", .x = 93, .y = 10 },
    { .name = "190 St", .x = 91, .y = 10 },
    { .name = "181 St", .x = 89, .y = 10 },
    { .name = "175 St", .x = 87, .y = 10 },
    { .name = "168 St", .x = 85, .y = 10 },
    { .name = "145 St", .x = 79, .y = 10 },
    { .name = "125 St", .x = 75, .y = 10 },
    { .name = "59 St-Columbus Circle", .x = 57, .y = 10 },
    { .name = "42 St-Port Authority", .x = 49, .y = 10 },
    { .name = "34 St-Penn Station", .x = 47, .y = 10 },
    { .name = "14 St", .x = 39, .y = 10 },
    { .name = "W 4 St", .x = 35, .y = 10 },
    { .name = "Canal St", .x = 31, .y = 10 },
    { .name = "Chambers St", .x = 29, .y = 10 },
    { .name = "Fulton St", .x = 27, .y = 10 },
    { .name = "High St", .x = 21, .y = 10 },
    { .name = "Jay St-MetroTech", .x = 19, .y = 10 },
    { .name = "Hoyt-Schermerhorn Sts", .x = 17, .y = 10 },
    { .x = 12, .y = 10, .is_corner = true },
    { .name = "Nostrand Av", .x = 12, .y = 27 },
    { .name = "Utica Av", .x = 12, .y = 31 },
    { .name = "Broadway Junction", .x = 12, .y = 37 },
    { .name = "Euclid Av", .x = 12, .y = 45 },
    { .name = "Grant Av", .x = 12, .y = 47 },
    { .name = "80 St", .x = 12, .y = 49 },
    { .name = "88 St", .x = 12, .y = 51 },
    { .name = "Rockaway Blvd", .x = 12, .y = 53 },
    { .x = 12, .y = 54, .is_corner = true },
    { .name = "Aqueduct Racetrack", .x = 9, .y = 54 },
    { .name = "Aqueduct-N Conduit Av", .x = 7, .y = 54 },
    { .name = "Howard Beach-JFK Airport", .x = 5, .y = 54 },
    { .name = "Broad Channel", .x = 3, .y = 54 },
    { .x = 0, .y = 54, .is_corner = true },
    { .name = "Beach 67 St", .x = 0, .y = 57 },
    { .name = "Beach 60 St", .x = 0, .y = 59 },
    { .name = "Beach 44 St", .x = 0, .y = 61 },
    { .name = "Beach 36 St", .x = 0, .y = 63 },
    { .name = "Beach 25 St", .x = 0, .y = 65 },
    { .name = "Far Rockaway-Mott Av", .x = 0, .y = 67 },
};

/* The A splits at Rockaway Blvd, so both of its tables have that station. */
static const struct station stations_A_Lefferts[] = {
    { .name = "Rockaway Blvd", .x = 12, .y = 53 },
    { .name = "104 St", .x = 12, .y = 55 },
    { .name = "111 St", .x = 12, .y = 57 },
    { .name = "Ozone Park-Lefferts Blvd", .x = 12, .y = 59 },
};

static const struct station stations_C[] = {
    { .name = "168 St", .x = 85, .y = 12 },
    { .name = "163 St-Amsterdam Av", .x = 83, .y = 12 },
    { .name = "155 St", .x = 81, .y = 12 },
    { .name = "145 St", .x = 79, .y = 12 },
    { .name = "135 St", .x = 77, .y = 12 },
    { .name = "125 St", .x = 75, .y = 12 },
    { .name = "116 St", .x = 73, .y = 12 },
    { .name = "Cathedral Pkwy-110 St", .x = 71, .y = 12 },
    { .name = "103 St", .x = 69, .y = 12 },
    { .name = "96 St", .x = 67, .y = 12 },
    { .name = "86 St", .x = 65, .y = 12 },
    { .name = "81 St", .x = 63, .y = 12 },
    { .name = "72 St", .x = 61, .y = 12 },
    { .name = "59 St-Columbus Circle", .x = 57, .y = 12 },
    { .name = "50 St", .x = 51, .y = 12 },
    { .name = "42 St-Port Authority", .x = 49, .y = 12 },
    { .name = "34 St-Penn Station", .x = 47, .y = 12 },
    { .name = "23 St", .x = 43, .y = 12 },
    { .name = "14 St", .x = 39, .y = 12 },
    { .name = "W 4 St", .x = 35, .y = 12 },
    { .name = "Spring St", .x = 33, .y = 12 },
    { .name = "Canal St", .x = 31, .y = 12 },
    { .name = "Chambers St", .x = 29, .y = 12 },
    { .name = "Fulton St", .x = 27, .y = 12 },
    { .name = "High St", .x = 21, .y = 12 },
    { .name = "Jay St-MetroTech", .x = 19, .y = 12 },
    { .name = "Hoyt-Schermerhorn Sts", .x = 17, .y = 12 },
    { .x = 14, .y = 12, .is_corner = true },
    { .name = "Lafayette Av", .x = 14, .y = 21 },
    { .name = "Clinton-Washington Avs", .x = 14, .y = 23 },
    { .name = "Franklin Av", .x = 14, .y = 25 },
    { .name = "Nostrand Av", .x = 14, .y = 27 },
    { .name = "Kingston-Throop Avs", .x = 14, .y = 29 },
    { .name = "Utica Av", .x = 14, .y = 31 },
    { .name = "Ralph Av", .x = 14, .y = 33 },
    { .name = "Rockaway Av", .x = 14, .y = 35 },
    { .name = "Broadway Junction", .x = 14, .y = 37 },
    { .name = "Liberty Av", .x = 14, .y = 39 },
    { .name = "Van Siclen Av", .x = 14, .y = 41 },
    { .name = "Shepherd Av", .x = 14, .y = 43 },
    { .name = "Euclid Av", .x = 14, .y = 45 },
};

static const struct station stations_E[] = {
    { .name = "Jamaica Center", .x = 54, .y = 89 },
    { .name = "Sutphin Blvd-Archer Av", .x = 54, .y = 87 },
    { .name = "Jamaica-Van Wyck", .x = 54, .y = 85 },
    { .name = "Kew Gardens-Union Tpke", .x = 54, .y = 81 },
    { .name = "Forest Hills-71 Av", .x = 54, .y = 77 },
    { .name = "Jackson Hts-Roosevelt Av", .x = 54, .y = 65 },
    { .name = "Queens Plaza", .x = 54, .y = 53 },
    { .name = "Court Sq-23 St", .x = 54, .y = 51 },
    { .name = "Lexington Av/53 St", .x = 54, .y = 43 },
    { .name = "5 Av/53 St", .x = 54, .y = 35 },
    { .name = "7 Av", .x = 54, .y = 17 },
    { .x = 54, .y = 14, .is_corner = true },
    { .name = "50 St", .x = 51, .y = 14 },
    { .name = "42 St-Port Authority", .x = 49, .y = 14 },
    { .name = "34 St-Penn Station", .x = 47, .y = 14 },
    { .name = "23 St", .x = 43, .y = 14 },
    { .name = "14 St", .x = 39, .y = 14 },
    { .name = "W 4 St", .x = 35, .y = 14 },
    { .name = "Spring St", .x = 33, .y = 14 },
    { .name = "Canal St", .x = 31, .y = 14 },
    { .name = "World Trade Center", .x = 29, .y = 14 },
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
