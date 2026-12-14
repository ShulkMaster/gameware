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

## GameCube 3.6.0.3 (`GQNE5D`)

The RenderWare units are built without optimization (`-opt off -opt space`)
and without automatic inlining: `_rwPluginRegistryWriteDataChunks` calls
`_rwPluginRegistryGetSize` from the same unit (`bl` at `0x8025230C`), a call
that automatic inlining would remove. mk-deception builds every unit with
`-opt off -opt space -inline noauto -fp_contract on`; seven units take
`-inline off` on top.

## GameCube 3.2.0.0 (`GMKE5D`)

The 3.2.0.0 units are optimized and inline automatically:
`_rwPluginRegistryWriteDataChunks` (`0x801B7858`) holds the body of
`_rwPluginRegistryGetSize` instead of a call.
