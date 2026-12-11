#ifndef GAMEWARE_BACLUMP_H
#define GAMEWARE_BACLUMP_H

#include "gameware/baframe.h"
#include "gameware/bageomet.h"
#include "gameware/baresour.h"
#include "gameware/batkreg.h"
#include "gameware/p2core.h"

typedef struct RWbaclumpUnk00 {
    unsigned char unk00[4];
    RWbaframeUnk00 *unk04;
    unsigned char unk08[0xC];
    RWbaresourUnk03 *unk14;
    RWbageometUnk00 *unk18;
    unsigned char unk1C[0x50];
    RWp2coreUnk01 *unk6C;
} RWbaclumpUnk00;

int RpAtomicRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RpAtomicRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3);
int RpAtomicSetStreamAlwaysCallBack(unsigned int arg0, RWCBSkinAtomicAlways arg1);
int RpAtomicSetStreamRightsCallBack(unsigned int arg0, RWCBSkinAtomicRights arg1);
int RpAtomicGetPluginOffset(unsigned int arg0);

#endif
