#ifndef GAMEWARE_BAWORLD_H
#define GAMEWARE_BAWORLD_H

#include "gameware/version.h"
#include "gameware/p2core.h"

typedef struct RWbaworldUnk00 {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned char unk00[0x6C];
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    unsigned char unk00[0x78];
#endif
    RWp2coreUnk01 *renderPipe;
} RWbaworldUnk00;

#endif
