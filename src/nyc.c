#include "map.h"

#define RED { .red = 216, .green = 34, .blue = 51 }
#define GREEN { .red = 0, .green = 153, .blue = 82 }
#define PURPLE { .red = 154, .green = 56, .blue = 161 }
#define BLUE { .red = 0, .green = 98, .blue = 207 }
#define ORANGE { .red = 235, .green = 104, .blue = 0 }
#define LIME { .red = 121, .green = 149, .blue = 52 }
#define BROWN { .red = 142, .green = 92, .blue = 51 }
#define GRAY { .red = 124, .green = 133, .blue = 140 }
#define YELLOW { .red = 246, .green = 188, .blue = 38 }

enum {
    FEED_1234567S,
    FEED_ACE,
    FEED_BDFM,
    FEED_G,
    FEED_JZ,
    FEED_NQRW,
    FEED_L,
};

#define SERVICE(service_name, service_feed, service_color, table)              \
    {                                                                          \
        .name = service_name,                                                  \
        .feed = service_feed,                                                  \
        .color = service_color,                                                \
        .station_count = sizeof table / sizeof table[0],                       \
        .stations = table,                                                     \
    }

/*
 * Tracks run only straight across or straight up and down. Keep each station
 * off other services' tracks, since a track drawn over it hides its light.
 */

static const struct station stations_1[] = {
    { .id = "101", .x = 169, .y = 6 }, // Van Cortlandt Park-242 St
    { .id = "103", .x = 165, .y = 6 }, // 238 St
    { .id = "104", .x = 161, .y = 6 }, // 231 St
    { .id = "106", .x = 158, .y = 6 }, // Marble Hill-225 St
    { .id = "107", .x = 153, .y = 6 }, // 215 St
    { .id = "108", .x = 149, .y = 6 }, // 207 St
    { .id = "109", .x = 147, .y = 6 }, // Dyckman St
    { .id = "110", .x = 143, .y = 6 }, // 191 St
    { .id = "111", .x = 141, .y = 6 }, // 181 St
    { .id = "112", .x = 137, .y = 6 }, // 168 St-Washington Hts
    { .x = 135, .y = 6, .is_corner = true },
    { .x = 135, .y = 2, .is_corner = true },
    { .id = "113", .x = 133, .y = 2 }, // 157 St
    { .id = "114", .x = 127, .y = 2 }, // 145 St
    { .id = "115", .x = 119, .y = 2 }, // 137 St-City College
    { .id = "116", .x = 111, .y = 2 }, // 125 St
    { .id = "117", .x = 105, .y = 2 }, // 116 St-Columbia University
    { .id = "118", .x = 100, .y = 2 }, // Cathedral Pkwy (110 St)
    { .id = "119", .x = 94, .y = 2 },  // 103 St
    { .id = "120", .x = 89, .y = 2 },  // 96 St
    { .x = 88, .y = 2, .is_corner = true },
    { .id = "121", .x = 88, .y = 6 },  // 86 St
    { .id = "122", .x = 88, .y = 11 }, // 79 St
    { .x = 88, .y = 14, .is_corner = true },
    { .id = "123", .x = 85, .y = 14 }, // 72 St
    { .id = "124", .x = 80, .y = 14 }, // 66 St-Lincoln Center
    { .id = "125", .x = 75, .y = 14 }, // 59 St-Columbus Circle
    { .id = "126", .x = 70, .y = 14 }, // 50 St
    { .id = "127", .x = 64, .y = 14 }, // Times Sq-42 St
    { .id = "128", .x = 59, .y = 14 }, // 34 St-Penn Station
    { .id = "129", .x = 54, .y = 14 }, // 28 St
    { .id = "130", .x = 49, .y = 14 }, // 23 St
    { .id = "131", .x = 43, .y = 14 }, // 18 St
    { .id = "132", .x = 38, .y = 14 }, // 14 St
    { .id = "133", .x = 33, .y = 14 }, // Christopher St-Stonewall
    { .id = "134", .x = 28, .y = 14 }, // Houston St
    { .x = 26, .y = 14, .is_corner = true },
    { .id = "135", .x = 26, .y = 18 }, // Canal St
    { .id = "136", .x = 26, .y = 23 }, // Franklin St
    { .id = "137", .x = 26, .y = 28 }, // Chambers St
    { .id = "138", .x = 26, .y = 33 }, // WTC Cortlandt
    { .id = "139", .x = 26, .y = 39 }, // Rector St
    { .x = 26, .y = 41, .is_corner = true },
    { .id = "142", .x = 29, .y = 41 }, // South Ferry
};

static const struct station stations_2[] = {
    { .id = "201", .x = 169, .y = 54 }, // Wakefield-241 St
    { .id = "204", .x = 167, .y = 54 }, // Nereid Av
    { .id = "205", .x = 165, .y = 54 }, // 233 St
    { .id = "206", .x = 163, .y = 54 }, // 225 St
    { .id = "207", .x = 161, .y = 54 }, // 219 St
    { .id = "208", .x = 159, .y = 54 }, // Gun Hill Rd
    { .id = "209", .x = 157, .y = 54 }, // Burke Av
    { .id = "210", .x = 155, .y = 54 }, // Allerton Av
    { .id = "211", .x = 153, .y = 54 }, // Pelham Pkwy
    { .id = "212", .x = 151, .y = 54 }, // Bronx Park East
    { .id = "213", .x = 147, .y = 54 }, // E 180 St
    { .id = "214", .x = 145, .y = 54 }, // West Farms Sq-E Tremont Av
    { .id = "215", .x = 143, .y = 54 }, // 174 St
    { .id = "216", .x = 141, .y = 54 }, // Freeman St
    { .id = "217", .x = 139, .y = 54 }, // Simpson St
    { .id = "218", .x = 137, .y = 54 }, // Intervale Av
    { .x = 136, .y = 54, .is_corner = true },
    { .id = "219", .x = 136, .y = 53 }, // Prospect Av
    { .id = "220", .x = 136, .y = 51 }, // Jackson Av
    { .id = "221", .x = 136, .y = 49 }, // 3 Av-149 St
    { .id = "222", .x = 136, .y = 47 }, // 149 St-Hostos
    { .x = 136, .y = 28, .is_corner = true },
    { .id = "224", .x = 127, .y = 28 }, // 135 St
    { .id = "225", .x = 125, .y = 28 }, // 125 St
    { .id = "226", .x = 123, .y = 28 }, // 116 St
    { .id = "227", .x = 121, .y = 28 }, // 110 St-Malcolm X Plaza
    { .x = 118, .y = 28, .is_corner = true },
    { .x = 118, .y = 4, .is_corner = true },
    { .id = "120", .x = 115, .y = 4 }, // 96 St
    { .id = "123", .x = 111, .y = 4 }, // 72 St
    { .id = "127", .x = 104, .y = 4 }, // Times Sq-42 St
    { .id = "128", .x = 97, .y = 4 },  // 34 St-Penn Station
    { .id = "132", .x = 90, .y = 4 },  // 14 St
    { .id = "137", .x = 90, .y = 11 }, // Chambers St
    { .x = 90, .y = 16, .is_corner = true },
    { .id = "228", .x = 88, .y = 16 }, // Park Place
    { .id = "229", .x = 81, .y = 16 }, // Fulton St
    { .id = "230", .x = 74, .y = 16 }, // Wall St
    { .id = "231", .x = 67, .y = 16 }, // Clark St
    { .id = "232", .x = 60, .y = 16 }, // Borough Hall
    { .id = "233", .x = 53, .y = 16 }, // Hoyt St
    { .id = "234", .x = 46, .y = 16 }, // Nevins St
    { .id = "235", .x = 39, .y = 16 }, // Atlantic Av-Barclays Ctr
    { .x = 38, .y = 16, .is_corner = true },
    { .id = "236", .x = 38, .y = 22 }, // Bergen St
    { .id = "237", .x = 38, .y = 29 }, // Grand Army Plaza
    { .id = "238", .x = 38, .y = 36 }, // Eastern Pkwy-Brooklyn Museum
    { .id = "239", .x = 38, .y = 43 }, // Franklin Av-Medgar Evers College
    { .id = "241", .x = 38, .y = 50 }, // President St-Medgar Evers College
    { .id = "242", .x = 38, .y = 57 }, // Sterling St
    { .id = "243", .x = 38, .y = 63 }, // Winthrop St
    { .id = "244", .x = 38, .y = 71 }, // Church Av
    { .id = "245", .x = 38, .y = 78 }, // Beverly Rd
    { .x = 38, .y = 80, .is_corner = true },
    { .id = "246", .x = 33, .y = 80 }, // Newkirk Av-Little Haiti
    { .id = "247", .x = 26, .y = 80 }, // Flatbush Av-Brooklyn College
};

