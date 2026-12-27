# cmetro

A live New York City subway map for your terminal, made to be left running
like [cmatrix](https://github.com/abishekvashok/cmatrix). A station lights up
when a train is there.

**Status:** early work. The program builds, but it doesn't draw a map yet.

## What the first version will do

- Draw each service as its own strand on a stylized map with right angles.
- Light a station when a train on that service is stopped there.
- Turn the map sideways in wide terminals, with south on the left.
- Show a warning when the terminal is too small.

The Staten Island Railway is left out for now. Other cities may come later.

## Build

You need Clang with its sanitizer libraries, and Make.

```sh
make            # debug build with memory checks
make test       # run the tests
make release    # optimized build in build/release/cmetro
```

## Data

Train data will come from the public feeds of the Metropolitan Transportation
Authority (MTA). This project is not affiliated with the MTA.

## License

[MIT](LICENSE)
