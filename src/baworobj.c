#include "gameware/baworobj.h"
#include "gameware/baclump.h"
#include "gameware/bacamera.h"
#include "gameware/badevice.h"
#include "gameware/babinwor.h"
#include "gameware/baerr.h"
#include "gameware/bageomet.h"
#include "gameware/balight.h"
#include "gameware/bamateri.h"
#include "gameware/bamemory.h"
#include "gameware/bamesh.h"
#include "gameware/bapipew.h"
#include "gameware/basector.h"
#include "gameware/batkreg.h"
#include "gameware/baworld.h"
#include "gameware/native.h"
#include "gameware/imports.h"

enum {
    stkTieSize = 0x18
};

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static RWbamemoryUnk00 _rpTieFreeList;
static RWbamemoryUnk00 _rpLightTieFreeList;
#endif
static int cameraExtOffset = 0;
static int atomicExtOffset = 0;
static int clumpExtOffset = 0;
static int lightExtOffset = 0;
static RWbaworobjUnk00 worldObjModule;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static unsigned int _rpTieFreeListBlockSize = 0x100;
static unsigned int _rpTieFreeListPreallocBlocks = 1;
static unsigned int _rpLightTieFreeListBlockSize = 0x20;
static unsigned int _rpLightTieFreeListPreallocBlocks = 1;
#endif

static void *WorldCameraSync(void *arg0);
static RWbaworldUnk00 *WorldSyncCamera(RWbaworldUnk00 *arg0, RWbacameraUnk04 *arg1);

