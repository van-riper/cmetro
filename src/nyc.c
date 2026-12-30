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

#define SERVICE(service_name, service_feed, service_color, table) \
    { \
        .name = service_name, \
        .feed = service_feed, \
        .color = service_color, \
        .station_count = sizeof table / sizeof table[0], \
        .stations = table, \
    }

/*
 * Stations that share a street in Manhattan share an x. Tracks that run up
 * and down use an even x, and tracks that run across use an even y. Stations
 * sit on the odd numbers between, so a crossing never covers one.
 */

static const struct station stations_1[] = {
    { .id = "101", .x = 153, .y = 2 }, // Van Cortlandt Park-242 St
    { .id = "103", .x = 151, .y = 2 }, // 238 St
    { .id = "104", .x = 149, .y = 2 }, // 231 St
    { .id = "106", .x = 147, .y = 2 }, // Marble Hill-225 St
    { .id = "107", .x = 145, .y = 2 }, // 215 St
    { .id = "108", .x = 143, .y = 2 }, // 207 St
    { .id = "109", .x = 141, .y = 2 }, // Dyckman St
    { .id = "110", .x = 139, .y = 2 }, // 191 St
    { .id = "111", .x = 137, .y = 2 }, // 181 St
    { .id = "112", .x = 133, .y = 2 }, // 168 St-Washington Hts
    { .id = "113", .x = 129, .y = 2 }, // 157 St
    { .id = "114", .x = 127, .y = 2 }, // 145 St
    { .id = "115", .x = 125, .y = 2 }, // 137 St-City College
    { .id = "116", .x = 123, .y = 2 }, // 125 St
    { .id = "117", .x = 121, .y = 2 }, // 116 St-Columbia University
    { .id = "118", .x = 119, .y = 2 }, // Cathedral Pkwy (110 St)
    { .id = "119", .x = 117, .y = 2 }, // 103 St
    { .id = "120", .x = 115, .y = 2 }, // 96 St
    { .id = "121", .x = 113, .y = 2 }, // 86 St
    { .id = "122", .x = 111, .y = 2 }, // 79 St
    { .id = "123", .x = 109, .y = 2 }, // 72 St
    { .id = "124", .x = 107, .y = 2 }, // 66 St-Lincoln Center
    { .id = "125", .x = 99, .y = 2 }, // 59 St-Columbus Circle
    { .id = "126", .x = 93, .y = 2 }, // 50 St
    { .id = "127", .x = 91, .y = 2 }, // Times Sq-42 St
    { .id = "128", .x = 89, .y = 2 }, // 34 St-Penn Station
    { .id = "129", .x = 87, .y = 2 }, // 28 St
    { .id = "130", .x = 85, .y = 2 }, // 23 St
    { .id = "131", .x = 83, .y = 2 }, // 18 St
    { .id = "132", .x = 81, .y = 2 }, // 14 St
    { .id = "133", .x = 79, .y = 2 }, // Christopher St-Stonewall
    { .id = "134", .x = 77, .y = 2 }, // Houston St
    { .id = "135", .x = 73, .y = 2 }, // Canal St
    { .id = "136", .x = 71, .y = 2 }, // Franklin St
    { .id = "137", .x = 69, .y = 2 }, // Chambers St
    { .id = "138", .x = 65, .y = 2 }, // WTC Cortlandt
    { .id = "139", .x = 63, .y = 2 }, // Rector St
    { .id = "142", .x = 61, .y = 2 }, // South Ferry
};

static const struct station stations_2[] = {
    { .id = "201", .x = 169, .y = 40 }, // Wakefield-241 St
    { .id = "204", .x = 167, .y = 40 }, // Nereid Av
    { .id = "205", .x = 165, .y = 40 }, // 233 St
    { .id = "206", .x = 163, .y = 40 }, // 225 St
    { .id = "207", .x = 161, .y = 40 }, // 219 St
    { .id = "208", .x = 159, .y = 40 }, // Gun Hill Rd
    { .id = "209", .x = 157, .y = 40 }, // Burke Av
    { .id = "210", .x = 155, .y = 40 }, // Allerton Av
    { .id = "211", .x = 153, .y = 40 }, // Pelham Pkwy
    { .id = "212", .x = 151, .y = 40 }, // Bronx Park East
    { .id = "213", .x = 149, .y = 40 }, // E 180 St
    { .id = "214", .x = 147, .y = 40 }, // West Farms Sq-E Tremont Av
    { .id = "215", .x = 145, .y = 40 }, // 174 St
    { .id = "216", .x = 143, .y = 40 }, // Freeman St
    { .id = "217", .x = 141, .y = 40 }, // Simpson St
    { .id = "218", .x = 139, .y = 40 }, // Intervale Av
    { .id = "219", .x = 137, .y = 40 }, // Prospect Av
    { .id = "220", .x = 135, .y = 40 }, // Jackson Av
    { .id = "221", .x = 133, .y = 40 }, // 3 Av-149 St
    { .id = "222", .x = 131, .y = 40 }, // 149 St-Hostos
    { .x = 130, .y = 40, .is_corner = true },
    { .x = 130, .y = 4, .is_corner = true },
    { .id = "224", .x = 125, .y = 4 }, // 135 St
    { .id = "225", .x = 123, .y = 4 }, // 125 St
    { .id = "226", .x = 121, .y = 4 }, // 116 St
    { .id = "227", .x = 119, .y = 4 }, // 110 St-Malcolm X Plaza
    { .id = "120", .x = 115, .y = 4 }, // 96 St
    { .id = "123", .x = 109, .y = 4 }, // 72 St
    { .id = "127", .x = 91, .y = 4 }, // Times Sq-42 St
    { .id = "128", .x = 89, .y = 4 }, // 34 St-Penn Station
    { .id = "132", .x = 81, .y = 4 }, // 14 St
    { .id = "137", .x = 69, .y = 4 }, // Chambers St
    { .id = "228", .x = 67, .y = 4 }, // Park Place
    { .id = "229", .x = 65, .y = 4 }, // Fulton St
    { .id = "230", .x = 63, .y = 4 }, // Wall St
    { .x = 56, .y = 4, .is_corner = true },
    { .id = "231", .x = 56, .y = 19 }, // Clark St
    { .x = 56, .y = 34, .is_corner = true },
    { .id = "232", .x = 55, .y = 34 }, // Borough Hall
    { .id = "233", .x = 53, .y = 34 }, // Hoyt St
    { .id = "234", .x = 51, .y = 34 }, // Nevins St
    { .id = "235", .x = 49, .y = 34 }, // Atlantic Av-Barclays Ctr
    { .id = "236", .x = 47, .y = 34 }, // Bergen St
    { .id = "237", .x = 45, .y = 34 }, // Grand Army Plaza
    { .id = "238", .x = 43, .y = 34 }, // Eastern Pkwy-Brooklyn Museum
    { .id = "239", .x = 41, .y = 34 }, // Franklin Av-Medgar Evers College
    { .id = "241", .x = 35, .y = 34 }, // President St-Medgar Evers College
    { .id = "242", .x = 33, .y = 34 }, // Sterling St
    { .id = "243", .x = 31, .y = 34 }, // Winthrop St
    { .id = "244", .x = 29, .y = 34 }, // Church Av
    { .id = "245", .x = 27, .y = 34 }, // Beverly Rd
    { .id = "246", .x = 25, .y = 34 }, // Newkirk Av-Little Haiti
    { .id = "247", .x = 23, .y = 34 }, // Flatbush Av-Brooklyn College
};

