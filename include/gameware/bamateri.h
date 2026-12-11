#ifndef GAMEWARE_BAMATERI_H
#define GAMEWARE_BAMATERI_H

#include "gameware/version.h"
#include "gameware/bamemory.h"
#include "gameware/batextur.h"
#include "gameware/batkreg.h"
#include "gameware/p2core.h"

typedef struct RWbamateriUnk01 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
} RWbamateriUnk01;

typedef struct RWbamateriUnk02 {
    float unk00;
    float unk04;
    float unk08;
} RWbamateriUnk02;

typedef struct RWbamateriUnk00 {
    RWbatexturUnk00 *unk00;
    RWbamateriUnk01 unk04;
    RWp2coreUnk01 *unk08;
    RWbamateriUnk02 unk0C;
    short unk18;
} RWbamateriUnk00;

typedef struct RWbamateriUnk03 {
    int unk00;
    int unk04;
} RWbamateriUnk03;

typedef struct RWbamateriUnk04 {
    RWbamemoryUnk00 *unk00;
} RWbamateriUnk04;

typedef struct RWbamateriUnk05 {
    unsigned char unk00[4];
    RWbamateriUnk01 unk04;
    unsigned char unk08[4];
    int unk0C;
    RWbamateriUnk02 unk10;
} RWbamateriUnk05;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void *_rpReadMaterialRights(void *arg0, int arg1, void *arg2, int arg3, int arg4);
void *_rpWriteMaterialRights(void *arg0, int arg1, void *arg2, int arg3, int arg4);
int _rpSizeMaterialRights(void *arg0, int arg1, int arg2);
void _rpMaterialSetDefaultSurfaceProperties(RWbamateriUnk02 *arg0);
#endif
void *_rpMaterialOpen(void *arg0, int arg1, int arg2);
void *_rpMaterialClose(void *arg0, int arg1, int arg2);
RWbamateriUnk00 *RpMaterialCreate(void);
int RpMaterialDestroy(RWbamateriUnk00 *arg0);
RWbamateriUnk00 *RpMaterialSetTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1);
int RpMaterialRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                             RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RpMaterialRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2,
                                   RWCBStreamSize arg3);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
int RpMaterialGetPluginOffset(unsigned int arg0);
#endif
RWbamateriUnk00 *RpMaterialStreamRead(void *arg0);

#endif