static const struct station stations_3[] = {
    { .id = "301", .x = 131, .y = 22 }, // Harlem-148 St
    { .id = "302", .x = 131, .y = 26 }, // 145 St
    { .id = "224", .x = 127, .y = 26 }, // 135 St
    { .id = "225", .x = 125, .y = 26 }, // 125 St
    { .id = "226", .x = 123, .y = 26 }, // 116 St
    { .id = "227", .x = 121, .y = 26 }, // 110 St-Malcolm X Plaza
    { .x = 120, .y = 26, .is_corner = true },
    { .x = 120, .y = 6, .is_corner = true },
    { .id = "120", .x = 115, .y = 6 }, // 96 St
    { .id = "123", .x = 111, .y = 6 }, // 72 St
    { .id = "127", .x = 105, .y = 6 }, // Times Sq-42 St
    { .id = "128", .x = 98, .y = 6 },  // 34 St-Penn Station
    { .id = "132", .x = 92, .y = 6 },  // 14 St
    { .id = "137", .x = 92, .y = 13 }, // Chambers St
    { .x = 92, .y = 18, .is_corner = true },
    { .id = "228", .x = 91, .y = 18 }, // Park Place
    { .id = "229", .x = 84, .y = 18 }, // Fulton St
    { .id = "230", .x = 78, .y = 18 }, // Wall St
    { .id = "231", .x = 71, .y = 18 }, // Clark St
    { .id = "232", .x = 65, .y = 18 }, // Borough Hall
    { .id = "233", .x = 58, .y = 18 }, // Hoyt St
    { .id = "234", .x = 52, .y = 18 }, // Nevins St
    { .id = "235", .x = 45, .y = 18 }, // Atlantic Av-Barclays Ctr
    { .x = 40, .y = 18, .is_corner = true },
    { .id = "236", .x = 40, .y = 19 }, // Bergen St
    { .id = "237", .x = 40, .y = 25 }, // Grand Army Plaza
    { .id = "238", .x = 40, .y = 32 }, // Eastern Pkwy-Brooklyn Museum
    { .id = "239", .x = 40, .y = 38 }, // Franklin Av-Medgar Evers College
    { .id = "248", .x = 40, .y = 44 }, // Nostrand Av
    { .id = "249", .x = 40, .y = 52 }, // Kingston Av
    { .id = "250", .x = 40, .y = 58 }, // Crown Hts-Utica Av
    { .id = "251", .x = 40, .y = 65 }, // Sutter Av-Rutland Rd
    { .id = "252", .x = 40, .y = 71 }, // Saratoga Av
    { .id = "253", .x = 40, .y = 77 }, // Rockaway Av
    { .id = "254", .x = 40, .y = 84 }, // Junius St
    { .x = 40, .y = 88, .is_corner = true },
    { .id = "255", .x = 42, .y = 88 }, // Pennsylvania Av
    { .id = "256", .x = 49, .y = 88 }, // Van Siclen Av
    { .id = "257", .x = 55, .y = 88 }, // New Lots Av
};

static const struct station stations_4[] = {
    { .id = "401", .x = 163, .y = 36 }, // Woodlawn
    { .id = "402", .x = 161, .y = 36 }, // Mosholu Pkwy
    { .id = "405", .x = 159, .y = 36 }, // Bedford Park Blvd-Lehman College
    { .id = "406", .x = 157, .y = 36 }, // Kingsbridge Rd
    { .id = "407", .x = 155, .y = 36 }, // Fordham Rd
    { .id = "408", .x = 153, .y = 36 }, // 183 St
    { .id = "409", .x = 151, .y = 36 }, // Burnside Av
    { .id = "410", .x = 149, .y = 36 }, // 176 St
    { .id = "411", .x = 147, .y = 36 }, // Mt Eden Av
    { .id = "412", .x = 145, .y = 36 }, // 170 St
    { .id = "413", .x = 143, .y = 36 }, // 167 St
    { .id = "414", .x = 141, .y = 36 }, // 161 St-Yankee Stadium
    { .id = "415", .x = 135, .y = 36 }, // 149 St-Hostos
    { .id = "416", .x = 133, .y = 36 }, // 138 St-Grand Concourse
    { .id = "621", .x = 127, .y = 36 }, // 125 St
    { .id = "626", .x = 117, .y = 36 }, // 86 St
    { .id = "629", .x = 105, .y = 36 }, // 59 St
    { .id = "631", .x = 95, .y = 36 },  // Grand Central-42 St
    { .id = "635", .x = 87, .y = 36 },  // 14 St-Union Sq
    { .id = "640", .x = 79, .y = 36 },  // Brooklyn Bridge-City Hall
    { .id = "418", .x = 71, .y = 36 },  // Fulton St
    { .id = "419", .x = 65, .y = 36 },  // Wall St
    { .x = 62, .y = 36, .is_corner = true },
    { .id = "420", .x = 62, .y = 41 }, // Bowling Green
    { .id = "423", .x = 62, .y = 49 }, // Borough Hall
    { .id = "234", .x = 62, .y = 57 }, // Nevins St
    { .id = "235", .x = 62, .y = 65 }, // Atlantic Av-Barclays Ctr
    { .id = "239", .x = 62, .y = 73 }, // Franklin Av-Medgar Evers College
    { .id = "250", .x = 62, .y = 80 }, // Crown Hts-Utica Av
};

static const struct station stations_5[] = {
    { .id = "501", .x = 167, .y = 62 }, // Eastchester-Dyre Av
    { .id = "502", .x = 165, .y = 62 }, // Baychester Av
    { .id = "503", .x = 163, .y = 62 }, // Gun Hill Rd
    { .id = "504", .x = 161, .y = 62 }, // Pelham Pkwy
    { .id = "505", .x = 159, .y = 62 }, // Morris Park
    { .x = 150, .y = 62, .is_corner = true },
    { .id = "213", .x = 150, .y = 56 }, // E 180 St
    { .id = "214", .x = 147, .y = 56 }, // West Farms Sq-E Tremont Av
    { .id = "215", .x = 145, .y = 56 }, // 174 St
    { .id = "216", .x = 143, .y = 56 }, // Freeman St
    { .id = "217", .x = 139, .y = 56 }, // Simpson St
    { .id = "218", .x = 137, .y = 56 }, // Intervale Av
    { .id = "219", .x = 135, .y = 56 }, // Prospect Av
    { .x = 134, .y = 56, .is_corner = true },
    { .id = "220", .x = 134, .y = 55 }, // Jackson Av
    { .id = "221", .x = 134, .y = 51 }, // 3 Av-149 St
    { .id = "222", .x = 134, .y = 49 }, // 149 St-Hostos
    { .x = 134, .y = 38, .is_corner = true },
    { .id = "416", .x = 133, .y = 38 }, // 138 St-Grand Concourse
    { .id = "621", .x = 127, .y = 38 }, // 125 St
    { .id = "626", .x = 117, .y = 38 }, // 86 St
    { .id = "629", .x = 105, .y = 38 }, // 59 St
    { .id = "631", .x = 95, .y = 38 },  // Grand Central-42 St
    { .id = "635", .x = 87, .y = 38 },  // 14 St-Union Sq
    { .id = "640", .x = 81, .y = 38 },  // Brooklyn Bridge-City Hall
    { .id = "418", .x = 73, .y = 38 },  // Fulton St
    { .id = "419", .x = 67, .y = 38 },  // Wall St
    { .x = 64, .y = 38, .is_corner = true },
    { .id = "420", .x = 64, .y = 43 }, // Bowling Green
    { .id = "423", .x = 64, .y = 49 }, // Borough Hall
    { .id = "234", .x = 64, .y = 57 }, // Nevins St
    { .id = "235", .x = 64, .y = 63 }, // Atlantic Av-Barclays Ctr
    { .id = "239", .x = 64, .y = 71 }, // Franklin Av-Medgar Evers College
    { .id = "241", .x = 64, .y = 77 }, // President St-Medgar Evers College
    { .x = 64, .y = 82, .is_corner = true },
    { .id = "242", .x = 61, .y = 82 }, // Sterling St
    { .id = "243", .x = 55, .y = 82 }, // Winthrop St
    { .id = "244", .x = 47, .y = 82 }, // Church Av
    { .id = "245", .x = 41, .y = 82 }, // Beverly Rd
    { .id = "246", .x = 33, .y = 82 }, // Newkirk Av-Little Haiti
    { .id = "247", .x = 26, .y = 82 }, // Flatbush Av-Brooklyn College
};

