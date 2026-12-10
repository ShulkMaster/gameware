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

## Documentation

- [RenderWare versions](docs/versions.md)
- [Compilers](docs/compilers.md)
- [Evidence sources](docs/evidence.md)
- [Source layout](docs/layout.md)
- [DeDuck library site](https://shulkmaster.github.io/gameware/)
