#ifndef GAMEWARE_SKINGCN_H
#define GAMEWARE_SKINGCN_H

#include "gameware/p2core.h"

typedef struct RWskingcnUnk00 {
    unsigned char unk00[0x24];
    RWp2coreUnk01 *unk24[2];
    unsigned char unk2C[0x10];
} RWskingcnUnk00;

extern RWskingcnUnk00 _rpSkinGlobals;

#endif