static const struct station stations_6[] = {
    { .id = "601", .x = 157, .y = 70 }, // Pelham Bay Park
    { .id = "602", .x = 155, .y = 70 }, // Buhre Av
    { .id = "603", .x = 153, .y = 70 }, // Middletown Rd
    { .id = "604", .x = 151, .y = 70 }, // Westchester Sq-E Tremont Av
    { .id = "606", .x = 149, .y = 70 }, // Zerega Av
    { .id = "607", .x = 147, .y = 70 }, // Castle Hill Av
    { .id = "608", .x = 143, .y = 70 }, // Parkchester
    { .id = "609", .x = 143, .y = 67 }, // St Lawrence Av
    { .id = "610", .x = 143, .y = 63 }, // Morrison Av-Soundview
    { .id = "611", .x = 143, .y = 60 }, // Elder Av
    { .id = "612", .x = 139, .y = 60 }, // Whitlock Av
    { .id = "613", .x = 135, .y = 60 }, // Hunts Point Av
    { .x = 132, .y = 60, .is_corner = true },
    { .id = "614", .x = 132, .y = 59 }, // Longwood Av
    { .id = "615", .x = 132, .y = 55 }, // E 149 St
    { .id = "616", .x = 132, .y = 51 }, // E 143 St-St Mary's St
    { .id = "617", .x = 132, .y = 47 }, // Cypress Av
    { .id = "618", .x = 132, .y = 43 }, // Brook Av
    { .x = 132, .y = 40, .is_corner = true },
    { .id = "619", .x = 131, .y = 40 }, // 3 Av-138 St
    { .id = "621", .x = 127, .y = 40 }, // 125 St
    { .id = "622", .x = 125, .y = 40 }, // 116 St
    { .id = "623", .x = 123, .y = 40 }, // 110 St
    { .id = "624", .x = 121, .y = 40 }, // 103 St
    { .id = "625", .x = 119, .y = 40 }, // 96 St
    { .id = "626", .x = 117, .y = 40 }, // 86 St
    { .id = "627", .x = 113, .y = 40 }, // 77 St
    { .id = "628", .x = 109, .y = 40 }, // 68 St-Hunter College
    { .id = "629", .x = 105, .y = 40 }, // 59 St
    { .id = "630", .x = 101, .y = 40 }, // 51 St
    { .id = "631", .x = 95, .y = 40 },  // Grand Central-42 St
    { .id = "632", .x = 91, .y = 40 },  // 33 St
    { .id = "633", .x = 89, .y = 40 },  // 28 St
    { .id = "634", .x = 85, .y = 40 },  // 23 St-Baruch College
    { .id = "635", .x = 83, .y = 40 },  // 14 St-Union Sq
    { .id = "636", .x = 79, .y = 40 },  // Astor Pl
    { .id = "637", .x = 77, .y = 40 },  // Bleecker St
    { .id = "638", .x = 73, .y = 40 },  // Spring St
    { .id = "639", .x = 71, .y = 40 },  // Canal St
    { .id = "640", .x = 67, .y = 40 },  // Brooklyn Bridge-City Hall
};

static const struct station stations_7[] = {
    { .id = "701", .x = 129, .y = 85 }, // Flushing-Main St
    { .id = "702", .x = 126, .y = 85 }, // Mets-Willets Point
    { .id = "705", .x = 122, .y = 85 }, // 111 St
    { .id = "706", .x = 119, .y = 85 }, // 103 St-Corona Plaza
    { .id = "707", .x = 119, .y = 81 }, // Junction Blvd
    { .id = "708", .x = 119, .y = 78 }, // 90 St-Elmhurst Av
    { .id = "709", .x = 119, .y = 74 }, // 82 St-Jackson Hts
    { .id = "710", .x = 119, .y = 71 }, // 74 St-Broadway
    { .id = "711", .x = 119, .y = 68 }, // 69 St
    { .id = "712", .x = 119, .y = 64 }, // 61 St-Woodside
    { .x = 119, .y = 63, .is_corner = true },
    { .id = "713", .x = 111, .y = 63 }, // 52 St
    { .id = "714", .x = 104, .y = 63 }, // 46 St-Bliss St
    { .id = "715", .x = 96, .y = 63 },  // 40 St-Lowery St
    { .id = "716", .x = 87, .y = 63 },  // 33 St-Rawson St
    { .x = 86, .y = 63, .is_corner = true },
    { .id = "718", .x = 86, .y = 57 }, // Queensboro Plaza
    { .id = "719", .x = 86, .y = 49 }, // Court Sq
    { .id = "720", .x = 86, .y = 41 }, // Hunters Point Av
    { .id = "721", .x = 86, .y = 33 }, // Vernon Blvd-Jackson Av
    { .id = "723", .x = 86, .y = 25 }, // Grand Central-42 St
    { .id = "724", .x = 86, .y = 17 }, // 5 Av
    { .id = "725", .x = 86, .y = 9 },  // Times Sq-42 St
    { .x = 86, .y = 3, .is_corner = true },
    { .id = "726", .x = 83, .y = 3 }, // 34 St-Hudson Yards
};

static const struct station stations_A[] = {
    { .id = "A02", .x = 149, .y = 2 }, // Inwood-207 St
    { .id = "A03", .x = 147, .y = 2 }, // Dyckman St
    { .id = "A05", .x = 143, .y = 2 }, // 190 St
    { .id = "A06", .x = 141, .y = 2 }, // 181 St
    { .x = 139, .y = 2, .is_corner = true },
    { .id = "A07", .x = 139, .y = 7 }, // 175 St
    { .x = 139, .y = 8, .is_corner = true },
    { .id = "A09", .x = 133, .y = 8 }, // 168 St
    { .id = "A12", .x = 129, .y = 8 }, // 145 St
    { .id = "A15", .x = 123, .y = 8 }, // 125 St
    { .id = "A24", .x = 107, .y = 8 }, // 59 St-Columbus Circle
    { .id = "A27", .x = 95, .y = 8 },  // 42 St-Port Authority Bus Terminal
    { .id = "A28", .x = 83, .y = 8 },  // 34 St-Penn Station
    { .id = "A31", .x = 71, .y = 8 },  // 14 St
    { .id = "A32", .x = 61, .y = 8 },  // W 4 St-Wash Sq
    { .id = "A34", .x = 49, .y = 8 },  // Canal St
    { .id = "A36", .x = 37, .y = 8 },  // Chambers St
    { .x = 32, .y = 8, .is_corner = true },
    { .id = "A38", .x = 32, .y = 15 }, // Fulton St
    { .id = "A40", .x = 32, .y = 27 }, // High St
    { .id = "A41", .x = 32, .y = 39 }, // Jay St-MetroTech
    { .id = "A42", .x = 32, .y = 49 }, // Hoyt-Schermerhorn Sts
    { .x = 32, .y = 51, .is_corner = true },
    { .id = "A46", .x = 42, .y = 51 }, // Nostrand Av
    { .id = "A48", .x = 55, .y = 51 }, // Utica Av
    { .id = "A51", .x = 66, .y = 51 }, // Broadway Junction
    { .id = "A55", .x = 77, .y = 51 }, // Euclid Av
    { .x = 80, .y = 51, .is_corner = true },
    { .id = "A57", .x = 80, .y = 61 }, // Grant Av
    { .id = "A59", .x = 80, .y = 71 }, // 80 St
    { .id = "A60", .x = 80, .y = 83 }, // 88 St
    { .id = "A61", .x = 80, .y = 95 }, // Rockaway Blvd
    { .x = 80, .y = 97, .is_corner = true },
    { .id = "H01", .x = 78, .y = 97 },  // Aqueduct Racetrack
    { .id = "H02", .x = 74, .y = 97 },  // Aqueduct-N Conduit Av
    { .id = "H03", .x = 71, .y = 97 },  // Howard Beach-JFK Airport
    { .id = "H04", .x = 66, .y = 97 },  // Broad Channel
    { .id = "H06", .x = 66, .y = 101 }, // Beach 67 St
    { .id = "H07", .x = 68, .y = 101 }, // Beach 60 St
    { .id = "H08", .x = 71, .y = 101 }, // Beach 44 St
    { .id = "H09", .x = 74, .y = 101 }, // Beach 36 St
    { .id = "H10", .x = 77, .y = 101 }, // Beach 25 St
    { .id = "H11", .x = 80, .y = 101 }, // Far Rockaway-Mott Av
};

/* The A splits at Rockaway Blvd, so both of its tables have that station. */
static const struct station stations_A_Lefferts[] = {
    { .id = "A61", .x = 80, .y = 95 }, // Rockaway Blvd
    { .id = "A63", .x = 82, .y = 95 }, // 104 St
    { .id = "A64", .x = 85, .y = 95 }, // 111 St
    { .id = "A65", .x = 87, .y = 95 }, // Ozone Park-Lefferts Blvd
};