static void *WorldObjectOpen(void *arg0, int arg1, int arg2)
{
    worldObjModule.unk00 = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00 = RwFreeListCreateAndPreallocateSpace(
        stkTieSize, _rpTieFreeListBlockSize, 4, _rpTieFreeListPreallocBlocks, &_rpTieFreeList, 0x40507);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00 = RwFreeListCreate(stkTieSize, 4, 0);
#endif
    if (((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00 == 0) {
        return 0;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04 = RwFreeListCreateAndPreallocateSpace(
        stkTieSize, _rpLightTieFreeListBlockSize, 4, _rpLightTieFreeListPreallocBlocks, &_rpLightTieFreeList, 0x40507);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04 = RwFreeListCreate(stkTieSize, 4, 0);
#endif
    if (((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04 == 0) {
        RwFreeListDestroy(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00);
        ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00 = 0;
        return 0;
    }
    ((RWbadeviceUnk06 *)RwEngineInstance)->unk08 = 1;
    ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk08 = 0;
    worldObjModule.unk04 += 1;
    return arg0;
}

static void *WorldObjectClose(void *arg0, int arg1, int arg2)
{
    if (((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04 != 0) {
        RwFreeListDestroy(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04);
        ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04 = 0;
    }
    if (((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00 != 0) {
        RwFreeListDestroy(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00);
        ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00 = 0;
    }
    worldObjModule.unk04 -= 1;
    return arg0;
}

static int SectorsInFrustumDeinitialise(RWbaworobjUnk02 *arg0)
{
    if (arg0->unk00 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk00);
    }
    arg0->unk00 = 0;
    arg0->unk04 = 0;
    arg0->unk08 = 0;
    return 1;
}

static int SectorsInFrustumAddSpace(RWbaworobjUnk02 *arg0, int arg1)
{
    void *grown;
    unsigned int bytes;
    RWbaerrUnk01 err;

    bytes = (arg0->unk04 + arg1) * 4;
    if (arg0->unk00 != 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(arg0->unk00, bytes, 0x1030507);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(arg0->unk00, bytes);
#endif
    } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x1030507);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes);
#endif
    }
    if (grown != 0) {
        arg0->unk00 = grown;
        arg0->unk04 = arg0->unk04 + arg1;
        return 1;
    }
    err.unk00 = 2;
    err.unk04 = _rwerror(0x80000013, bytes);
    RwErrorSet(&err);
    return 0;
}

static RWbacameraUnk04 *WorldCameraBeginUpdate(RWbacameraUnk04 *arg0)
{
    RWbaworobjUnk03 *ext = (RWbaworobjUnk03 *)((char *)arg0 + cameraExtOffset);

    ((RWbadeviceUnk06 *)RwEngineInstance)->unk04 = ext->unk0C;
    ((RWbadeviceUnk06 *)RwEngineInstance)->unk08 += 1;
    return ext->unk10(arg0);
}

static RWbacameraUnk04 *WorldCameraEndUpdate(RWbacameraUnk04 *arg0)
{
    RWbaworobjUnk03 *ext;

    ext = (RWbaworobjUnk03 *)((char *)arg0 + cameraExtOffset);
    ((RWbadeviceUnk06 *)RwEngineInstance)->unk04 = 0;
    return ext->unk14(arg0);
}

static void *WorldCameraSync(void *arg0)
{
    RWbaworobjUnk03 *ext = (RWbaworobjUnk03 *)((char *)arg0 + cameraExtOffset);

    if (ext->unk18(arg0) != 0) {
        RWbacameraUnk04 *camera = arg0;
        RWbaworldUnk00 *world = ext->unk0C;

        if (world != 0) {
            RWCBDeviceTableEntry slot = ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk58;

            WorldSyncCamera(world, camera);
            slot(0, 0, world->unk0C == 1);
        }
        return arg0;
    } else {
        return 0;
    }
}

static void *WorldInitCameraExt(void *arg0, int arg1, int arg2)
{
    RWbaworobjUnk03 *ext = (RWbaworobjUnk03 *)((char *)arg0 + cameraExtOffset);
    RWbacameraUnk04 *camera = arg0;

    ext->unk00.unk00 = 0;
    ext->unk00.unk04 = 0;
    ext->unk00.unk08 = 0;
    ext->unk10 = camera->unk18;
    ext->unk14 = camera->unk1C;
    ext->unk18 = camera->unk00.unk10;
    camera->unk00.unk10 = WorldCameraSync;
    camera->unk18 = WorldCameraBeginUpdate;
    camera->unk1C = WorldCameraEndUpdate;
    ext->unk0C = 0;
    return arg0;
}

static void *WorldCopyCameraExt(void *arg0, void *arg1, int arg2, int arg3)
{
    RWbaworobjUnk03 *dstExt = (RWbaworobjUnk03 *)((char *)arg0 + cameraExtOffset);
    RWbaworobjUnk03 *srcExt = (RWbaworobjUnk03 *)((char *)arg1 + cameraExtOffset);

    dstExt->unk00.unk00 = 0;
    dstExt->unk00.unk04 = 0;
    dstExt->unk00.unk08 = 0;
    if (srcExt->unk0C != 0) {
        RpWorldAddCamera(srcExt->unk0C, arg0);
    }
    return arg0;
}

static void *WorldDeInitCameraExt(void *arg0, int arg1, int arg2)
{
    RWbaworobjUnk03 *ext = (RWbaworobjUnk03 *)((char *)arg0 + cameraExtOffset);
    RWbacameraUnk04 *camera = arg0;

    SectorsInFrustumDeinitialise(&ext->unk00);
    camera->unk18 = ext->unk10;
    camera->unk1C = ext->unk14;
    camera->unk00.unk10 = ext->unk18;
    return arg0;
}

static inline void fn_unlink(RWbaframeUnk01 *arg0)
{
    RWbaframeUnk01 *prev;

    arg0->unk04->unk00 = arg0->unk00;
    prev = arg0->unk04;
    arg0->unk00->unk04 = prev;
}

int _rpLightTieDestroy(RWbaframeUnk01 *arg0)
{
    fn_unlink(&((RWbaworobjUnk04 *)arg0)->unk0C);
    fn_unlink(&((RWbaworobjUnk04 *)arg0)->unk00);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
        ->unk14(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04, arg0);
    return 1;
}

int _rpTieDestroy(RWbaframeUnk01 *arg0)
{
    if (((RWbaworobjUnk04 *)arg0)->unk08 != 0 && ((RWbaworobjUnk04 *)arg0)->unk14 != 0) {
        fn_unlink(&((RWbaworobjUnk04 *)arg0)->unk0C);
        fn_unlink(&((RWbaworobjUnk04 *)arg0)->unk00);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
            ->unk14(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00, arg0);
    }
    return 1;
}

static void AtomicDestroyTies(RWbaclumpUnk00 *arg0)
{
    RWbaframeUnk01 *node;
    RWbaframeUnk01 *head;
    RWbaworobjUnk04 *tie;

    head = &arg0->unk64;
    node = arg0->unk64.unk00;
    while (node != head) {
        tie = (RWbaworobjUnk04 *)((char *)node - 0xC);
        node = node->unk00;
        _rpTieDestroy(&tie->unk00);
    }
}

static inline void fn_linkFirst(RWbaframeUnk01 *arg0, RWbaframeUnk01 *arg1)
{
    arg1->unk00 = arg0->unk00;
    arg1->unk04 = arg0;
    (void)(arg0->unk00->unk04 = arg1, arg0->unk00 = arg1);
}

static void WorldAttachAtomicSphere(RWbaworldUnk00 *arg0, RWbaclumpUnk00 *arg1)
{
    RWbaworldUnk02 *node;
    RWbacameraUnk05 *sphere;
    RWbavectorUnk02 inf;
    RWbavectorUnk02 sup;
    RWbaworldUnk02 *stack[64];
    int top;
    RWbaworobjUnk04 *tie;
    RWbaworldUnk02 *plane;

    top = 0;
    sphere = RpAtomicGetWorldBoundingSphere(arg1);
    inf = sphere->unk00;
    sup = inf;
    inf.unk00 -= sphere->unk0C;
    inf.unk04 -= sphere->unk0C;
    inf.unk08 -= sphere->unk0C;
    sup.unk00 += sphere->unk0C;
    sup.unk04 += sphere->unk0C;
    sup.unk08 += sphere->unk0C;
    node = arg0->unk1C;
    do {
        if (node->unk00 < 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            tie = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                      ->unk10(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00, 0x30507);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            tie = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                      ->unk10(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk00);
#endif
            tie->unk14 = (RWbasectorUnk01 *)node;
            tie->unk08 = arg1;
            fn_linkFirst(&((RWbasectorUnk01 *)node)->unk38, &tie->unk00);
            fn_linkFirst(&arg1->unk64, &tie->unk0C);
            node = stack[top--];
        } else {
            plane = node;
            if (*(float *)((char *)&inf + node->unk00) < plane->unk10) {
                node = plane->unk08;
                if (plane->unk14 < *(float *)((char *)&sup + plane->unk00)) {
                    stack[++top] = plane->unk0C;
                }
            } else if (plane->unk14 < *(float *)((char *)&sup + plane->unk00)) {
                node = plane->unk0C;
            } else {
                node = stack[top--];
            }
        }
    } while (top >= 0);
}

static void *WorldAtomicSync(void *arg0)
{
    RWbaclumpUnk00 *atomic = arg0;
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg0 + atomicExtOffset);

    if (ext->unk04(arg0) != 0) {
        RWbaworldUnk00 *world = ext->unk00;

        if (world != 0) {
            AtomicDestroyTies(atomic);
            WorldAttachAtomicSphere(world, atomic);
        }
        return arg0;
    }
    return 0;
}

static void *WorldInitAtomicExt(void *arg0, int arg1, int arg2)
{
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg0 + atomicExtOffset);
    RWbaclumpUnk00 *atomic = arg0;

    ext->unk00 = 0;
    atomic->unk60 = ((RWbadeviceUnk06 *)RwEngineInstance)->unk08 - 1;
    ext->unk04 = atomic->unk10;
    atomic->unk10 = WorldAtomicSync;
    return arg0;
}

static void *WorldCopyAtomicExt(void *arg0, void *arg1, int arg2, int arg3)
{
    return arg0;
}

static void *WorldDeInitAtomicExt(void *arg0, int arg1, int arg2)
{
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg0 + atomicExtOffset);
    RWbaclumpUnk00 *atomic = arg0;

    AtomicDestroyTies(atomic);
    atomic->unk10 = ext->unk04;
    return arg0;
}

static void *WorldInitClumpExt(void *arg0, int arg1, int arg2)
{
    RWbaworobjUnk06 *ext = (RWbaworobjUnk06 *)((char *)arg0 + clumpExtOffset);

    ext->unk00 = 0;
    ext->unk04 = ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk08;
    return arg0;
}

static void *WorldCopyClumpExt(void *arg0, void *arg1, int arg2, int arg3)
{
    RWbaworobjUnk06 *sourceExt;

    sourceExt = (RWbaworobjUnk06 *)((char *)arg1 + clumpExtOffset);
    if (sourceExt->unk00 != 0) {
        RpWorldAddClump(sourceExt->unk00, arg0);
    }
    return arg0;
}

static void *WorldDeInitClumpExt(void *arg0, int arg1, int arg2)
{
    return arg0;
}

static void LightDestroyTies(RWbalightUnk03 *arg0)
{
    RWbaframeUnk01 *link;
    RWbaframeUnk01 *end;

    link = arg0->unk2C.unk00;
    end = &arg0->unk2C;
    while (link != end) {
        RWbaworobjUnk04 *tie = (RWbaworobjUnk04 *)((char *)link - 0xC);

        link = link->unk00;
        _rpLightTieDestroy(&tie->unk00);
    }
}

static void *WorldLightSync(void *arg0)
{
    RWbaworobjUnk04 *tie;
    RWbaworldUnk02 *plane;
    RWbalightUnk03 *light = arg0;
    RWbaworldUnk02 *node;
    int top;
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)light + lightExtOffset);
    RWbaworldUnk00 *world;
    RWbaframeUnk00 *frame;
    int type;

    if (ext->unk04(arg0) != 0) {
        type = light->unk00.unk00[1];
        if (type < 0x80) {
            return arg0;
        }
        world = ext->unk00;
        frame = light->unk00.unk04;
        if (world != 0 && frame != 0) {
            RWbaworobjUnk07 box;
            RWbaworldUnk02 *stack[64];
            float radius;

            top = 0;
            radius = light->unk14;
            LightDestroyTies(light);
            box.unk0C = RwFrameGetLTM(frame)->unk30;
            box.unk00 = box.unk0C;
            box.unk00.unk00 += radius;
            box.unk00.unk04 += radius;
            box.unk00.unk08 += radius;
            box.unk0C.unk00 -= radius;
            box.unk0C.unk04 -= radius;
            box.unk0C.unk08 -= radius;
            node = world->unk1C;
            do {
                if (node->unk00 < 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                    tie = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                              ->unk10(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04, 0x30507);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                    tie = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                              ->unk10(((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk04);
#endif
                    tie->unk14 = (RWbasectorUnk01 *)node;
                    tie->unk08 = light;
                    fn_linkFirst(&((RWbasectorUnk01 *)node)->unk40, &tie->unk00);
                    fn_linkFirst(&light->unk2C, &tie->unk0C);
                    node = stack[top--];
                } else {
                    plane = node;
                    if (*(float *)((char *)&box.unk0C + node->unk00) < plane->unk10) {
                        node = plane->unk08;
                        if (plane->unk14 < *(float *)((char *)&box.unk00 + plane->unk00)) {
                            stack[++top] = plane->unk0C;
                        }
                    } else if (plane->unk14 < *(float *)((char *)&box.unk00 + plane->unk00)) {
                        node = plane->unk0C;
                    } else {
                        node = stack[top--];
                    }
                }
            } while (top >= 0);
        }
    } else {
        RWbaerrUnk01 err;

        err.unk00 = 2;
        err.unk04 = _rwerror(0x80000016);
        RwErrorSet(&err);
    }
    return arg0;
}

static void *WorldInitLightExt(void *arg0, int arg1, int arg2)
{
    RWbalightUnk03 *light = arg0;
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg0 + lightExtOffset);

    ext->unk00 = 0;
    ext->unk04 = light->unk00.unk10;
    light->unk00.unk10 = WorldLightSync;
    return arg0;
}

static void *WorldCopyLightExt(void *arg0, void *arg1, int arg2, int arg3)
{
    RWbaworobjUnk05 *srcExt = (RWbaworobjUnk05 *)((char *)arg1 + lightExtOffset);

    if (srcExt->unk00 != 0) {
        RpWorldAddLight(srcExt->unk00, arg0);
    }
    return arg0;
}

static void *WorldDeInitLightExt(void *arg0, int arg1, int arg2)
{
    RWbalightUnk03 *light = arg0;

    LightDestroyTies(light);
    return arg0;
}

static RWbaworldUnk00 *WorldSyncCamera(RWbaworldUnk00 *arg0, RWbacameraUnk04 *arg1)
{
    RWbaworldUnk02 *stack[64];
    RWbavectorUnk02 eye;
    RWbabboxUnk01 sup;
    RWbabboxUnk01 inf;
    RWbavectorUnk02 corner;
    int leaf;
    float side;
    float gapSup;
    float gapInf;
    RWbaworldUnk02 *node;
    RWbacameraUnk03 *planes;
    RWbaworldUnk02 *sector;
    RWbaworobjUnk03 *ext;
    int plane;
    int top;
    RWgeominstUnk00 *bounds;
    int found;
    int reversed;
    int outside;
    RWbasectorUnk01 *leafSector;
    int eyeFar;
    RWbaworldUnk02 *next;

    top = 0;
    found = 0;
    ext = (RWbaworobjUnk03 *)((char *)arg1 + cameraExtOffset);
    eye = RwFrameGetLTM(arg1->unk00.unk04)->unk30;
    sup = arg1->unk10C.unk0C;
    inf = arg1->unk10C.unk00;
    planes = arg1->unk94;
    reversed = arg0->unk0C == 2;
    sector = ext->unk0C->unk1C;
    while (1) {
        leaf = (unsigned int)sector->unk00 >> 31;
        if (leaf != 0) {
            leafSector = (RWbasectorUnk01 *)sector;
            bounds = &leafSector->unk48;
            (void)bounds;
            for (plane = 0; plane < 6; plane++) {
                corner.unk00 = bounds[planes[plane].unk10].unk00;
                corner.unk04 = bounds[planes[plane].unk11].unk04;
                corner.unk08 = bounds[planes[plane].unk12].unk08;
                side = corner.unk00 * planes[plane].unk00.unk00 + corner.unk04 * planes[plane].unk00.unk04 +
                       corner.unk08 * planes[plane].unk00.unk08 - planes[plane].unk0C;
                outside = *(int *)&side > 0;
                if (outside) {
                    break;
                }
            }
            if (!outside) {
                if (found >= ext->unk00.unk04) {
                    if (SectorsInFrustumAddSpace(&ext->unk00, 50) == 0) {
                        ext->unk00.unk08 = found;
                        return arg0;
                    }
                }
                ext->unk00.unk00[found++] = leafSector;
            }
            sector = stack[top--];
        } else {
            node = sector;
            gapSup = *(float *)((char *)&sup + sector->unk00) - node->unk10;
            gapInf = node->unk14 - *(float *)((char *)&inf + sector->unk00);
            if (*(int *)&gapSup < 0 && *(int *)&gapInf < 0) {
                eyeFar = *(float *)((char *)&eye + node->unk00) > node->unk04;
                if ((reversed && eyeFar) || (!reversed && !eyeFar)) {
                    sector = node->unk08;
                    stack[++top] = node->unk0C;
                } else {
                    sector = node->unk0C;
                    stack[++top] = node->unk08;
                }
            } else {
                if (*(int *)&gapSup < 0) {
                    next = node->unk08;
                } else {
                    next = node->unk0C;
                }
                sector = next;
            }
        }
        if (top < 0) {
            break;
        }
    }
    ext->unk00.unk08 = found;
    return arg0;
}

static RWbaclumpUnk00 *WorldAddClumpAtomic(RWbaclumpUnk00 *arg0, void *arg1)
{
    RpWorldAddAtomic(arg1, arg0);
    return arg0;
}

static RWbaclumpUnk00 *WorldRemoveClumpAtomic(RWbaclumpUnk00 *arg0, void *arg1)
{
    RWbaworldUnk00 *world = arg1;
    RWbaworobjUnk05 *atomicExt = (RWbaworobjUnk05 *)((char *)arg0 + atomicExtOffset);

    if (atomicExt != 0) {
        if (world == atomicExt->unk00) {
            RpWorldRemoveAtomic(world, arg0);
        }
    }
    return arg0;
}

static RWbalightUnk03 *WorldAddClumpLight(RWbalightUnk03 *arg0, void *arg1)
{
    RpWorldAddLight(arg1, arg0);
    return arg0;
}

static RWbalightUnk03 *WorldRemoveClumpLight(RWbalightUnk03 *arg0, void *arg1)
{
    RWbaworldUnk00 *world = arg1;
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg0 + lightExtOffset);

    if (ext != 0 && world == ext->unk00) {
        RpWorldRemoveLight(world, arg0);
    }
    return arg0;
}