static const struct station stations_3[] = {
    { .id = "301", .x = 129, .y = 6 }, // Harlem-148 St
    { .id = "302", .x = 127, .y = 6 }, // 145 St
    { .id = "224", .x = 125, .y = 6 }, // 135 St
    { .id = "225", .x = 123, .y = 6 }, // 125 St
    { .id = "226", .x = 121, .y = 6 }, // 116 St
    { .id = "227", .x = 119, .y = 6 }, // 110 St-Malcolm X Plaza
    { .id = "120", .x = 115, .y = 6 }, // 96 St
    { .id = "123", .x = 109, .y = 6 }, // 72 St
    { .id = "127", .x = 91, .y = 6 }, // Times Sq-42 St
    { .id = "128", .x = 89, .y = 6 }, // 34 St-Penn Station
    { .id = "132", .x = 81, .y = 6 }, // 14 St
    { .id = "137", .x = 69, .y = 6 }, // Chambers St
    { .id = "228", .x = 67, .y = 6 }, // Park Place
    { .id = "229", .x = 65, .y = 6 }, // Fulton St
    { .id = "230", .x = 63, .y = 6 }, // Wall St
    { .x = 58, .y = 6, .is_corner = true },
    { .id = "231", .x = 58, .y = 19 }, // Clark St
    { .x = 58, .y = 36, .is_corner = true },
    { .id = "232", .x = 55, .y = 36 }, // Borough Hall
    { .id = "233", .x = 53, .y = 36 }, // Hoyt St
    { .id = "234", .x = 51, .y = 36 }, // Nevins St
    { .id = "235", .x = 49, .y = 36 }, // Atlantic Av-Barclays Ctr
    { .id = "236", .x = 47, .y = 36 }, // Bergen St
    { .id = "237", .x = 45, .y = 36 }, // Grand Army Plaza
    { .id = "238", .x = 43, .y = 36 }, // Eastern Pkwy-Brooklyn Museum
    { .id = "239", .x = 41, .y = 36 }, // Franklin Av-Medgar Evers College
    { .x = 38, .y = 36, .is_corner = true },
    { .id = "248", .x = 38, .y = 45 }, // Nostrand Av
    { .id = "249", .x = 38, .y = 47 }, // Kingston Av
    { .id = "250", .x = 38, .y = 49 }, // Crown Hts-Utica Av
    { .id = "251", .x = 38, .y = 55 }, // Sutter Av-Rutland Rd
    { .id = "252", .x = 38, .y = 59 }, // Saratoga Av
    { .id = "253", .x = 38, .y = 63 }, // Rockaway Av
    { .id = "254", .x = 38, .y = 67 }, // Junius St
    { .id = "255", .x = 38, .y = 71 }, // Pennsylvania Av
    { .id = "256", .x = 38, .y = 75 }, // Van Siclen Av
    { .id = "257", .x = 38, .y = 79 }, // New Lots Av
};

static const struct station stations_4[] = {
    { .id = "401", .x = 157, .y = 38 }, // Woodlawn
    { .id = "402", .x = 155, .y = 38 }, // Mosholu Pkwy
    { .id = "405", .x = 153, .y = 38 }, // Bedford Park Blvd-Lehman College
    { .id = "406", .x = 151, .y = 38 }, // Kingsbridge Rd
    { .id = "407", .x = 149, .y = 38 }, // Fordham Rd
    { .id = "408", .x = 147, .y = 38 }, // 183 St
    { .id = "409", .x = 145, .y = 38 }, // Burnside Av
    { .id = "410", .x = 143, .y = 38 }, // 176 St
    { .id = "411", .x = 141, .y = 38 }, // Mt Eden Av
    { .id = "412", .x = 139, .y = 38 }, // 170 St
    { .id = "413", .x = 137, .y = 38 }, // 167 St
    { .id = "414", .x = 135, .y = 38 }, // 161 St-Yankee Stadium
    { .id = "415", .x = 131, .y = 38 }, // 149 St-Hostos
    { .id = "416", .x = 127, .y = 38 }, // 138 St-Grand Concourse
    { .id = "621", .x = 123, .y = 38 }, // 125 St
    { .id = "626", .x = 113, .y = 38 }, // 86 St
    { .id = "629", .x = 99, .y = 38 }, // 59 St
    { .id = "631", .x = 91, .y = 38 }, // Grand Central-42 St
    { .id = "635", .x = 81, .y = 38 }, // 14 St-Union Sq
    { .id = "640", .x = 69, .y = 38 }, // Brooklyn Bridge-City Hall
    { .id = "418", .x = 65, .y = 38 }, // Fulton St
    { .id = "419", .x = 63, .y = 38 }, // Wall St
    { .id = "420", .x = 61, .y = 38 }, // Bowling Green
    { .id = "423", .x = 55, .y = 38 }, // Borough Hall
    { .id = "234", .x = 51, .y = 38 }, // Nevins St
    { .id = "235", .x = 49, .y = 38 }, // Atlantic Av-Barclays Ctr
    { .id = "239", .x = 41, .y = 38 }, // Franklin Av-Medgar Evers College
    { .x = 40, .y = 38, .is_corner = true },
    { .id = "250", .x = 40, .y = 49 }, // Crown Hts-Utica Av
};

static const struct station stations_5[] = {
    { .id = "501", .x = 161, .y = 46 }, // Eastchester-Dyre Av
    { .id = "502", .x = 159, .y = 46 }, // Baychester Av
    { .id = "503", .x = 157, .y = 46 }, // Gun Hill Rd
    { .id = "504", .x = 155, .y = 46 }, // Pelham Pkwy
    { .id = "505", .x = 153, .y = 46 }, // Morris Park
    { .x = 150, .y = 46, .is_corner = true },
    { .x = 150, .y = 42, .is_corner = true },
    { .id = "213", .x = 149, .y = 42 }, // E 180 St
    { .id = "214", .x = 147, .y = 42 }, // West Farms Sq-E Tremont Av
    { .id = "215", .x = 145, .y = 42 }, // 174 St
    { .id = "216", .x = 143, .y = 42 }, // Freeman St
    { .id = "217", .x = 141, .y = 42 }, // Simpson St
    { .id = "218", .x = 139, .y = 42 }, // Intervale Av
    { .id = "219", .x = 137, .y = 42 }, // Prospect Av
    { .id = "220", .x = 135, .y = 42 }, // Jackson Av
    { .id = "221", .x = 133, .y = 42 }, // 3 Av-149 St
    { .id = "222", .x = 131, .y = 42 }, // 149 St-Hostos
    { .x = 128, .y = 42, .is_corner = true },
    { .x = 128, .y = 40, .is_corner = true },
    { .id = "416", .x = 127, .y = 40 }, // 138 St-Grand Concourse
    { .id = "621", .x = 123, .y = 40 }, // 125 St
    { .id = "626", .x = 113, .y = 40 }, // 86 St
    { .id = "629", .x = 99, .y = 40 }, // 59 St
    { .id = "631", .x = 91, .y = 40 }, // Grand Central-42 St
    { .id = "635", .x = 81, .y = 40 }, // 14 St-Union Sq
    { .id = "640", .x = 69, .y = 40 }, // Brooklyn Bridge-City Hall
    { .id = "418", .x = 65, .y = 40 }, // Fulton St
    { .id = "419", .x = 63, .y = 40 }, // Wall St
    { .id = "420", .x = 61, .y = 40 }, // Bowling Green
    { .id = "423", .x = 55, .y = 40 }, // Borough Hall
    { .id = "234", .x = 51, .y = 40 }, // Nevins St
    { .id = "235", .x = 49, .y = 40 }, // Atlantic Av-Barclays Ctr
    { .id = "239", .x = 41, .y = 40 }, // Franklin Av-Medgar Evers College
    { .x = 36, .y = 40, .is_corner = true },
    { .x = 36, .y = 36, .is_corner = true },
    { .id = "241", .x = 35, .y = 36 }, // President St-Medgar Evers College
    { .id = "242", .x = 33, .y = 36 }, // Sterling St
    { .id = "243", .x = 31, .y = 36 }, // Winthrop St
    { .id = "244", .x = 29, .y = 36 }, // Church Av
    { .id = "245", .x = 27, .y = 36 }, // Beverly Rd
    { .id = "246", .x = 25, .y = 36 }, // Newkirk Av-Little Haiti
    { .id = "247", .x = 23, .y = 36 }, // Flatbush Av-Brooklyn College
};

