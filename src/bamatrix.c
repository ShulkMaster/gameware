#include "gameware/bamatrix.h"
#include "gameware/badevice.h"
#include "gameware/bamemory.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
float sinf(float arg0);
float cosf(float arg0);
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
double sin(double arg0);
double cos(double arg0);
#endif

static RWbamatrixUnk00 matrixModule;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static unsigned int _rwMatrixFreeListBlockSize = 0x100;
static unsigned int _rwMatrixFreeListPreallocBlocks = 1;
static RWbamemoryUnk00 _rwMatrixFreeList;
#endif

#ifdef GW_PLATFORM_GCN
enum {
    stkMatrixAlign = 4
};
#endif

#ifdef GW_PLATFORM_PS2
enum {
    stkMatrixAlign = 16
};
#endif

#ifdef GW_PLATFORM_PS2
float sqrtf(float arg0);

static inline float fn_invSqrt(float arg0)
{
    float root;

    root = sqrtf(arg0);
    return (root > 0.0f) ? 1.0f / root : root;
}
#endif

static void MatrixMultiply(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1, RWbavectorUnk03 *arg2)
{
    arg0->unk00.unk00 =
        arg1->unk00.unk00 * arg2->unk00.unk00 + arg1->unk00.unk04 * arg2->unk10.unk00 + arg1->unk00.unk08 * arg2->unk20.unk00;
    arg0->unk00.unk04 =
        arg1->unk00.unk00 * arg2->unk00.unk04 + arg1->unk00.unk04 * arg2->unk10.unk04 + arg1->unk00.unk08 * arg2->unk20.unk04;
    arg0->unk00.unk08 =
        arg1->unk00.unk00 * arg2->unk00.unk08 + arg1->unk00.unk04 * arg2->unk10.unk08 + arg1->unk00.unk08 * arg2->unk20.unk08;
    arg0->unk10.unk00 =
        arg1->unk10.unk00 * arg2->unk00.unk00 + arg1->unk10.unk04 * arg2->unk10.unk00 + arg1->unk10.unk08 * arg2->unk20.unk00;
    arg0->unk10.unk04 =
        arg1->unk10.unk00 * arg2->unk00.unk04 + arg1->unk10.unk04 * arg2->unk10.unk04 + arg1->unk10.unk08 * arg2->unk20.unk04;
    arg0->unk10.unk08 =
        arg1->unk10.unk00 * arg2->unk00.unk08 + arg1->unk10.unk04 * arg2->unk10.unk08 + arg1->unk10.unk08 * arg2->unk20.unk08;
    arg0->unk20.unk00 =
        arg1->unk20.unk00 * arg2->unk00.unk00 + arg1->unk20.unk04 * arg2->unk10.unk00 + arg1->unk20.unk08 * arg2->unk20.unk00;
    arg0->unk20.unk04 =
        arg1->unk20.unk00 * arg2->unk00.unk04 + arg1->unk20.unk04 * arg2->unk10.unk04 + arg1->unk20.unk08 * arg2->unk20.unk04;
    arg0->unk20.unk08 =
        arg1->unk20.unk00 * arg2->unk00.unk08 + arg1->unk20.unk04 * arg2->unk10.unk08 + arg1->unk20.unk08 * arg2->unk20.unk08;
    arg0->unk30.unk00 = arg2->unk30.unk00 + (arg1->unk30.unk00 * arg2->unk00.unk00 + arg1->unk30.unk04 * arg2->unk10.unk00 +
                                             arg1->unk30.unk08 * arg2->unk20.unk00);
    arg0->unk30.unk04 = arg2->unk30.unk04 + (arg1->unk30.unk00 * arg2->unk00.unk04 + arg1->unk30.unk04 * arg2->unk10.unk04 +
                                             arg1->unk30.unk08 * arg2->unk20.unk04);
    arg0->unk30.unk08 = arg2->unk30.unk08 + (arg1->unk30.unk00 * arg2->unk00.unk08 + arg1->unk30.unk04 * arg2->unk10.unk08 +
                                             arg1->unk30.unk08 * arg2->unk20.unk08);
}

