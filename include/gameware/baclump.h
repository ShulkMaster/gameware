#ifndef GAMEWARE_BACLUMP_H
#define GAMEWARE_BACLUMP_H

#include "gameware/baframe.h"
#include "gameware/batypehf.h"
#include "gameware/balight.h"
#include "gameware/bacamera.h"
#include "gameware/bageomet.h"
#include "gameware/baresour.h"
#include "gameware/bamemory.h"
#include "gameware/batkreg.h"
#include "gameware/p2core.h"

typedef struct RWbaclumpUnk00 RWbaclumpUnk00;
typedef struct RWbaclumpUnk01 RWbaclumpUnk01;

typedef RWbaclumpUnk00 *(*RWCBAtomicDefaultRenderCallBack)(RWbaclumpUnk00 *);
typedef RWbaclumpUnk01 *(*RWCBClumpCallBack)(RWbaclumpUnk01 *, void *);
typedef RWbaclumpUnk00 *(*RWCBDestroyClumpAtomic)(RWbaclumpUnk00 *, void *);
typedef RWbalightUnk03 *(*RWCBDestroyClumpLight)(RWbalightUnk03 *, void *);
typedef RWbacameraUnk04 *(*RWCBDestroyClumpCamera)(RWbacameraUnk04 *, void *);

struct RWbaclumpUnk00 {
    unsigned char unk00[3];
    unsigned char unk03;
    RWbaframeUnk00 *unk04;
    RWbaframeUnk01 unk08;
    RWCBSync unk10;
    RWbaresourUnk03 *unk14;
    RWbageometUnk00 *unk18;
    RWbageometUnk02 unk1C;
    RWbacameraUnk05 unk2C;
    RWbaclumpUnk01 *unk3C;
    RWbaframeUnk01 unk40;
    RWCBAtomicDefaultRenderCallBack unk48;
    int unk4C;
    short unk50;
    short unk52;
    float unk54;
    float unk58;
    float unk5C;
    unsigned short unk60;
    unsigned char unk62[2];
    RWbaframeUnk01 unk64;
    RWp2coreUnk01 *unk6C;
};

struct RWbaclumpUnk01 {
    unsigned char unk00[4];
    RWbaframeUnk00 *unk04;
    RWbaframeUnk01 unk08;
    RWbaframeUnk01 unk10;
    RWbaframeUnk01 unk18;
    union {
        struct {
            int unk20;
            int unk24;
        };
        RWbaframeUnk01 unk20Link;
    };
    RWCBClumpCallBack unk28;
};

typedef struct RWbaclumpUnk02 {
    RWbageometUnk00 **unk00;
    int unk04;
} RWbaclumpUnk02;

typedef struct RWbaclumpUnk03 {
    RWbaclumpUnk01 *unk00;
    RWbaframeUnk01 unk04;
} RWbaclumpUnk03;

typedef struct RWbaclumpUnk04 {
    int unk00;
    int unk04;
} RWbaclumpUnk04;

typedef struct RWbaclumpUnk05 {
    RWbamemoryUnk00 *unk00;
    RWbamemoryUnk00 *unk04;
} RWbaclumpUnk05;

typedef struct RWbaclumpUnk06 {
    int unk00;
    short unk04;
    short unk06;
    unsigned char unk08[4];
    float unk0C;
    float unk10;
} RWbaclumpUnk06;

extern RWbatkregUnk00 atomicTKList;
extern RWbatkregUnk00 clumpTKList;
extern int lastSeenExtraData;
extern int lastSeenRightsPluginId;

void *_rpReadAtomicRights(void *arg0, int arg1);
void *_rpWriteAtomicRights(void *arg0, int arg1, void *arg2, int arg3, int arg4);
int _rpSizeAtomicRights(void *arg0, int arg1, int arg2);
RWbaclumpUnk00 *AtomicDefaultRenderCallBack(RWbaclumpUnk00 *arg0);
RWbaclumpUnk02 *GeometryListDeinitialize(RWbaclumpUnk02 *arg0);
void _rpAtomicResyncInterpolatedSphere(RWbaclumpUnk00 *arg0);
void *_rpClumpClose(void *arg0, int arg1, int arg2);
void *_rpClumpOpen(void *arg0, int arg1, int arg2);
int _rpClumpRegisterExtensions(void);
RWbaclumpUnk01 *RpClumpRender(RWbaclumpUnk01 *arg0);
RWbaclumpUnk01 *RpClumpForAllAtomics(RWbaclumpUnk01 *arg0, RWCBDestroyClumpAtomic arg1, void *arg2);
RWbaclumpUnk01 *RpClumpForAllCameras(RWbaclumpUnk01 *arg0, RWCBDestroyClumpCamera arg1, void *arg2);
RWbaclumpUnk01 *RpClumpForAllLights(RWbaclumpUnk01 *arg0, RWCBDestroyClumpLight arg1, void *arg2);
RWbaclumpUnk00 *RpAtomicCreate(void);
RWbaclumpUnk00 *RpAtomicSetGeometry(RWbaclumpUnk00 *arg0, RWbageometUnk00 *arg1, unsigned int arg2);
int RpAtomicDestroy(RWbaclumpUnk00 *arg0);
void RpClumpSetCallBack(RWbaclumpUnk01 *arg0, RWCBClumpCallBack arg1);
RWbaclumpUnk01 *RpClumpCreate(void);
int RpClumpDestroy(RWbaclumpUnk01 *arg0);
RWbaclumpUnk01 *RpClumpAddAtomic(RWbaclumpUnk01 *arg0, RWbaclumpUnk00 *arg1);
RWbaclumpUnk01 *RpClumpRemoveLight(RWbaclumpUnk01 *arg0, RWbalightUnk03 *arg1);
RWbaclumpUnk01 *RpClumpRemoveCamera(RWbaclumpUnk01 *arg0, RWbacameraUnk04 *arg1);
int RpClumpRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                          RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RpClumpRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3);
RWbaclumpUnk00 *RpAtomicSetFrame(RWbaclumpUnk00 *arg0, RWbaframeUnk00 *arg1);
int RpAtomicRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RpAtomicRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3);
int RpAtomicSetStreamAlwaysCallBack(unsigned int arg0, RWCBSkinAtomicAlways arg1);
int RpAtomicSetStreamRightsCallBack(unsigned int arg0, RWCBSkinAtomicRights arg1);
int RpAtomicGetPluginOffset(unsigned int arg0);
RWbacameraUnk05 *RpAtomicGetWorldBoundingSphere(RWbaclumpUnk00 *arg0);

#endif