static const struct station stations_6[] = {
    { .id = "601", .x = 161, .y = 54 }, // Pelham Bay Park
    { .id = "602", .x = 159, .y = 54 }, // Buhre Av
    { .id = "603", .x = 157, .y = 54 }, // Middletown Rd
    { .id = "604", .x = 155, .y = 54 }, // Westchester Sq-E Tremont Av
    { .id = "606", .x = 153, .y = 54 }, // Zerega Av
    { .id = "607", .x = 151, .y = 54 }, // Castle Hill Av
    { .id = "608", .x = 149, .y = 54 }, // Parkchester
    { .id = "609", .x = 147, .y = 54 }, // St Lawrence Av
    { .id = "610", .x = 145, .y = 54 }, // Morrison Av-Soundview
    { .id = "611", .x = 143, .y = 54 }, // Elder Av
    { .id = "612", .x = 141, .y = 54 }, // Whitlock Av
    { .id = "613", .x = 139, .y = 54 }, // Hunts Point Av
    { .id = "614", .x = 137, .y = 54 }, // Longwood Av
    { .id = "615", .x = 135, .y = 54 }, // E 149 St
    { .id = "616", .x = 133, .y = 54 }, // E 143 St-St Mary's St
    { .id = "617", .x = 131, .y = 54 }, // Cypress Av
    { .id = "618", .x = 129, .y = 54 }, // Brook Av
    { .id = "619", .x = 127, .y = 54 }, // 3 Av-138 St
    { .x = 124, .y = 54, .is_corner = true },
    { .x = 124, .y = 42, .is_corner = true },
    { .id = "621", .x = 123, .y = 42 }, // 125 St
    { .id = "622", .x = 121, .y = 42 }, // 116 St
    { .id = "623", .x = 119, .y = 42 }, // 110 St
    { .id = "624", .x = 117, .y = 42 }, // 103 St
    { .id = "625", .x = 115, .y = 42 }, // 96 St
    { .id = "626", .x = 113, .y = 42 }, // 86 St
    { .id = "627", .x = 111, .y = 42 }, // 77 St
    { .id = "628", .x = 107, .y = 42 }, // 68 St-Hunter College
    { .id = "629", .x = 99, .y = 42 }, // 59 St
    { .id = "630", .x = 93, .y = 42 }, // 51 St
    { .id = "631", .x = 91, .y = 42 }, // Grand Central-42 St
    { .id = "632", .x = 89, .y = 42 }, // 33 St
    { .id = "633", .x = 87, .y = 42 }, // 28 St
    { .id = "634", .x = 85, .y = 42 }, // 23 St-Baruch College
    { .id = "635", .x = 81, .y = 42 }, // 14 St-Union Sq
    { .id = "636", .x = 79, .y = 42 }, // Astor Pl
    { .id = "637", .x = 77, .y = 42 }, // Bleecker St
    { .id = "638", .x = 75, .y = 42 }, // Spring St
    { .id = "639", .x = 73, .y = 42 }, // Canal St
    { .id = "640", .x = 69, .y = 42 }, // Brooklyn Bridge-City Hall
};

static const struct station stations_7[] = {
    { .id = "701", .x = 110, .y = 81 }, // Flushing-Main St
    { .id = "702", .x = 110, .y = 79 }, // Mets-Willets Point
    { .id = "705", .x = 110, .y = 77 }, // 111 St
    { .id = "706", .x = 110, .y = 75 }, // 103 St-Corona Plaza
    { .id = "707", .x = 110, .y = 73 }, // Junction Blvd
    { .id = "708", .x = 110, .y = 71 }, // 90 St-Elmhurst Av
    { .id = "709", .x = 110, .y = 69 }, // 82 St-Jackson Hts
    { .id = "710", .x = 110, .y = 67 }, // 74 St-Broadway
    { .id = "711", .x = 110, .y = 65 }, // 69 St
    { .id = "712", .x = 110, .y = 63 }, // 61 St-Woodside
    { .id = "713", .x = 110, .y = 61 }, // 52 St
    { .id = "714", .x = 110, .y = 59 }, // 46 St-Bliss St
    { .id = "715", .x = 110, .y = 57 }, // 40 St-Lowery St
    { .id = "716", .x = 110, .y = 55 }, // 33 St-Rawson St
    { .x = 110, .y = 52, .is_corner = true },
    { .id = "718", .x = 109, .y = 52 }, // Queensboro Plaza
    { .id = "719", .x = 93, .y = 52 }, // Court Sq
    { .x = 92, .y = 52, .is_corner = true },
    { .id = "720", .x = 92, .y = 49 }, // Hunters Point Av
    { .id = "721", .x = 92, .y = 47 }, // Vernon Blvd-Jackson Av
    { .id = "723", .x = 92, .y = 43 }, // Grand Central-42 St
    { .id = "724", .x = 92, .y = 37 }, // 5 Av
    { .id = "725", .x = 92, .y = 9 }, // Times Sq-42 St
    { .id = "726", .x = 92, .y = 1 }, // 34 St-Hudson Yards
};

static const struct station stations_A[] = {
    { .id = "A02", .x = 143, .y = 10 }, // Inwood-207 St
    { .id = "A03", .x = 141, .y = 10 }, // Dyckman St
    { .id = "A05", .x = 139, .y = 10 }, // 190 St
    { .id = "A06", .x = 137, .y = 10 }, // 181 St
    { .id = "A07", .x = 135, .y = 10 }, // 175 St
    { .id = "A09", .x = 133, .y = 10 }, // 168 St
    { .id = "A12", .x = 127, .y = 10 }, // 145 St
    { .id = "A15", .x = 123, .y = 10 }, // 125 St
    { .id = "A24", .x = 99, .y = 10 }, // 59 St-Columbus Circle
    { .id = "A27", .x = 91, .y = 10 }, // 42 St-Port Authority Bus Terminal
    { .id = "A28", .x = 89, .y = 10 }, // 34 St-Penn Station
    { .id = "A31", .x = 81, .y = 10 }, // 14 St
    { .id = "A32", .x = 79, .y = 10 }, // W 4 St-Wash Sq
    { .id = "A34", .x = 73, .y = 10 }, // Canal St
    { .id = "A36", .x = 69, .y = 10 }, // Chambers St
    { .id = "A38", .x = 65, .y = 10 }, // Fulton St
    { .x = 60, .y = 10, .is_corner = true },
    { .id = "A40", .x = 60, .y = 45 }, // High St
    { .id = "A41", .x = 60, .y = 47 }, // Jay St-MetroTech
    { .id = "A42", .x = 60, .y = 53 }, // Hoyt-Schermerhorn Sts
    { .id = "A46", .x = 60, .y = 61 }, // Nostrand Av
    { .id = "A48", .x = 60, .y = 65 }, // Utica Av
    { .id = "A51", .x = 60, .y = 71 }, // Broadway Junction
    { .id = "A55", .x = 60, .y = 79 }, // Euclid Av
    { .id = "A57", .x = 60, .y = 81 }, // Grant Av
    { .id = "A59", .x = 60, .y = 83 }, // 80 St
    { .id = "A60", .x = 60, .y = 85 }, // 88 St
    { .id = "A61", .x = 60, .y = 87 }, // Rockaway Blvd
    { .x = 60, .y = 88, .is_corner = true },
    { .id = "H01", .x = 57, .y = 88 }, // Aqueduct Racetrack
    { .id = "H02", .x = 55, .y = 88 }, // Aqueduct-N Conduit Av
    { .id = "H03", .x = 53, .y = 88 }, // Howard Beach-JFK Airport
    { .id = "H04", .x = 49, .y = 88 }, // Broad Channel
    { .x = 46, .y = 88, .is_corner = true },
    { .id = "H06", .x = 46, .y = 91 }, // Beach 67 St
    { .id = "H07", .x = 46, .y = 93 }, // Beach 60 St
    { .id = "H08", .x = 46, .y = 95 }, // Beach 44 St
    { .id = "H09", .x = 46, .y = 97 }, // Beach 36 St
    { .id = "H10", .x = 46, .y = 99 }, // Beach 25 St
    { .id = "H11", .x = 46, .y = 101 }, // Far Rockaway-Mott Av
};

/* The A splits at Rockaway Blvd, so both of its tables have that station. */
static const struct station stations_A_Lefferts[] = {
    { .id = "A61", .x = 60, .y = 87 }, // Rockaway Blvd
    { .id = "A63", .x = 60, .y = 89 }, // 104 St
    { .id = "A64", .x = 60, .y = 91 }, // 111 St
    { .id = "A65", .x = 60, .y = 93 }, // Ozone Park-Lefferts Blvd
};