static const struct station stations_C[] = {
    { .id = "A09", .x = 133, .y = 10 }, // 168 St
    { .id = "A10", .x = 131, .y = 10 }, // 163 St-Amsterdam Av
    { .id = "A11", .x = 129, .y = 10 }, // 155 St
    { .id = "A12", .x = 127, .y = 10 }, // 145 St
    { .id = "A14", .x = 125, .y = 10 }, // 135 St
    { .id = "A15", .x = 123, .y = 10 }, // 125 St
    { .id = "A16", .x = 121, .y = 10 }, // 116 St
    { .id = "A17", .x = 119, .y = 10 }, // Cathedral Pkwy (110 St)
    { .id = "A18", .x = 117, .y = 10 }, // 103 St
    { .id = "A19", .x = 115, .y = 10 }, // 96 St
    { .id = "A20", .x = 113, .y = 10 }, // 86 St
    { .id = "A21", .x = 111, .y = 10 }, // 81 St-Museum of Natural History
    { .id = "A22", .x = 109, .y = 10 }, // 72 St
    { .id = "A24", .x = 107, .y = 10 }, // 59 St-Columbus Circle
    { .id = "A25", .x = 101, .y = 10 }, // 50 St
    { .id = "A27", .x = 95, .y = 10 },  // 42 St-Port Authority Bus Terminal
    { .id = "A28", .x = 87, .y = 10 },  // 34 St-Penn Station
    { .id = "A30", .x = 81, .y = 10 },  // 23 St
    { .id = "A31", .x = 73, .y = 10 },  // 14 St
    { .id = "A32", .x = 67, .y = 10 },  // W 4 St-Wash Sq
    { .id = "A33", .x = 59, .y = 10 },  // Spring St
    { .id = "A34", .x = 51, .y = 10 },  // Canal St
    { .id = "A36", .x = 45, .y = 10 },  // Chambers St
    { .id = "A38", .x = 37, .y = 10 },  // Fulton St
    { .x = 34, .y = 10, .is_corner = true },
    { .id = "A40", .x = 34, .y = 15 }, // High St
    { .id = "A41", .x = 34, .y = 21 }, // Jay St-MetroTech
    { .id = "A42", .x = 34, .y = 29 }, // Hoyt-Schermerhorn Sts
    { .id = "A43", .x = 34, .y = 35 }, // Lafayette Av
    { .id = "A44", .x = 34, .y = 43 }, // Clinton-Washington Avs
    { .id = "A45", .x = 34, .y = 49 }, // Franklin Av
    { .x = 34, .y = 53, .is_corner = true },
    { .id = "A46", .x = 39, .y = 53 }, // Nostrand Av
    { .id = "A47", .x = 45, .y = 53 }, // Kingston-Throop Avs
    { .id = "A48", .x = 53, .y = 53 }, // Utica Av
    { .id = "A49", .x = 60, .y = 53 }, // Ralph Av
    { .id = "A50", .x = 68, .y = 53 }, // Rockaway Av
    { .id = "A51", .x = 75, .y = 53 }, // Broadway Junction
    { .x = 76, .y = 53, .is_corner = true },
    { .id = "A52", .x = 76, .y = 59 }, // Liberty Av
    { .id = "A53", .x = 76, .y = 67 }, // Van Siclen Av
    { .id = "A54", .x = 76, .y = 75 }, // Shepherd Av
    { .id = "A55", .x = 76, .y = 81 }, // Euclid Av
};

static const struct station stations_E[] = {
    { .id = "G05", .x = 107, .y = 95 }, // Jamaica Center-York College
    { .id = "G06", .x = 104, .y = 95 }, // Sutphin Blvd-Archer Av-JFK Airport
    { .x = 102, .y = 95, .is_corner = true },
    { .id = "G07", .x = 102, .y = 91 }, // Jamaica-Van Wyck
    { .x = 102, .y = 87, .is_corner = true },
    { .x = 106, .y = 87, .is_corner = true },
    { .id = "F06", .x = 106, .y = 85 }, // Kew Gardens-Union Tpke
    { .id = "G08", .x = 106, .y = 83 }, // Forest Hills-71 Av
    { .id = "G14", .x = 106, .y = 71 }, // Jackson Hts-Roosevelt Av
    { .id = "G21", .x = 106, .y = 61 }, // Queens Plaza
    { .x = 106, .y = 60, .is_corner = true },
    { .x = 102, .y = 60, .is_corner = true },
    { .id = "F09", .x = 102, .y = 53 }, // Court Sq-23 St
    { .id = "F11", .x = 102, .y = 39 }, // Lexington Av/53 St
    { .id = "F12", .x = 102, .y = 29 }, // 5 Av/53 St
    { .id = "D14", .x = 102, .y = 19 }, // 7 Av
    { .x = 102, .y = 12, .is_corner = true },
    { .id = "A25", .x = 98, .y = 12 }, // 50 St
    { .id = "A27", .x = 93, .y = 12 }, // 42 St-Port Authority Bus Terminal
    { .id = "A28", .x = 85, .y = 12 }, // 34 St-Penn Station
    { .id = "A30", .x = 77, .y = 12 }, // 23 St
    { .id = "A31", .x = 69, .y = 12 }, // 14 St
    { .id = "A32", .x = 61, .y = 12 }, // W 4 St-Wash Sq
    { .id = "A33", .x = 53, .y = 12 }, // Spring St
    { .id = "A34", .x = 45, .y = 12 }, // Canal St
    { .id = "E01", .x = 37, .y = 12 }, // World Trade Center
};

static const struct station stations_B[] = {
    { .id = "D03", .x = 157, .y = 42 }, // Bedford Park Blvd
    { .id = "D04", .x = 155, .y = 42 }, // Kingsbridge Rd
    { .id = "D05", .x = 153, .y = 42 }, // Fordham Rd
    { .id = "D06", .x = 151, .y = 42 }, // 182-183 Sts
    { .id = "D07", .x = 149, .y = 42 }, // Tremont Av
    { .id = "D08", .x = 147, .y = 42 }, // 174-175 Sts
    { .id = "D09", .x = 145, .y = 42 }, // 170 St
    { .id = "D10", .x = 143, .y = 42 }, // 167 St
    { .id = "D11", .x = 140, .y = 42 }, // 161 St-Yankee Stadium
    { .x = 140, .y = 14, .is_corner = true },
    { .id = "D12", .x = 137, .y = 14 }, // 155 St
    { .id = "D13", .x = 135, .y = 14 }, // 145 St
    { .id = "A14", .x = 131, .y = 14 }, // 135 St
    { .id = "A15", .x = 129, .y = 14 }, // 125 St
    { .id = "A16", .x = 127, .y = 14 }, // 116 St
    { .id = "A17", .x = 125, .y = 14 }, // Cathedral Pkwy (110 St)
    { .id = "A18", .x = 121, .y = 14 }, // 103 St
    { .id = "A19", .x = 119, .y = 14 }, // 96 St
    { .id = "A20", .x = 117, .y = 14 }, // 86 St
    { .id = "A21", .x = 115, .y = 14 }, // 81 St-Museum of Natural History
    { .id = "A22", .x = 111, .y = 14 }, // 72 St
    { .id = "A24", .x = 109, .y = 14 }, // 59 St-Columbus Circle
    { .x = 98, .y = 14, .is_corner = true },
    { .id = "D14", .x = 98, .y = 17 }, // 7 Av
    { .x = 98, .y = 28, .is_corner = true },
    { .id = "D15", .x = 95, .y = 28 }, // 47-50 Sts-Rockefeller Ctr
    { .id = "D16", .x = 87, .y = 28 }, // 42 St-Bryant Pk
    { .id = "D17", .x = 77, .y = 28 }, // 34 St-Herald Sq
    { .id = "D20", .x = 69, .y = 28 }, // W 4 St-Wash Sq
    { .id = "D21", .x = 59, .y = 28 }, // Broadway-Lafayette St
    { .x = 52, .y = 28, .is_corner = true },
    { .id = "D22", .x = 52, .y = 29 }, // Grand St
    { .id = "R30", .x = 52, .y = 39 }, // DeKalb Av
    { .id = "D24", .x = 52, .y = 49 }, // Atlantic Av-Barclays Ctr
    { .id = "D25", .x = 52, .y = 55 }, // 7 Av
    { .id = "D26", .x = 52, .y = 65 }, // Prospect Park
    { .id = "D28", .x = 52, .y = 73 }, // Church Av
    { .x = 52, .y = 74, .is_corner = true },
    { .id = "D31", .x = 43, .y = 74 }, // Newkirk Plaza
    { .id = "D35", .x = 35, .y = 74 }, // Kings Hwy
    { .id = "D39", .x = 25, .y = 74 }, // Sheepshead Bay
    { .id = "D40", .x = 17, .y = 74 }, // Brighton Beach
};

