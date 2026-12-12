#ifndef GAMEWARE_BACLUMP_H
#define GAMEWARE_BACLUMP_H

#include "gameware/baframe.h"
#include "gameware/bacamera.h"
#include "gameware/bageomet.h"
#include "gameware/baresour.h"
#include "gameware/batkreg.h"
#include "gameware/p2core.h"

typedef struct RWbaclumpUnk00 RWbaclumpUnk00;
typedef struct RWbaclumpUnk01 RWbaclumpUnk01;

typedef RWbaclumpUnk00 *(*RWCBAtomicDefaultRenderCallBack)(RWbaclumpUnk00 *);
typedef RWbaclumpUnk01 *(*RWCBClumpCallBack)(RWbaclumpUnk01 *, void *);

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

int RpAtomicRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RpAtomicRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3);
int RpAtomicSetStreamAlwaysCallBack(unsigned int arg0, RWCBSkinAtomicAlways arg1);
int RpAtomicSetStreamRightsCallBack(unsigned int arg0, RWCBSkinAtomicRights arg1);
int RpAtomicGetPluginOffset(unsigned int arg0);
RWbacameraUnk05 *RpAtomicGetWorldBoundingSphere(RWbaclumpUnk00 *arg0);

#endif
