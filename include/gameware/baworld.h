#ifndef GAMEWARE_BAWORLD_H
#define GAMEWARE_BAWORLD_H

#include "gameware/version.h"
#include "gameware/p2core.h"
#include "gameware/batkreg.h"
#include "gameware/baframe.h"
#include "gameware/basector.h"
#include "gameware/bamatlst.h"
#include "gameware/balight.h"

typedef RWbasectorUnk01 *(*RWCBRpSectorDefaultRenderCallBack)(RWbasectorUnk01 *arg0);
typedef RWbasectorUnk01 *(*RWCBWorldFindSector)(RWbasectorUnk01 *arg0, void *arg1);
typedef RWbalightUnk03 *(*RWCBWorldLight)(RWbalightUnk03 *arg0, void *arg1);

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

typedef struct RWbaworldUnk03 {
    RWbaworldUnk00 *unk00;
    unsigned int unk04;
    RWbaframeUnk01 unk08;
} RWbaworldUnk03;

typedef struct RWbaworldUnk04 {
    RWbamemoryUnk00 *unk00;
    RWbaframeUnk01 unk04;
} RWbaworldUnk04;

typedef struct RWbaworldUnk05 {
    RWbasectorUnk01 *unk00;
    int unk04;
} RWbaworldUnk05;

typedef struct RWbaworldUnk06 {
    int unk00;
    int unk04;
} RWbaworldUnk06;

extern RWbatkregUnk00 worldTKList;

RWbasectorUnk01 *_rpSectorDefaultRenderCallBack(RWbasectorUnk01 *arg0);
void _rpWorldSectorDeinstanceAll(RWbaworldUnk02 *arg0);
void _rpWorldSectorDestroyRecurse(RWbaworldUnk02 *arg0);
void _rpWorldRegisterWorld(RWbaworldUnk00 *arg0, int arg1);
void _rpWorldUnregisterWorld(RWbaworldUnk00 *arg0);
RWbaworldUnk00 *RpWorldLock(RWbaworldUnk00 *arg0);
RWbaworldUnk00 *RpWorldUnlock(RWbaworldUnk00 *arg0);
RWbaworldUnk00 *RpWorldSectorGetWorld(RWbasectorUnk01 *arg0);
int RpWorldDestroy(RWbaworldUnk00 *arg0);
void RpWorldSetSectorRenderCallBack(RWbaworldUnk00 *arg0, RWCBRpSectorDefaultRenderCallBack arg1);
RWbaworldUnk00 *RpWorldCreate(RWbaworldUnk01 *arg0);
RWbaworldUnk00 *RpWorldForAllLights(RWbaworldUnk00 *arg0, RWCBWorldLight arg1, void *arg2);
RWbaworldUnk00 *RpWorldForAllWorldSectors(RWbaworldUnk00 *arg0, RWCBWorldFindSector arg1, void *arg2);
int RpWorldRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                          RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RpWorldRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3);
int RpWorldPluginAttach(void);

#endif
