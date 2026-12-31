# cmetro

A live New York City subway map for your terminal, made to be left running
like [cmatrix](https://github.com/abishekvashok/cmatrix). A station lights up
when a train is there.

**Status:** it works. The map shows live trains, follows the size of the
terminal, and keeps running when a download fails.

## What it does

- Draw each service as its own strand on a stylized map with right angles.
- Light a station when a train on that service is stopped there.
- Draw the map in landscape, with south on the left.
- Show the boroughs as blocks of land, with water between them.
- Show a warning when the terminal is too small.

The Staten Island Railway is left out for now. Other cities may come later.

## Build

You need Clang with its sanitizer libraries, Make, and libcurl.

```sh
make            # debug build with memory checks
make test       # run the tests
make release    # optimized build in build/release/cmetro
```

## Run

The terminal needs at least 167 columns and 51 rows, and 24-bit color.

```sh
build/release/cmetro
```

Press Ctrl+C to quit.

The colors follow your terminal's background. To choose them yourself, pass
`--theme light` or `--theme dark`.

`cmetro --version` prints the version.

To run it from anywhere, install it to `~/.local/bin`:

```sh
./install.sh
```

## Data

Train data comes from the public feeds of the Metropolitan Transportation
Authority (MTA). This project is not affiliated with the MTA.

## License

[MIT](LICENSE)