static const struct station stations_D[] = {
    { .id = "D01", .x = 161, .y = 44 }, // Norwood-205 St
    { .id = "D03", .x = 155, .y = 44 }, // Bedford Park Blvd
    { .id = "D04", .x = 153, .y = 44 }, // Kingsbridge Rd
    { .id = "D05", .x = 151, .y = 44 }, // Fordham Rd
    { .id = "D06", .x = 149, .y = 44 }, // 182-183 Sts
    { .id = "D07", .x = 147, .y = 44 }, // Tremont Av
    { .id = "D08", .x = 145, .y = 44 }, // 174-175 Sts
    { .id = "D09", .x = 143, .y = 44 }, // 170 St
    { .id = "D10", .x = 141, .y = 44 }, // 167 St
    { .id = "D11", .x = 138, .y = 44 }, // 161 St-Yankee Stadium
    { .x = 138, .y = 16, .is_corner = true },
    { .id = "D12", .x = 135, .y = 16 }, // 155 St
    { .id = "D13", .x = 127, .y = 16 }, // 145 St
    { .id = "A15", .x = 117, .y = 16 }, // 125 St
    { .id = "A24", .x = 109, .y = 16 }, // 59 St-Columbus Circle
    { .x = 100, .y = 16, .is_corner = true },
    { .id = "D14", .x = 100, .y = 21 }, // 7 Av
    { .x = 100, .y = 30, .is_corner = true },
    { .id = "D15", .x = 95, .y = 30 }, // 47-50 Sts-Rockefeller Ctr
    { .id = "D16", .x = 89, .y = 30 }, // 42 St-Bryant Pk
    { .id = "D17", .x = 81, .y = 30 }, // 34 St-Herald Sq
    { .id = "D20", .x = 75, .y = 30 }, // W 4 St-Wash Sq
    { .id = "D21", .x = 69, .y = 30 }, // Broadway-Lafayette St
    { .id = "D22", .x = 61, .y = 30 }, // Grand St
    { .id = "R31", .x = 55, .y = 30 }, // Atlantic Av-Barclays Ctr
    { .x = 54, .y = 30, .is_corner = true },
    { .id = "R36", .x = 54, .y = 37 }, // 36 St
    { .id = "B12", .x = 54, .y = 43 }, // 9 Av
    { .id = "B13", .x = 54, .y = 49 }, // Fort Hamilton Pkwy
    { .id = "B14", .x = 54, .y = 57 }, // 50 St
    { .id = "B15", .x = 54, .y = 63 }, // 55 St
    { .x = 54, .y = 64, .is_corner = true },
    { .id = "B16", .x = 49, .y = 64 }, // 62 St
    { .id = "B17", .x = 41, .y = 64 }, // 71 St
    { .id = "B18", .x = 35, .y = 64 }, // 79 St
    { .id = "B19", .x = 27, .y = 64 }, // 18 Av
    { .id = "B20", .x = 21, .y = 64 }, // 20 Av
    { .id = "B21", .x = 15, .y = 64 }, // Bay Pkwy
    { .x = 8, .y = 64, .is_corner = true },
    { .id = "B22", .x = 8, .y = 65 }, // 25 Av
    { .id = "B23", .x = 8, .y = 71 }, // Bay 50 St
    { .id = "D43", .x = 8, .y = 78 }, // Coney Island-Stillwell Av
};

static const struct station stations_F[] = {
    { .id = "F01", .x = 122, .y = 99 }, // Jamaica-179 St
    { .id = "F02", .x = 117, .y = 99 }, // 169 St
    { .id = "F03", .x = 112, .y = 99 }, // Parsons Blvd
    { .x = 110, .y = 99, .is_corner = true },
    { .id = "F04", .x = 110, .y = 97 }, // Sutphin Blvd
    { .id = "F05", .x = 110, .y = 91 }, // Briarwood
    { .id = "F06", .x = 110, .y = 87 }, // Kew Gardens-Union Tpke
    { .id = "F07", .x = 110, .y = 85 }, // 75 Av
    { .id = "G08", .x = 110, .y = 83 }, // Forest Hills-71 Av
    { .id = "G14", .x = 110, .y = 71 }, // Jackson Hts-Roosevelt Av
    { .id = "G21", .x = 110, .y = 59 }, // Queens Plaza
    { .x = 110, .y = 58, .is_corner = true },
    { .x = 104, .y = 58, .is_corner = true },
    { .id = "F09", .x = 104, .y = 53 }, // Court Sq-23 St
    { .id = "F11", .x = 104, .y = 39 }, // Lexington Av/53 St
    { .x = 104, .y = 32, .is_corner = true },
    { .id = "F12", .x = 103, .y = 32 }, // 5 Av/53 St
    { .id = "D15", .x = 95, .y = 32 },  // 47-50 Sts-Rockefeller Ctr
    { .id = "D16", .x = 91, .y = 32 },  // 42 St-Bryant Pk
    { .id = "D17", .x = 87, .y = 32 },  // 34 St-Herald Sq
    { .id = "D18", .x = 83, .y = 32 },  // 23 St
    { .id = "D19", .x = 79, .y = 32 },  // 14 St
    { .id = "D20", .x = 73, .y = 32 },  // W 4 St-Wash Sq
    { .id = "D21", .x = 69, .y = 32 },  // Broadway-Lafayette St
    { .id = "F14", .x = 65, .y = 32 },  // 2 Av
    { .id = "F15", .x = 61, .y = 32 },  // Delancey St-Essex St
    { .x = 58, .y = 32, .is_corner = true },
    { .id = "F16", .x = 58, .y = 33 }, // East Broadway
    { .id = "F18", .x = 58, .y = 37 }, // York St
    { .id = "A41", .x = 58, .y = 41 }, // Jay St-MetroTech
    { .id = "F20", .x = 58, .y = 43 }, // Bergen St
    { .id = "F21", .x = 58, .y = 49 }, // Carroll St
    { .id = "F22", .x = 58, .y = 55 }, // Smith-9 Sts
    { .id = "F23", .x = 58, .y = 59 }, // 4 Av-9 St
    { .id = "F24", .x = 58, .y = 63 }, // 7 Av
    { .id = "F25", .x = 58, .y = 67 }, // 15 St-Prospect Park
    { .x = 58, .y = 68, .is_corner = true },
    { .id = "F26", .x = 55, .y = 68 }, // Fort Hamilton Pkwy
    { .id = "F27", .x = 51, .y = 68 }, // Church Av
    { .id = "F29", .x = 47, .y = 68 }, // Ditmas Av
    { .id = "F30", .x = 43, .y = 68 }, // 18 Av
    { .id = "F31", .x = 39, .y = 68 }, // Avenue I
    { .id = "F32", .x = 33, .y = 68 }, // Bay Pkwy
    { .id = "F33", .x = 29, .y = 68 }, // Avenue N
    { .id = "F34", .x = 25, .y = 68 }, // Avenue P
    { .id = "F35", .x = 21, .y = 68 }, // Kings Hwy
    { .id = "F36", .x = 17, .y = 68 }, // Avenue U
    { .id = "F38", .x = 13, .y = 68 }, // Avenue X
    { .x = 10, .y = 68, .is_corner = true },
    { .id = "F39", .x = 10, .y = 69 }, // Neptune Av
    { .id = "D42", .x = 10, .y = 73 }, // W 8 St-NY Aquarium
    { .id = "D43", .x = 10, .y = 78 }, // Coney Island-Stillwell Av
};

static const struct station stations_M[] = {
    { .id = "G08", .x = 112, .y = 83 }, // Forest Hills-71 Av
    { .id = "G09", .x = 112, .y = 81 }, // 67 Av
    { .id = "G10", .x = 112, .y = 79 }, // 63 Dr-Rego Park
    { .id = "G11", .x = 112, .y = 77 }, // Woodhaven Blvd
    { .id = "G12", .x = 112, .y = 75 }, // Grand Av-Newtown
    { .id = "G13", .x = 112, .y = 73 }, // Elmhurst Av
    { .id = "G14", .x = 112, .y = 71 }, // Jackson Hts-Roosevelt Av
    { .id = "G15", .x = 112, .y = 69 }, // 65 St
    { .id = "G16", .x = 112, .y = 67 }, // Northern Blvd
    { .id = "G18", .x = 112, .y = 65 }, // 46 St
    { .id = "G19", .x = 112, .y = 62 }, // Steinway St
    { .id = "G20", .x = 112, .y = 59 }, // 36 St
    { .id = "B04", .x = 112, .y = 51 }, // 21 St-Queensbridge
    { .id = "B06", .x = 112, .y = 47 }, // Roosevelt Island
    { .id = "B08", .x = 112, .y = 39 }, // Lexington Av/63 St
    { .x = 112, .y = 34, .is_corner = true },
    { .id = "B10", .x = 101, .y = 34 }, // 57 St
    { .id = "D15", .x = 95, .y = 34 },  // 47-50 Sts-Rockefeller Ctr
    { .id = "D16", .x = 91, .y = 34 },  // 42 St-Bryant Pk
    { .id = "D17", .x = 89, .y = 34 },  // 34 St-Herald Sq
    { .id = "D18", .x = 85, .y = 34 },  // 23 St
    { .id = "D19", .x = 81, .y = 34 },  // 14 St
    { .id = "D20", .x = 78, .y = 34 },  // W 4 St-Wash Sq
    { .id = "D21", .x = 75, .y = 34 },  // Broadway-Lafayette St
    { .x = 74, .y = 34, .is_corner = true },
    { .id = "M18", .x = 74, .y = 43 }, // Delancey St-Essex St
    { .id = "M16", .x = 74, .y = 57 }, // Marcy Av
    { .id = "M14", .x = 74, .y = 59 }, // Hewes St
    { .id = "M13", .x = 74, .y = 61 }, // Lorimer St
    { .id = "M12", .x = 74, .y = 63 }, // Flushing Av
    { .id = "M11", .x = 74, .y = 67 }, // Myrtle Av
    { .id = "M10", .x = 74, .y = 71 }, // Central Av
    { .x = 74, .y = 73, .is_corner = true },
    { .id = "M09", .x = 78, .y = 73 }, // Knickerbocker Av
    { .id = "M08", .x = 83, .y = 73 }, // Myrtle-Wyckoff Avs
    { .id = "M06", .x = 86, .y = 73 }, // Seneca Av
    { .id = "M05", .x = 89, .y = 73 }, // Forest Av
    { .id = "M04", .x = 93, .y = 73 }, // Fresh Pond Rd
    { .id = "M01", .x = 96, .y = 73 }, // Middle Village-Metropolitan Av
};