static RWbacameraUnk04 *WorldAddClumpCamera(RWbacameraUnk04 *arg0, void *arg1)
{
    RpWorldAddCamera(arg1, arg0);
    return arg0;
}

static RWbacameraUnk04 *WorldRemoveClumpCamera(RWbacameraUnk04 *arg0, void *arg1)
{
    RWbaworldUnk00 *world = arg1;
    RWbaworobjUnk03 *ext = (RWbaworobjUnk03 *)((char *)arg0 + cameraExtOffset);

    if (ext != 0 && world == ext->unk0C) {
        RpWorldRemoveCamera(world, arg0);
    }
    return arg0;
}

static void *writeGeometryMesh(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbageometUnk00 *geometry = arg2;

    return _rpMeshWrite(geometry->unk54, geometry, arg0, &geometry->unk20);
}

static void *readGeometryMesh(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbageometUnk00 *geometry = arg2;

    geometry->unk54 = _rpMeshRead(arg0, geometry, &geometry->unk20);
    if (geometry->unk54 != 0) {
        return arg0;
    }
    return 0;
}

static int sizeGeometryMesh(void *arg0, int arg1, int arg2)
{
    RWbageometUnk00 *geometry = arg0;

    return _rpMeshSize(geometry->unk54, arg0);
}

