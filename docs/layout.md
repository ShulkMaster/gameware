# Source layout

```
gameware/
  src/                units, named like the host game's RenderWare units
  include/gameware/   headers, included as "gameware/<name>.h"
  tools/              host build check, retail compare
  docs/               facts about the reconstruction
```

## Versions and platforms in one tree

One tree serves every RenderWare version and platform. Code that differs
between them sits in version or platform blocks, selected by the host's
compile flags:

| Define | Values |
| --- | --- |
| `GW_RW_VERSION` | the retail `RwEngineGetVersion` value: `0x32000` (3.2.0.0) or `0x36003` (3.6.0.3) |
| `GW_PLATFORM_GCN`, `GW_PLATFORM_PS2` | exactly one is defined |

`include/gameware/version.h` names the versions (`GW_RW_VERSION_3_2_0_0`,
`GW_RW_VERSION_3_6_0_3`). No `#else` arm. A host builds a unit that exists on
one platform only for that platform.