static const struct station stations_G[] = {
    { .id = "G22", .x = 99, .y = 53 }, // Court Sq
    { .id = "G24", .x = 95, .y = 53 }, // 21 St
    { .id = "G26", .x = 90, .y = 53 }, // Greenpoint Av
    { .x = 88, .y = 53, .is_corner = true },
    { .id = "G28", .x = 88, .y = 55 }, // Nassau Av
    { .id = "G29", .x = 88, .y = 61 }, // Metropolitan Av
    { .id = "G30", .x = 88, .y = 65 }, // Broadway
    { .id = "G31", .x = 88, .y = 69 }, // Flushing Av
    { .x = 88, .y = 70, .is_corner = true },
    { .id = "G32", .x = 85, .y = 70 }, // Myrtle-Willoughby Avs
    { .id = "G33", .x = 79, .y = 70 }, // Bedford-Nostrand Avs
    { .id = "G34", .x = 75, .y = 70 }, // Classon Av
    { .id = "G35", .x = 71, .y = 70 }, // Clinton-Washington Avs
    { .id = "G36", .x = 65, .y = 70 }, // Fulton St
    { .id = "A42", .x = 61, .y = 70 }, // Hoyt-Schermerhorn Sts
    { .id = "F20", .x = 57, .y = 70 }, // Bergen St
    { .id = "F21", .x = 53, .y = 70 }, // Carroll St
    { .id = "F22", .x = 47, .y = 70 }, // Smith-9 Sts
    { .id = "F23", .x = 43, .y = 70 }, // 4 Av-9 St
    { .id = "F24", .x = 39, .y = 70 }, // 7 Av
    { .id = "F25", .x = 35, .y = 70 }, // 15 St-Prospect Park
    { .id = "F26", .x = 29, .y = 70 }, // Fort Hamilton Pkwy
    { .id = "F27", .x = 25, .y = 70 }, // Church Av
};

static const struct station stations_J[] = {
    { .id = "G05", .x = 107, .y = 97 }, // Jamaica Center-York College
    { .id = "G06", .x = 104, .y = 97 }, // Sutphin Blvd-Archer Av-JFK Airport
    { .id = "J12", .x = 102, .y = 97 }, // 121 St
    { .id = "J13", .x = 99, .y = 97 },  // 111 St
    { .id = "J14", .x = 96, .y = 97 },  // 104 St
    { .id = "J15", .x = 92, .y = 97 },  // Woodhaven Blvd
    { .id = "J16", .x = 88, .y = 97 },  // 85 St-Forest Pkwy
    { .id = "J17", .x = 88, .y = 93 },  // 75 St-Elderts Ln
    { .id = "J19", .x = 88, .y = 89 },  // Cypress Hills
    { .x = 88, .y = 85, .is_corner = true },
    { .id = "J20", .x = 87, .y = 85 }, // Crescent St
    { .id = "J21", .x = 83, .y = 85 }, // Norwood Av
    { .id = "J22", .x = 79, .y = 85 }, // Cleveland St
    { .id = "J23", .x = 74, .y = 85 }, // Van Siclen Av
    { .x = 72, .y = 85, .is_corner = true },
    { .id = "J24", .x = 72, .y = 83 }, // Alabama Av
    { .id = "J27", .x = 72, .y = 79 }, // Broadway Junction
    { .id = "J28", .x = 72, .y = 75 }, // Chauncey St
    { .id = "J29", .x = 72, .y = 71 }, // Halsey St
    { .id = "J30", .x = 72, .y = 69 }, // Gates Av
    { .id = "J31", .x = 72, .y = 65 }, // Kosciuszko St
    { .id = "M11", .x = 72, .y = 61 }, // Myrtle Av
    { .id = "M12", .x = 72, .y = 57 }, // Flushing Av
    { .id = "M13", .x = 72, .y = 55 }, // Lorimer St
    { .id = "M14", .x = 72, .y = 52 }, // Hewes St
    { .id = "M16", .x = 72, .y = 49 }, // Marcy Av
    { .id = "M18", .x = 72, .y = 43 }, // Delancey St-Essex St
    { .x = 72, .y = 42, .is_corner = true },
    { .id = "M19", .x = 69, .y = 42 }, // Bowery
    { .id = "M20", .x = 63, .y = 42 }, // Canal St
    { .id = "M21", .x = 59, .y = 42 }, // Chambers St
    { .id = "M22", .x = 53, .y = 42 }, // Fulton St
    { .id = "M23", .x = 49, .y = 42 }, // Broad St
};

static const struct station stations_Z[] = {
    { .id = "G05", .x = 107, .y = 99 }, // Jamaica Center-York College
    { .id = "G06", .x = 101, .y = 99 }, // Sutphin Blvd-Archer Av-JFK Airport
    { .id = "J12", .x = 96, .y = 99 },  // 121 St
    { .id = "J14", .x = 90, .y = 99 },  // 104 St
    { .x = 86, .y = 99, .is_corner = true },
    { .id = "J15", .x = 86, .y = 97 }, // Woodhaven Blvd
    { .id = "J17", .x = 86, .y = 91 }, // 75 St-Elderts Ln
    { .x = 86, .y = 87, .is_corner = true },
    { .id = "J20", .x = 85, .y = 87 }, // Crescent St
    { .id = "J21", .x = 79, .y = 87 }, // Norwood Av
    { .id = "J23", .x = 73, .y = 87 }, // Van Siclen Av
    { .x = 70, .y = 87, .is_corner = true },
    { .id = "J24", .x = 70, .y = 85 }, // Alabama Av
    { .id = "J27", .x = 70, .y = 79 }, // Broadway Junction
    { .id = "J28", .x = 70, .y = 73 }, // Chauncey St
    { .id = "J30", .x = 70, .y = 67 }, // Gates Av
    { .id = "M11", .x = 70, .y = 63 }, // Myrtle Av
    { .id = "M16", .x = 70, .y = 57 }, // Marcy Av
    { .id = "M18", .x = 70, .y = 52 }, // Delancey St-Essex St
    { .id = "M19", .x = 70, .y = 44 }, // Bowery
    { .id = "M20", .x = 65, .y = 44 }, // Canal St
    { .id = "M21", .x = 61, .y = 44 }, // Chambers St
    { .id = "M22", .x = 55, .y = 44 }, // Fulton St
    { .id = "M23", .x = 49, .y = 44 }, // Broad St
};

static const struct station stations_L[] = {
    { .id = "L01", .x = 82, .y = 9 },  // 8 Av
    { .id = "L02", .x = 82, .y = 31 }, // 6 Av
    { .id = "L03", .x = 82, .y = 39 }, // 14 St-Union Sq
    { .id = "L05", .x = 82, .y = 43 }, // 3 Av
    { .id = "L06", .x = 82, .y = 49 }, // 1 Av
    { .id = "L08", .x = 82, .y = 51 }, // Bedford Av
    { .id = "L10", .x = 82, .y = 55 }, // Lorimer St
    { .id = "L11", .x = 82, .y = 59 }, // Graham Av
    { .id = "L12", .x = 82, .y = 63 }, // Grand St
    { .id = "L13", .x = 82, .y = 67 }, // Montrose Av
    { .id = "L14", .x = 82, .y = 71 }, // Morgan Av
    { .id = "L15", .x = 82, .y = 77 }, // Jefferson St
    { .id = "L16", .x = 82, .y = 81 }, // DeKalb Av
    { .id = "L17", .x = 82, .y = 83 }, // Myrtle-Wyckoff Avs
    { .id = "L19", .x = 82, .y = 89 }, // Halsey St
    { .x = 82, .y = 91, .is_corner = true },
    { .id = "L20", .x = 81, .y = 91 }, // Wilson Av
    { .id = "L21", .x = 76, .y = 91 }, // Bushwick Av-Aberdeen St
    { .id = "L22", .x = 72, .y = 91 }, // Broadway Junction
    { .id = "L24", .x = 68, .y = 91 }, // Atlantic Av
    { .id = "L25", .x = 64, .y = 91 }, // Sutter Av
    { .id = "L26", .x = 59, .y = 91 }, // Livonia Av
    { .id = "L27", .x = 55, .y = 91 }, // New Lots Av
    { .id = "L28", .x = 51, .y = 91 }, // East 105 St
    { .id = "L29", .x = 47, .y = 91 }, // Canarsie-Rockaway Pkwy
};