static const struct station stations_C[] = {
    { .id = "A09", .x = 133, .y = 12 }, // 168 St
    { .id = "A10", .x = 131, .y = 12 }, // 163 St-Amsterdam Av
    { .id = "A11", .x = 129, .y = 12 }, // 155 St
    { .id = "A12", .x = 127, .y = 12 }, // 145 St
    { .id = "A14", .x = 125, .y = 12 }, // 135 St
    { .id = "A15", .x = 123, .y = 12 }, // 125 St
    { .id = "A16", .x = 121, .y = 12 }, // 116 St
    { .id = "A17", .x = 119, .y = 12 }, // Cathedral Pkwy (110 St)
    { .id = "A18", .x = 117, .y = 12 }, // 103 St
    { .id = "A19", .x = 115, .y = 12 }, // 96 St
    { .id = "A20", .x = 113, .y = 12 }, // 86 St
    { .id = "A21", .x = 111, .y = 12 }, // 81 St-Museum of Natural History
    { .id = "A22", .x = 109, .y = 12 }, // 72 St
    { .id = "A24", .x = 99, .y = 12 }, // 59 St-Columbus Circle
    { .id = "A25", .x = 93, .y = 12 }, // 50 St
    { .id = "A27", .x = 91, .y = 12 }, // 42 St-Port Authority Bus Terminal
    { .id = "A28", .x = 89, .y = 12 }, // 34 St-Penn Station
    { .id = "A30", .x = 85, .y = 12 }, // 23 St
    { .id = "A31", .x = 81, .y = 12 }, // 14 St
    { .id = "A32", .x = 79, .y = 12 }, // W 4 St-Wash Sq
    { .id = "A33", .x = 75, .y = 12 }, // Spring St
    { .id = "A34", .x = 73, .y = 12 }, // Canal St
    { .id = "A36", .x = 69, .y = 12 }, // Chambers St
    { .id = "A38", .x = 65, .y = 12 }, // Fulton St
    { .x = 62, .y = 12, .is_corner = true },
    { .id = "A40", .x = 62, .y = 45 }, // High St
    { .id = "A41", .x = 62, .y = 47 }, // Jay St-MetroTech
    { .id = "A42", .x = 62, .y = 53 }, // Hoyt-Schermerhorn Sts
    { .id = "A43", .x = 62, .y = 55 }, // Lafayette Av
    { .id = "A44", .x = 62, .y = 57 }, // Clinton-Washington Avs
    { .id = "A45", .x = 62, .y = 59 }, // Franklin Av
    { .id = "A46", .x = 62, .y = 61 }, // Nostrand Av
    { .id = "A47", .x = 62, .y = 63 }, // Kingston-Throop Avs
    { .id = "A48", .x = 62, .y = 65 }, // Utica Av
    { .id = "A49", .x = 62, .y = 67 }, // Ralph Av
    { .id = "A50", .x = 62, .y = 69 }, // Rockaway Av
    { .id = "A51", .x = 62, .y = 71 }, // Broadway Junction
    { .id = "A52", .x = 62, .y = 73 }, // Liberty Av
    { .id = "A53", .x = 62, .y = 75 }, // Van Siclen Av
    { .id = "A54", .x = 62, .y = 77 }, // Shepherd Av
    { .id = "A55", .x = 62, .y = 79 }, // Euclid Av
};

static const struct station stations_E[] = {
    { .id = "G05", .x = 94, .y = 91 }, // Jamaica Center-York College
    { .id = "G06", .x = 94, .y = 89 }, // Sutphin Blvd-Archer Av-JFK Airport
    { .id = "G07", .x = 94, .y = 87 }, // Jamaica-Van Wyck
    { .id = "F06", .x = 94, .y = 83 }, // Kew Gardens-Union Tpke
    { .id = "G08", .x = 94, .y = 79 }, // Forest Hills-71 Av
    { .id = "G14", .x = 94, .y = 67 }, // Jackson Hts-Roosevelt Av
    { .id = "G21", .x = 94, .y = 55 }, // Queens Plaza
    { .id = "F09", .x = 94, .y = 53 }, // Court Sq-23 St
    { .id = "F11", .x = 94, .y = 43 }, // Lexington Av/53 St
    { .id = "F12", .x = 94, .y = 37 }, // 5 Av/53 St
    { .id = "D14", .x = 94, .y = 19 }, // 7 Av
    { .x = 94, .y = 14, .is_corner = true },
    { .id = "A25", .x = 93, .y = 14 }, // 50 St
    { .id = "A27", .x = 91, .y = 14 }, // 42 St-Port Authority Bus Terminal
    { .id = "A28", .x = 89, .y = 14 }, // 34 St-Penn Station
    { .id = "A30", .x = 85, .y = 14 }, // 23 St
    { .id = "A31", .x = 81, .y = 14 }, // 14 St
    { .id = "A32", .x = 79, .y = 14 }, // W 4 St-Wash Sq
    { .id = "A33", .x = 75, .y = 14 }, // Spring St
    { .id = "A34", .x = 73, .y = 14 }, // Canal St
    { .id = "E01", .x = 69, .y = 14 }, // World Trade Center
};

static const struct station stations_B[] = {
    { .id = "D03", .x = 151, .y = 26 }, // Bedford Park Blvd
    { .id = "D04", .x = 149, .y = 26 }, // Kingsbridge Rd
    { .id = "D05", .x = 147, .y = 26 }, // Fordham Rd
    { .id = "D06", .x = 145, .y = 26 }, // 182-183 Sts
    { .id = "D07", .x = 143, .y = 26 }, // Tremont Av
    { .id = "D08", .x = 141, .y = 26 }, // 174-175 Sts
    { .id = "D09", .x = 139, .y = 26 }, // 170 St
    { .id = "D10", .x = 137, .y = 26 }, // 167 St
    { .id = "D11", .x = 135, .y = 26 }, // 161 St-Yankee Stadium
    { .x = 134, .y = 26, .is_corner = true },
    { .x = 134, .y = 14, .is_corner = true },
    { .id = "D12", .x = 129, .y = 14 }, // 155 St
    { .id = "D13", .x = 127, .y = 14 }, // 145 St
    { .id = "A14", .x = 125, .y = 14 }, // 135 St
    { .id = "A15", .x = 123, .y = 14 }, // 125 St
    { .id = "A16", .x = 121, .y = 14 }, // 116 St
    { .id = "A17", .x = 119, .y = 14 }, // Cathedral Pkwy (110 St)
    { .id = "A18", .x = 117, .y = 14 }, // 103 St
    { .id = "A19", .x = 115, .y = 14 }, // 96 St
    { .id = "A20", .x = 113, .y = 14 }, // 86 St
    { .id = "A21", .x = 111, .y = 14 }, // 81 St-Museum of Natural History
    { .id = "A22", .x = 109, .y = 14 }, // 72 St
    { .id = "A24", .x = 99, .y = 14 }, // 59 St-Columbus Circle
    { .x = 96, .y = 14, .is_corner = true },
    { .x = 96, .y = 18, .is_corner = true },
    { .id = "D14", .x = 95, .y = 18 }, // 7 Av
    { .id = "D15", .x = 93, .y = 18 }, // 47-50 Sts-Rockefeller Ctr
    { .id = "D16", .x = 91, .y = 18 }, // 42 St-Bryant Pk
    { .id = "D17", .x = 89, .y = 18 }, // 34 St-Herald Sq
    { .id = "D20", .x = 79, .y = 18 }, // W 4 St-Wash Sq
    { .id = "D21", .x = 77, .y = 18 }, // Broadway-Lafayette St
    { .id = "D22", .x = 71, .y = 18 }, // Grand St
    { .id = "R30", .x = 51, .y = 18 }, // DeKalb Av
    { .id = "D24", .x = 49, .y = 18 }, // Atlantic Av-Barclays Ctr
    { .x = 40, .y = 18, .is_corner = true },
    { .x = 40, .y = 28, .is_corner = true },
    { .id = "D25", .x = 37, .y = 28 }, // 7 Av
    { .id = "D26", .x = 35, .y = 28 }, // Prospect Park
    { .id = "D28", .x = 31, .y = 28 }, // Church Av
    { .id = "D31", .x = 25, .y = 28 }, // Newkirk Plaza
    { .id = "D35", .x = 17, .y = 28 }, // Kings Hwy
    { .id = "D39", .x = 11, .y = 28 }, // Sheepshead Bay
    { .id = "D40", .x = 9, .y = 28 }, // Brighton Beach
};

