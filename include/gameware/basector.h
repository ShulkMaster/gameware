#ifndef GAMEWARE_BASECTOR_H
#define GAMEWARE_BASECTOR_H

#include "gameware/version.h"
#include "gameware/bamesh.h"
#include "gameware/baresour.h"
#include "gameware/batkreg.h"
#include "gameware/p2core.h"
#include "gameware/geominst.h"

typedef struct RWbasectorUnk00 {
    int unk00;
    int unk04;
} RWbasectorUnk00;

typedef struct RWbasectorUnk02 {
    signed char unk00[3];
    signed char unk03;
} RWbasectorUnk02;

typedef struct RWbasectorUnk01 {
    unsigned char unk00[8];
    RWgeominstUnk00 *unk08;
    RWbasectorUnk02 *unk0C;
    RWgeominstUnk01 *unk10[8];
    RWgeominstUnk02 *unk30;
    RWbaresourUnk03 *unk34;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned char unk38[0x34];
    RWgeominstUnk00 unk6C;
    RWbameshUnk01 *unk78;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    unsigned char unk38[0x4C];
    RWbameshUnk01 *unk84;
#endif
    RWp2coreUnk01 *renderPipe;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned char unk80[2];
    unsigned short unk82;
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