static const struct station stations_N[] = {
    { .id = "R01", .x = 125, .y = 55 }, // Astoria-Ditmars Blvd
    { .id = "R03", .x = 123, .y = 55 }, // Astoria Blvd
    { .id = "R04", .x = 120, .y = 55 }, // 30 Av
    { .id = "R05", .x = 118, .y = 55 }, // Broadway
    { .id = "R06", .x = 116, .y = 55 }, // 36 Av
    { .id = "R08", .x = 113, .y = 55 }, // 39 Av-Dutch Kills
    { .id = "R09", .x = 111, .y = 55 }, // Queensboro Plaza
    { .x = 110, .y = 55, .is_corner = true },
    { .id = "R11", .x = 110, .y = 41 }, // Lexington Av/59 St
    { .id = "R13", .x = 110, .y = 27 }, // 5 Av/59 St
    { .x = 110, .y = 20, .is_corner = true },
    { .id = "R14", .x = 103, .y = 20 }, // 57 St-7 Av
    { .id = "R15", .x = 99, .y = 20 },  // 49 St
    { .id = "R16", .x = 95, .y = 20 },  // Times Sq-42 St
    { .id = "R17", .x = 85, .y = 20 },  // 34 St-Herald Sq
    { .id = "R20", .x = 77, .y = 20 },  // 14 St-Union Sq
    { .id = "Q01", .x = 67, .y = 20 },  // Canal St
    { .id = "R31", .x = 59, .y = 20 },  // Atlantic Av-Barclays Ctr
    { .id = "R36", .x = 49, .y = 20 },  // 36 St
    { .x = 44, .y = 20, .is_corner = true },
    { .id = "R41", .x = 44, .y = 25 }, // 59 St
    { .id = "N02", .x = 44, .y = 33 }, // 8 Av
    { .id = "N03", .x = 44, .y = 43 }, // Fort Hamilton Pkwy
    { .id = "N04", .x = 44, .y = 52 }, // New Utrecht Av
    { .x = 44, .y = 60, .is_corner = true },
    { .id = "N05", .x = 43, .y = 60 }, // 18 Av
    { .id = "N06", .x = 33, .y = 60 }, // 20 Av
    { .id = "N07", .x = 25, .y = 60 }, // Bay Pkwy
    { .id = "N08", .x = 15, .y = 60 }, // Kings Hwy
    { .id = "N09", .x = 7, .y = 60 },  // Avenue U
    { .x = 6, .y = 60, .is_corner = true },
    { .id = "N10", .x = 6, .y = 69 }, // 86 St
    { .id = "D43", .x = 6, .y = 78 }, // Coney Island-Stillwell Av
};

static const struct station stations_Q[] = {
    { .id = "Q05", .x = 123, .y = 43 }, // 96 St
    { .id = "Q04", .x = 120, .y = 43 }, // 86 St
    { .id = "Q03", .x = 117, .y = 43 }, // 72 St
    { .x = 114, .y = 43, .is_corner = true },
    { .id = "B08", .x = 114, .y = 39 }, // Lexington Av/63 St
    { .x = 114, .y = 22, .is_corner = true },
    { .id = "R14", .x = 103, .y = 22 }, // 57 St-7 Av
    { .id = "R16", .x = 95, .y = 22 },  // Times Sq-42 St
    { .id = "R17", .x = 89, .y = 22 },  // 34 St-Herald Sq
    { .id = "R20", .x = 83, .y = 22 },  // 14 St-Union Sq
    { .id = "Q01", .x = 77, .y = 22 },  // Canal St
    { .id = "R30", .x = 71, .y = 22 },  // DeKalb Av
    { .id = "D24", .x = 65, .y = 22 },  // Atlantic Av-Barclays Ctr
    { .id = "D25", .x = 59, .y = 22 },  // 7 Av
    { .id = "D26", .x = 53, .y = 22 },  // Prospect Park
    { .id = "D27", .x = 47, .y = 22 },  // Parkside Av
    { .x = 46, .y = 22, .is_corner = true },
    { .id = "D28", .x = 46, .y = 27 }, // Church Av
    { .id = "D29", .x = 46, .y = 33 }, // Beverley Rd
    { .id = "D30", .x = 46, .y = 39 }, // Cortelyou Rd
    { .id = "D31", .x = 46, .y = 44 }, // Newkirk Plaza
    { .id = "D32", .x = 46, .y = 52 }, // Avenue H
    { .id = "D33", .x = 46, .y = 57 }, // Avenue J
    { .id = "D34", .x = 46, .y = 63 }, // Avenue M
    { .id = "D35", .x = 46, .y = 69 }, // Kings Hwy
    { .x = 46, .y = 72, .is_corner = true },
    { .id = "D37", .x = 43, .y = 72 }, // Avenue U
    { .id = "D38", .x = 37, .y = 72 }, // Neck Rd
    { .id = "D39", .x = 31, .y = 72 }, // Sheepshead Bay
    { .id = "D40", .x = 25, .y = 72 }, // Brighton Beach
    { .id = "D41", .x = 19, .y = 72 }, // Ocean Pkwy
    { .id = "D42", .x = 13, .y = 72 }, // W 8 St-NY Aquarium
    { .x = 12, .y = 72, .is_corner = true },
    { .id = "D43", .x = 12, .y = 78 }, // Coney Island-Stillwell Av
};

static const struct station stations_R[] = {
    { .id = "G08", .x = 114, .y = 83 }, // Forest Hills-71 Av
    { .id = "G09", .x = 114, .y = 81 }, // 67 Av
    { .id = "G10", .x = 114, .y = 79 }, // 63 Dr-Rego Park
    { .id = "G11", .x = 114, .y = 77 }, // Woodhaven Blvd
    { .id = "G12", .x = 114, .y = 75 }, // Grand Av-Newtown
    { .id = "G13", .x = 114, .y = 73 }, // Elmhurst Av
    { .id = "G14", .x = 114, .y = 71 }, // Jackson Hts-Roosevelt Av
    { .id = "G15", .x = 114, .y = 67 }, // 65 St
    { .id = "G16", .x = 114, .y = 65 }, // Northern Blvd
    { .x = 114, .y = 61, .is_corner = true },
    { .id = "G18", .x = 111, .y = 61 }, // 46 St
    { .x = 108, .y = 61, .is_corner = true },
    { .id = "G19", .x = 108, .y = 59 }, // Steinway St
    { .id = "G20", .x = 108, .y = 52 }, // 36 St
    { .id = "G21", .x = 108, .y = 46 }, // Queens Plaza
    { .id = "R11", .x = 108, .y = 39 }, // Lexington Av/59 St
    { .id = "R13", .x = 108, .y = 29 }, // 5 Av/59 St
    { .x = 108, .y = 24, .is_corner = true },
    { .id = "R14", .x = 103, .y = 24 }, // 57 St-7 Av
    { .id = "R15", .x = 99, .y = 24 },  // 49 St
    { .id = "R16", .x = 95, .y = 24 },  // Times Sq-42 St
    { .id = "R17", .x = 89, .y = 24 },  // 34 St-Herald Sq
    { .id = "R18", .x = 85, .y = 24 },  // 28 St
    { .id = "R19", .x = 79, .y = 24 },  // 23 St
    { .id = "R20", .x = 75, .y = 24 },  // 14 St-Union Sq
    { .id = "R21", .x = 69, .y = 24 },  // 8 St-NYU
    { .id = "R22", .x = 63, .y = 24 },  // Prince St
    { .id = "R23", .x = 59, .y = 24 },  // Canal St
    { .id = "R24", .x = 53, .y = 24 },  // City Hall
    { .id = "R25", .x = 49, .y = 24 },  // Cortlandt St
    { .x = 48, .y = 24, .is_corner = true },
    { .id = "R26", .x = 48, .y = 29 }, // Rector St
    { .id = "R27", .x = 48, .y = 35 }, // Whitehall St-South Ferry
    { .id = "R28", .x = 48, .y = 39 }, // Court St
    { .id = "R29", .x = 48, .y = 43 }, // Jay St-MetroTech
    { .id = "R30", .x = 48, .y = 49 }, // DeKalb Av
    { .id = "R31", .x = 48, .y = 55 }, // Atlantic Av-Barclays Ctr
    { .x = 48, .y = 56, .is_corner = true },
    { .id = "R32", .x = 43, .y = 56 }, // Union St
    { .id = "R33", .x = 39, .y = 56 }, // 4 Av-9 St
    { .id = "R34", .x = 33, .y = 56 }, // Prospect Av
    { .id = "R35", .x = 27, .y = 56 }, // 25 St
    { .id = "R36", .x = 23, .y = 56 }, // 36 St
    { .id = "R39", .x = 17, .y = 56 }, // 45 St
    { .id = "R40", .x = 13, .y = 56 }, // 53 St
    { .x = 10, .y = 56, .is_corner = true },
    { .id = "R41", .x = 10, .y = 53 }, // 59 St
    { .id = "R42", .x = 10, .y = 47 }, // Bay Ridge Av
    { .id = "R43", .x = 10, .y = 43 }, // 77 St
    { .id = "R44", .x = 10, .y = 37 }, // 86 St
    { .x = 10, .y = 36, .is_corner = true },
    { .id = "R45", .x = 6, .y = 36 }, // Bay Ridge-95 St
};

