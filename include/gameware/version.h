#ifndef GAMEWARE_VERSION_H
#define GAMEWARE_VERSION_H

#define GW_RW_VERSION_3_2_0_0 0x32000
#define GW_RW_VERSION_3_6_0_3 0x36003

#define GW_OFFSETOF(type, member) ((char *)&((type *)0)->member - (char *)0)

#ifndef GW_RW_VERSION
#error "GW_RW_VERSION is not defined: the host defines it to one of the GW_RW_VERSION_* values"
#endif

#if defined(GW_PLATFORM_GCN) + defined(GW_PLATFORM_PS2) != 1
#error "the host defines exactly one of GW_PLATFORM_GCN and GW_PLATFORM_PS2"
#endif

#endif
