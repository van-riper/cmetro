# cmetro

<p align="center">
  <img width="1630" height="1080" alt="cmetro screenshot"
    src="https://github.com/user-attachments/assets/60e8d0b5-0a4b-4876-a1a8-4bdedc614450">
</p>

A real-time New York City subway map for your terminal, made to be left running
like [cmatrix](https://github.com/abishekvashok/cmatrix). A station lights up
when a train is currently stopped there.

## What it does

- Draws each service as its own strand on a stylized map with right angles.
- Lays the map out in landscape, with south on the left.
- Shows the boroughs as blocks of land, with water between them.
- Stays centered when you resize the terminal, and warns you if it gets too
  small.
- Keeps running if a download fails later on, and tells you why. If one fails
  at launch, it exits with the error.

The Staten Island Railway is left out for now. Other cities may come later.

## Install

To compile and copy the binary to `~/.local/bin`, run the install script:

```sh
./install.sh
```

Note: You need Clang, Make, and the libcurl system libraries. Make sure
`~/.local/bin` is listed in your `PATH`.

## Usage

After installing, run the program in your terminal:

```sh
cmetro
```

Press Ctrl+C to quit.

The colors follow your terminal's background. To choose them yourself, pass
`--theme light` or `--theme dark`. `cmetro --version` prints the version.

## Development

These builds also need Clang's sanitizer libraries.

```sh
make            # debug build with memory checks in build/debug/cmetro
make test       # run the tests
make release    # optimized build in build/release/cmetro
```

## Data

Transit feed data comes from the public feeds of the Metropolitan Transportation
Authority (MTA). This project is not affiliated with the MTA.

## License

[MIT](LICENSE)
