#ifndef GAMEWARE_BAWORLD_H
#define GAMEWARE_BAWORLD_H

#include "gameware/version.h"
#include "gameware/p2core.h"
#include "gameware/batkreg.h"
#include "gameware/baframe.h"
#include "gameware/basector.h"

typedef struct RWbaworldUnk00 {
    unsigned char unk00[8];
    unsigned int unk08;
    unsigned char unk0C[0x14];
    int unk20;
    unsigned char unk24[0x18];
    RWbaframeUnk01 unk3C;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned char unk44[0x28];
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    unsigned char unk44[0x34];
#endif
    RWp2coreUnk01 *renderPipe;
} RWbaworldUnk00;

RWbaworldUnk00 *RpWorldSectorGetWorld(RWbasectorUnk01 *arg0);
int RpWorldRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                          RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);

#endif