static const struct station stations_D[] = {
    { .id = "D01", .x = 153, .y = 28 }, // Norwood-205 St
    { .id = "D03", .x = 151, .y = 28 }, // Bedford Park Blvd
    { .id = "D04", .x = 149, .y = 28 }, // Kingsbridge Rd
    { .id = "D05", .x = 147, .y = 28 }, // Fordham Rd
    { .id = "D06", .x = 145, .y = 28 }, // 182-183 Sts
    { .id = "D07", .x = 143, .y = 28 }, // Tremont Av
    { .id = "D08", .x = 141, .y = 28 }, // 174-175 Sts
    { .id = "D09", .x = 139, .y = 28 }, // 170 St
    { .id = "D10", .x = 137, .y = 28 }, // 167 St
    { .id = "D11", .x = 135, .y = 28 }, // 161 St-Yankee Stadium
    { .x = 132, .y = 28, .is_corner = true },
    { .x = 132, .y = 16, .is_corner = true },
    { .id = "D12", .x = 129, .y = 16 }, // 155 St
    { .id = "D13", .x = 127, .y = 16 }, // 145 St
    { .id = "A15", .x = 123, .y = 16 }, // 125 St
    { .id = "A24", .x = 99, .y = 16 }, // 59 St-Columbus Circle
    { .x = 98, .y = 16, .is_corner = true },
    { .x = 98, .y = 20, .is_corner = true },
    { .id = "D14", .x = 95, .y = 20 }, // 7 Av
    { .id = "D15", .x = 93, .y = 20 }, // 47-50 Sts-Rockefeller Ctr
    { .id = "D16", .x = 91, .y = 20 }, // 42 St-Bryant Pk
    { .id = "D17", .x = 89, .y = 20 }, // 34 St-Herald Sq
    { .id = "D20", .x = 79, .y = 20 }, // W 4 St-Wash Sq
    { .id = "D21", .x = 77, .y = 20 }, // Broadway-Lafayette St
    { .id = "D22", .x = 71, .y = 20 }, // Grand St
    { .id = "R31", .x = 49, .y = 20 }, // Atlantic Av-Barclays Ctr
    { .x = 42, .y = 20, .is_corner = true },
    { .x = 42, .y = 16, .is_corner = true },
    { .id = "R36", .x = 37, .y = 16 }, // 36 St
    { .id = "B12", .x = 33, .y = 16 }, // 9 Av
    { .id = "B13", .x = 31, .y = 16 }, // Fort Hamilton Pkwy
    { .id = "B14", .x = 29, .y = 16 }, // 50 St
    { .id = "B15", .x = 27, .y = 16 }, // 55 St
    { .id = "B16", .x = 25, .y = 16 }, // 62 St
    { .id = "B17", .x = 23, .y = 16 }, // 71 St
    { .id = "B18", .x = 21, .y = 16 }, // 79 St
    { .id = "B19", .x = 19, .y = 16 }, // 18 Av
    { .id = "B20", .x = 17, .y = 16 }, // 20 Av
    { .id = "B21", .x = 15, .y = 16 }, // Bay Pkwy
    { .id = "B22", .x = 13, .y = 16 }, // 25 Av
    { .id = "B23", .x = 11, .y = 16 }, // Bay 50 St
    { .id = "D43", .x = 3, .y = 16 }, // Coney Island-Stillwell Av
};

static const struct station stations_F[] = {
    { .id = "F01", .x = 96, .y = 93 }, // Jamaica-179 St
    { .id = "F02", .x = 96, .y = 91 }, // 169 St
    { .id = "F03", .x = 96, .y = 89 }, // Parsons Blvd
    { .id = "F04", .x = 96, .y = 87 }, // Sutphin Blvd
    { .id = "F05", .x = 96, .y = 85 }, // Briarwood
    { .id = "F06", .x = 96, .y = 83 }, // Kew Gardens-Union Tpke
    { .id = "F07", .x = 96, .y = 81 }, // 75 Av
    { .id = "G08", .x = 96, .y = 79 }, // Forest Hills-71 Av
    { .id = "G14", .x = 96, .y = 67 }, // Jackson Hts-Roosevelt Av
    { .id = "G21", .x = 96, .y = 55 }, // Queens Plaza
    { .id = "F09", .x = 96, .y = 53 }, // Court Sq-23 St
    { .id = "F11", .x = 96, .y = 43 }, // Lexington Av/53 St
    { .id = "F12", .x = 96, .y = 37 }, // 5 Av/53 St
    { .x = 96, .y = 22, .is_corner = true },
    { .id = "D15", .x = 93, .y = 22 }, // 47-50 Sts-Rockefeller Ctr
    { .id = "D16", .x = 91, .y = 22 }, // 42 St-Bryant Pk
    { .id = "D17", .x = 89, .y = 22 }, // 34 St-Herald Sq
    { .id = "D18", .x = 85, .y = 22 }, // 23 St
    { .id = "D19", .x = 81, .y = 22 }, // 14 St
    { .id = "D20", .x = 79, .y = 22 }, // W 4 St-Wash Sq
    { .id = "D21", .x = 77, .y = 22 }, // Broadway-Lafayette St
    { .id = "F14", .x = 75, .y = 22 }, // 2 Av
    { .id = "F15", .x = 73, .y = 22 }, // Delancey St-Essex St
    { .id = "F16", .x = 71, .y = 22 }, // East Broadway
    { .id = "F18", .x = 57, .y = 22 }, // York St
    { .id = "A41", .x = 53, .y = 22 }, // Jay St-MetroTech
    { .id = "F20", .x = 49, .y = 22 }, // Bergen St
    { .id = "F21", .x = 47, .y = 22 }, // Carroll St
    { .id = "F22", .x = 45, .y = 22 }, // Smith-9 Sts
    { .id = "F23", .x = 43, .y = 22 }, // 4 Av-9 St
    { .id = "F24", .x = 41, .y = 22 }, // 7 Av
    { .id = "F25", .x = 39, .y = 22 }, // 15 St-Prospect Park
    { .id = "F26", .x = 37, .y = 22 }, // Fort Hamilton Pkwy
    { .id = "F27", .x = 35, .y = 22 }, // Church Av
    { .id = "F29", .x = 33, .y = 22 }, // Ditmas Av
    { .id = "F30", .x = 31, .y = 22 }, // 18 Av
    { .id = "F31", .x = 29, .y = 22 }, // Avenue I
    { .id = "F32", .x = 27, .y = 22 }, // Bay Pkwy
    { .id = "F33", .x = 25, .y = 22 }, // Avenue N
    { .id = "F34", .x = 23, .y = 22 }, // Avenue P
    { .id = "F35", .x = 21, .y = 22 }, // Kings Hwy
    { .id = "F36", .x = 19, .y = 22 }, // Avenue U
    { .id = "F38", .x = 17, .y = 22 }, // Avenue X
    { .id = "F39", .x = 15, .y = 22 }, // Neptune Av
    { .id = "D42", .x = 5, .y = 22 }, // W 8 St-NY Aquarium
    { .id = "D43", .x = 3, .y = 22 }, // Coney Island-Stillwell Av
};

static const struct station stations_M[] = {
    { .id = "G08", .x = 100, .y = 79 }, // Forest Hills-71 Av
    { .id = "G09", .x = 100, .y = 77 }, // 67 Av
    { .id = "G10", .x = 100, .y = 75 }, // 63 Dr-Rego Park
    { .id = "G11", .x = 100, .y = 73 }, // Woodhaven Blvd
    { .id = "G12", .x = 100, .y = 71 }, // Grand Av-Newtown
    { .id = "G13", .x = 100, .y = 69 }, // Elmhurst Av
    { .id = "G14", .x = 100, .y = 67 }, // Jackson Hts-Roosevelt Av
    { .id = "G15", .x = 100, .y = 65 }, // 65 St
    { .id = "G16", .x = 100, .y = 63 }, // Northern Blvd
    { .id = "G18", .x = 100, .y = 61 }, // 46 St
    { .id = "G19", .x = 100, .y = 59 }, // Steinway St
    { .id = "G20", .x = 100, .y = 57 }, // 36 St
    { .x = 100, .y = 56, .is_corner = true },
    { .x = 106, .y = 56, .is_corner = true },
    { .id = "B04", .x = 106, .y = 53 }, // 21 St-Queensbridge
    { .id = "B06", .x = 106, .y = 49 }, // Roosevelt Island
    { .id = "B08", .x = 106, .y = 43 }, // Lexington Av/63 St
    { .x = 106, .y = 24, .is_corner = true },
    { .id = "B10", .x = 97, .y = 24 }, // 57 St
    { .id = "D15", .x = 93, .y = 24 }, // 47-50 Sts-Rockefeller Ctr
    { .id = "D16", .x = 91, .y = 24 }, // 42 St-Bryant Pk
    { .id = "D17", .x = 89, .y = 24 }, // 34 St-Herald Sq
    { .id = "D18", .x = 85, .y = 24 }, // 23 St
    { .id = "D19", .x = 81, .y = 24 }, // 14 St
    { .id = "D20", .x = 79, .y = 24 }, // W 4 St-Wash Sq
    { .id = "D21", .x = 77, .y = 24 }, // Broadway-Lafayette St
    { .x = 76, .y = 24, .is_corner = true },
    { .id = "M18", .x = 76, .y = 47 }, // Delancey St-Essex St
    { .id = "M16", .x = 76, .y = 51 }, // Marcy Av
    { .id = "M14", .x = 76, .y = 53 }, // Hewes St
    { .id = "M13", .x = 76, .y = 55 }, // Lorimer St
    { .id = "M12", .x = 76, .y = 57 }, // Flushing Av
    { .id = "M11", .x = 76, .y = 61 }, // Myrtle Av
    { .x = 76, .y = 62, .is_corner = true },
    { .id = "M10", .x = 83, .y = 62 }, // Central Av
    { .id = "M09", .x = 87, .y = 62 }, // Knickerbocker Av
    { .id = "M08", .x = 89, .y = 62 }, // Myrtle-Wyckoff Avs
    { .id = "M06", .x = 91, .y = 62 }, // Seneca Av
    { .x = 92, .y = 62, .is_corner = true },
    { .id = "M05", .x = 92, .y = 65 }, // Forest Av
    { .id = "M04", .x = 92, .y = 67 }, // Fresh Pond Rd
    { .id = "M01", .x = 92, .y = 69 }, // Middle Village-Metropolitan Av
};

