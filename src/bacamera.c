#include "gameware/bacamera.h"
#include "gameware/babbox.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/baframe.h"
#include "gameware/bamatrix.h"
#include "gameware/bapipe.h"
#include "gameware/baraster.h"
#include "gameware/basync.h"
#include "gameware/batkreg.h"
#include "gameware/batypehf.h"
#include "gameware/bavector.h"
#include "gameware/version.h"

RWbatkregUnk00 cameraTKList = {sizeof(RWbacameraUnk04), sizeof(RWbacameraUnk04)};
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static RWbamemoryUnk00 _rwCameraFreeList;
static unsigned int _rwCameraFreeListBlockSize = 4;
static unsigned int _rwCameraFreeListPreallocBlocks = 1;
#endif
static RWbacameraUnk00 cameraModule;

#ifdef GW_PLATFORM_GCN
enum {
    stkFreeListAlign = 4
};
#endif

#ifdef GW_PLATFORM_PS2
enum {
    stkFreeListAlign = 16
};
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
float RwIm2DGetNearScreenZ(void);
float RwIm2DGetFarScreenZ(void);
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

static RWbacameraUnk04 *CameraUpdateZShiftScale(RWbacameraUnk04 *arg0)
{
    float lo;
    float hi;
    float nearSide;
    float farSide;
    float span;
    float slope;
    float margin;
    float bias;
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    float depth;
#endif

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    lo = ((RWbadeviceUnk06 *)RwEngineInstance)->unk18;
    hi = ((RWbadeviceUnk06 *)RwEngineInstance)->unk1C;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    lo = RwIm2DGetNearScreenZ();
    hi = RwIm2DGetFarScreenZ();
#endif
    switch (arg0->unk14) {
    case 2:
        farSide = arg0->unk84;
        nearSide = arg0->unk80;
        break;
    case 1:
    default:
        farSide = 1.0f / arg0->unk84;
        nearSide = 1.0f / arg0->unk80;
        break;
    }
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    depth = farSide - nearSide;
#endif
    span = hi - lo;
    margin = span * 0.0001f;
    hi = hi - margin;
    lo = lo + margin;
    span = hi - lo;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    slope = span / (farSide - nearSide);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    slope = span / depth;
#endif
    bias = 0.5f * ((hi + lo) - slope * (farSide + nearSide));
    arg0->unk8C = slope;
    arg0->unk90 = bias;
    return arg0;
}

