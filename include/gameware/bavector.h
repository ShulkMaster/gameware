#ifndef GAMEWARE_BAVECTOR_H
#define GAMEWARE_BAVECTOR_H

#include "gameware/version.h"
#include "gameware/batkreg.h"

typedef struct RWbavectorUnk02 {
    float unk00;
    float unk04;
    float unk08;
} RWbavectorUnk02;

typedef struct RWbavectorUnk04 {
    RWbavectorUnk02 unk00;
    float unk0C;
} RWbavectorUnk04;

typedef struct RWbavectorUnk03 {
    RWbavectorUnk02 unk00;
    unsigned int unk0C;
    RWbavectorUnk02 unk10;
    int unk1C;
    RWbavectorUnk02 unk20;
    int unk2C;
    RWbavectorUnk02 unk30;
    int unk3C;
} RWbavectorUnk03;

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3 || defined(GW_PLATFORM_PS2)
typedef RWbavectorUnk02 *(*RWCBVectorMultPoint)(RWbavectorUnk02 *, RWbavectorUnk02 *, int, RWbavectorUnk03 *);
typedef RWbavectorUnk02 *(*RWCBVectorMultVector)(RWbavectorUnk02 *, RWbavectorUnk02 *, int, RWbavectorUnk03 *);
#endif

#ifdef GW_PLATFORM_PS2
typedef RWbavectorUnk02 *(*RWCBTransformPoint)(RWbavectorUnk02 *, RWbavectorUnk02 *, RWbavectorUnk03 *);
typedef RWbavectorUnk02 *(*RWCBTransformVector)(RWbavectorUnk02 *, RWbavectorUnk02 *, RWbavectorUnk03 *);
#endif

typedef struct RWbavectorUnk01 {
    unsigned int *unk00;
    unsigned int *unk04;
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWCBVectorMultPoint unk08;
    RWCBVectorMultVector unk0C;
#endif
#ifdef GW_PLATFORM_PS2
    RWCBTransformPoint unk08;
    RWCBVectorMultPoint unk0C;
    RWCBTransformVector unk10;
    RWCBVectorMultVector unk14;
#endif
} RWbavectorUnk01;

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
int _rwVectorSetMultFn(RWCBVectorMultPoint arg0, RWCBVectorMultVector arg1);
#endif

#ifdef GW_PLATFORM_PS2
int _rwVectorSetMultFn(RWCBTransformPoint arg0, RWCBVectorMultPoint arg1, RWCBTransformVector arg2,
                       RWCBVectorMultVector arg3);
#endif

float _rwSqrt(float arg0);
float _rwInvSqrt(float arg0);

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
RWbavectorUnk02 *RwV3dTransformPoint(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, RWbavectorUnk03 *arg2);
RWbavectorUnk02 *RwV3dTransformVector(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, RWbavectorUnk03 *arg2);
#endif

RWbavectorUnk02 *RwV3dTransformPoints(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, int arg2, RWbavectorUnk03 *arg3);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWbavectorUnk02 *RwV3dTransformVectors(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, int arg2, RWbavectorUnk03 *arg3);
#endif
void *_rwVectorClose(void *arg0, int arg1, int arg2);
void *_rwVectorOpen(void *arg0, int arg1, int arg2);

#endif
