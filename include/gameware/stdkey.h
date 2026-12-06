#ifndef GAMEWARE_STDKEY_H
#define GAMEWARE_STDKEY_H

#include "gameware/bavector.h"
#include "gameware/rtanim.h"
#include "gameware/rtquat.h"
#include "gameware/version.h"

typedef struct RWstdkeyUnk00 {
    struct RWstdkeyUnk00 *unk00;
    float unk04;
    RWrtquatUnk00 unk08;
    RWbavectorUnk02 unk18;
} RWstdkeyUnk00;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void RpHAnimKeyFrameApply(void *arg0, void *arg1);
void RpHAnimKeyFrameInterpolate(void *arg0, void *arg1, void *arg2, float arg3);
void RpHAnimKeyFrameBlend(void *arg0, void *arg1, void *arg2, float arg3);
RWrtanimUnk00 *RpHAnimKeyFrameStreamRead(void *arg0, RWrtanimUnk00 *arg1);
int RpHAnimKeyFrameStreamWrite(RWrtanimUnk00 *arg0, void *arg1);
int RpHAnimKeyFrameStreamGetSize(RWrtanimUnk00 *arg0);
void RpHAnimKeyFrameMulRecip(void *arg0, void *arg1);
void RpHAnimKeyFrameAdd(void *arg0, void *arg1, void *arg2);
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void RpHAnimStdKeyFrameToMatrix(void *arg0, void *arg1);
void RpHAnimStdKeyFrameInterpolate(void *arg0, void *arg1, void *arg2, float arg3);
void RpHAnimStdKeyFrameBlend(void *arg0, void *arg1, void *arg2, float arg3);
RWrtanimUnk00 *RpHAnimStdKeyFrameStreamRead(void *arg0, RWrtanimUnk00 *arg1);
int RpHAnimStdKeyFrameStreamWrite(RWrtanimUnk00 *arg0, void *arg1);
int RpHAnimStdKeyFrameStreamGetSize(RWrtanimUnk00 *arg0);
void RpHAnimStdKeyFrameMulRecip(void *arg0, void *arg1);
void RpHAnimStdKeyFrameAdd(void *arg0, void *arg1, void *arg2);
#endif

#endif
