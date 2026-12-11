#include "gameware/bavector.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/version.h"
#include "gameware/imports.h"

static RWbavectorUnk00 vectorModule;

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3 || defined(GW_PLATFORM_PS2)
static RWbavectorUnk02 *VectorMultPoint(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, int arg2, RWbavectorUnk03 *arg3)
{
    RWbavectorUnk02 *out;
    float x;
    float y;
    float z;

    out = arg0;
    while (--arg2 >= 0) {
        x = arg1->unk00 * arg3->unk00.unk00;
        y = arg1->unk00 * arg3->unk00.unk04;
        z = arg1->unk00 * arg3->unk00.unk08;
        x += arg1->unk04 * arg3->unk10.unk00;
        y += arg1->unk04 * arg3->unk10.unk04;
        z += arg1->unk04 * arg3->unk10.unk08;
        x += arg1->unk08 * arg3->unk20.unk00;
        y += arg1->unk08 * arg3->unk20.unk04;
        z += arg1->unk08 * arg3->unk20.unk08;
        arg0->unk00 = x + arg3->unk30.unk00;
        arg0->unk04 = y + arg3->unk30.unk04;
        arg0->unk08 = z + arg3->unk30.unk08;
        arg1++;
        arg0++;
    }
    return out;
}
#endif

