#ifndef GAMEWARE_BASECTOR_H
#define GAMEWARE_BASECTOR_H

#include "gameware/version.h"
#include "gameware/bamesh.h"
#include "gameware/baresour.h"
#include "gameware/batkreg.h"
#include "gameware/p2core.h"
#include "gameware/baframe.h"
#include "gameware/baimage.h"
#include "gameware/geominst.h"
#include "gameware/bageomet.h"

typedef struct RWbasectorUnk00 {
    int unk00;
    int unk04;
} RWbasectorUnk00;

typedef struct RWbasectorUnk02 {
    signed char unk00[3];
    signed char unk03;
} RWbasectorUnk02;

typedef struct RWbasectorUnk01 {
    int unk00;
    RWbageometUnk03 *unk04;
    RWgeominstUnk00 *unk08;
    RWbasectorUnk02 *unk0C;
    RWgeominstUnk01 *unk10[8];
    RWbaimageUnk01 *unk30;
    RWbaresourUnk03 *unk34;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbaframeUnk01 unk38;
    RWbaframeUnk01 unk40;
    RWgeominstUnk00 unk48;
    RWgeominstUnk00 unk54;
    RWgeominstUnk00 unk60;
    RWgeominstUnk00 unk6C;
    RWbameshUnk01 *unk78;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    unsigned char unk38[0x4C];
    RWbameshUnk01 *unk84;
#endif
    RWp2coreUnk01 *renderPipe;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned short unk80;
    unsigned short unk82;
    unsigned short unk84;
    unsigned char unk86[2];
#endif
} RWbasectorUnk01;

extern RWbatkregUnk00 sectorTKList;

void *_rpSectorOpen(void *arg0, int arg1, int arg2);
void *_rpSectorClose(void *arg0, int arg1, int arg2);
int RpWorldSectorRegisterPlugin(int arg0, int arg1, RWCBPluginDefaultConstructor arg2, RWCBPluginDefaultDestructor arg3,
                                RWCBPluginDefaultCopy arg4);
int RpWorldSectorRegisterPluginStream(int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
unsigned short RpWorldSectorGetNumVertices(RWbasectorUnk01 *arg0);
#endif

#endif