static RWbavectorUnk03 *MatrixOrthoNormalize(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1)
{
    RWbavectorUnk02 *kept;
    RWbavectorUnk02 *second;
    RWbavectorUnk02 *first;
    float k;
    RWbavectorUnk02 xAxis;
    RWbavectorUnk02 yAxis;
    RWbavectorUnk02 zAxis;
    RWbavectorUnk02 origin;
    RWbavectorUnk02 inv;
    RWbavectorUnk02 cosines;
    float lenX;
    float lenY;
    float lenZ;
    float lenFirst;
    float lenSecond;

    xAxis = arg1->unk00;
    yAxis = arg1->unk10;
    zAxis = arg1->unk20;
    origin = arg1->unk30;
    lenX = xAxis.unk00 * xAxis.unk00 + xAxis.unk04 * xAxis.unk04 + xAxis.unk08 * xAxis.unk08;
#ifdef GW_PLATFORM_GCN
    inv.unk00 = _rwInvSqrt(lenX);
#endif
#ifdef GW_PLATFORM_PS2
    inv.unk00 = fn_invSqrt(lenX);
#endif
    xAxis.unk00 = xAxis.unk00 * inv.unk00;
    xAxis.unk04 = xAxis.unk04 * inv.unk00;
    xAxis.unk08 = xAxis.unk08 * inv.unk00;
    lenY = yAxis.unk00 * yAxis.unk00 + yAxis.unk04 * yAxis.unk04 + yAxis.unk08 * yAxis.unk08;
#ifdef GW_PLATFORM_GCN
    inv.unk04 = _rwInvSqrt(lenY);
#endif
#ifdef GW_PLATFORM_PS2
    inv.unk04 = fn_invSqrt(lenY);
#endif
    yAxis.unk00 = yAxis.unk00 * inv.unk04;
    yAxis.unk04 = yAxis.unk04 * inv.unk04;
    yAxis.unk08 = yAxis.unk08 * inv.unk04;
    lenZ = zAxis.unk00 * zAxis.unk00 + zAxis.unk04 * zAxis.unk04 + zAxis.unk08 * zAxis.unk08;
#ifdef GW_PLATFORM_GCN
    inv.unk08 = _rwInvSqrt(lenZ);
#endif
#ifdef GW_PLATFORM_PS2
    inv.unk08 = fn_invSqrt(lenZ);
#endif
    zAxis.unk00 = zAxis.unk00 * inv.unk08;
    zAxis.unk04 = zAxis.unk04 * inv.unk08;
    zAxis.unk08 = zAxis.unk08 * inv.unk08;
    if (inv.unk00 > 0.0f) {
        if (inv.unk04 > 0.0f) {
            if (inv.unk08 > 0.0f) {
                cosines.unk00 = yAxis.unk00 * zAxis.unk00 + yAxis.unk04 * zAxis.unk04 + yAxis.unk08 * zAxis.unk08;
                cosines.unk00 = (cosines.unk00 >= 0.0f) ? cosines.unk00 : -cosines.unk00;
                cosines.unk04 = zAxis.unk00 * xAxis.unk00 + zAxis.unk04 * xAxis.unk04 + zAxis.unk08 * xAxis.unk08;
                cosines.unk04 = (cosines.unk04 >= 0.0f) ? cosines.unk04 : -cosines.unk04;
                cosines.unk08 = xAxis.unk00 * yAxis.unk00 + xAxis.unk04 * yAxis.unk04 + xAxis.unk08 * yAxis.unk08;
                cosines.unk08 = (cosines.unk08 >= 0.0f) ? cosines.unk08 : -cosines.unk08;
                if (cosines.unk00 < cosines.unk04) {
                    if (cosines.unk00 < cosines.unk08) {
                        kept = &yAxis;
                        second = &zAxis;
                        first = &xAxis;
                    } else {
                        kept = &xAxis;
                        second = &yAxis;
                        first = &zAxis;
                    }
                } else {
                    if (cosines.unk04 < cosines.unk08) {
                        kept = &zAxis;
                        second = &xAxis;
                        first = &yAxis;
                    } else {
                        kept = &xAxis;
                        second = &yAxis;
                        first = &zAxis;
                    }
                }
            } else {
                kept = &xAxis;
                second = &yAxis;
                first = &zAxis;
            }
        } else {
            kept = &zAxis;
            second = &xAxis;
            first = &yAxis;
        }
    } else {
        kept = &yAxis;
        second = &zAxis;
        first = &xAxis;
    }
    first->unk00 = kept->unk04 * second->unk08 - kept->unk08 * second->unk04;
    first->unk04 = kept->unk08 * second->unk00 - kept->unk00 * second->unk08;
    first->unk08 = kept->unk00 * second->unk04 - kept->unk04 * second->unk00;
    lenFirst = first->unk00 * first->unk00 + first->unk04 * first->unk04 + first->unk08 * first->unk08;
#ifdef GW_PLATFORM_GCN
    k = _rwInvSqrt(lenFirst);
#endif
#ifdef GW_PLATFORM_PS2
    k = fn_invSqrt(lenFirst);
#endif
    first->unk00 = first->unk00 * k;
    first->unk04 = first->unk04 * k;
    first->unk08 = first->unk08 * k;
    second->unk00 = first->unk04 * kept->unk08 - first->unk08 * kept->unk04;
    second->unk04 = first->unk08 * kept->unk00 - first->unk00 * kept->unk08;
    second->unk08 = first->unk00 * kept->unk04 - first->unk04 * kept->unk00;
    lenSecond = second->unk00 * second->unk00 + second->unk04 * second->unk04 + second->unk08 * second->unk08;
#ifdef GW_PLATFORM_GCN
    k = _rwInvSqrt(lenSecond);
#endif
#ifdef GW_PLATFORM_PS2
    k = fn_invSqrt(lenSecond);
#endif
    second->unk00 = second->unk00 * k;
    second->unk04 = second->unk04 * k;
    second->unk08 = second->unk08 * k;
    arg0->unk00 = xAxis;
    arg0->unk10 = yAxis;
    arg0->unk20 = zAxis;
    arg0->unk30 = origin;
    arg0->unk0C = (arg0->unk0C | 3) & ~0x20000;
    return arg0;
}