static void *writeGeometryNative(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbageometUnk00 *geometry = arg2;

    return _rpGeometryNativeWrite(arg0, geometry);
}

static void *readGeometryNative(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbageometUnk00 *geometry = arg2;

    if (_rpGeometryNativeRead(arg0, geometry) != 0) {
        return arg0;
    }
    return 0;
}

static int sizeGeometryNative(void *arg0, int arg1, int arg2)
{
    RWbageometUnk00 *geometry = arg0;

    return _rpGeometryNativeSize(geometry);
}

static void *writeWorldSectorNative(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbasectorUnk01 *sector = arg2;

    (void)arg0;
    return _rpWorldSectorNativeWrite(arg0, sector);
}

static void *readWorldSectorNative(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbasectorUnk01 *sector = arg2;

    if (_rpWorldSectorNativeRead(arg0, sector) != 0) {
        return arg0;
    }
    return 0;
}

static int sizeWorldSectorNative(void *arg0, int arg1, int arg2)
{
    RWbasectorUnk01 *sector = arg0;

    return _rpWorldSectorNativeSize(sector);
}

static void *writeSectorMesh(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbasectorUnk01 *sector = arg2;
    RWbaworldUnk00 *world = RpWorldSectorGetWorld(sector);

    return _rpMeshWrite(sector->unk78, world, arg0, &world->unk10);
}