static const struct station stations_G[] = {
    { .id = "G22", .x = 91, .y = 54 }, // Court Sq
    { .id = "G24", .x = 89, .y = 54 }, // 21 St
    { .id = "G26", .x = 87, .y = 54 }, // Greenpoint Av
    { .id = "G28", .x = 85, .y = 54 }, // Nassau Av
    { .id = "G29", .x = 83, .y = 54 }, // Metropolitan Av
    { .id = "G30", .x = 75, .y = 54 }, // Broadway
    { .id = "G31", .x = 73, .y = 54 }, // Flushing Av
    { .id = "G32", .x = 71, .y = 54 }, // Myrtle-Willoughby Avs
    { .id = "G33", .x = 69, .y = 54 }, // Bedford-Nostrand Avs
    { .id = "G34", .x = 67, .y = 54 }, // Classon Av
    { .id = "G35", .x = 65, .y = 54 }, // Clinton-Washington Avs
    { .id = "G36", .x = 63, .y = 54 }, // Fulton St
    { .id = "A42", .x = 59, .y = 54 }, // Hoyt-Schermerhorn Sts
    { .x = 54, .y = 54, .is_corner = true },
    { .x = 54, .y = 24, .is_corner = true },
    { .id = "F20", .x = 49, .y = 24 }, // Bergen St
    { .id = "F21", .x = 47, .y = 24 }, // Carroll St
    { .id = "F22", .x = 45, .y = 24 }, // Smith-9 Sts
    { .id = "F23", .x = 43, .y = 24 }, // 4 Av-9 St
    { .id = "F24", .x = 41, .y = 24 }, // 7 Av
    { .id = "F25", .x = 39, .y = 24 }, // 15 St-Prospect Park
    { .id = "F26", .x = 37, .y = 24 }, // Fort Hamilton Pkwy
    { .id = "F27", .x = 35, .y = 24 }, // Church Av
};

static const struct station stations_J[] = {
    { .id = "G05", .x = 93, .y = 88 }, // Jamaica Center-York College
    { .id = "G06", .x = 91, .y = 88 }, // Sutphin Blvd-Archer Av-JFK Airport
    { .id = "J12", .x = 87, .y = 88 }, // 121 St
    { .id = "J13", .x = 83, .y = 88 }, // 111 St
    { .id = "J14", .x = 79, .y = 88 }, // 104 St
    { .id = "J15", .x = 75, .y = 88 }, // Woodhaven Blvd
    { .id = "J16", .x = 71, .y = 88 }, // 85 St-Forest Pkwy
    { .x = 68, .y = 88, .is_corner = true },
    { .id = "J17", .x = 68, .y = 85 }, // 75 St-Elderts Ln
    { .id = "J19", .x = 68, .y = 83 }, // Cypress Hills
    { .id = "J20", .x = 68, .y = 81 }, // Crescent St
    { .id = "J21", .x = 68, .y = 79 }, // Norwood Av
    { .id = "J22", .x = 68, .y = 77 }, // Cleveland St
    { .id = "J23", .x = 68, .y = 75 }, // Van Siclen Av
    { .id = "J24", .x = 68, .y = 73 }, // Alabama Av
    { .id = "J27", .x = 68, .y = 71 }, // Broadway Junction
    { .x = 68, .y = 66, .is_corner = true },
    { .id = "J28", .x = 71, .y = 66 }, // Chauncey St
    { .id = "J29", .x = 73, .y = 66 }, // Halsey St
    { .id = "J30", .x = 75, .y = 66 }, // Gates Av
    { .id = "J31", .x = 77, .y = 66 }, // Kosciuszko St
    { .x = 80, .y = 66, .is_corner = true },
    { .id = "M11", .x = 80, .y = 61 }, // Myrtle Av
    { .id = "M12", .x = 80, .y = 57 }, // Flushing Av
    { .id = "M13", .x = 80, .y = 55 }, // Lorimer St
    { .id = "M14", .x = 80, .y = 53 }, // Hewes St
    { .id = "M16", .x = 80, .y = 51 }, // Marcy Av
    { .x = 80, .y = 46, .is_corner = true },
    { .id = "M18", .x = 77, .y = 46 }, // Delancey St-Essex St
    { .id = "M19", .x = 75, .y = 46 }, // Bowery
    { .id = "M20", .x = 73, .y = 46 }, // Canal St
    { .id = "M21", .x = 69, .y = 46 }, // Chambers St
    { .id = "M22", .x = 65, .y = 46 }, // Fulton St
    { .id = "M23", .x = 63, .y = 46 }, // Broad St
};

static const struct station stations_Z[] = {
    { .id = "G05", .x = 93, .y = 90 }, // Jamaica Center-York College
    { .id = "G06", .x = 91, .y = 90 }, // Sutphin Blvd-Archer Av-JFK Airport
    { .id = "J12", .x = 87, .y = 90 }, // 121 St
    { .id = "J14", .x = 79, .y = 90 }, // 104 St
    { .id = "J15", .x = 75, .y = 90 }, // Woodhaven Blvd
    { .x = 66, .y = 90, .is_corner = true },
    { .id = "J17", .x = 66, .y = 85 }, // 75 St-Elderts Ln
    { .id = "J20", .x = 66, .y = 81 }, // Crescent St
    { .id = "J21", .x = 66, .y = 79 }, // Norwood Av
    { .id = "J23", .x = 66, .y = 75 }, // Van Siclen Av
    { .id = "J24", .x = 66, .y = 73 }, // Alabama Av
    { .id = "J27", .x = 66, .y = 71 }, // Broadway Junction
    { .x = 66, .y = 64, .is_corner = true },
    { .id = "J28", .x = 71, .y = 64 }, // Chauncey St
    { .id = "J30", .x = 75, .y = 64 }, // Gates Av
    { .x = 78, .y = 64, .is_corner = true },
    { .id = "M11", .x = 78, .y = 61 }, // Myrtle Av
    { .id = "M16", .x = 78, .y = 51 }, // Marcy Av
    { .x = 78, .y = 48, .is_corner = true },
    { .id = "M18", .x = 77, .y = 48 }, // Delancey St-Essex St
    { .id = "M19", .x = 75, .y = 48 }, // Bowery
    { .id = "M20", .x = 73, .y = 48 }, // Canal St
    { .id = "M21", .x = 69, .y = 48 }, // Chambers St
    { .id = "M22", .x = 65, .y = 48 }, // Fulton St
    { .id = "M23", .x = 63, .y = 48 }, // Broad St
};