static void MatrixInvertOrthoNormalized(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1)
{
    arg0->unk00.unk00 = arg1->unk00.unk00;
    arg0->unk00.unk04 = arg1->unk10.unk00;
    arg0->unk00.unk08 = arg1->unk20.unk00;
    arg0->unk10.unk00 = arg1->unk00.unk04;
    arg0->unk10.unk04 = arg1->unk10.unk04;
    arg0->unk10.unk08 = arg1->unk20.unk04;
    arg0->unk20.unk00 = arg1->unk00.unk08;
    arg0->unk20.unk04 = arg1->unk10.unk08;
    arg0->unk20.unk08 = arg1->unk20.unk08;
    arg0->unk30.unk00 = -(arg1->unk30.unk00 * arg1->unk00.unk00 + arg1->unk30.unk04 * arg1->unk00.unk04 +
                          arg1->unk30.unk08 * arg1->unk00.unk08);
    arg0->unk30.unk04 = -(arg1->unk30.unk00 * arg1->unk10.unk00 + arg1->unk30.unk04 * arg1->unk10.unk04 +
                          arg1->unk30.unk08 * arg1->unk10.unk08);
    arg0->unk30.unk08 = -(arg1->unk30.unk00 * arg1->unk20.unk00 + arg1->unk30.unk04 * arg1->unk20.unk04 +
                          arg1->unk30.unk08 * arg1->unk20.unk08);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    arg0->unk0C = 3;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    arg0->unk0C = (arg0->unk0C | 3) & ~0x20000;
#endif
}

static RWbavectorUnk03 *MatrixInvertGeneric(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1)
{
    float inverse;
    float vol;

    arg0->unk00.unk00 = arg1->unk10.unk04 * arg1->unk20.unk08 - arg1->unk10.unk08 * arg1->unk20.unk04;
    arg0->unk00.unk04 = -(arg1->unk00.unk04 * arg1->unk20.unk08 - arg1->unk00.unk08 * arg1->unk20.unk04);
    arg0->unk00.unk08 = arg1->unk00.unk04 * arg1->unk10.unk08 - arg1->unk00.unk08 * arg1->unk10.unk04;
    vol = arg0->unk00.unk00 * arg1->unk00.unk00 + arg0->unk00.unk04 * arg1->unk10.unk00 +
          arg0->unk00.unk08 * arg1->unk20.unk00;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    inverse = (*(int *)&vol != 0) ? 1.0f / vol : 1.0f;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    inverse = (vol != 0.0f) ? 1.0f / vol : 1.0f;
#endif
    arg0->unk00.unk00 *= inverse;
    arg0->unk00.unk04 *= inverse;
    arg0->unk00.unk08 *= inverse;
    arg0->unk10.unk00 = inverse * -(arg1->unk10.unk00 * arg1->unk20.unk08 - arg1->unk10.unk08 * arg1->unk20.unk00);
    arg0->unk10.unk04 = inverse * (arg1->unk00.unk00 * arg1->unk20.unk08 - arg1->unk00.unk08 * arg1->unk20.unk00);
    arg0->unk10.unk08 = inverse * -(arg1->unk00.unk00 * arg1->unk10.unk08 - arg1->unk00.unk08 * arg1->unk10.unk00);
    arg0->unk20.unk00 = inverse * (arg1->unk10.unk00 * arg1->unk20.unk04 - arg1->unk10.unk04 * arg1->unk20.unk00);
    arg0->unk20.unk04 = inverse * -(arg1->unk00.unk00 * arg1->unk20.unk04 - arg1->unk00.unk04 * arg1->unk20.unk00);
    arg0->unk20.unk08 = inverse * (arg1->unk00.unk00 * arg1->unk10.unk04 - arg1->unk00.unk04 * arg1->unk10.unk00);
    arg0->unk30.unk00 = -(arg1->unk30.unk00 * arg0->unk00.unk00 + arg1->unk30.unk04 * arg0->unk10.unk00 +
                          arg1->unk30.unk08 * arg0->unk20.unk00);
    arg0->unk30.unk04 = -(arg1->unk30.unk00 * arg0->unk00.unk04 + arg1->unk30.unk04 * arg0->unk10.unk04 +
                          arg1->unk30.unk08 * arg0->unk20.unk04);
    arg0->unk30.unk08 = -(arg1->unk30.unk00 * arg0->unk00.unk08 + arg1->unk30.unk04 * arg0->unk10.unk08 +
                          arg1->unk30.unk08 * arg0->unk20.unk08);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    arg0->unk0C = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    arg0->unk0C &= ~0x20000;
#endif
    return arg0;
}