static void *readSectorMesh(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbasectorUnk01 *sector = arg2;
    RWbaworldUnk00 *world = RpWorldSectorGetWorld(sector);

    sector->unk78 = _rpMeshRead(arg0, world, &world->unk10);
    if (sector->unk78 != 0) {
        return arg0;
    }
    return 0;
}

static int sizeSectorMesh(void *arg0, int arg1, int arg2)
{
    RWbasectorUnk01 *sector = arg0;

    return _rpMeshSize(sector->unk78, (RWbameshUnk06 *)RpWorldSectorGetWorld(sector));
}

int _rpWorldObjRegisterExtensions(void)
{
    int offsets;

    offsets = RwEngineRegisterPlugin(12, 0x509, WorldObjectOpen, WorldObjectClose);
    cameraExtOffset = RwCameraRegisterPlugin(0x1C, 0x509, WorldInitCameraExt, WorldDeInitCameraExt, WorldCopyCameraExt);
    offsets |= cameraExtOffset;
    atomicExtOffset = RpAtomicRegisterPlugin(8, 0x509, WorldInitAtomicExt, WorldDeInitAtomicExt, WorldCopyAtomicExt);
    offsets |= atomicExtOffset;
    clumpExtOffset = RpClumpRegisterPlugin(8, 0x509, WorldInitClumpExt, WorldDeInitClumpExt, WorldCopyClumpExt);
    offsets |= clumpExtOffset;
    lightExtOffset = RpLightRegisterPlugin(8, 0x509, WorldInitLightExt, WorldDeInitLightExt, WorldCopyLightExt);
    offsets |= lightExtOffset;
    offsets |= RpGeometryRegisterPlugin(0, 0x50E, 0, 0, 0);
    offsets |= RpWorldSectorRegisterPlugin(0, 0x50E, 0, 0, 0);
    offsets |= RpGeometryRegisterPluginStream(0x50E, readGeometryMesh, writeGeometryMesh, sizeGeometryMesh);
    offsets |= RpWorldSectorRegisterPluginStream(0x50E, readSectorMesh, writeSectorMesh, sizeSectorMesh);
    offsets |= RpGeometryRegisterPlugin(0, 0x510, 0, 0, 0);
    offsets |= RpWorldSectorRegisterPlugin(0, 0x510, 0, 0, 0);
    offsets |= RpGeometryRegisterPluginStream(0x510, readGeometryNative, writeGeometryNative, sizeGeometryNative);
    offsets |= RpWorldSectorRegisterPluginStream(0x510, readWorldSectorNative, writeWorldSectorNative,
                                                 sizeWorldSectorNative);
    offsets |= RpAtomicRegisterPlugin(0, 0x1F, 0, 0, 0);
    offsets |= RpAtomicRegisterPluginStream(0x1F, _rpReadAtomicRights, _rpWriteAtomicRights, _rpSizeAtomicRights);
    offsets |= RpWorldRegisterPlugin(0, 0x1F, 0, 0, 0);
    offsets |= RpWorldRegisterPluginStream(0x1F, _rpReadWorldRights, _rpWriteWorldRights, _rpSizeWorldRights);
    offsets |= RpWorldSectorRegisterPlugin(0, 0x1F, 0, 0, 0);
    offsets |= RpWorldSectorRegisterPluginStream(0x1F, _rpReadSectRights, _rpWriteSectRights, _rpSizeSectRights);
    offsets |= RpMaterialRegisterPlugin(0, 0x1F, 0, 0, 0);
    offsets |= RpMaterialRegisterPluginStream(0x1F, _rpReadMaterialRights, _rpWriteMaterialRights,
                                              _rpSizeMaterialRights);
    if (offsets < 0) {
        return 0;
    }
    if (_rpWorldPipeAttach() == 0) {
        return 0;
    }
    return 1;
}