static void CameraBuildPerspClipPlanes(RWbacameraUnk04 *arg0)
{
    RWbavectorUnk03 *world;
    RWbavectorUnk02 *corners;
    RWbacameraUnk03 *planes;
    int k;
    RWbavectorUnk02 *point;
    float flip;
    float invLen;
    float lenA;
    float lenB;
    float lenC;
    float lenD;
    RWbavectorUnk02 probe;
    RWbavectorUnk02 edge;
    RWbavectorUnk02 across;
    RWbavectorUnk02 rise;
    RWbavectorUnk02 shift;

    world = &arg0->unk00.unk04->unk50;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    corners = arg0->unk124;
    planes = arg0->unk94;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    corners = arg0->unk128;
    planes = arg0->unk98;
#endif
    flip = -arg0->unk78;
    shift.unk00 = world->unk00.unk00 * flip;
    shift.unk04 = world->unk00.unk04 * flip;
    shift.unk08 = world->unk00.unk08 * flip;
    shift.unk00 = world->unk10.unk00 * arg0->unk7C + shift.unk00;
    shift.unk04 = world->unk10.unk04 * arg0->unk7C + shift.unk04;
    shift.unk08 = world->unk10.unk08 * arg0->unk7C + shift.unk08;
    across.unk00 = world->unk00.unk00 * arg0->unk68.unk00;
    across.unk04 = world->unk00.unk04 * arg0->unk68.unk00;
    across.unk08 = world->unk00.unk08 * arg0->unk68.unk00;
    probe.unk00 = world->unk20.unk00 + across.unk00;
    probe.unk04 = world->unk20.unk04 + across.unk04;
    probe.unk08 = world->unk20.unk08 + across.unk08;
    rise.unk00 = world->unk10.unk00 * arg0->unk68.unk04;
    rise.unk04 = world->unk10.unk04 * arg0->unk68.unk04;
    rise.unk08 = world->unk10.unk08 * arg0->unk68.unk04;
    probe.unk00 = probe.unk00 + rise.unk00;
    probe.unk04 = probe.unk04 + rise.unk04;
    probe.unk08 = probe.unk08 + rise.unk08;
    across.unk00 = 2.0f * across.unk00;
    across.unk04 = 2.0f * across.unk04;
    across.unk08 = 2.0f * across.unk08;
    rise.unk00 = 2.0f * rise.unk00;
    rise.unk04 = 2.0f * rise.unk04;
    rise.unk08 = 2.0f * rise.unk08;
    corners[0] = probe;
    probe.unk00 = probe.unk00 - across.unk00;
    probe.unk04 = probe.unk04 - across.unk04;
    probe.unk08 = probe.unk08 - across.unk08;
    corners[1] = probe;
    probe.unk00 = probe.unk00 - rise.unk00;
    probe.unk04 = probe.unk04 - rise.unk04;
    probe.unk08 = probe.unk08 - rise.unk08;
    corners[2] = probe;
    probe.unk00 = probe.unk00 + across.unk00;
    probe.unk04 = probe.unk04 + across.unk04;
    probe.unk08 = probe.unk08 + across.unk08;
    corners[3] = probe;
    k = 0;
    while (k < 4) {
        point = &corners[k];
        probe.unk00 = point->unk00 - shift.unk00;
        probe.unk04 = point->unk04 - shift.unk04;
        probe.unk08 = point->unk08 - shift.unk08;
        point->unk00 = shift.unk00 + world->unk30.unk00;
        point->unk04 = shift.unk04 + world->unk30.unk04;
        point->unk08 = shift.unk08 + world->unk30.unk08;
        point->unk00 += probe.unk00 * arg0->unk80;
        point->unk04 += probe.unk04 * arg0->unk80;
        point->unk08 += probe.unk08 * arg0->unk80;
        point = &corners[k + 4];
        point->unk00 = shift.unk00 + world->unk30.unk00;
        point->unk04 = shift.unk04 + world->unk30.unk04;
        point->unk08 = shift.unk08 + world->unk30.unk08;
        point->unk00 += probe.unk00 * arg0->unk84;
        point->unk04 += probe.unk04 * arg0->unk84;
        point->unk08 += probe.unk08 * arg0->unk84;
        k++;
    }
    planes[0].unk00 = world->unk20;
    planes[0].unk0C = corners[4].unk00 * world->unk20.unk00 + corners[4].unk04 * world->unk20.unk04 +
                      corners[4].unk08 * world->unk20.unk08;
    planes[0].unk10 = (*(int *)&planes[0].unk00.unk00 >> 31) + 1;
    planes[0].unk11 = (*(int *)&planes[0].unk00.unk04 >> 31) + 1;
    planes[0].unk12 = (*(int *)&planes[0].unk00.unk08 >> 31) + 1;
    planes[1].unk00.unk00 = -planes[0].unk00.unk00;
    planes[1].unk00.unk04 = -planes[0].unk00.unk04;
    planes[1].unk00.unk08 = -planes[0].unk00.unk08;
    planes[1].unk0C = corners[0].unk00 * planes[1].unk00.unk00 + corners[0].unk04 * planes[1].unk00.unk04 +
                      corners[0].unk08 * planes[1].unk00.unk08;
    planes[1].unk10 = (*(int *)&planes[1].unk00.unk00 >> 31) + 1;
    planes[1].unk11 = (*(int *)&planes[1].unk00.unk04 >> 31) + 1;
    planes[1].unk12 = (*(int *)&planes[1].unk00.unk08 >> 31) + 1;
    probe.unk00 = corners[1].unk00 - corners[5].unk00;
    probe.unk04 = corners[1].unk04 - corners[5].unk04;
    probe.unk08 = corners[1].unk08 - corners[5].unk08;
    edge.unk00 = corners[6].unk00 - corners[5].unk00;
    edge.unk04 = corners[6].unk04 - corners[5].unk04;
    edge.unk08 = corners[6].unk08 - corners[5].unk08;
    planes[2].unk00.unk00 = probe.unk04 * edge.unk08 - probe.unk08 * edge.unk04;
    planes[2].unk00.unk04 = probe.unk08 * edge.unk00 - probe.unk00 * edge.unk08;
    planes[2].unk00.unk08 = probe.unk00 * edge.unk04 - probe.unk04 * edge.unk00;
    lenA = planes[2].unk00.unk00 * planes[2].unk00.unk00 + planes[2].unk00.unk04 * planes[2].unk00.unk04 +
           planes[2].unk00.unk08 * planes[2].unk00.unk08;
#ifdef GW_PLATFORM_GCN
    invLen = _rwInvSqrt(lenA);
#endif
#ifdef GW_PLATFORM_PS2
    invLen = fn_invSqrt(lenA);
#endif
    planes[2].unk00.unk00 = planes[2].unk00.unk00 * invLen;
    planes[2].unk00.unk04 = planes[2].unk00.unk04 * invLen;
    planes[2].unk00.unk08 = planes[2].unk00.unk08 * invLen;
    planes[2].unk0C = corners[1].unk00 * planes[2].unk00.unk00 + corners[1].unk04 * planes[2].unk00.unk04 +
                      corners[1].unk08 * planes[2].unk00.unk08;
    planes[2].unk10 = (*(int *)&planes[2].unk00.unk00 >> 31) + 1;
    planes[2].unk11 = (*(int *)&planes[2].unk00.unk04 >> 31) + 1;
    planes[2].unk12 = (*(int *)&planes[2].unk00.unk08 >> 31) + 1;
    edge.unk00 = corners[4].unk00 - corners[5].unk00;
    edge.unk04 = corners[4].unk04 - corners[5].unk04;
    edge.unk08 = corners[4].unk08 - corners[5].unk08;
    planes[3].unk00.unk00 = edge.unk04 * probe.unk08 - edge.unk08 * probe.unk04;
    planes[3].unk00.unk04 = edge.unk08 * probe.unk00 - edge.unk00 * probe.unk08;
    planes[3].unk00.unk08 = edge.unk00 * probe.unk04 - edge.unk04 * probe.unk00;
    lenB = planes[3].unk00.unk00 * planes[3].unk00.unk00 + planes[3].unk00.unk04 * planes[3].unk00.unk04 +
           planes[3].unk00.unk08 * planes[3].unk00.unk08;
#ifdef GW_PLATFORM_GCN
    invLen = _rwInvSqrt(lenB);
#endif
#ifdef GW_PLATFORM_PS2
    invLen = fn_invSqrt(lenB);
#endif
    planes[3].unk00.unk00 = planes[3].unk00.unk00 * invLen;
    planes[3].unk00.unk04 = planes[3].unk00.unk04 * invLen;
    planes[3].unk00.unk08 = planes[3].unk00.unk08 * invLen;
    planes[3].unk0C = corners[1].unk00 * planes[3].unk00.unk00 + corners[1].unk04 * planes[3].unk00.unk04 +
                      corners[1].unk08 * planes[3].unk00.unk08;
    planes[3].unk10 = (*(int *)&planes[3].unk00.unk00 >> 31) + 1;
    planes[3].unk11 = (*(int *)&planes[3].unk00.unk04 >> 31) + 1;
    planes[3].unk12 = (*(int *)&planes[3].unk00.unk08 >> 31) + 1;
    probe.unk00 = corners[3].unk00 - corners[7].unk00;
    probe.unk04 = corners[3].unk04 - corners[7].unk04;
    probe.unk08 = corners[3].unk08 - corners[7].unk08;
    edge.unk00 = corners[4].unk00 - corners[7].unk00;
    edge.unk04 = corners[4].unk04 - corners[7].unk04;
    edge.unk08 = corners[4].unk08 - corners[7].unk08;
    planes[4].unk00.unk00 = probe.unk04 * edge.unk08 - probe.unk08 * edge.unk04;
    planes[4].unk00.unk04 = probe.unk08 * edge.unk00 - probe.unk00 * edge.unk08;
    planes[4].unk00.unk08 = probe.unk00 * edge.unk04 - probe.unk04 * edge.unk00;
    lenC = planes[4].unk00.unk00 * planes[4].unk00.unk00 + planes[4].unk00.unk04 * planes[4].unk00.unk04 +
           planes[4].unk00.unk08 * planes[4].unk00.unk08;
#ifdef GW_PLATFORM_GCN
    invLen = _rwInvSqrt(lenC);
#endif
#ifdef GW_PLATFORM_PS2
    invLen = fn_invSqrt(lenC);
#endif
    planes[4].unk00.unk00 = planes[4].unk00.unk00 * invLen;
    planes[4].unk00.unk04 = planes[4].unk00.unk04 * invLen;
    planes[4].unk00.unk08 = planes[4].unk00.unk08 * invLen;
    planes[4].unk0C = corners[3].unk00 * planes[4].unk00.unk00 + corners[3].unk04 * planes[4].unk00.unk04 +
                      corners[3].unk08 * planes[4].unk00.unk08;
    planes[4].unk10 = (*(int *)&planes[4].unk00.unk00 >> 31) + 1;
    planes[4].unk11 = (*(int *)&planes[4].unk00.unk04 >> 31) + 1;
    planes[4].unk12 = (*(int *)&planes[4].unk00.unk08 >> 31) + 1;
    edge.unk00 = corners[6].unk00 - corners[7].unk00;
    edge.unk04 = corners[6].unk04 - corners[7].unk04;
    edge.unk08 = corners[6].unk08 - corners[7].unk08;
    planes[5].unk00.unk00 = edge.unk04 * probe.unk08 - edge.unk08 * probe.unk04;
    planes[5].unk00.unk04 = edge.unk08 * probe.unk00 - edge.unk00 * probe.unk08;
    planes[5].unk00.unk08 = edge.unk00 * probe.unk04 - edge.unk04 * probe.unk00;
    lenD = planes[5].unk00.unk00 * planes[5].unk00.unk00 + planes[5].unk00.unk04 * planes[5].unk00.unk04 +
           planes[5].unk00.unk08 * planes[5].unk00.unk08;
#ifdef GW_PLATFORM_GCN
    invLen = _rwInvSqrt(lenD);
#endif
#ifdef GW_PLATFORM_PS2
    invLen = fn_invSqrt(lenD);
#endif
    planes[5].unk00.unk00 = planes[5].unk00.unk00 * invLen;
    planes[5].unk00.unk04 = planes[5].unk00.unk04 * invLen;
    planes[5].unk00.unk08 = planes[5].unk00.unk08 * invLen;
    planes[5].unk0C = corners[3].unk00 * planes[5].unk00.unk00 + corners[3].unk04 * planes[5].unk00.unk04 +
                      corners[3].unk08 * planes[5].unk00.unk08;
    planes[5].unk10 = (*(int *)&planes[5].unk00.unk00 >> 31) + 1;
    planes[5].unk11 = (*(int *)&planes[5].unk00.unk04 >> 31) + 1;
    planes[5].unk12 = (*(int *)&planes[5].unk00.unk08 >> 31) + 1;
}

