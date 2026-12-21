# Tile Layer for Windows

Open `Tlayer1.bpr` to inspect this early multi-window graphics editor
from `borland/cbuilder3/projects/tlayer`. It stores each document in
an `Item` and provides separate tile, clipboard and palette forms.
The earlier single-window project comes from `old/TLAYER.ZIP` and
is in `variants/single-window/`.

Related projects include [Tile Layer for DOS](https://github.com/khansen/tile-layer)
and [Tile Layer Pro](https://github.com/khansen/tile-layer-pro). The Pro
project uses `tilepro.bpr` and a different image class in `tlclass.h`.
None of the 18 source, project and form files checked here matched Pro.

The [original import](https://github.com/khansen/tlayer/tree/41c0df0e0e610fc47e650fdc1ee22b345d66a564)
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

Tests exercise horizontal and vertical flips, rotation, bitplane encoding,
copy dimensions and drawing at the tile boundaries. The clipboard test
checks allocation size only. The original copy command is incomplete.
These tests do not open actual Windows documents.