RWbaworldUnk00 *RpWorldAddCamera(RWbaworldUnk00 *arg0, RWbacameraUnk04 *arg1)
{
    RWbaworobjUnk03 *ext = (RWbaworobjUnk03 *)((char *)arg1 + cameraExtOffset);
    RWbaframeUnk00 *frame;

    ext = (RWbaworobjUnk03 *)((char *)arg1 + cameraExtOffset);
    frame = arg1->unk00.unk04;
    (void)frame;
    if (frame != 0) {
        RwFrameUpdateObjects(frame);
    }
    ext->unk0C = arg0;
    return arg0;
}

RWbaworldUnk00 *RpWorldRemoveCamera(RWbaworldUnk00 *arg0, RWbacameraUnk04 *arg1)
{
    RWbaworobjUnk03 *ext = (RWbaworobjUnk03 *)((char *)arg1 + cameraExtOffset);

    if (ext->unk0C != 0) {
        ext->unk0C = 0;
        ext->unk00.unk08 = 0;
        return arg0;
    }
    return 0;
}

RWbaworldUnk00 *RwCameraGetWorld(RWbacameraUnk04 *arg0)
{
    RWbaworobjUnk03 *slot = (RWbaworobjUnk03 *)((char *)arg0 + cameraExtOffset);

    return slot->unk0C;
}