static RWbacameraUnk04 *CameraBuildPerspViewMatrix(RWbacameraUnk04 *arg0)
{
    RWbavectorUnk03 *world;
    RWbavectorUnk03 *dest;
    float factor;
    RWbavectorUnk02 axis;

    world = &arg0->unk00.unk04->unk50;
    dest = &arg0->unk20;
    factor = arg0->unk70 * -0.5f;
    axis.unk00 = world->unk00.unk00 * factor;
    axis.unk04 = world->unk00.unk04 * factor;
    axis.unk08 = world->unk00.unk08 * factor;
    factor = 0.5f - factor * arg0->unk78;
    axis.unk00 = world->unk20.unk00 * factor + axis.unk00;
    axis.unk04 = world->unk20.unk04 * factor + axis.unk04;
    axis.unk08 = world->unk20.unk08 * factor + axis.unk08;
    dest->unk00.unk00 = axis.unk00;
    dest->unk10.unk00 = axis.unk04;
    dest->unk20.unk00 = axis.unk08;
    dest->unk30.unk00 = 0.5f - ((world->unk30.unk00 * axis.unk00 + world->unk30.unk04 * axis.unk04 +
                                 world->unk30.unk08 * axis.unk08) + factor);
    factor = arg0->unk74 * -0.5f;
    axis.unk00 = world->unk10.unk00 * factor;
    axis.unk04 = world->unk10.unk04 * factor;
    axis.unk08 = world->unk10.unk08 * factor;
    factor = 0.5f + factor * arg0->unk7C;
    axis.unk00 = world->unk20.unk00 * factor + axis.unk00;
    axis.unk04 = world->unk20.unk04 * factor + axis.unk04;
    axis.unk08 = world->unk20.unk08 * factor + axis.unk08;
    dest->unk00.unk04 = axis.unk00;
    dest->unk10.unk04 = axis.unk04;
    dest->unk20.unk04 = axis.unk08;
    dest->unk30.unk04 = 0.5f - ((world->unk30.unk00 * axis.unk00 + world->unk30.unk04 * axis.unk04 +
                                 world->unk30.unk08 * axis.unk08) + factor);
    dest->unk00.unk08 = world->unk20.unk00;
    dest->unk10.unk08 = world->unk20.unk04;
    dest->unk20.unk08 = world->unk20.unk08;
    dest->unk30.unk08 = -(world->unk30.unk00 * world->unk20.unk00 + world->unk30.unk04 * world->unk20.unk04 +
                          world->unk30.unk08 * world->unk20.unk08);
    RwMatrixOptimize(dest, 0);
    return arg0;
}

