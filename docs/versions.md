# RenderWare versions

Each retail build links one RenderWare version.

| Build | Game | Retail code | Version | Evidence |
| --- | --- | --- | --- | --- |
| `GMKE5D` | MK: Deadly Alliance (GC) | `lis r3,3; addi r3,r3,0x2000` → `0x32000` | 3.2.0.0 | `mk5gc_release.elf` @ `0x801BBABC` |
| `GQNE5D` | MK: Deception (GC) | `lis r3,3; addi r3,r3,0x6003` → `0x36003` | 3.6.0.3 | `mk6gc_release.elf` @ `0x80256ADC` |
| `SLUS_208.81` | MK: Deception (PS2) | `lui at,3; ori at,at,0x6004; sltu at,v0,at` → `v < 0x36004` | 3.6.0.3 | `SLUS_208.81` @ `0x001A7BA0` |

The GC versions come from the retail `RwEngineGetVersion`, which returns a
constant. The PS2 build inlines the getter, so its version comes from the
stream-version range checks, which accept `0x34000 <= v < 0x36004`.
