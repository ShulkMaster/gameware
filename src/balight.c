#include "gameware/balight.h"
#include "gameware/badevice.h"
#include "gameware/baframe.h"
#include "gameware/bavector.h"
#include "gameware/version.h"

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
float cosf(float arg0);
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
double cos(double arg0);
#endif

static RWbatkregUnk00 lightTKList = {0x40, 0x40};
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static RWbamemoryUnk00 _rpLightFreeList;
static unsigned int _rpLightFreeListBlockSize = 0x20;
static unsigned int _rpLightFreeListPreallocBlocks = 1;
#endif
static RWbalightUnk00 lightModule;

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

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
static const float stkConeLimit = 1.57079637f;
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static const float stkConeLimit = 89.9999008f;
#endif

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_PS2)
static const float stkConeLimit = 3.14159274f;
#endif

static void LightTidyDestroyLight(void *arg0, void *arg1)
{
    RpLightDestroy(arg0);
}

static void *LightSync(void *arg0)
{
    return arg0;
}

RWbalightUnk03 *RpLightSetRadius(RWbalightUnk03 *arg0, float arg1)
{
    RWbaframeUnk00 *attached = arg0->unk00.unk04;

    arg0->unk14 = arg1;
    if (attached != 0) {
        RwFrameUpdateObjects(attached);
    }
    return arg0;
}

RWbalightUnk03 *RpLightSetColor(RWbalightUnk03 *arg0, RWbalightUnk02 *arg1)
{
    arg0->unk18 = *arg1;
    if (arg0->unk18.unk00 == arg0->unk18.unk04 && arg0->unk18.unk00 == arg0->unk18.unk08) {
        arg0->unk00.unk00[3] = 1;
    } else {
        arg0->unk00.unk00[3] = 0;
    }
    return arg0;
}

float RpLightGetConeAngle(RWbalightUnk03 *arg0)
{
    float span;
    float sq;
    float num;
    float den;
    float ratio;
    float root;
    float lead;
    float tail;
    float fix;
    float bits;
    float probe;
    int pattern;
    int mag;
    unsigned int low;
    unsigned int cut;

    span = 0.0f;
    span = -arg0->unk28;
    bits = span;
    pattern = *(int *)&bits;
    mag = pattern & 0x7FFFFFFF;
    if (mag >= 0x3F800000) {
        if (pattern > 0) {
            span = 0.0f;
        } else {
            span = 3.14159274f;
        }
    } else {
        if (mag < 0x3F000000) {
            if (mag <= 0x23000000) {
                span = 1.57079637f;
            } else {
                sq = span * span;
                num = sq * (sq * (sq * (sq * (sq * (sq * 3.47933092e-05f + 0.000791535014f) + -0.0400555357f) + 0.201212525f) + -0.325565815f) + 0.166666672f);
                den = sq * (sq * (sq * (sq * 0.077038154f + -0.68828398f) + 2.02094579f) + -2.40339494f) + 1.0f;
                ratio = num / den;
                span = 1.57079625f - (span - (7.54978942e-08f - span * ratio));
            }
        } else {
            if (pattern < 0) {
                sq = 0.5f * (span + 1.0f);
                num = sq * (sq * (sq * (sq * (sq * (sq * 3.47933092e-05f + 0.000791535014f) + -0.0400555357f) + 0.201212525f) + -0.325565815f) + 0.166666672f);
                den = sq * (sq * (sq * (sq * 0.077038154f + -0.68828398f) + 2.02094579f) + -2.40339494f) + 1.0f;
                root = _rwSqrt(sq);
                ratio = num / den;
                tail = ratio * root - 7.54978942e-08f;
                span = 3.1415925f - (root + tail) * 2.0f;
            } else {
                sq = 0.5f * (1.0f - span);
                root = _rwSqrt(sq);
                lead = root;
                probe = lead;
                low = *(unsigned int *)&probe;
                cut = low & 0xFFFFF000;
                lead = *(float *)&cut;
                fix = (sq - lead * lead) / (root + lead);
                num = sq * (sq * (sq * (sq * (sq * (sq * 3.47933092e-05f + 0.000791535014f) + -0.0400555357f) + 0.201212525f) + -0.325565815f) + 0.166666672f);
                den = sq * (sq * (sq * (sq * 0.077038154f + -0.68828398f) + 2.02094579f) + -2.40339494f) + 1.0f;
                ratio = num / den;
                tail = fix + ratio * root;
                span = (lead + tail) * 2.0f;
            }
        }
    }
    return span;
}

RWbalightUnk03 *RpLightSetConeAngle(RWbalightUnk03 *arg0, float arg1)
{
    float bound;

    if (arg1 < 0.0f || arg1 > stkConeLimit) {
        return 0;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    bound = -cosf(arg1);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    bound = -(float)cos(arg1);
#endif
    arg0->unk28 = bound;
    return arg0;
}

int RpLightRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                          RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int offset = _rwPluginRegistryAddPlugin(&lightTKList, arg0, arg1, arg2, arg3, arg4);

    return offset;
}

int RpLightDestroy(RWbalightUnk03 *arg0)
{
    _rwPluginRegistryDeInitObject(&lightTKList, arg0);
    _rwObjectHasFrameReleaseFrame(arg0);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
        ((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00, arg0);
    return 1;
}

RWbalightUnk03 *RpLightCreate(int arg0)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbalightUnk03 *created = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00, 0x30012);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbalightUnk03 *created = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00);
#endif

    if (created == 0) {
        return 0;
    }
    created->unk00.unk00[0] = 3;
    created->unk00.unk00[1] = arg0;
    created->unk00.unk00[2] = 0;
    created->unk00.unk00[3] = 0;
    created->unk00.unk04 = 0;
    created->unk00.unk10 = LightSync;
    created->unk14 = 0.0f;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    created->unk28 = 0.0f;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    created->unk28 = 1.0f;
#endif
    created->unk18.unk00 = 1.0f;
    created->unk18.unk04 = 1.0f;
    created->unk18.unk08 = 1.0f;
    created->unk18.unk0C = 1.0f;
    created->unk00.unk00[3] = 1;
    (void)(created->unk2C.unk00 = &created->unk2C, created->unk2C.unk04 = &created->unk2C);
    (void)(created->unk34.unk04 = 0, created->unk34.unk00 = 0);
    created->unk3C = ((RWbadeviceUnk03 *)&RwEngineInstance[stkEngineLightPass])->unk00 - 1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    (void)(created->unk00.unk00[2] = 3, created);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    created->unk00.unk00[2] = 3;
#endif
    _rwPluginRegistryInitObject(&lightTKList, created);
    return created;
}

void *_rpLightClose(void *arg0, int arg1, int arg2)
{
    RwFreeListForAllUsed(((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00, LightTidyDestroyLight, 0);
    RwFreeListDestroy(((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00);
    ((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00 = 0;
    lightModule.unk04 -= 1;
    return arg0;
}

void *_rpLightOpen(void *arg0, int arg1, int arg2)
{
    lightModule.unk00 = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00 =
        RwFreeListCreateAndPreallocateSpace(lightTKList.unk00, _rpLightFreeListBlockSize, stkFreeListAlign,
                                            _rpLightFreeListPreallocBlocks, &_rpLightFreeList, 0x40012);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00 = RwFreeListCreate(lightTKList.unk00, 0x14, 0);
#endif
    if (((RWbalightUnk01 *)&RwEngineInstance[lightModule.unk00])->unk00 != 0) {
        lightModule.unk04 += 1;
        return arg0;
    } else {
        return 0;
    }
}