static void CameraBuildParallelClipPlanes(RWbacameraUnk04 *arg0)
{
    RWbavectorUnk02 *corners;
    RWbavectorUnk03 *world;
    RWbacameraUnk03 *planes;
    float halfWidth;
    float halfHeight;
    float nearSide;
    float farSide;
    float skewX;
    float skewY;
    float shift;
    float invLen;
    float lenA;
    float lenB;
    RWbavectorUnk02 probe;
    RWbavectorUnk02 edge;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    corners = arg0->unk124;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    corners = arg0->unk128;
#endif
    world = &arg0->unk00.unk04->unk50;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    planes = arg0->unk94;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    planes = arg0->unk98;
#endif
    halfWidth = arg0->unk68.unk00;
    halfHeight = arg0->unk68.unk04;
    nearSide = arg0->unk80;
    farSide = arg0->unk84;
    skewX = -arg0->unk78;
    skewY = arg0->unk7C;
    corners[0].unk08 = corners[1].unk08 = corners[2].unk08 = corners[3].unk08 = nearSide;
    corners[4].unk08 = corners[5].unk08 = corners[6].unk08 = corners[7].unk08 = farSide;
    shift = (1.0f - nearSide) * skewX;
    corners[0].unk00 = corners[3].unk00 = halfWidth + shift;
    corners[1].unk00 = corners[2].unk00 = -halfWidth + shift;
    shift = (1.0f - farSide) * skewX;
    corners[4].unk00 = corners[7].unk00 = halfWidth + shift;
    corners[5].unk00 = corners[6].unk00 = -halfWidth + shift;
    shift = (1.0f - nearSide) * skewY;
    corners[0].unk04 = corners[1].unk04 = halfHeight + shift;
    corners[2].unk04 = corners[3].unk04 = -halfHeight + shift;
    shift = (1.0f - farSide) * skewY;
    corners[4].unk04 = corners[5].unk04 = halfHeight + shift;
    corners[6].unk04 = corners[7].unk04 = -halfHeight + shift;
    RwV3dTransformPoints(corners, corners, 8, world);
    planes[0].unk00 = world->unk20;
    planes[0].unk0C = corners[4].unk00 * planes[0].unk00.unk00 + corners[4].unk04 * planes[0].unk00.unk04 +
                      corners[4].unk08 * planes[0].unk00.unk08;
    planes[0].unk10 = (*(int *)&planes[0].unk00.unk00 >> 31) + 1;
    planes[0].unk11 = (*(int *)&planes[0].unk00.unk04 >> 31) + 1;
    planes[0].unk12 = (*(int *)&planes[0].unk00.unk08 >> 31) + 1;
    planes[1].unk00.unk00 = -planes[0].unk00.unk00;
    planes[1].unk00.unk04 = -planes[0].unk00.unk04;
    planes[1].unk00.unk08 = -planes[0].unk00.unk08;
    planes[1].unk0C = corners[0].unk00 * planes[1].unk00.unk00 + corners[0].unk04 * planes[1].unk00.unk04 +
                      corners[0].unk08 * planes[1].unk00.unk08;
    planes[1].unk10 = (*(int *)&planes[1].unk00.unk00 >> 31) + 1;
    planes[1].unk11 = (*(int *)&planes[1].unk00.unk04 >> 31) + 1;
    planes[1].unk12 = (*(int *)&planes[1].unk00.unk08 >> 31) + 1;
    probe.unk00 = corners[1].unk00 - corners[5].unk00;
    probe.unk04 = corners[1].unk04 - corners[5].unk04;
    probe.unk08 = corners[1].unk08 - corners[5].unk08;
    edge.unk00 = corners[6].unk00 - corners[5].unk00;
    edge.unk04 = corners[6].unk04 - corners[5].unk04;
    edge.unk08 = corners[6].unk08 - corners[5].unk08;
    planes[2].unk00.unk00 = probe.unk04 * edge.unk08 - probe.unk08 * edge.unk04;
    planes[2].unk00.unk04 = probe.unk08 * edge.unk00 - probe.unk00 * edge.unk08;
    planes[2].unk00.unk08 = probe.unk00 * edge.unk04 - probe.unk04 * edge.unk00;
    lenA = planes[2].unk00.unk00 * planes[2].unk00.unk00 + planes[2].unk00.unk04 * planes[2].unk00.unk04 +
           planes[2].unk00.unk08 * planes[2].unk00.unk08;
#ifdef GW_PLATFORM_GCN
    invLen = _rwInvSqrt(lenA);
#endif
#ifdef GW_PLATFORM_PS2
    invLen = fn_invSqrt(lenA);
#endif
    planes[2].unk00.unk00 = planes[2].unk00.unk00 * invLen;
    planes[2].unk00.unk04 = planes[2].unk00.unk04 * invLen;
    planes[2].unk00.unk08 = planes[2].unk00.unk08 * invLen;
    planes[2].unk0C = corners[1].unk00 * planes[2].unk00.unk00 + corners[1].unk04 * planes[2].unk00.unk04 +
                      corners[1].unk08 * planes[2].unk00.unk08;
    planes[2].unk10 = (*(int *)&planes[2].unk00.unk00 >> 31) + 1;
    planes[2].unk11 = (*(int *)&planes[2].unk00.unk04 >> 31) + 1;
    planes[2].unk12 = (*(int *)&planes[2].unk00.unk08 >> 31) + 1;
    edge.unk00 = corners[4].unk00 - corners[5].unk00;
    edge.unk04 = corners[4].unk04 - corners[5].unk04;
    edge.unk08 = corners[4].unk08 - corners[5].unk08;
    planes[3].unk00.unk00 = edge.unk04 * probe.unk08 - edge.unk08 * probe.unk04;
    planes[3].unk00.unk04 = edge.unk08 * probe.unk00 - edge.unk00 * probe.unk08;
    planes[3].unk00.unk08 = edge.unk00 * probe.unk04 - edge.unk04 * probe.unk00;
    lenB = planes[3].unk00.unk00 * planes[3].unk00.unk00 + planes[3].unk00.unk04 * planes[3].unk00.unk04 +
           planes[3].unk00.unk08 * planes[3].unk00.unk08;
#ifdef GW_PLATFORM_GCN
    invLen = _rwInvSqrt(lenB);
#endif
#ifdef GW_PLATFORM_PS2
    invLen = fn_invSqrt(lenB);
#endif
    planes[3].unk00.unk00 = planes[3].unk00.unk00 * invLen;
    planes[3].unk00.unk04 = planes[3].unk00.unk04 * invLen;
    planes[3].unk00.unk08 = planes[3].unk00.unk08 * invLen;
    planes[3].unk0C = corners[1].unk00 * planes[3].unk00.unk00 + corners[1].unk04 * planes[3].unk00.unk04 +
                      corners[1].unk08 * planes[3].unk00.unk08;
    planes[3].unk10 = (*(int *)&planes[3].unk00.unk00 >> 31) + 1;
    planes[3].unk11 = (*(int *)&planes[3].unk00.unk04 >> 31) + 1;
    planes[3].unk12 = (*(int *)&planes[3].unk00.unk08 >> 31) + 1;
    planes[4].unk00.unk00 = -planes[2].unk00.unk00;
    planes[4].unk00.unk04 = -planes[2].unk00.unk04;
    planes[4].unk00.unk08 = -planes[2].unk00.unk08;
    planes[4].unk0C = corners[3].unk00 * planes[4].unk00.unk00 + corners[3].unk04 * planes[4].unk00.unk04 +
                      corners[3].unk08 * planes[4].unk00.unk08;
    planes[4].unk10 = (*(int *)&planes[4].unk00.unk00 >> 31) + 1;
    planes[4].unk11 = (*(int *)&planes[4].unk00.unk04 >> 31) + 1;
    planes[4].unk12 = (*(int *)&planes[4].unk00.unk08 >> 31) + 1;
    planes[5].unk00.unk00 = -planes[3].unk00.unk00;
    planes[5].unk00.unk04 = -planes[3].unk00.unk04;
    planes[5].unk00.unk08 = -planes[3].unk00.unk08;
    planes[5].unk0C = corners[3].unk00 * planes[5].unk00.unk00 + corners[3].unk04 * planes[5].unk00.unk04 +
                      corners[3].unk08 * planes[5].unk00.unk08;
    planes[5].unk10 = (*(int *)&planes[5].unk00.unk00 >> 31) + 1;
    planes[5].unk11 = (*(int *)&planes[5].unk00.unk04 >> 31) + 1;
    planes[5].unk12 = (*(int *)&planes[5].unk00.unk08 >> 31) + 1;
}

