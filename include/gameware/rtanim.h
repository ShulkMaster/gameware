#ifndef GAMEWARE_RTANIM_H
#define GAMEWARE_RTANIM_H

#include "gameware/bamemory.h"

typedef struct RWrtanimUnk00 {
    unsigned char unk00[4];
    int unk04;
    unsigned char unk08[8];
    void *unk10;
    unsigned char unk14[4];
} RWrtanimUnk00;

typedef void (*RWCBRpHAnimKeyFrameApply)(void *, void *);
typedef void (*RWCBRpHAnimKeyFrameBlend)(void *, void *, void *, float);
typedef void (*RWCBRpHAnimKeyFrameInterpolate)(void *, void *, void *, float);
typedef void (*RWCBRpHAnimKeyFrameAdd)(void *, void *, void *);
typedef void (*RWCBRpHAnimKeyFrameMulRecip)(void *, void *);
typedef RWrtanimUnk00 *(*RWCBRpHAnimKeyFrameStreamRead)(void *, RWrtanimUnk00 *);
typedef int (*RWCBRpHAnimKeyFrameStreamWrite)(RWrtanimUnk00 *, void *);
typedef int (*RWCBRpHAnimKeyFrameStreamGetSize)(RWrtanimUnk00 *);

typedef struct RWrtanimUnk01 {
    int unk00;
    int unk04;
    int unk08;
    RWCBRpHAnimKeyFrameApply unk0C;
    RWCBRpHAnimKeyFrameBlend unk10;
    RWCBRpHAnimKeyFrameInterpolate unk14;
    RWCBRpHAnimKeyFrameAdd unk18;
    RWCBRpHAnimKeyFrameMulRecip unk1C;
    RWCBRpHAnimKeyFrameStreamRead unk20;
    RWCBRpHAnimKeyFrameStreamWrite unk24;
    RWCBRpHAnimKeyFrameStreamGetSize unk28;
    int unk2C;
} RWrtanimUnk01;

typedef struct RWrtanimUnk02 {
    int unk00;
    float unk04;
    int unk08;
    int unk0C;
    int unk10;
    float unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    struct RWrtanimUnk02 *unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
} RWrtanimUnk02;

extern RWbamemoryUnk00 RtAnimAnimationFreeListSpace;
extern RWrtanimUnk01 RtAnimInterpolatorInfoBlock[16];
extern int RtAnimInterpolatorInfoBlockNumEntries;
extern RWbamemoryUnk00 *RtAnimAnimationFreeList;

int RtAnimInitialize(void);
int RtAnimRegisterInterpolationScheme(const RWrtanimUnk01 *arg0);
RWrtanimUnk02 *RtAnimInterpolatorCreate(int arg0, int arg1);
void RtAnimInterpolatorDestroy(RWrtanimUnk02 *arg0);

#endif
