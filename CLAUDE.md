# cmetro

An ambient NYC subway map for the terminal, written in C17. It is a
screensaver first: minimal, calm, and not interactive beyond quitting.

## Commands

```sh
make            # debug build with ASan and UBSan: build/debug/cmetro
make test       # build and run every tests/test_*.c
make release    # optimized build: build/release/cmetro
make clean
```

CI adds `CFLAGS=-Werror`. Run `make clean` after changing `CFLAGS`, since Make
does not track it.

## Files

| File | Job |
|---|---|
| `src/main.c` | Main loop and quitting |
| `src/map.c` | Station and service types, and the map's size |
| `src/lights.c` | Which stations are lit, and each feed's error |
| `src/draw.c` | Pixel grid and station lights |
| `src/theme.c` | Light and dark colors |
| `src/buffer.c` | Growable byte buffer |
| `src/feed.c` | GTFS-realtime decoder |
| `src/terminal.c` | Terminal setup, size, and cleanup |
| `src/fetch.c` | Feed downloads with libcurl |
| `src/nyc.c` | NYC layout tables, borough shapes, and feed URLs |

Keep code for one city out of the drawing code. Do not build a plugin system.

## Display rules

- The map is a stylized diagram with right angles, not true geography.
- Each service has its own strand. Services that share a main line in
  Manhattan share its color, so A, C, and E are the same blue.
- Services on the same route run side by side. A strand that skips a station
  stays in place and has no dot there.
- Express variants such as the 6X share a strand with their service. Each
  shuttle gets its own.
- A station lights up only while a train is stopped there. There are no fades
  and no lights between stations.
- Trains in both directions at one station share that service's light.
- Tracks and empty stations are dim shades of the service's color. Strands stay
  visible when the service is not running.
- Each borough is a plain block of land, with water between and around them.
- There are two themes, light and dark.
- A train lights stations only on its own service. A rerouted train lights
  nothing while it is at a stop its service doesn't have.
- The Staten Island Railway is left out.
- The only text is each borough's name on an empty patch of its land, the
  "too small" warning, and a small notice when a feed fails.
- Do not use MTA logos or route bullets.

### Orientation

The map is landscape only. South is left, north is right, and Queens and
Brooklyn sit below Manhattan. The tables store positions as they appear on
screen. Half-block characters give two square pixels per cell.

The minimum terminal size comes from the lowest and highest station positions.
It is 164 columns by 50 rows for now. In a larger terminal, the map is centered.

## Technical decisions

- Draw with ANSI escape codes. Do not add ncurses.
- Decode the feed by hand. Do not add a protobuf library.
- Use libcurl for downloads. It is the only planned dependency.
- Fetch one feed every second, in turn, so the map changes in small steps. A
  full round of seven takes about 8 seconds, and most feeds change every 10 to
  15 seconds. At launch, fetch all seven before drawing.
- Run one loop with no threads.
- Quit with Ctrl+C only. Other keys do nothing.
- Pick the theme once, at startup. `--theme light` or `--theme dark` decides.
  Without it, ask the terminal for its background color, and use dark if it
  doesn't say.
- Compile map data into the program as C tables.
- Exit with a clear error if a feed fails at launch. If one fails later, only
  its trains go dark, and the notice gives the reason. Try that
  feed again on its next turn.

## Feed facts

The feeds need no API key. The base URL is
`https://api-endpoint.mta.info/Dataservice/mtagtfsfeeds/nyct%2Fgtfs`. The bare
URL covers 1 to 7 and S. The other suffixes are `-ace`, `-bdfm`, `-g`, `-jz`,
`-nqrw`, and `-l`.

A sample from 2026-12-26 showed:

- Every vehicle had a `stop_id`. None had coordinates.
- About half were marked `STOPPED_AT`.
- Many had no `current_status`. The
  [GTFS-realtime reference](https://gtfs.org/documentation/realtime/reference/)
  gives the default, `IN_TRANSIT_TO`.
- The 1 to 7 and S feed changed every 3 to 6 seconds.

Treat feed bytes as untrusted. Check every length before reading, and test the
decoder with feeds cut short.

## Conventions

- Keep lines to 80 characters.
- Return errors to the caller. Do not hide them.
- Say in the header who frees any memory a function returns, unless a
  `_create` and `_destroy` pair makes it clear.
- Code must pass `make test` with no warnings and no sanitizer reports.

## Still open

- Exact shade for each color
- The MTA's [terms](https://www.mta.info/developers/terms-and-conditions) want an
  app's users to get the data from the app's own server. `cmetro` downloads
  straight from the MTA, as other open source projects do. Only the MTA can say
  whether that is fine.

## Far future

Do not build these until Finn asks.

- Show rerouted trains: light the station on a strand that stops there, in the
  train's own color. Each light would have to hold a color instead of a `bool`.
  Only 1 of 347 stopped trains was rerouted on a Tuesday afternoon, 2026-12-29.
  Count them again on a weekend, when there is more track work.
- Slow down when the MTA blocks us: after a 403 or 429, try that feed once a
  minute. Other errors keep the normal speed, so the map recovers quickly.
  `fetch` would have to report the status code, and each feed would need a wait
  counter. We found no reports of a rate limit on these feeds on 2026-12-30.
