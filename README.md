# NES Screen Arranger

The Windows prototype in `borland/cbuilder3/projects/nsa` uses the
project name `NSAwin.bpr`. It draws a 32×30 name table using 8×8 NES
tiles, a 64-byte attribute table and a 16-entry palette.

The renderer is in `nesimage.h`. A left click places the current tile.
The prototype starts with blank tiles. Tile selection and the file
menu are unfinished. There are no game graphics in this repository.

The [original import](https://github.com/khansen/nes-screen-arranger/tree/aef91fcec3e19bb6186b7ec3664a62b0e1208937)
keeps the project, sources, binary forms and resource file byte for byte.
The Windows project uses Borland C++Builder 3 and the VCL. Adjust the
local toolchain paths in the project file before building. Compiled
programs, routine IDE backups and external libraries are omitted.

## Portable tests

Use Make, Python 3 and a C++17 compiler on macOS or Linux.

```sh
make test
make sanitize
```

The tests check the project dependencies, binary form headers and event
handlers. They compile selected methods from the project sources with
test substitutes for platform APIs. The sanitizer build runs the same
tests with AddressSanitizer and UndefinedBehaviorSanitizer.

The tests compile the image class and click handler with an in-memory
bitmap. They exercise bitplane order, palette selection, attribute
quadrants, clicks at the last tile and clicks outside the bitmap.
A real Windows display and message loop are outside the suite.
