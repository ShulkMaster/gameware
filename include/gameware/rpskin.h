#ifndef GAMEWARE_RPSKIN_H
#define GAMEWARE_RPSKIN_H

#include "gameware/version.h"
#include "gameware/bageomet.h"
#include "gameware/baresour.h"
#include "gameware/bsplit.h"
#include "gameware/baclump.h"
#include "gameware/bavector.h"
#include "gameware/rphanim.h"

typedef struct RWrpskinUnk02 {
    unsigned int unk00[4];
} RWrpskinUnk02;

typedef struct RWrpskinUnk00 {
    unsigned int unk00;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned int unk04;
    unsigned char *unk08;
    unsigned char *unk0C;
    unsigned int unk10;
    unsigned int *unk14;
    RWrpskinUnk02 *unk18;
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
    RWbaresourUnk03 **unk1C;
    void *unk20;
    unsigned char *unk24;
    unsigned char *unk28;
    unsigned int unk2C;
#endif
#ifdef GW_PLATFORM_PS2
    int unk1C[4];
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbsplitUnk00 split;
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
    unsigned char *unk48;
#endif
#ifdef GW_PLATFORM_PS2
    unsigned char *unk44;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbavectorUnk03 *unk04;
    unsigned char unk08[0x4];
    unsigned int *unk0C;
    RWrpskinUnk02 *unk10;
    RWbavectorUnk02 *unk14;
    RWbavectorUnk02 *unk18;
    void *unk1C;
#endif
} RWrpskinUnk00;

typedef struct RWrpskinUnk01 {
    RWrphanimUnk01 *unk00;
#ifdef GW_PLATFORM_GCN
    RWbaresourUnk03 **unk04;
    void *unk08;
#endif
} RWrpskinUnk01;

int RpSkinPluginAttach(void);
RWbaclumpUnk00 *RpSkinAtomicSetHAnimHierarchy(RWbaclumpUnk00 *arg0, RWrphanimUnk01 *arg1);
RWrpskinUnk00 *RpSkinGeometryGetSkin(RWbageometUnk00 *arg0);
RWbageometUnk00 *RpSkinGeometrySetSkin(RWbageometUnk00 *arg0, RWrpskinUnk00 *arg1);
RWrpskinUnk00 *RpSkinDestroy(RWrpskinUnk00 *arg0);
RWbavectorUnk03 *RpSkinGetSkinToBoneMatrices(RWrpskinUnk00 *arg0);
RWbaclumpUnk00 *RpSkinAtomicSetType(RWbaclumpUnk00 *arg0, int arg1);

#endif