int _rwMatrixSetMultFn(RWCBMatrixMultiply arg0)
{
    if (arg0 == 0) {
        arg0 = MatrixMultiply;
    }
    ((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk08 = arg0;
    return 1;
}

int _rwMatrixSetOptimizations(unsigned int arg0)
{
    ((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk04 = arg0;
    return 1;
}

float _rwMatrixDeterminant(RWbavectorUnk03 *arg0)
{
    RWbavectorUnk02 *row0;
    RWbavectorUnk02 *row1;
    RWbavectorUnk02 *row2;
    RWbavectorUnk02 perp;
    float vol;

    row0 = &arg0->unk00;
    row1 = &arg0->unk10;
    row2 = &arg0->unk20;
    perp.unk00 = row1->unk04 * row2->unk08 - row1->unk08 * row2->unk04;
    perp.unk04 = row1->unk08 * row2->unk00 - row1->unk00 * row2->unk08;
    perp.unk08 = row1->unk00 * row2->unk04 - row1->unk04 * row2->unk00;
    vol = perp.unk00 * row0->unk00 + perp.unk04 * row0->unk04 + perp.unk08 * row0->unk08;
    return vol;
}

float _rwMatrixOrthogonalError(RWbavectorUnk03 *arg0)
{
    RWbavectorUnk02 *row0;
    RWbavectorUnk02 *row1;
    RWbavectorUnk02 *row2;
    RWbavectorUnk02 dots;
    float err;

    row0 = &arg0->unk00;
    row1 = &arg0->unk10;
    row2 = &arg0->unk20;
    dots.unk00 = row1->unk00 * row2->unk00 + row1->unk04 * row2->unk04 + row1->unk08 * row2->unk08;
    dots.unk04 = row2->unk00 * row0->unk00 + row2->unk04 * row0->unk04 + row2->unk08 * row0->unk08;
    dots.unk08 = row0->unk00 * row1->unk00 + row0->unk04 * row1->unk04 + row0->unk08 * row1->unk08;
    err = dots.unk00 * dots.unk00 + dots.unk04 * dots.unk04 + dots.unk08 * dots.unk08;
    return err;
}

float _rwMatrixNormalError(RWbavectorUnk03 *arg0)
{
    RWbavectorUnk02 *row0;
    RWbavectorUnk02 *row1;
    RWbavectorUnk02 *row2;
    RWbavectorUnk02 dots;
    float err;

    row0 = &arg0->unk00;
    row1 = &arg0->unk10;
    row2 = &arg0->unk20;
    dots.unk00 = row0->unk00 * row0->unk00 + row0->unk04 * row0->unk04 + row0->unk08 * row0->unk08 - 1.0f;
    dots.unk04 = row1->unk00 * row1->unk00 + row1->unk04 * row1->unk04 + row1->unk08 * row1->unk08 - 1.0f;
    dots.unk08 = row2->unk00 * row2->unk00 + row2->unk04 * row2->unk04 + row2->unk08 * row2->unk08 - 1.0f;
    err = dots.unk00 * dots.unk00 + dots.unk04 * dots.unk04 + dots.unk08 * dots.unk08;
    return err;
}

float _rwMatrixIdentityError(RWbavectorUnk03 *arg0)
{
    RWbavectorUnk02 *row0;
    RWbavectorUnk02 *row1;
    RWbavectorUnk02 *row2;
    RWbavectorUnk02 *row3;
    float e0;
    float e1;
    float e2;
    float err;
    float e3;

    row0 = &arg0->unk00;
    row1 = &arg0->unk10;
    row2 = &arg0->unk20;
    row3 = &arg0->unk30;
    e0 = row0->unk00 - 1.0f;
    e0 = e0 * e0 + row0->unk04 * row0->unk04 + row0->unk08 * row0->unk08;
    e1 = row1->unk04 - 1.0f;
    e1 = row1->unk00 * row1->unk00 + e1 * e1 + row1->unk08 * row1->unk08;
    e2 = row2->unk08 - 1.0f;
    e2 = row2->unk00 * row2->unk00 + row2->unk04 * row2->unk04 + e2 * e2;
    e3 = row3->unk00 * row3->unk00 + row3->unk04 * row3->unk04 + row3->unk08 * row3->unk08;
    err = e0 + e1 + e2 + e3;
    return err;
}

void *_rwMatrixClose(void *arg0, int arg1, int arg2)
{
    if (((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk00 != 0) {
        RwFreeListDestroy(((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk00);
        ((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk00 = 0;
    }
    matrixModule.unk04 -= 1;
    return arg0;
}

void *_rwMatrixOpen(void *arg0, int arg1, int arg2)
{
    matrixModule.unk00 = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk00 = RwFreeListCreateAndPreallocateSpace(
        sizeof(RWbavectorUnk03), _rwMatrixFreeListBlockSize, stkMatrixAlign, _rwMatrixFreeListPreallocBlocks, &_rwMatrixFreeList,
        0x4000D);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk00 =
        RwFreeListCreate(sizeof(RWbavectorUnk03), 50, stkMatrixAlign);
#endif
    if (((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk00 == 0) {
        arg0 = 0;
    } else {
        RWbamatrixUnk01 tolerances = {0.01f, 0.01f, 0.01f};

        _rwMatrixSetOptimizations(0x20000);
        _rwMatrixSetMultFn(0);
        RwEngineSetMatrixTolerances(&tolerances);
        matrixModule.unk04 += 1;
    }
    return arg0;
}

int RwEngineSetMatrixTolerances(RWbamatrixUnk01 *arg0)
{
    RWbamatrixUnk01 *slot;

    slot = &((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk0C;
    *slot = *arg0;
    return 1;
}

RWbavectorUnk03 *RwMatrixOptimize(RWbavectorUnk03 *arg0, RWbamatrixUnk01 *arg1)
{
    int unitOk;
    int squareOk;
    int identOk;
    unsigned int bits;

    if ((RWbamatrixUnk01 *)0 == arg1) {
        arg1 = &((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk0C;
    }
    unitOk = arg1->unk00 >= _rwMatrixNormalError(arg0);
    squareOk = arg1->unk04 >= _rwMatrixOrthogonalError(arg0);
    identOk = unitOk && squareOk && arg1->unk08 >= _rwMatrixIdentityError(arg0);
    bits = arg0->unk0C;
    if (unitOk != 0) {
        bits = bits | 1;
    } else {
        bits = bits & ~1;
    }
    if (squareOk != 0) {
        bits = bits | 2;
    } else {
        bits = bits & ~2;
    }
    if (identOk != 0) {
        bits = bits | 0x20000;
    } else {
        bits = bits & ~0x20000;
    }
    arg0->unk0C = bits;
    return arg0;
}

RWbavectorUnk03 *RwMatrixUpdate(RWbavectorUnk03 *arg0)
{
    arg0->unk0C &= ~0x20003;
    return arg0;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
RWbavectorUnk03 *RwMatrixMultiply(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1, RWbavectorUnk03 *arg2)
{
    register RWbavectorUnk03 *result;
    register RWbavectorUnk03 *left;
    register RWbavectorUnk03 *right;

    result = arg0;
    left = arg1;
    right = arg2;
    asm {
        psq_l f8, 0x0(right), 0, 0
        psq_l f0, 0x0(left), 0, 0
        psq_l f2, 0x10(left), 0, 0
        psq_l f4, 0x20(left), 0, 0
        ps_muls0 f12, f8, f0
        psq_l f6, 0x30(left), 0, 0
        ps_muls0 f13, f8, f2
        psq_l f11, 0x30(right), 0, 0
        ps_muls0 f30, f8, f4
        psq_l f9, 0x10(right), 0, 0
        ps_madds0 f31, f8, f6, f11
        psq_l f10, 0x20(right), 0, 0
        ps_madds1 f12, f9, f0, f12
        psq_l f1, 0x8(left), 1, 0
        ps_madds1 f13, f9, f2, f13
        psq_l f3, 0x18(left), 1, 0
        ps_madds1 f30, f9, f4, f30
        psq_l f5, 0x28(left), 1, 0
        ps_madds1 f31, f9, f6, f31
        psq_l f7, 0x38(left), 1, 0
        ps_madds0 f12, f10, f1, f12
        psq_l f8, 0x8(right), 1, 0
        ps_madds0 f13, f10, f3, f13
        psq_l f11, 0x38(right), 1, 0
        ps_madds0 f30, f10, f5, f30
        psq_l f9, 0x18(right), 1, 0
        ps_madds0 f31, f10, f7, f31
        psq_l f10, 0x28(right), 1, 0
        psq_st f12, 0x0(result), 0, 0
        psq_st f13, 0x10(result), 0, 0
        psq_st f30, 0x20(result), 0, 0
        ps_muls0 f12, f8, f0
        psq_st f31, 0x30(result), 0, 0
        ps_muls0 f13, f8, f2
        ps_muls0 f30, f8, f4
        lwz left, 0xC(left)
        lwz right, 0xC(right)
        ps_madds0 f11, f8, f6, f11
        ps_madds1 f12, f9, f0, f12
        ps_madds1 f13, f9, f2, f13
        ps_madds1 f8, f9, f4, f30
        ps_madds1 f11, f9, f6, f11
        ps_madds0 f12, f10, f1, f12
        ps_madds0 f13, f10, f3, f13
        and right, left, right
        ps_madds0 f8, f10, f5, f8
        stw right, 0xC(result)
        ps_madds0 f11, f10, f7, f11
        psq_st f12, 0x8(result), 1, 0
        psq_st f13, 0x18(result), 1, 0
        psq_st f8, 0x28(result), 1, 0
        psq_st f11, 0x38(result), 1, 0
    }
    return arg0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWbavectorUnk03 *RwMatrixMultiply(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1, RWbavectorUnk03 *arg2)
{
    unsigned int lhs;
    unsigned int rhs;
    unsigned int ident;
    unsigned int merged;

    lhs = arg1->unk0C;
    rhs = arg2->unk0C;
    ident = ((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk04 & 0x20000;
    if (lhs & ident) {
        *arg0 = *arg2;
    } else {
        if (rhs & ident) {
            *arg0 = *arg1;
        } else {
            merged = lhs & rhs;
            ((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk08(arg0, arg1, arg2);
            arg0->unk0C = merged;
        }
    }
    return arg0;
}
#endif

RWbavectorUnk03 *RwMatrixOrthoNormalize(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1)
{
    return MatrixOrthoNormalize(arg0, arg1);
}

RWbavectorUnk03 *RwMatrixRotateOneMinusCosineSine(RWbavectorUnk03 *arg0, RWbavectorUnk02 *arg1, float arg2, float arg3,
                                                  int arg4)
{
    RWbaerrUnk01 err;
    RWbavectorUnk02 lead;
    RWbavectorUnk02 skew;
    RWbavectorUnk02 pairs;
    RWbavectorUnk03 rotation;
    RWbavectorUnk03 product;

    lead.unk00 = 1.0f - arg1->unk00 * arg1->unk00;
    lead.unk04 = 1.0f - arg1->unk04 * arg1->unk04;
    lead.unk08 = 1.0f - arg1->unk08 * arg1->unk08;
    lead.unk00 = lead.unk00 * arg2;
    lead.unk04 = lead.unk04 * arg2;
    lead.unk08 = lead.unk08 * arg2;
    pairs.unk00 = arg1->unk04 * arg1->unk08;
    pairs.unk04 = arg1->unk08 * arg1->unk00;
    pairs.unk08 = arg1->unk00 * arg1->unk04;
    pairs.unk00 = pairs.unk00 * arg2;
    pairs.unk04 = pairs.unk04 * arg2;
    pairs.unk08 = pairs.unk08 * arg2;
    skew.unk00 = arg1->unk00 * arg3;
    skew.unk04 = arg1->unk04 * arg3;
    skew.unk08 = arg1->unk08 * arg3;
    rotation.unk00.unk00 = 1.0f - lead.unk00;
    rotation.unk00.unk04 = pairs.unk08 + skew.unk08;
    rotation.unk00.unk08 = pairs.unk04 - skew.unk04;
    rotation.unk10.unk00 = pairs.unk08 - skew.unk08;
    rotation.unk10.unk04 = 1.0f - lead.unk04;
    rotation.unk10.unk08 = pairs.unk00 + skew.unk00;
    rotation.unk20.unk00 = pairs.unk04 + skew.unk04;
    rotation.unk20.unk04 = pairs.unk00 - skew.unk00;
    rotation.unk20.unk08 = 1.0f - lead.unk08;
    rotation.unk30.unk00 = 0.0f;
    rotation.unk30.unk04 = 0.0f;
    rotation.unk30.unk08 = 0.0f;
    rotation.unk0C = 3;
    switch (arg4) {
    case 0:
        *arg0 = rotation;
        break;
    case 1:
        RwMatrixMultiply(&product, &rotation, arg0);
        *arg0 = product;
        break;
    case 2:
        RwMatrixMultiply(&product, arg0, &rotation);
        *arg0 = product;
        break;
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000003, "Invalid combination type");
        RwErrorSet(&err);
        arg0 = 0;
        break;
    }
    return arg0;
}

RWbavectorUnk03 *RwMatrixRotate(RWbavectorUnk03 *arg0, RWbavectorUnk02 *arg1, float arg2, int arg3)
{
    float norm;
    float s;
    float theta;
    float c;
    float len;
    RWbavectorUnk02 dir;

    theta = 0.017453292f * arg2;
    len = arg1->unk00 * arg1->unk00 + arg1->unk04 * arg1->unk04 + arg1->unk08 * arg1->unk08;
#ifdef GW_PLATFORM_GCN
    norm = _rwInvSqrt(len);
#endif
#ifdef GW_PLATFORM_PS2
    norm = fn_invSqrt(len);
#endif
    dir.unk00 = arg1->unk00 * norm;
    dir.unk04 = arg1->unk04 * norm;
    dir.unk08 = arg1->unk08 * norm;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    s = sinf(theta);
    c = 1.0f - cosf(theta);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    s = sin(theta);
    c = 1.0f - (float)cos(theta);
#endif
    RwMatrixRotateOneMinusCosineSine(arg0, &dir, c, s, arg3);
    return arg0;
}

RWbavectorUnk03 *RwMatrixInvert(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1)
{
    if (arg1->unk0C & (((RWbamatrixUnk02 *)&RwEngineInstance[matrixModule.unk00])->unk04 & 0x20000)) {
        *arg0 = *arg1;
    } else {
        if ((arg1->unk0C & 3) == 3) {
            MatrixInvertOrthoNormalized(arg0, arg1);
        } else {
            MatrixInvertGeneric(arg0, arg1);
        }
    }
    return arg0;
}

RWbavectorUnk03 *RwMatrixScale(RWbavectorUnk03 *arg0, RWbavectorUnk02 *arg1, int arg2)
{
    RWbaerrUnk01 err;

    switch (arg2) {
    case 0:
        arg0->unk00.unk00 = arg0->unk10.unk04 = arg0->unk20.unk08 = 1.0f;
        arg0->unk00.unk04 = arg0->unk00.unk08 = arg0->unk10.unk00 = 0.0f;
        arg0->unk10.unk08 = arg0->unk20.unk00 = arg0->unk20.unk04 = 0.0f;
        arg0->unk30.unk00 = arg0->unk30.unk04 = arg0->unk30.unk08 = 0.0f;
        arg0->unk0C |= 0x20003;
        arg0->unk00.unk00 = arg1->unk00;
        arg0->unk10.unk04 = arg1->unk04;
        arg0->unk20.unk08 = arg1->unk08;
        break;
    case 1:
        arg0->unk00.unk00 = arg0->unk00.unk00 * arg1->unk00;
        arg0->unk00.unk04 = arg0->unk00.unk04 * arg1->unk00;
        arg0->unk00.unk08 = arg0->unk00.unk08 * arg1->unk00;
        arg0->unk10.unk00 = arg0->unk10.unk00 * arg1->unk04;
        arg0->unk10.unk04 = arg0->unk10.unk04 * arg1->unk04;
        arg0->unk10.unk08 = arg0->unk10.unk08 * arg1->unk04;
        arg0->unk20.unk00 = arg0->unk20.unk00 * arg1->unk08;
        arg0->unk20.unk04 = arg0->unk20.unk04 * arg1->unk08;
        arg0->unk20.unk08 = arg0->unk20.unk08 * arg1->unk08;
        break;
    case 2:
        arg0->unk00.unk00 = arg0->unk00.unk00 * arg1->unk00;
        arg0->unk00.unk04 = arg0->unk00.unk04 * arg1->unk04;
        arg0->unk00.unk08 = arg0->unk00.unk08 * arg1->unk08;
        arg0->unk10.unk00 = arg0->unk10.unk00 * arg1->unk00;
        arg0->unk10.unk04 = arg0->unk10.unk04 * arg1->unk04;
        arg0->unk10.unk08 = arg0->unk10.unk08 * arg1->unk08;
        arg0->unk20.unk00 = arg0->unk20.unk00 * arg1->unk00;
        arg0->unk20.unk04 = arg0->unk20.unk04 * arg1->unk04;
        arg0->unk20.unk08 = arg0->unk20.unk08 * arg1->unk08;
        arg0->unk30.unk00 = arg0->unk30.unk00 * arg1->unk00;
        arg0->unk30.unk04 = arg0->unk30.unk04 * arg1->unk04;
        arg0->unk30.unk08 = arg0->unk30.unk08 * arg1->unk08;
        break;
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000003, "Invalid combination type");
        RwErrorSet(&err);
        arg0 = 0;
        break;
    }
    arg0->unk0C &= ~0x20003;
    return arg0;
}

RWbavectorUnk03 *RwMatrixTranslate(RWbavectorUnk03 *arg0, RWbavectorUnk02 *arg1, int arg2)
{
    RWbaerrUnk01 err;

    switch (arg2) {
    case 0:
        arg0->unk00.unk00 = arg0->unk10.unk04 = arg0->unk20.unk08 = 1.0f;
        arg0->unk00.unk04 = arg0->unk00.unk08 = arg0->unk10.unk00 = 0.0f;
        arg0->unk10.unk08 = arg0->unk20.unk00 = arg0->unk20.unk04 = 0.0f;
        arg0->unk30.unk00 = arg0->unk30.unk04 = arg0->unk30.unk08 = 0.0f;
        arg0->unk0C |= 0x20003;
        arg0->unk30.unk00 = arg1->unk00;
        arg0->unk30.unk04 = arg1->unk04;
        arg0->unk30.unk08 = arg1->unk08;
        break;
    case 1:
        arg0->unk30.unk00 =
            arg0->unk30.unk00 + (arg1->unk00 * arg0->unk00.unk00 + arg1->unk04 * arg0->unk10.unk00 + arg1->unk08 * arg0->unk20.unk00);
        arg0->unk30.unk04 =
            arg0->unk30.unk04 + (arg1->unk00 * arg0->unk00.unk04 + arg1->unk04 * arg0->unk10.unk04 + arg1->unk08 * arg0->unk20.unk04);
        arg0->unk30.unk08 =
            arg0->unk30.unk08 + (arg1->unk00 * arg0->unk00.unk08 + arg1->unk04 * arg0->unk10.unk08 + arg1->unk08 * arg0->unk20.unk08);
        break;
    case 2:
        arg0->unk30.unk00 = arg0->unk30.unk00 + arg1->unk00;
        arg0->unk30.unk04 = arg0->unk30.unk04 + arg1->unk04;
        arg0->unk30.unk08 = arg0->unk30.unk08 + arg1->unk08;
        break;
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000003, "Invalid combination type");
        RwErrorSet(&err);
        arg0 = 0;
        break;
    }
    arg0->unk0C &= ~0x20000;
    return arg0;
}

RWbavectorUnk03 *RwMatrixTransform(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1, int arg2)
{
    RWbavectorUnk03 pre;
    RWbavectorUnk03 post;
    RWbaerrUnk01 err;

    switch (arg2) {
    case 0:
        *arg0 = *arg1;
        break;
    case 1:
        RwMatrixMultiply(&pre, arg1, arg0);
        *arg0 = pre;
        break;
    case 2:
        RwMatrixMultiply(&post, arg0, arg1);
        *arg0 = post;
        break;
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000003, "Invalid combination type");
        RwErrorSet(&err);
        arg0 = 0;
        break;
    }
    return arg0;
}