RWbaworldUnk00 *RpWorldAddAtomic(RWbaworldUnk00 *arg0, RWbaclumpUnk00 *arg1)
{
    RWbaframeUnk00 *frame;
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg1 + atomicExtOffset);

    frame = arg1->unk04;
    if (frame != 0) {
        RwFrameUpdateObjects(frame);
    }
    ext->unk00 = arg0;
    return arg0;
}

RWbaworldUnk00 *RpWorldRemoveAtomic(RWbaworldUnk00 *arg0, RWbaclumpUnk00 *arg1)
{
    RWbaworobjUnk05 *owner = (RWbaworobjUnk05 *)((char *)arg1 + atomicExtOffset);

    if (arg1->unk14 != 0) {
        RwResourcesFreeResEntry(arg1->unk14);
    }
    AtomicDestroyTies(arg1);
    owner->unk00 = 0;
    return arg0;
}

RWbaworldUnk00 *RpAtomicGetWorld(RWbaclumpUnk00 *arg0)
{
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg0 + atomicExtOffset);

    return ext->unk00;
}

RWbaworldUnk00 *RpWorldAddClump(RWbaworldUnk00 *arg0, RWbaclumpUnk01 *arg1)
{
    RWbaframeUnk00 *frame = arg1->unk04;
    RWbaworobjUnk06 *joined = (RWbaworobjUnk06 *)((char *)arg1 + clumpExtOffset);

    fn_linkFirst(&arg0->unk2C, &arg1->unk20);
    arg0->unk24++;
    joined->unk00 = arg0;
    RpClumpForAllAtomics(arg1, WorldAddClumpAtomic, arg0);
    RpClumpForAllLights(arg1, WorldAddClumpLight, arg0);
    RpClumpForAllCameras(arg1, WorldAddClumpCamera, arg0);
    if (frame != 0) {
        RwMatrixOptimize(&frame->unk10, 0);
        RwFrameUpdateObjects(frame);
    }
    joined->unk04 = ((RWbaworobjUnk01 *)&RwEngineInstance[worldObjModule.unk00])->unk08;
    return arg0;
}