static RWbacameraUnk04 *CameraBuildParallelViewMatrix(RWbacameraUnk04 *arg0)
{
    RWbavectorUnk03 *world;
    RWbavectorUnk03 *dest;
    float factor;
    RWbavectorUnk02 axis;

    world = &arg0->unk00.unk04->unk50;
    dest = &arg0->unk20;
    factor = arg0->unk70 * -0.5f;
    axis.unk00 = world->unk00.unk00 * factor;
    axis.unk04 = world->unk00.unk04 * factor;
    axis.unk08 = world->unk00.unk08 * factor;
    factor = -(factor * arg0->unk78);
    axis.unk00 = world->unk20.unk00 * factor + axis.unk00;
    axis.unk04 = world->unk20.unk04 * factor + axis.unk04;
    axis.unk08 = world->unk20.unk08 * factor + axis.unk08;
    dest->unk00.unk00 = axis.unk00;
    dest->unk10.unk00 = axis.unk04;
    dest->unk20.unk00 = axis.unk08;
    dest->unk30.unk00 = 0.5f - ((world->unk30.unk00 * axis.unk00 + world->unk30.unk04 * axis.unk04 +
                                 world->unk30.unk08 * axis.unk08) + factor);
    factor = arg0->unk74 * -0.5f;
    axis.unk00 = world->unk10.unk00 * factor;
    axis.unk04 = world->unk10.unk04 * factor;
    axis.unk08 = world->unk10.unk08 * factor;
    factor = factor * arg0->unk7C;
    axis.unk00 = world->unk20.unk00 * factor + axis.unk00;
    axis.unk04 = world->unk20.unk04 * factor + axis.unk04;
    axis.unk08 = world->unk20.unk08 * factor + axis.unk08;
    dest->unk00.unk04 = axis.unk00;
    dest->unk10.unk04 = axis.unk04;
    dest->unk20.unk04 = axis.unk08;
    dest->unk30.unk04 = 0.5f - ((world->unk30.unk00 * axis.unk00 + world->unk30.unk04 * axis.unk04 +
                                 world->unk30.unk08 * axis.unk08) + factor);
    dest->unk00.unk08 = world->unk20.unk00;
    dest->unk10.unk08 = world->unk20.unk04;
    dest->unk20.unk08 = world->unk20.unk08;
    dest->unk30.unk08 = -(world->unk30.unk00 * world->unk20.unk00 + world->unk30.unk04 * world->unk20.unk04 +
                          world->unk30.unk08 * world->unk20.unk08);
    RwMatrixOptimize(dest, 0);
    return arg0;
}