static const struct station stations_W[] = {
    { .id = "R01", .x = 125, .y = 53 }, // Astoria-Ditmars Blvd
    { .id = "R03", .x = 123, .y = 53 }, // Astoria Blvd
    { .id = "R04", .x = 120, .y = 53 }, // 30 Av
    { .id = "R05", .x = 118, .y = 53 }, // Broadway
    { .id = "R06", .x = 116, .y = 53 }, // 36 Av
    { .id = "R08", .x = 113, .y = 53 }, // 39 Av-Dutch Kills
    { .id = "R09", .x = 111, .y = 53 }, // Queensboro Plaza
    { .x = 106, .y = 53, .is_corner = true },
    { .id = "R11", .x = 106, .y = 47 }, // Lexington Av/59 St
    { .id = "R13", .x = 106, .y = 35 }, // 5 Av/59 St
    { .x = 106, .y = 26, .is_corner = true },
    { .id = "R14", .x = 103, .y = 26 }, // 57 St-7 Av
    { .id = "R15", .x = 99, .y = 26 },  // 49 St
    { .id = "R16", .x = 95, .y = 26 },  // Times Sq-42 St
    { .id = "R17", .x = 91, .y = 26 },  // 34 St-Herald Sq
    { .id = "R18", .x = 89, .y = 26 },  // 28 St
    { .id = "R19", .x = 85, .y = 26 },  // 23 St
    { .id = "R20", .x = 81, .y = 26 },  // 14 St-Union Sq
    { .id = "R21", .x = 77, .y = 26 },  // 8 St-NYU
    { .id = "R22", .x = 75, .y = 26 },  // Prince St
    { .id = "R23", .x = 71, .y = 26 },  // Canal St
    { .id = "R24", .x = 67, .y = 26 },  // City Hall
    { .id = "R25", .x = 63, .y = 26 },  // Cortlandt St
    { .id = "R26", .x = 61, .y = 26 },  // Rector St
    { .id = "R27", .x = 57, .y = 26 },  // Whitehall St-South Ferry
};

static const struct station stations_GS[] = {
    { .id = "902", .x = 92, .y = 21 }, // Times Sq-42 St
    { .id = "901", .x = 92, .y = 37 }, // Grand Central-42 St
};

static const struct station stations_FS[] = {
    { .id = "S01", .x = 50, .y = 55 }, // Franklin Av
    { .id = "S03", .x = 50, .y = 61 }, // Park Pl
    { .id = "S04", .x = 50, .y = 65 }, // Botanic Garden
    { .id = "D26", .x = 50, .y = 71 }, // Prospect Park
};

static const struct station stations_H[] = {
    { .id = "H04", .x = 64, .y = 99 }, // Broad Channel
    { .id = "H12", .x = 62, .y = 99 }, // Beach 90 St
    { .id = "H13", .x = 54, .y = 99 }, // Beach 98 St
    { .id = "H14", .x = 48, .y = 99 }, // Beach 105 St
    { .id = "H15", .x = 43, .y = 99 }, // Rockaway Park-Beach 116 St
};

static const struct service services[SERVICE_COUNT] = {
    SERVICE("1", FEED_1234567S, RED, stations_1),
    SERVICE("2", FEED_1234567S, RED, stations_2),
    SERVICE("3", FEED_1234567S, RED, stations_3),
    SERVICE("4", FEED_1234567S, GREEN, stations_4),
    SERVICE("5", FEED_1234567S, GREEN, stations_5),
    SERVICE("6", FEED_1234567S, GREEN, stations_6),
    SERVICE("7", FEED_1234567S, PURPLE, stations_7),
    SERVICE("A", FEED_ACE, BLUE, stations_A),
    SERVICE("A", FEED_ACE, BLUE, stations_A_Lefferts),
    SERVICE("C", FEED_ACE, BLUE, stations_C),
    SERVICE("E", FEED_ACE, BLUE, stations_E),
    SERVICE("B", FEED_BDFM, ORANGE, stations_B),
    SERVICE("D", FEED_BDFM, ORANGE, stations_D),
    SERVICE("F", FEED_BDFM, ORANGE, stations_F),
    SERVICE("M", FEED_BDFM, ORANGE, stations_M),
    SERVICE("G", FEED_G, LIME, stations_G),
    SERVICE("J", FEED_JZ, BROWN, stations_J),
    SERVICE("Z", FEED_JZ, BROWN, stations_Z),
    SERVICE("L", FEED_L, GRAY, stations_L),
    SERVICE("N", FEED_NQRW, YELLOW, stations_N),
    SERVICE("Q", FEED_NQRW, YELLOW, stations_Q),
    SERVICE("R", FEED_NQRW, YELLOW, stations_R),
    SERVICE("W", FEED_NQRW, YELLOW, stations_W),
    SERVICE("GS", FEED_1234567S, GRAY, stations_GS),
    SERVICE("FS", FEED_BDFM, GRAY, stations_FS),
    SERVICE("H", FEED_ACE, GRAY, stations_H),
};

const struct service *get_services(void)
{
    return &services[0];
}

/*
 * The land, traced from the MTA's subway diagram. Points sit on the corners of
 * pixels, and every edge is straight or at 45 degrees. The Bronx and Long
 * Island run far past the map, so they fill a terminal of any size.
 */

static const struct point manhattan[] = {
    { 154, 0 },
    { 154, 12 },
    { 149, 12 },
    { 128, 33 },
    { 128, 45 },
    { 24, 45 },
    { 17, 38 },
    { 17, 22 },
    { 39, 0 },
};

static const struct point roosevelt_island[] = {
    { 106, 46 },
    { 117, 46 },
    { 117, 48 },
    { 106, 48 },
};

static const struct point bronx[] = {
    { 157, 0 },
    { 400, 0 },
    { 400, 68 },
    { 163, 68 },
    { 158, 73 },
    { 142, 73 },
    { 131, 62 },
    { 131, 34 },
    { 151, 14 },
    { 157, 14 },
};

static const struct point long_island[] = {
    { 128, 49 },
    { 128, 69 },
    { 359, 300 },
    { 239, 300 },
    { 35, 96 },
    { 35, 95 },
    { 52, 95 },
    { 58, 101 },
    { 75, 101 },
    { 66, 92 },
    { 14, 92 },
    { 0, 78 },
    { 0, 62 },
    { 5, 57 },
    { 5, 36 },
    { 11, 30 },
    { 13, 30 },
    { 13, 43 },
    { 19, 49 },
    { 86, 49 },
    { 92, 49 },
    { 92, 57 },
    { 94, 57 },
    { 94, 49 },
};

static const struct point broad_channel[] = {
    { 61, 98 },
    { 64, 95 },
    { 66, 95 },
    { 68, 97 },
    { 68, 98 },
    { 66, 100 },
    { 63, 100 },
};

static const struct point queens_border[] = {
    { 93, 57 },
    { 94, 57 },
    { 94, 64 },
    { 87, 71 },
    { 87, 76 },
    { 94, 83 },
    { 94, 88 },
    { 91, 91 },
    { 78, 91 },
    { 72, 97 },
    { 71, 97 },
    { 78, 90 },
    { 91, 90 },
    { 93, 88 },
    { 93, 83 },
    { 86, 76 },
    { 86, 71 },
    { 93, 64 },
};

#define SHAPE(table)                                                           \
    {                                                                          \
        .point_count = sizeof table / sizeof table[0],                         \
        .points = table,                                                       \
    }

static const struct shape shapes[SHAPE_COUNT] = {
    SHAPE(manhattan),
    SHAPE(roosevelt_island),
    SHAPE(bronx),
    SHAPE(long_island),
    SHAPE(broad_channel),
    {
        .is_border = true,
        .point_count = sizeof queens_border / sizeof queens_border[0],
        .points = queens_border,
    },
};

const struct shape *get_shapes(void)
{
    return &shapes[0];
}

static const struct label labels[LABEL_COUNT] = {
    { .text = "Manhattan", .x = 56, .y = 4 },
    { .text = "The Bronx", .x = 148, .y = 28 },
    { .text = "Brooklyn", .x = 14, .y = 84 },
    { .text = "Queens", .x = 120, .y = 91 },
};

const struct label *get_labels(void)
{
    return &labels[0];
}

#define FEED_URL(suffix)                                                       \
    "https://api-endpoint.mta.info/Dataservice/mtagtfsfeeds/"                  \
    "nyct%2Fgtfs" suffix

static const char *const feed_urls[] = {
    [FEED_1234567S] = FEED_URL(""),
    [FEED_ACE] = FEED_URL("-ace"),
    [FEED_BDFM] = FEED_URL("-bdfm"),
    [FEED_G] = FEED_URL("-g"),
    [FEED_JZ] = FEED_URL("-jz"),
    [FEED_NQRW] = FEED_URL("-nqrw"),
    [FEED_L] = FEED_URL("-l"),
};

const char *const *get_feed_urls(void)
{
    return &feed_urls[0];
}