RWbaworldUnk00 *RpWorldRemoveClump(RWbaworldUnk00 *arg0, RWbaclumpUnk01 *arg1)
{
    RWbaworobjUnk06 *joined = (RWbaworobjUnk06 *)((char *)arg1 + clumpExtOffset);
    RWbaerrUnk01 err;

    if (joined->unk00 != 0) {
        joined->unk00->unk24--;
        if (&arg1->unk20 == joined->unk00->unk28) {
            joined->unk00->unk28 = arg1->unk20.unk00;
        }
        fn_unlink(&arg1->unk20);
        RpClumpForAllAtomics(arg1, WorldRemoveClumpAtomic, arg0);
        RpClumpForAllLights(arg1, WorldRemoveClumpLight, arg0);
        RpClumpForAllCameras(arg1, WorldRemoveClumpCamera, arg0);
        joined->unk00 = 0;
        return arg0;
    }
    err.unk00 = 2;
    err.unk04 = _rwerror(4);
    RwErrorSet(&err);
    return 0;
}

RWbaworldUnk00 *RpClumpGetWorld(RWbaclumpUnk01 *arg0)
{
    RWbaworobjUnk06 *ext = (RWbaworobjUnk06 *)((char *)arg0 + clumpExtOffset);

    return ext->unk00;
}

RWbaworldUnk00 *RpWorldAddLight(RWbaworldUnk00 *arg0, RWbalightUnk03 *arg1)
{
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg1 + lightExtOffset);

    (void)arg0;
    (void)arg0;
    ext->unk00 = arg0;
    if (arg1->unk00.unk00[1] < 0x80) {
        fn_linkFirst(&arg0->unk3C, &arg1->unk34);
    } else {
        RWbaframeUnk00 *frame = arg1->unk00.unk04;

        if (frame != 0) {
            RwFrameUpdateObjects(frame);
        }
        fn_linkFirst(&arg0->unk34, &arg1->unk34);
    }
    return arg0;
}

RWbaworldUnk00 *RpWorldRemoveLight(RWbaworldUnk00 *arg0, RWbalightUnk03 *arg1)
{
    RWbaworobjUnk05 *lightExt = (RWbaworobjUnk05 *)((char *)arg1 + lightExtOffset);

    lightExt->unk00 = 0;
    LightDestroyTies(arg1);
    fn_unlink(&arg1->unk34);
    return arg0;
}

RWbaworldUnk00 *RpLightGetWorld(RWbalightUnk03 *arg0)
{
    RWbaworobjUnk05 *ext = (RWbaworobjUnk05 *)((char *)arg0 + lightExtOffset);

    return ext->unk00;
}