static const struct station stations_L[] = {
    { .id = "L01", .x = 82, .y = 15 }, // 8 Av
    { .id = "L02", .x = 82, .y = 25 }, // 6 Av
    { .id = "L03", .x = 82, .y = 35 }, // 14 St-Union Sq
    { .id = "L05", .x = 82, .y = 45 }, // 3 Av
    { .id = "L06", .x = 82, .y = 47 }, // 1 Av
    { .id = "L08", .x = 82, .y = 51 }, // Bedford Av
    { .id = "L10", .x = 82, .y = 55 }, // Lorimer St
    { .x = 82, .y = 56, .is_corner = true },
    { .id = "L11", .x = 85, .y = 56 }, // Graham Av
    { .id = "L12", .x = 87, .y = 56 }, // Grand St
    { .id = "L13", .x = 89, .y = 56 }, // Montrose Av
    { .x = 90, .y = 56, .is_corner = true },
    { .id = "L14", .x = 90, .y = 57 }, // Morgan Av
    { .id = "L15", .x = 90, .y = 59 }, // Jefferson St
    { .id = "L16", .x = 90, .y = 61 }, // DeKalb Av
    { .id = "L17", .x = 90, .y = 63 }, // Myrtle-Wyckoff Avs
    { .id = "L19", .x = 90, .y = 65 }, // Halsey St
    { .id = "L20", .x = 90, .y = 67 }, // Wilson Av
    { .id = "L21", .x = 90, .y = 69 }, // Bushwick Av-Aberdeen St
    { .x = 90, .y = 70, .is_corner = true },
    { .id = "L22", .x = 65, .y = 70 }, // Broadway Junction
    { .x = 56, .y = 70, .is_corner = true },
    { .id = "L24", .x = 56, .y = 73 }, // Atlantic Av
    { .id = "L25", .x = 56, .y = 75 }, // Sutter Av
    { .id = "L26", .x = 56, .y = 77 }, // Livonia Av
    { .id = "L27", .x = 56, .y = 79 }, // New Lots Av
    { .id = "L28", .x = 56, .y = 81 }, // East 105 St
    { .id = "L29", .x = 56, .y = 83 }, // Canarsie-Rockaway Pkwy
};

static const struct station stations_N[] = {
    { .id = "R01", .x = 121, .y = 48 }, // Astoria-Ditmars Blvd
    { .id = "R03", .x = 119, .y = 48 }, // Astoria Blvd
    { .id = "R04", .x = 117, .y = 48 }, // 30 Av
    { .id = "R05", .x = 115, .y = 48 }, // Broadway
    { .id = "R06", .x = 113, .y = 48 }, // 36 Av
    { .id = "R08", .x = 111, .y = 48 }, // 39 Av-Dutch Kills
    { .id = "R09", .x = 109, .y = 48 }, // Queensboro Plaza
    { .x = 102, .y = 48, .is_corner = true },
    { .id = "R11", .x = 102, .y = 43 }, // Lexington Av/59 St
    { .id = "R13", .x = 102, .y = 37 }, // 5 Av/59 St
    { .x = 102, .y = 30, .is_corner = true },
    { .id = "R14", .x = 97, .y = 30 }, // 57 St-7 Av
    { .id = "R15", .x = 93, .y = 30 }, // 49 St
    { .id = "R16", .x = 91, .y = 30 }, // Times Sq-42 St
    { .id = "R17", .x = 89, .y = 30 }, // 34 St-Herald Sq
    { .id = "R20", .x = 81, .y = 30 }, // 14 St-Union Sq
    { .id = "Q01", .x = 73, .y = 30 }, // Canal St
    { .id = "R31", .x = 49, .y = 30 }, // Atlantic Av-Barclays Ctr
    { .x = 44, .y = 30, .is_corner = true },
    { .x = 44, .y = 14, .is_corner = true },
    { .id = "R36", .x = 37, .y = 14 }, // 36 St
    { .id = "R41", .x = 31, .y = 14 }, // 59 St
    { .id = "N02", .x = 27, .y = 14 }, // 8 Av
    { .id = "N03", .x = 25, .y = 14 }, // Fort Hamilton Pkwy
    { .id = "N04", .x = 23, .y = 14 }, // New Utrecht Av
    { .id = "N05", .x = 21, .y = 14 }, // 18 Av
    { .id = "N06", .x = 19, .y = 14 }, // 20 Av
    { .id = "N07", .x = 17, .y = 14 }, // Bay Pkwy
    { .id = "N08", .x = 15, .y = 14 }, // Kings Hwy
    { .id = "N09", .x = 13, .y = 14 }, // Avenue U
    { .id = "N10", .x = 11, .y = 14 }, // 86 St
    { .id = "D43", .x = 3, .y = 14 }, // Coney Island-Stillwell Av
};

static const struct station stations_Q[] = {
    { .id = "Q05", .x = 115, .y = 46 }, // 96 St
    { .id = "Q04", .x = 113, .y = 46 }, // 86 St
    { .id = "Q03", .x = 109, .y = 46 }, // 72 St
    { .x = 104, .y = 46, .is_corner = true },
    { .id = "B08", .x = 104, .y = 43 }, // Lexington Av/63 St
    { .x = 104, .y = 28, .is_corner = true },
    { .id = "R14", .x = 97, .y = 28 }, // 57 St-7 Av
    { .id = "R16", .x = 91, .y = 28 }, // Times Sq-42 St
    { .id = "R17", .x = 89, .y = 28 }, // 34 St-Herald Sq
    { .id = "R20", .x = 81, .y = 28 }, // 14 St-Union Sq
    { .id = "Q01", .x = 73, .y = 28 }, // Canal St
    { .id = "R30", .x = 51, .y = 28 }, // DeKalb Av
    { .id = "D24", .x = 49, .y = 28 }, // Atlantic Av-Barclays Ctr
    { .x = 42, .y = 28, .is_corner = true },
    { .x = 42, .y = 30, .is_corner = true },
    { .id = "D25", .x = 37, .y = 30 }, // 7 Av
    { .id = "D26", .x = 35, .y = 30 }, // Prospect Park
    { .id = "D27", .x = 33, .y = 30 }, // Parkside Av
    { .id = "D28", .x = 31, .y = 30 }, // Church Av
    { .id = "D29", .x = 29, .y = 30 }, // Beverley Rd
    { .id = "D30", .x = 27, .y = 30 }, // Cortelyou Rd
    { .id = "D31", .x = 25, .y = 30 }, // Newkirk Plaza
    { .id = "D32", .x = 23, .y = 30 }, // Avenue H
    { .id = "D33", .x = 21, .y = 30 }, // Avenue J
    { .id = "D34", .x = 19, .y = 30 }, // Avenue M
    { .id = "D35", .x = 17, .y = 30 }, // Kings Hwy
    { .id = "D37", .x = 15, .y = 30 }, // Avenue U
    { .id = "D38", .x = 13, .y = 30 }, // Neck Rd
    { .id = "D39", .x = 11, .y = 30 }, // Sheepshead Bay
    { .id = "D40", .x = 9, .y = 30 }, // Brighton Beach
    { .id = "D41", .x = 7, .y = 30 }, // Ocean Pkwy
    { .id = "D42", .x = 5, .y = 30 }, // W 8 St-NY Aquarium
    { .id = "D43", .x = 3, .y = 30 }, // Coney Island-Stillwell Av
};

