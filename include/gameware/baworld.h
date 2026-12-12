#ifndef GAMEWARE_BAWORLD_H
#define GAMEWARE_BAWORLD_H

#include "gameware/version.h"
#include "gameware/p2core.h"
#include "gameware/batkreg.h"
#include "gameware/baframe.h"
#include "gameware/basector.h"

typedef RWbasectorUnk01 *(*RWCBRpSectorDefaultRenderCallBack)(RWbasectorUnk01 *arg0);

typedef struct RWbaworldUnk01 {
    RWgeominstUnk00 unk00;
    RWgeominstUnk00 unk0C;
} RWbaworldUnk01;

typedef struct RWbaworldUnk02 {
    int unk00;
    float unk04;
    struct RWbaworldUnk02 *unk08;
    struct RWbaworldUnk02 *unk0C;
    float unk10;
    float unk14;
} RWbaworldUnk02;

typedef struct RWbaworldUnk00 {
    unsigned char unk00[4];
    void *unk04;
    unsigned int unk08;
    int unk0C;
    RWbamatlstUnk00 unk10;
    RWbaworldUnk02 *unk1C;
    int unk20;
    int unk24;
    RWbaframeUnk01 *unk28;
    RWbaframeUnk01 unk2C;
    RWbaframeUnk01 unk34;
    RWbaframeUnk01 unk3C;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWgeominstUnk00 unk44;
    RWbaworldUnk01 unk50;
    RWCBRpSectorDefaultRenderCallBack unk68;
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
