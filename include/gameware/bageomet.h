#ifndef GAMEWARE_BAGEOMET_H
#define GAMEWARE_BAGEOMET_H

#include "gameware/baimage.h"
#include "gameware/bamateri.h"
#include "gameware/bamatlst.h"
#include "gameware/bamesh.h"
#include "gameware/baresour.h"
#include "gameware/batkreg.h"
#include "gameware/version.h"

typedef struct RWbageometUnk02 {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
} RWbageometUnk02;

typedef struct RWbageometUnk01 {
    struct RWbageometUnk00 *unk00;
    RWbageometUnk02 unk04;
    float *unk14;
    float *unk18;
} RWbageometUnk01;

typedef struct RWbageometUnk03 {
    unsigned short unk00;
    unsigned short unk02;
    unsigned short unk04;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned short unk06;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    short unk06;
#endif
} RWbageometUnk03;

typedef struct RWbageometUnk00 {
    unsigned char unk00[4];
    int unk04;
    unsigned int unk08;
    unsigned short unk0C;
    short unk0E;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    RWbamatlstUnk00 unk20;
    RWbageometUnk03 *unk2C;
    RWbaimageUnk01 *unk30;
    float *unk34[8];
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbameshUnk01 *unk54;
    RWbaresourUnk03 *unk58;
    RWbageometUnk01 *unk5C;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbamateriUnk01 unk54;
    RWbameshUnk01 *unk60;
    RWbaresourUnk03 *unk64;
    RWbageometUnk01 *unk68;
#endif
} RWbageometUnk00;

typedef struct RWbageometUnk04 {
    int unk00;
    int unk04;
} RWbageometUnk04;

typedef struct RWbageometUnk05 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
} RWbageometUnk05;

typedef struct RWbageometUnk06 {
    RWbageometUnk02 unk00;
    int unk10;
    int unk14;
} RWbageometUnk06;

typedef RWbamateriUnk00 *(*RWCBMaterialVisitor)(RWbamateriUnk00 *, void *);

extern RWbatkregUnk00 geometryTKList;

void *_rpGeometryOpen(void *arg0, int arg1, int arg2);
void *_rpGeometryClose(void *arg0, int arg1, int arg2);
int RpGeometryAddMorphTargets(RWbageometUnk00 *arg0, int arg1);
int RpGeometryAddMorphTarget(RWbageometUnk00 *arg0);
RWbageometUnk00 *RpGeometryForAllMaterials(RWbageometUnk00 *arg0, RWCBMaterialVisitor arg1, void *arg2);
RWbageometUnk00 *RpGeometryLock(RWbageometUnk00 *arg0, int arg1);
RWbageometUnk00 *RpGeometryUnlock(RWbageometUnk00 *arg0);
RWbageometUnk00 *RpGeometryCreate(int arg0, int arg1, unsigned int arg2);
RWbageometUnk00 *_rpGeometryAddRef(RWbageometUnk00 *arg0);
int RpGeometryDestroy(RWbageometUnk00 *arg0);
int RpGeometryRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                             RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RpGeometryRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2,
                                   RWCBStreamSize arg3);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
RWbageometUnk00 *RpGeometryStreamRead(void *arg0);
#endif

#endif
