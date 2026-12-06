# gameware

Reconstruction of the RenderWare Graphics libraries that the Midway GameCube
*Mortal Kombat* titles link statically. Every source line is derived from
retail evidence: shipped binaries, their symbol tables, and cross-platform
builds of the same game. Leaked RenderWare source and SDK headers are not
sources. This repository does not contain any game assets.

## Setup

Clone the repository on its own:

```sh
git clone https://github.com/ShulkMaster/gameware.git
```

or as the `extern/gameware` submodule of a host decomp that links it:

```sh
git submodule update --init extern/gameware
```

## Build

gameware has no build of its own. A host decomp compiles the units it links
from its `extern/gameware` submodule with its own compiler and flags, and
checks its retail SHA-1. `tools/check_rw.py` builds a host with a given
gameware checkout and reports per-unit matches:

```sh
python3 tools/check_rw.py path/to/gameware path/to/mk-deception GQNE5D
python3 tools/check_rw.py path/to/gameware path/to/mk-deception GQNE5D --baseline path/to/other-gameware
```

## Compare

`tools/compare_rw.py` compiles gameware units with a host's compiler and flags
and diffs them against that host's split retail objects, without building or
changing the host:

```sh
python3 tools/compare_rw.py diff GQNE5D path/to/mk-deception
python3 tools/compare_rw.py diff GMKE5D path/to/mk-da
python3 tools/compare_rw.py diff GQNE5D path/to/mk-deception --platform ps2
python3 tools/compare_rw.py m2c GQNE5D path/to/mk-deception baerr -f RwErrorSet --m2c path/to/m2c.py
```

## Documentation

- [RenderWare versions](docs/versions.md)
- [Compilers](docs/compilers.md)
- [Evidence sources](docs/evidence.md)
- [Libraries in scope](docs/libraries.md)
- [Source layout](docs/layout.md)
- [Tools](docs/tools.md)
- [Continuous integration](docs/ci.md)