static void *CameraSync(void *arg0)
{
    RWbacameraUnk04 *synced = arg0;

    if (synced->unk14 == 1) {
        CameraBuildPerspViewMatrix(synced);
        CameraBuildPerspClipPlanes(synced);
    } else {
        CameraBuildParallelViewMatrix(synced);
        CameraBuildParallelClipPlanes(synced);
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RwBBoxCalculate(&synced->unk10C, (RWbabboxUnk01 *)synced->unk124, 8);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RwBBoxCalculate(&synced->unk110, (RWbabboxUnk01 *)synced->unk128, 8);
#endif
    return arg0;
}

static RWbacameraUnk04 *CameraEndUpdate(RWbacameraUnk04 *arg0)
{
    RWCBDeviceTableEntry slot;

    slot = ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk28;
    if (slot(0, arg0, 0) != 0) {
        ((RWbadeviceUnk06 *)RwEngineInstance)->unk00 = 0;
        return arg0;
    } else {
        return 0;
    }
}

static RWbacameraUnk04 *CameraBeginUpdate(RWbacameraUnk04 *arg0)
{
    RWCBDeviceTableEntry slot;

    ((RWbadeviceUnk06 *)RwEngineInstance)->unk00 = arg0;
    _rwFrameSyncDirty();
    slot = ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk04;
    if (slot(0, arg0, 0) != 0) {
        _rwPipeInitForCamera(arg0);
        return arg0;
    } else {
        return 0;
    }
}

void *_rwCameraClose(void *arg0, int arg1, int arg2)
{
    if (((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00 != 0) {
        RwFreeListDestroy(((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00);
        ((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00 = 0;
    }
    cameraModule.unk04 -= 1;
    return arg0;
}

void *_rwCameraOpen(void *arg0, int arg1, int arg2)
{
    cameraModule.unk00 = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00 =
        RwFreeListCreateAndPreallocateSpace(cameraTKList.unk00, _rwCameraFreeListBlockSize, stkFreeListAlign,
                                            _rwCameraFreeListPreallocBlocks, &_rwCameraFreeList, 0x40005);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00 =
        RwFreeListCreate(cameraTKList.unk00, 4, stkFreeListAlign);
#endif
    if (((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00 == 0) {
        return 0;
    }
    cameraModule.unk04 += 1;
    return arg0;
}

RWbacameraUnk04 *RwCameraEndUpdate(RWbacameraUnk04 *arg0)
{
    RWbacameraUnk04 *updated = arg0->unk1C(arg0);

    return updated;
}

RWbacameraUnk04 *RwCameraBeginUpdate(RWbacameraUnk04 *arg0)
{
    RWbacameraUnk04 *updated = arg0->unk18(arg0);

    return updated;
}

RWbacameraUnk04 *RwCameraSetNearClipPlane(RWbacameraUnk04 *arg0, float arg1)
{
    RWbaframeUnk00 *attached;

    arg0->unk80 = arg1;
    CameraUpdateZShiftScale(arg0);
    attached = arg0->unk00.unk04;
    if (attached != 0) {
        RwFrameUpdateObjects(attached);
    }
    return arg0;
}

RWbacameraUnk04 *RwCameraSetFarClipPlane(RWbacameraUnk04 *arg0, float arg1)
{
    RWbaframeUnk00 *attached;

    arg0->unk84 = arg1;
    CameraUpdateZShiftScale(arg0);
    attached = arg0->unk00.unk04;
    if (attached != 0) {
        RwFrameUpdateObjects(attached);
    }
    return arg0;
}

int RwCameraFrustumTestSphere(RWbacameraUnk04 *arg0, RWbacameraUnk05 *arg1)
{
    RWbacameraUnk03 *face;
    int count;
    int verdict;
    float side;

    verdict = 2;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    face = arg0->unk94;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    face = arg0->unk98;
#endif
    count = 6;
    while (count--) {
        side = arg1->unk00.unk00 * face->unk00.unk00 + arg1->unk00.unk04 * face->unk00.unk04 +
               arg1->unk00.unk08 * face->unk00.unk08;
        side = side - face->unk0C;
        if (side > arg1->unk0C) {
            return 0;
        } else if (side > -arg1->unk0C) {
            verdict = 1;
        }
        face += 1;
    }
    return verdict;
}

RWbacameraUnk04 *RwCameraClear(RWbacameraUnk04 *arg0, void *arg1, int arg2)
{
    RWCBDeviceTableEntry slot;

    slot = ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk54;
    if (slot(arg0, arg1, arg2) != 0) {
        return arg0;
    } else {
        return 0;
    }
}

RWbacameraUnk04 *RwCameraShowRaster(RWbacameraUnk04 *arg0, void *arg1, int arg2)
{
    if (RwRasterShowRaster(arg0->unk60, arg1, arg2) != 0) {
        return arg0;
    } else {
        return 0;
    }
}

RWbacameraUnk04 *RwCameraSetProjection(RWbacameraUnk04 *arg0, int arg1)
{
    RWbaframeUnk00 *attached;
    RWbaerrUnk01 err;

    switch (arg1) {
    case 2:
    case 1:
        arg0->unk14 = arg1;
        attached = arg0->unk00.unk04;
        if (attached != 0) {
            RwFrameUpdateObjects(attached);
        }
        CameraUpdateZShiftScale(arg0);
        return arg0;
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000003, "Invalid projection type specified");
        RwErrorSet(&err);
        return 0;
    }
}

RWbacameraUnk04 *RwCameraSetViewWindow(RWbacameraUnk04 *arg0, RWbacameraUnk02 *arg1)
{
    RWbaframeUnk00 *attached;

    arg0->unk68 = *arg1;
    arg0->unk70 = 1.0f / arg0->unk68.unk00;
    arg0->unk74 = 1.0f / arg0->unk68.unk04;
    attached = arg0->unk00.unk04;
    if (attached != 0) {
        RwFrameUpdateObjects(attached);
    }
    return arg0;
}

int RwCameraRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int offset = _rwPluginRegistryAddPlugin(&cameraTKList, arg0, arg1, arg2, arg3, arg4);

    return offset;
}

int RwCameraDestroy(RWbacameraUnk04 *arg0)
{
    _rwPluginRegistryDeInitObject(&cameraTKList, arg0);
    _rwObjectHasFrameReleaseFrame(arg0);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
        ((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00, arg0);
    return 1;
}

RWbacameraUnk04 *RwCameraCreate(void)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbacameraUnk04 *created = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00, 0x30005);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbacameraUnk04 *created = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbacameraUnk01 *)&RwEngineInstance[cameraModule.unk00])->unk00);
#endif

    if (created == 0) {
        return 0;
    }
    created->unk00.unk00[0] = 4;
    created->unk00.unk00[1] = 0;
    created->unk00.unk00[2] = 0;
    created->unk00.unk00[3] = 0;
    created->unk00.unk04 = 0;
    created->unk00.unk10 = CameraSync;
    created->unk18 = CameraBeginUpdate;
    created->unk1C = CameraEndUpdate;
    created->unk68.unk00 = created->unk68.unk04 = 1.0f;
    created->unk70 = created->unk74 = 1.0f;
    created->unk78 = created->unk7C = 0.0f;
    created->unk80 = 0.05f;
    created->unk84 = 10.0f;
    created->unk88 = 5.0f;
    created->unk60 = 0;
    created->unk64 = 0;
    created->unk14 = 1;
    CameraUpdateZShiftScale(created);
    created->unk20.unk0C = 0;
    _rwPluginRegistryInitObject(&cameraTKList, created);
    return created;
}
