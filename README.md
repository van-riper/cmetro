# cmetro

A live New York City subway map for your terminal, made to be left running
like [cmatrix](https://github.com/abishekvashok/cmatrix). A station lights up
when a train is there.

**Status:** early work. The map shows live trains and keeps running when a
download fails. It doesn't follow changes to the terminal's size yet.

## What the first version will do

- Draw each service as its own strand on a stylized map with right angles.
- Light a station when a train on that service is stopped there.
- Draw the map in landscape, with south on the left.
- Show a warning when the terminal is too small.

The Staten Island Railway is left out for now. Other cities may come later.

## Build

You need Clang with its sanitizer libraries, Make, and libcurl.

```sh
make            # debug build with memory checks
make test       # run the tests
make release    # optimized build in build/release/cmetro
```

## Data

Train data comes from the public feeds of the Metropolitan Transportation
Authority (MTA). This project is not affiliated with the MTA.

## License

[MIT](LICENSE)
