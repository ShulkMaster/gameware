# Compilers

## PS2 (`SLUS_208.81`)

The PS2 RenderWare code was built with an older compiler than the game code
(`mwcps2` 3.0.1 build 87):

- From the same source, `mwcps2` 3.0 build 52 compiles every unit placed in
  the PS2 executable to the retail bytes.
- Build 87 matches 13 of those 24 functions.
- Build 38 gives the same output as build 52.

The PS2 RenderWare libraries are optimized (`-O4,p`), unlike the GameCube
3.6.0.3 ones.