#ifdef GW_PLATFORM_PS2
static RWbavectorUnk02 *fn_multPoint(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, RWbavectorUnk03 *arg2)
{
    float y;
    float x;
    float z;

    x = arg1->unk00 * arg2->unk00.unk00;
    y = arg1->unk00 * arg2->unk00.unk04;
    z = arg1->unk00 * arg2->unk00.unk08;
    x += arg1->unk04 * arg2->unk10.unk00;
    y += arg1->unk04 * arg2->unk10.unk04;
    z += arg1->unk04 * arg2->unk10.unk08;
    x += arg1->unk08 * arg2->unk20.unk00;
    y += arg1->unk08 * arg2->unk20.unk04;
    z += arg1->unk08 * arg2->unk20.unk08;
    arg0->unk00 = x + arg2->unk30.unk00;
    arg0->unk04 = y + arg2->unk30.unk04;
    arg0->unk08 = z + arg2->unk30.unk08;
    return arg0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3 || defined(GW_PLATFORM_PS2)
static RWbavectorUnk02 *VectorMultVector(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, int arg2, RWbavectorUnk03 *arg3)
{
    RWbavectorUnk02 *out;
    float w;
    float x;
    float y;
    float z;

    out = arg0;
    while (--arg2 >= 0) {
        x = arg1->unk00 * arg3->unk00.unk00;
        y = arg1->unk00 * arg3->unk00.unk04;
        z = arg1->unk00 * arg3->unk00.unk08;
        x += arg1->unk04 * arg3->unk10.unk00;
        y += arg1->unk04 * arg3->unk10.unk04;
        z += arg1->unk04 * arg3->unk10.unk08;
        w = arg1->unk08;
        arg0->unk00 = x + w * arg3->unk20.unk00;
        arg0->unk04 = y + w * arg3->unk20.unk04;
        arg0->unk08 = z + w * arg3->unk20.unk08;
        arg1++;
        arg0++;
    }
    return out;
}
#endif

#ifdef GW_PLATFORM_PS2
static RWbavectorUnk02 *fn_multVector(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, RWbavectorUnk03 *arg2)
{
    float x;
    float y;
    float z;
    float a;
    float c;
    float b;

    a = arg1->unk00;
    b = arg1->unk04;
    c = arg1->unk08;
    x = a * arg2->unk00.unk00;
    y = a * arg2->unk00.unk04;
    z = a * arg2->unk00.unk08;
    x += b * arg2->unk10.unk00;
    y += b * arg2->unk10.unk04;
    z += b * arg2->unk10.unk08;
    arg0->unk00 = x + c * arg2->unk20.unk00;
    arg0->unk04 = y + c * arg2->unk20.unk04;
    arg0->unk08 = z + c * arg2->unk20.unk08;
    return arg0;
}

int _rwVectorSetMultFn(RWCBTransformPoint arg0, RWCBVectorMultPoint arg1, RWCBTransformVector arg2,
                       RWCBVectorMultVector arg3)
{
    if (arg0 == 0) {
        arg0 = fn_multPoint;
    }
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk08 = arg0;
    if (arg1 == 0) {
        arg1 = VectorMultPoint;
    }
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk0C = arg1;
    if (arg2 == 0) {
        arg2 = fn_multVector;
    }
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk10 = arg2;
    if (arg3 == 0) {
        arg3 = VectorMultVector;
    }
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk14 = arg3;
    return 1;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
int _rwVectorSetMultFn(RWCBVectorMultPoint arg0, RWCBVectorMultVector arg1)
{
    if (arg0 == 0) {
        arg0 = VectorMultPoint;
    }
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk08 = arg0;
    if (arg1 == 0) {
        arg1 = VectorMultVector;
    }
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk0C = arg1;
    return 1;
}
#endif

#ifdef GW_PLATFORM_GCN
static void SqrtTableDestroy(void)
{
    if (((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk00 == 0) {
        return;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(
        ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk00);
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk00 = 0;
}

static int SqrtTableCreate(void)
{
    float step;
    float root;
    RWbaerrUnk01 err;
    unsigned int *table;
    unsigned int *high;
    unsigned int n;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(0x4000, 0x40401);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(0x4000);
#endif
    if (table == 0) {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000013, 0x4000);
        RwErrorSet(&err);
        return 0;
    }
    high = table + 0x800;
    step = 1.0f;
    n = 0;
    while (n < 0x800) {
        root = sqrtf(step);
        *(unsigned int *)&root -= 0x1FC00000;
        high[n] = *(unsigned int *)&root;
        *(unsigned int *)&step += 0x1000;
        n += 1;
    }
    n = 0;
    while (n < 0x800) {
        root = sqrtf(step);
        *(unsigned int *)&root -= 0x20000000;
        table[n] = *(unsigned int *)&root;
        *(unsigned int *)&step += 0x1000;
        n += 1;
    }
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk00 = table;
    return 1;
}

static void InvSqrtTableDestroy(void)
{
    if (((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk04 == 0) {
        return;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(
        ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk04);
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk04 = 0;
}

static int InvSqrtTableCreate(void)
{
    float step;
    float root;
    RWbaerrUnk01 err;
    unsigned int *table;
    unsigned int *high;
    unsigned int n;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(0x4000, 0x40401);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(0x4000);
#endif
    if (table == 0) {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000013, 0x4000);
        RwErrorSet(&err);
        return 0;
    }
    high = table + 0x800;
    step = 1.0f;
    n = 0;
    while (n < 0x800) {
        root = 1.0f / sqrtf(step);
        *(unsigned int *)&root -= 0x20000000;
        high[n] = *(unsigned int *)&root;
        *(unsigned int *)&step += 0x1000;
        n += 1;
    }
    n = 0;
    while (n < 0x800) {
        root = 1.0f / sqrtf(step);
        *(unsigned int *)&root -= 0x1FC00000;
        table[n] = *(unsigned int *)&root;
        *(unsigned int *)&step += 0x1000;
        n += 1;
    }
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk04 = table;
    return 1;
}

float _rwSqrt(float arg0)
{
    unsigned int *table;

    if (*(unsigned int *)&arg0 != 0) {
        table = ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk00;
        *(unsigned int *)&arg0 += 0x800;
        *(unsigned int *)&arg0 =
            ((*(unsigned int *)&arg0 & 0x7F800000) >> 1) + table[(*(unsigned int *)&arg0 & 0xFFFFFF) >> 12];
    }
    return arg0;
}

float _rwInvSqrt(float arg0)
{
    unsigned int *table;

    if (*(unsigned int *)&arg0 != 0) {
        table = ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk04;
        *(unsigned int *)&arg0 += 0x800;
        *(unsigned int *)&arg0 =
            ((~*(unsigned int *)&arg0 & 0x7F800000) >> 1) + table[(*(unsigned int *)&arg0 & 0xFFFFFF) >> 12];
    }
    return arg0;
}
#endif

#ifdef GW_PLATFORM_PS2
RWbavectorUnk02 *RwV3dTransformPoint(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, RWbavectorUnk03 *arg2)
{
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk08(arg0, arg1, arg2);
    return arg0;
}

RWbavectorUnk02 *RwV3dTransformPoints(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, int arg2, RWbavectorUnk03 *arg3)
{
    ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk0C(arg0, arg1, arg2, arg3);
    return arg0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWbavectorUnk02 *RwV3dTransformPoints(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, int arg2, RWbavectorUnk03 *arg3)
{
    return ((RWbavectorUnk01 *)&RwEngineInstance[vectorModule.unk00])->unk08(arg0, arg1, arg2, arg3);
}
#endif

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
RWbavectorUnk02 *RwV3dTransformPoint(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, RWbavectorUnk03 *arg2)
{
    register RWbavectorUnk02 *result;
    register RWbavectorUnk02 *source;
    register RWbavectorUnk03 *basis;

    result = arg0;
    source = arg1;
    basis = arg2;
    asm {
        psq_l f8, 0x0(source), 0, 0
        psq_l f9, 0x8(source), 1, 0
        psq_l f0, 0x0(basis), 0, 0
        psq_l f1, 0x8(basis), 1, 0
        psq_l f6, 0x30(basis), 0, 0
        psq_l f7, 0x38(basis), 1, 0
        psq_l f2, 0x10(basis), 0, 0
        psq_l f3, 0x18(basis), 1, 0
        ps_madds0 f10, f0, f8, f6
        ps_madds0 f11, f1, f8, f7
        psq_l f4, 0x20(basis), 0, 0
        psq_l f5, 0x28(basis), 1, 0
        ps_madds1 f10, f2, f8, f10
        ps_madds1 f11, f3, f8, f11
        ps_madds0 f10, f4, f9, f10
        ps_madds0 f11, f5, f9, f11
        psq_st f10, 0x0(result), 0, 0
        psq_st f11, 0x8(result), 1, 0
    }
    return arg0;
}

RWbavectorUnk02 *RwV3dTransformPoints(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, int arg2, RWbavectorUnk03 *arg3)
{
    register RWbavectorUnk02 *result;
    register RWbavectorUnk02 *source;
    register int remaining;
    register RWbavectorUnk03 *basis;

    result = arg0;
    source = arg1;
    remaining = arg2;
    basis = arg3;
    asm {
        mtctr remaining
        psq_l f0, 0x0(basis), 0, 0
        psq_l f1, 0x8(basis), 1, 0
        subi result, result, 4
        psq_l f6, 0x30(basis), 0, 0
        psq_l f7, 0x38(basis), 1, 0
        psq_l f8, 0x0(source), 0, 0
        psq_lu f9, 0x8(source), 1, 0
        psq_l f2, 0x10(basis), 0, 0
        psq_l f3, 0x18(basis), 1, 0
        psq_l f4, 0x20(basis), 0, 0
        psq_l f5, 0x28(basis), 1, 0
    perPoint:
        ps_madds0 f10, f0, f8, f6
        ps_madds0 f11, f1, f8, f7
        ps_madds1 f10, f2, f8, f10
        ps_madds1 f11, f3, f8, f11
        psq_lu f8, 0x4(source), 0, 0
        ps_madds0 f10, f4, f9, f10
        ps_madds0 f11, f5, f9, f11
        psq_lu f9, 0x8(source), 1, 0
        psq_stu f10, 0x4(result), 0, 0
        psq_stu f11, 0x8(result), 1, 0
        bdnz perPoint
    }
    return arg0;
}

RWbavectorUnk02 *RwV3dTransformVector(RWbavectorUnk02 *arg0, RWbavectorUnk02 *arg1, RWbavectorUnk03 *arg2)
{
    register RWbavectorUnk02 *result;
    register RWbavectorUnk02 *source;
    register RWbavectorUnk03 *basis;

    result = arg0;
    source = arg1;
    basis = arg2;
    asm {
        psq_l f6, 0x0(source), 0, 0
        psq_l f7, 0x8(source), 1, 0
        psq_l f0, 0x0(basis), 0, 0
        psq_l f1, 0x8(basis), 1, 0
        psq_l f2, 0x10(basis), 0, 0
        psq_l f3, 0x18(basis), 1, 0
        ps_muls0 f10, f0, f6
        ps_muls0 f11, f1, f6
        psq_l f4, 0x20(basis), 0, 0
        psq_l f5, 0x28(basis), 1, 0
        ps_madds1 f10, f2, f6, f10
        ps_madds1 f11, f3, f6, f11
        ps_madds0 f10, f4, f7, f10
        ps_madds0 f11, f5, f7, f11
        psq_st f10, 0x0(result), 0, 0
        psq_st f11, 0x8(result), 1, 0
    }
    return arg0;
}
#endif

void *_rwVectorClose(void *arg0, int arg1, int arg2)
{
#ifdef GW_PLATFORM_GCN
    InvSqrtTableDestroy();
    SqrtTableDestroy();
#endif
    vectorModule.unk04 -= 1;
    return arg0;
}

void *_rwVectorOpen(void *arg0, int arg1, int arg2)
{
    vectorModule.unk00 = arg1;
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    _rwVectorSetMultFn(0, 0);
#endif
#ifdef GW_PLATFORM_PS2
    _rwVectorSetMultFn(0, 0, 0, 0);
#endif
#ifdef GW_PLATFORM_GCN
    if (SqrtTableCreate() == 0) {
        return 0;
    }
    if (InvSqrtTableCreate() == 0) {
        return 0;
    }
#endif
    vectorModule.unk04 += 1;
    return arg0;
}
