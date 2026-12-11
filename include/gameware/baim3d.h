#ifndef GAMEWARE_BAIM3D_H
#define GAMEWARE_BAIM3D_H

#include "gameware/version.h"
#include "gameware/bavector.h"
#include "gameware/p2core.h"

typedef struct RWbaim3dUnk00 {
    int unk00;
    int unk04;
} RWbaim3dUnk00;

typedef struct RWbaim3dUnk01 {
    unsigned int unk00;
    RWbavectorUnk03 *unk04;
    unsigned char unk08[0x18];
    RWp2coreUnk01 *unk20;
    int unk24;
    unsigned short *unk28;
    unsigned int unk2C;
} RWbaim3dUnk01;

typedef struct RWbaim3dUnk02 {
    unsigned short unk00;
    void *unk04;
    int unk08;
    RWbaim3dUnk01 unk0C;
} RWbaim3dUnk02;

typedef struct RWbaim3dUnk03 {
    RWp2coreUnk01 *unk00;
    RWp2coreUnk01 *unk04;
    RWp2coreUnk01 *unk08;
    RWp2coreUnk01 *unk0C;
    RWp2coreUnk01 *unk10;
    RWp2coreUnk01 *unk14;
    RWp2coreUnk01 *unk18;
} RWbaim3dUnk03;

typedef struct RWbaim3dUnk04 {
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbaim3dUnk03 stock;
#endif
    RWbaim3dUnk03 live;
    RWbaim3dUnk03 preset;
#ifdef GW_PLATFORM_PS2
    RWp2coreUnk01 *unk38;
    RWp2coreUnk01 *unk3C;
#endif
    RWbaim3dUnk02 batch;
} RWbaim3dUnk04;

typedef struct RWbaim3dUnk05 {
    RWbavectorUnk02 unk00;
    unsigned char unk0C[0xC];
    unsigned char unk18[4];
    float unk1C;
    float unk20;
} RWbaim3dUnk05;

extern RWbaim3dUnk00 _rwIm3DModule;
extern RWbaim3dUnk04 *_rwIm3DGlobals;

void *RwIm3DTransform(void *arg0, unsigned int arg1, RWbavectorUnk03 *arg2, int arg3);
int RwIm3DEnd(void);
int RwIm3DRenderIndexedPrimitive(int arg0, unsigned short *arg1, int arg2);
int RwIm3DRenderPrimitive(int arg0);
RWp2coreUnk01 *RwIm3DSetTransformPipeline(RWp2coreUnk01 *arg0);
RWp2coreUnk01 *RwIm3DSetRenderPipeline(RWp2coreUnk01 *arg0, int arg1);
void *_rwIm3DClose(void *arg0, int arg1, int arg2);
void *_rwIm3DOpen(void *arg0, int arg1, int arg2);

#endif