static const struct station stations_R[] = {
    { .id = "G08", .x = 98, .y = 79 }, // Forest Hills-71 Av
    { .id = "G09", .x = 98, .y = 77 }, // 67 Av
    { .id = "G10", .x = 98, .y = 75 }, // 63 Dr-Rego Park
    { .id = "G11", .x = 98, .y = 73 }, // Woodhaven Blvd
    { .id = "G12", .x = 98, .y = 71 }, // Grand Av-Newtown
    { .id = "G13", .x = 98, .y = 69 }, // Elmhurst Av
    { .id = "G14", .x = 98, .y = 67 }, // Jackson Hts-Roosevelt Av
    { .id = "G15", .x = 98, .y = 65 }, // 65 St
    { .id = "G16", .x = 98, .y = 63 }, // Northern Blvd
    { .id = "G18", .x = 98, .y = 61 }, // 46 St
    { .id = "G19", .x = 98, .y = 59 }, // Steinway St
    { .id = "G20", .x = 98, .y = 57 }, // 36 St
    { .id = "G21", .x = 98, .y = 55 }, // Queens Plaza
    { .x = 98, .y = 54, .is_corner = true },
    { .x = 100, .y = 54, .is_corner = true },
    { .id = "R11", .x = 100, .y = 43 }, // Lexington Av/59 St
    { .id = "R13", .x = 100, .y = 37 }, // 5 Av/59 St
    { .x = 100, .y = 32, .is_corner = true },
    { .id = "R14", .x = 97, .y = 32 }, // 57 St-7 Av
    { .id = "R15", .x = 93, .y = 32 }, // 49 St
    { .id = "R16", .x = 91, .y = 32 }, // Times Sq-42 St
    { .id = "R17", .x = 89, .y = 32 }, // 34 St-Herald Sq
    { .id = "R18", .x = 87, .y = 32 }, // 28 St
    { .id = "R19", .x = 85, .y = 32 }, // 23 St
    { .id = "R20", .x = 81, .y = 32 }, // 14 St-Union Sq
    { .id = "R21", .x = 79, .y = 32 }, // 8 St-NYU
    { .id = "R22", .x = 75, .y = 32 }, // Prince St
    { .id = "R23", .x = 73, .y = 32 }, // Canal St
    { .id = "R24", .x = 67, .y = 32 }, // City Hall
    { .id = "R25", .x = 65, .y = 32 }, // Cortlandt St
    { .id = "R26", .x = 63, .y = 32 }, // Rector St
    { .id = "R27", .x = 61, .y = 32 }, // Whitehall St-South Ferry
    { .id = "R28", .x = 55, .y = 32 }, // Court St
    { .id = "R29", .x = 53, .y = 32 }, // Jay St-MetroTech
    { .id = "R30", .x = 51, .y = 32 }, // DeKalb Av
    { .id = "R31", .x = 49, .y = 32 }, // Atlantic Av-Barclays Ctr
    { .x = 48, .y = 32, .is_corner = true },
    { .x = 48, .y = 12, .is_corner = true },
    { .id = "R32", .x = 45, .y = 12 }, // Union St
    { .id = "R33", .x = 43, .y = 12 }, // 4 Av-9 St
    { .id = "R34", .x = 41, .y = 12 }, // Prospect Av
    { .id = "R35", .x = 39, .y = 12 }, // 25 St
    { .id = "R36", .x = 37, .y = 12 }, // 36 St
    { .id = "R39", .x = 35, .y = 12 }, // 45 St
    { .id = "R40", .x = 33, .y = 12 }, // 53 St
    { .id = "R41", .x = 31, .y = 12 }, // 59 St
    { .id = "R42", .x = 29, .y = 12 }, // Bay Ridge Av
    { .id = "R43", .x = 27, .y = 12 }, // 77 St
    { .id = "R44", .x = 25, .y = 12 }, // 86 St
    { .id = "R45", .x = 23, .y = 12 }, // Bay Ridge-95 St
};

static const struct station stations_W[] = {
    { .id = "R01", .x = 121, .y = 50 }, // Astoria-Ditmars Blvd
    { .id = "R03", .x = 119, .y = 50 }, // Astoria Blvd
    { .id = "R04", .x = 117, .y = 50 }, // 30 Av
    { .id = "R05", .x = 115, .y = 50 }, // Broadway
    { .id = "R06", .x = 113, .y = 50 }, // 36 Av
    { .id = "R08", .x = 111, .y = 50 }, // 39 Av-Dutch Kills
    { .id = "R09", .x = 109, .y = 50 }, // Queensboro Plaza
    { .x = 98, .y = 50, .is_corner = true },
    { .id = "R11", .x = 98, .y = 43 }, // Lexington Av/59 St
    { .id = "R13", .x = 98, .y = 37 }, // 5 Av/59 St
    { .x = 98, .y = 34, .is_corner = true },
    { .id = "R14", .x = 97, .y = 34 }, // 57 St-7 Av
    { .id = "R15", .x = 93, .y = 34 }, // 49 St
    { .id = "R16", .x = 91, .y = 34 }, // Times Sq-42 St
    { .id = "R17", .x = 89, .y = 34 }, // 34 St-Herald Sq
    { .id = "R18", .x = 87, .y = 34 }, // 28 St
    { .id = "R19", .x = 85, .y = 34 }, // 23 St
    { .id = "R20", .x = 81, .y = 34 }, // 14 St-Union Sq
    { .id = "R21", .x = 79, .y = 34 }, // 8 St-NYU
    { .id = "R22", .x = 75, .y = 34 }, // Prince St
    { .id = "R23", .x = 73, .y = 34 }, // Canal St
    { .id = "R24", .x = 67, .y = 34 }, // City Hall
    { .id = "R25", .x = 65, .y = 34 }, // Cortlandt St
    { .id = "R26", .x = 63, .y = 34 }, // Rector St
    { .id = "R27", .x = 61, .y = 34 }, // Whitehall St-South Ferry
};

static const struct station stations_GS[] = {
    { .id = "902", .x = 90, .y = 9 }, // Times Sq-42 St
    { .id = "901", .x = 90, .y = 43 }, // Grand Central-42 St
};

static const struct station stations_FS[] = {
    { .id = "S01", .x = 57, .y = 58 }, // Franklin Av
    { .id = "S03", .x = 47, .y = 58 }, // Park Pl
    { .x = 34, .y = 58, .is_corner = true },
    { .id = "S04", .x = 34, .y = 45 }, // Botanic Garden
    { .id = "D26", .x = 34, .y = 31 }, // Prospect Park
};

static const struct station stations_H[] = {
    { .id = "H04", .x = 49, .y = 90 }, // Broad Channel
    { .x = 44, .y = 90, .is_corner = true },
    { .id = "H12", .x = 44, .y = 87 }, // Beach 90 St
    { .id = "H13", .x = 44, .y = 85 }, // Beach 98 St
    { .id = "H14", .x = 44, .y = 83 }, // Beach 105 St
    { .id = "H15", .x = 44, .y = 81 }, // Rockaway Park-Beach 116 St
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
 * The boroughs, with gaps between them for the rivers. Some areas reach past
 * the outer stations, so they can be cut off in a small terminal.
 */
static const struct area land[AREA_COUNT] = {
    // Manhattan, and Roosevelt Island last
    { .x = 59, .y = -1, .width = 89, .height = 9 },
    { .x = 63, .y = 8, .width = 83, .height = 6 },
    { .x = 63, .y = 14, .width = 69, .height = 17 },
    { .x = 59, .y = 31, .width = 72, .height = 6 },
    { .x = 59, .y = 37, .width = 66, .height = 6 },
    { .x = 64, .y = 43, .width = 61, .height = 2 },
    { .x = 64, .y = 45, .width = 21, .height = 5 },
    { .x = 105, .y = 45, .width = 13, .height = 2 },
    { .x = 105, .y = 48, .width = 3, .height = 3 },
    // Brooklyn
    { .x = 1, .y = 10, .width = 47, .height = 7 },
    { .x = 1, .y = 17, .width = 59, .height = 13 },
    { .x = 1, .y = 30, .width = 57, .height = 4 },
    { .x = 21, .y = 34, .width = 37, .height = 8 },
    { .x = 32, .y = 42, .width = 26, .height = 2 },
    { .x = 32, .y = 44, .width = 30, .height = 7 },
    { .x = 32, .y = 51, .width = 56, .height = 5 },
    { .x = 32, .y = 56, .width = 58, .height = 15 },
    { .x = 32, .y = 71, .width = 39, .height = 9 },
    { .x = 54, .y = 80, .width = 17, .height = 3 },
    // Queens
    { .x = 90, .y = 46, .width = 14, .height = 6 },
    { .x = 109, .y = 48, .width = 15, .height = 4 },
    { .x = 89, .y = 52, .width = 35, .height = 3 },
    { .x = 92, .y = 55, .width = 21, .height = 17 },
    { .x = 72, .y = 72, .width = 41, .height = 12 },
    { .x = 42, .y = 81, .width = 11, .height = 4 },
    { .x = 72, .y = 84, .width = 27, .height = 1 },
    { .x = 42, .y = 85, .width = 57, .height = 11 },
    { .x = 42, .y = 96, .width = 9, .height = 8 },
    // The Bronx
    { .x = 149, .y = -1, .width = 7, .height = 24 },
    { .x = 133, .y = 23, .width = 23, .height = 13 },
    { .x = 133, .y = 36, .width = 39, .height = 2 },
    { .x = 126, .y = 38, .width = 46, .height = 6 },
    { .x = 126, .y = 44, .width = 38, .height = 13 },
};

const struct area *get_land(void)
{
    return &land[0];
}

#define FEED_URL(suffix) \
    "https://api-endpoint.mta.info/Dataservice/mtagtfsfeeds/nyct%2Fgtfs" suffix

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
