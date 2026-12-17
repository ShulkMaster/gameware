#include "gameware/baclump.h"
#include "gameware/baworobj.h"
#include "gameware/badevice.h"
#include "gameware/bapipe.h"
#include "gameware/batkbin.h"
#include "gameware/version.h"
#include "gameware/imports.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

RWbatkregUnk00 atomicTKList = {sizeof(RWbaclumpUnk00), sizeof(RWbaclumpUnk00)};
RWbatkregUnk00 clumpTKList = {sizeof(RWbaclumpUnk01), sizeof(RWbaclumpUnk01)};
static RWbamemoryUnk00 _rpAtomicFreeList;
static RWbamemoryUnk00 _rpClumpFreeList;
static RWbatkregUnk02 clumpModule;
unsigned int lastSeenRightsPluginId;
int lastSeenExtraData;
static int _rpClumpLightExtOffset;
static int _rpClumpCameraExtOffset;
static unsigned int _rpAtomicFreeListBlockSize = 0x80;
static unsigned int _rpAtomicFreeListPreallocBlocks = 1;
static unsigned int _rpClumpFreeListBlockSize = 0x80;
static unsigned int _rpClumpFreeListPreallocBlocks = 1;

static void ClumpTidyDestroyClump(void *arg0, void *arg1)
{
    RpClumpDestroy(arg0);
}

static void ClumpTidyDestroyAtomic(void *arg0, void *arg1)
{
    RpAtomicDestroy(arg0);
}

void *_rpReadAtomicRights(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    if (RwStreamReadInt32(arg0, (int *)&lastSeenRightsPluginId, 4) == 0) {
        return 0;
    }
    if (arg1 == 8 && RwStreamReadInt32(arg0, &lastSeenExtraData, 4) == 0) {
        return 0;
    }
    return arg0;
}

void *_rpWriteAtomicRights(void *stream, int binaryLength, void *object, int offset, int size)
{
    RWbaclumpUnk00 *atomic = object;

    if (RwStreamWriteInt32(stream, (const int *)&atomic->unk6C->unk2C, 4) == 0) {
        return 0;
    }
    if (RwStreamWriteInt32(stream, &atomic->unk6C->unk30, 4) == 0) {
        return 0;
    }
    return stream;
}

int _rpSizeAtomicRights(void *object, int offset, int size)
{
    RWbaclumpUnk00 *atomic = object;

    if (atomic->unk6C && atomic->unk6C->unk2C) {
        return 8;
    }
    return 0;
}

static RWbaclumpUnk00 *AtomicSync(RWbaclumpUnk00 *arg0)
{
    RWbaclumpUnk00 *atomic = arg0;
    int *flags = &atomic->unk4C.unk00;

    if ((*flags & 2) != 0) {
        _rpAtomicResyncInterpolatedSphere(atomic);
    }
    arg0->unk00.unk00[3] |= 1;
    return arg0;
}

RWbaclumpUnk00 *AtomicDefaultRenderCallBack(RWbaclumpUnk00 *atomic)
{
    RWp2coreUnk01 *pipeline = atomic->unk6C;
    if (pipeline == 0) {
        pipeline = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk3C;
    }
    if (RxPipelineExecute(pipeline, atomic, 1) != 0) {
        return atomic;
    }
    return 0;
}

RWbaclumpUnk02 *GeometryListDeinitialize(RWbaclumpUnk02 *list)
{
    int i = 0;

    while (i < list->unk04) {
        RpGeometryDestroy(list->unk00[i]);
        i++;
    }
    if (list->unk00) {
        ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(list->unk00);
        list->unk00 = 0;
    }
    return list;
}

static void *ClumpInitCameraExt(void *arg0, int arg1, int arg2)
{
    RWbaclumpUnk03 *ext = (RWbaclumpUnk03 *)((char *)arg0 + _rpClumpCameraExtOffset);

    (void)(ext->unk04.unk04 = 0, ext->unk04.unk00 = 0);
    ext->unk00 = 0;
    return arg0;
}

static void *ClumpDeInitCameraExt(void *arg0, int arg1, int arg2)
{
    return arg0;
}

static void *ClumpInitLightExt(void *light, int offset, int size)
{
    RWbaclumpUnk03 *ext = (RWbaclumpUnk03 *)((char *)light + _rpClumpLightExtOffset);

    (void)(ext->unk04.unk04 = 0, ext->unk04.unk00 = 0);
    ext->unk00 = 0;
    return light;
}

static void *ClumpDeInitLightExt(void *arg0, int arg1, int arg2)
{
    return arg0;
}

static RWbalightUnk03 *DestroyClumpLight(RWbalightUnk03 *light, void *data)
{
    RWbaclumpUnk03 *ext = (RWbaclumpUnk03 *)((char *)light + _rpClumpLightExtOffset);

    RpClumpRemoveLight(ext->unk00, light);
    RpLightDestroy(light);
    return light;
}

static RWbacameraUnk04 *DestroyClumpCamera(RWbacameraUnk04 *camera, void *data)
{
    RWbaclumpUnk01 **clumpSlot = (RWbaclumpUnk01 **)((char *)camera + _rpClumpCameraExtOffset);
    RpClumpRemoveCamera(*clumpSlot, camera);
    RwCameraDestroy(camera);
    return camera;
}

static RWbaclumpUnk01 *ClumpCallBack(RWbaclumpUnk01 *arg0, void *arg1)
{
    return arg0;
}

static RWbaclumpUnk00 *DestroyClumpAtomic(RWbaclumpUnk00 *atomic, void *data)
{
    RpAtomicDestroy(atomic);
    return atomic;
}

void _rpAtomicResyncInterpolatedSphere(RWbaclumpUnk00 *atomic)
{
    RWbageometUnk00 *geometry = atomic->unk18;
    if (geometry) {
        RWbaclumpUnk06 *interp = &atomic->unk4C;
        if (interp->unk04 == interp->unk06 || interp->unk04 >= geometry->unk18 || interp->unk06 >= geometry->unk18) {
            if (interp->unk04 >= geometry->unk18 || interp->unk06 >= geometry->unk18) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                atomic->unk1C = geometry->unk5C[0].unk04;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                atomic->unk1C = geometry->unk68[0].unk04;
#endif
            } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                atomic->unk1C = geometry->unk5C[interp->unk04].unk04;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                atomic->unk1C = geometry->unk68[interp->unk04].unk04;
#endif
            }
        } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            RWbageometUnk01 *start = &geometry->unk5C[interp->unk04];
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            RWbageometUnk01 *start = &geometry->unk68[interp->unk04];
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            RWbageometUnk01 *end = &geometry->unk5C[interp->unk06];
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            RWbageometUnk01 *end = &geometry->unk68[interp->unk06];
#endif
            float scale = interp->unk0C * interp->unk10;
            atomic->unk1C.unk0C = scale * (end->unk04.unk0C - start->unk04.unk0C) + start->unk04.unk0C;
            atomic->unk1C.unk00.unk00 = end->unk04.unk00.unk00 - start->unk04.unk00.unk00;
            atomic->unk1C.unk00.unk04 = end->unk04.unk00.unk04 - start->unk04.unk00.unk04;
            atomic->unk1C.unk00.unk08 = end->unk04.unk00.unk08 - start->unk04.unk00.unk08;
            atomic->unk1C.unk00.unk00 *= scale;
            atomic->unk1C.unk00.unk04 *= scale;
            atomic->unk1C.unk00.unk08 *= scale;
            atomic->unk1C.unk00.unk00 += start->unk04.unk00.unk00;
            atomic->unk1C.unk00.unk04 += start->unk04.unk00.unk04;
            atomic->unk1C.unk00.unk08 += start->unk04.unk00.unk08;
        }
        interp->unk00 &= ~2;
        atomic->unk00.unk00[3] |= 1;
    }
}

RWbavectorUnk04 *RpAtomicGetWorldBoundingSphere(RWbaclumpUnk00 *atomic)
{
    RWbaframeUnk00 *frame = atomic->unk00.unk04;
    if (atomic->unk4C.unk00 & 2) {
        _rpAtomicResyncInterpolatedSphere(atomic);
    }
    if (RwFrameDirty(frame) || (atomic->unk00.unk00[3] & 1)) {
        RWbavectorUnk03 *ltm = RwFrameGetLTM(frame);
        RwV3dTransformPoint(&atomic->unk2C.unk00, &atomic->unk1C.unk00, ltm);
        if ((ltm->unk0C & 3) != 3) {
            RWbavectorUnk02 *right = &ltm->unk00;
            RWbavectorUnk02 *up = &ltm->unk10;
            RWbavectorUnk02 *at = &ltm->unk20;
            float lengthRight = right->unk00 * right->unk00 + right->unk04 * right->unk04 + right->unk08 * right->unk08;
            float lengthUp = up->unk00 * up->unk00 + up->unk04 * up->unk04 + up->unk08 * up->unk08;
            float lengthAt = at->unk00 * at->unk00 + at->unk04 * at->unk04 + at->unk08 * at->unk08;
            float scale;
            float longest = lengthRight >= (lengthUp >= lengthAt ? lengthUp : lengthAt) ? lengthRight : (lengthUp >= lengthAt ? lengthUp : lengthAt);
#ifdef GW_PLATFORM_GCN
            scale = _rwSqrt(longest);
#endif
#ifdef GW_PLATFORM_PS2
            scale = sqrtf(longest);
#endif
            atomic->unk2C.unk0C = atomic->unk1C.unk0C * scale;
        } else {
            atomic->unk2C.unk0C = atomic->unk1C.unk0C;
        }
        atomic->unk00.unk00[3] &= ~1;
    }
    return &atomic->unk2C;
}

void *_rpClumpClose(void *arg0, int arg1, int arg2)
{
    RwFreeListForAllUsed(((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk04, ClumpTidyDestroyClump, 0);
    RwFreeListForAllUsed(((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00, ClumpTidyDestroyAtomic, 0);
    RwFreeListDestroy(((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00);
    RwFreeListDestroy(((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk04);
    ((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00 = 0;
    ((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk04 = 0;
    clumpModule.unk04 -= 1;
    return arg0;
}

void *_rpClumpOpen(void *arg0, int arg1, int arg2)
{
    clumpModule.unk00 = arg1;
    ((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00 =
        RwFreeListCreateAndPreallocateSpace(atomicTKList.unk00, _rpAtomicFreeListBlockSize, stkFreeListAlign,
                                            _rpAtomicFreeListPreallocBlocks, &_rpAtomicFreeList, 0x40010);
    if (((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00 != 0) {
        ((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk04 =
            RwFreeListCreateAndPreallocateSpace(clumpTKList.unk00, _rpClumpFreeListBlockSize, stkFreeListAlign,
                                                _rpClumpFreeListPreallocBlocks, &_rpClumpFreeList, 0x40014);
        if (((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk04 != 0) {
            clumpModule.unk04 += 1;
            return arg0;
        }
        RwFreeListDestroy(((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00);
        ((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00 = 0;
    }
    return 0;
}

int _rpClumpRegisterExtensions(void)
{
    _rpClumpCameraExtOffset =
        RwCameraRegisterPlugin(sizeof(RWbaclumpUnk03), 16, ClumpInitCameraExt, ClumpDeInitCameraExt, 0);
    if (_rpClumpCameraExtOffset < 0) {
        return 0;
    }
    _rpClumpLightExtOffset =
        RpLightRegisterPlugin(sizeof(RWbaclumpUnk03), 16, ClumpInitLightExt, ClumpDeInitLightExt, 0);
    if (_rpClumpLightExtOffset < 0) {
        return 0;
    }
    return 1;
}

RWbaclumpUnk01 *RpClumpRender(RWbaclumpUnk01 *arg0)
{
    RWbaclumpUnk01 *result = arg0;
    RWbamemoryUnk01 *link = arg0->unk08.unk00;
    RWbamemoryUnk01 *end = &arg0->unk08;

    while (link != end) {
        RWbaclumpUnk00 *atomic = (RWbaclumpUnk00 *)((char *)link - GW_OFFSETOF(RWbaclumpUnk00, unk40));

        if (((RWbatypehfUnk00 *)atomic)->unk00[2] & 4) {
            RwFrameGetLTM(((RWbatypehfUnk00 *)atomic)->unk04);
            if (atomic->unk48(atomic) == 0) {
                result = 0;
            }
        }
        link = link->unk00;
    }
    return result;
}

RWbaclumpUnk01 *RpClumpForAllAtomics(RWbaclumpUnk01 *clump, RWCBDestroyClumpAtomic callback, void *data)
{
    RWbamemoryUnk01 *link = clump->unk08.unk00;
    RWbamemoryUnk01 *terminator = &clump->unk08;
    while (link != terminator) {
        RWbamemoryUnk01 *next;
        RWbaclumpUnk00 *atomic;
        atomic = (RWbaclumpUnk00 *)((unsigned char *)link - GW_OFFSETOF(RWbaclumpUnk00, unk40));
        next = link->unk00;
        if (callback(atomic, data) == 0) {
            return clump;
        }
        link = next;
    }
    return clump;
}

RWbaclumpUnk01 *RpClumpForAllCameras(RWbaclumpUnk01 *arg0, RWCBDestroyClumpCamera arg1, void *arg2)
{
    RWbamemoryUnk01 *link;
    RWbamemoryUnk01 *end;
    RWbamemoryUnk01 *next;

    link = arg0->unk18.unk00;
    end = &arg0->unk18;
    for (; link != end; link = next) {
        RWbacameraUnk04 *camera =
            (RWbacameraUnk04 *)((unsigned char *)link - GW_OFFSETOF(RWbaclumpUnk03, unk04) - _rpClumpCameraExtOffset);
        next = link->unk00;
        if (arg1(camera, arg2) == 0) {
            return arg0;
        }
    }
    return arg0;
}

RWbaclumpUnk01 *RpClumpForAllLights(RWbaclumpUnk01 *clump, RWCBDestroyClumpLight callback, void *data)
{
    RWbamemoryUnk01 *node = clump->unk10.unk00;
    RWbamemoryUnk01 *end = &clump->unk10;
    RWbamemoryUnk01 *next;

    for (; node != end; node = next) {
        RWbalightUnk03 *light =
            (RWbalightUnk03 *)((unsigned char *)node - GW_OFFSETOF(RWbaclumpUnk03, unk04) - _rpClumpLightExtOffset);

        next = node->unk00;

        if (!callback(light, data)) {
            return clump;
        }
    }
    return clump;
}

RWbaclumpUnk00 *RpAtomicCreate(void)
{
    RWbaclumpUnk00 *atomic;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    atomic = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk10(
        ((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00, 0x30014);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    atomic = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk10(
        ((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00);
#endif

    if (atomic == 0) {
        return 0;
    }
    atomic->unk00.unk00[0] = 1;
    atomic->unk00.unk00[1] = 0;
    atomic->unk00.unk00[2] = 0;
    atomic->unk00.unk00[3] = 0;
    atomic->unk00.unk04 = 0;
    atomic->unk00.unk10 = (RWCBSync)AtomicSync;
    atomic->unk14 = 0;
    (void)(atomic->unk00.unk00[2] = 5, atomic);
    atomic->unk00.unk00[3] = 1;
    RpAtomicSetFrame(atomic, 0);
    atomic->unk18 = 0;
    atomic->unk1C.unk0C = 0.0f;
    atomic->unk1C.unk00.unk00 = 0.0f;
    atomic->unk1C.unk00.unk04 = 0.0f;
    atomic->unk1C.unk00.unk08 = 0.0f;
    atomic->unk2C.unk0C = 0.0f;
    atomic->unk2C.unk00.unk00 = 0.0f;
    atomic->unk2C.unk00.unk04 = 0.0f;
    atomic->unk2C.unk00.unk08 = 0.0f;
    atomic->unk48 = AtomicDefaultRenderCallBack;
    if (atomic->unk48 == 0) {
        atomic->unk48 = AtomicDefaultRenderCallBack;
    }
    atomic->unk4C.unk04 = 0;
    atomic->unk4C.unk06 = 0;
    atomic->unk4C.unk08 = 1.0f;
    atomic->unk4C.unk0C = 1.0f;
    atomic->unk4C.unk10 = 0.0f;
    atomic->unk4C.unk00 = 3;
    (void)(atomic->unk40.unk04 = 0, atomic->unk40.unk00 = 0);
    atomic->unk3C = 0;
    atomic->unk6C = 0;
    (void)(atomic->unk64.unk00 = &atomic->unk64, atomic->unk64.unk04 = &atomic->unk64);
    _rwPluginRegistryInitObject(&atomicTKList, atomic);
    return atomic;
}

RWbaclumpUnk00 *RpAtomicSetGeometry(RWbaclumpUnk00 *atomic, RWbageometUnk00 *geometry, unsigned int flags)
{
    RWbaframeUnk00 *frame;

    if (geometry != atomic->unk18) {
        if (geometry != 0) {
            _rpGeometryAddRef(geometry);
        }
        if (atomic->unk18 != 0) {
            RpGeometryDestroy(atomic->unk18);
        }
        atomic->unk18 = geometry;
        if (!(flags & 1)) {
            if (geometry != 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                atomic->unk1C = geometry->unk5C->unk04;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                atomic->unk1C = geometry->unk68->unk04;
#endif
            }
            frame = atomic->unk00.unk04;
            if (frame != 0) {
                if (RpAtomicGetWorld(atomic) != 0) {
                    RwFrameUpdateObjects(frame);
                }
            }
        }
    }
    return atomic;
}

int RpAtomicDestroy(RWbaclumpUnk00 *atomic)
{
    _rwPluginRegistryDeInitObject(&atomicTKList, atomic);
    if (atomic->unk14 != 0) {
        RwResourcesFreeResEntry(atomic->unk14);
    }
    RpAtomicSetGeometry(atomic, 0, 0);
    _rwObjectHasFrameReleaseFrame(atomic);
    ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk14(
        ((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk00, atomic);
    return 1;
}

void RpClumpSetCallBack(RWbaclumpUnk01 *arg0, RWCBClumpCallBack arg1)
{
    if (arg1 != 0) {
        arg0->unk28 = arg1;
    } else {
        arg0->unk28 = ClumpCallBack;
    }
}

RWbaclumpUnk01 *RpClumpCreate(void)
{
    RWbaclumpUnk01 *made;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk05 *)RwEngineInstance)
               ->unk134.unk10(((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk04, 0x30010);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk05 *)RwEngineInstance)
               ->unk134.unk10(((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk04);
#endif
    if (made == 0) {
        return made;
    }
    made->unk00[0] = 2;
    made->unk00[1] = 0;
    made->unk00[2] = 0;
    made->unk00[3] = 0;
    made->unk04 = 0;
    (void)(made->unk04 = 0, made);
    (void)(made->unk08.unk00 = &made->unk08, made->unk08.unk04 = &made->unk08);
    (void)(made->unk10.unk00 = &made->unk10, made->unk10.unk04 = &made->unk10);
    (void)(made->unk18.unk00 = &made->unk18, made->unk18.unk04 = &made->unk18);
    (void)(made->unk20.unk04 = 0, made->unk20.unk00 = 0);
    RpClumpSetCallBack(made, 0);
    _rwPluginRegistryInitObject(&clumpTKList, made);
    return made;
}

int RpClumpDestroy(RWbaclumpUnk01 *clump)
{
    RWbaframeUnk00 *frame;

    _rwPluginRegistryDeInitObject(&clumpTKList, clump);
    RpClumpForAllAtomics(clump, DestroyClumpAtomic, 0);
    RpClumpForAllLights(clump, DestroyClumpLight, 0);
    RpClumpForAllCameras(clump, DestroyClumpCamera, 0);
    frame = clump->unk04;
    if (frame != 0) {
        RwFrameDestroyHierarchy(frame);
    }
    ((RWbadeviceUnk05 *)RwEngineInstance)
        ->unk134.unk14(((RWbaclumpUnk05 *)&RwEngineInstance[clumpModule.unk00])->unk04, clump);
    return 1;
}

RWbaclumpUnk01 *RpClumpAddAtomic(RWbaclumpUnk01 *arg0, RWbaclumpUnk00 *arg1)
{
    (void)(arg1->unk40.unk00 = arg0->unk08.unk00, arg1->unk40.unk04 = &arg0->unk08,
           arg0->unk08.unk00->unk04 = &arg1->unk40, arg0->unk08.unk00 = &arg1->unk40);
    arg1->unk3C = arg0;
    return arg0;
}

RWbaclumpUnk01 *RpClumpRemoveLight(RWbaclumpUnk01 *clump, RWbalightUnk03 *light)
{
    RWbaclumpUnk03 *ext = (RWbaclumpUnk03 *)((unsigned char *)light + _rpClumpLightExtOffset);

    (void)(ext->unk04.unk04->unk00 = ext->unk04.unk00, ext->unk04.unk00->unk04 = ext->unk04.unk04);
    (void)(ext->unk04.unk04 = 0, ext->unk04.unk00 = 0);
    ext->unk00 = 0;
    return clump;
}

RWbaclumpUnk01 *RpClumpRemoveCamera(RWbaclumpUnk01 *arg0, RWbacameraUnk04 *arg1)
{
    RWbaclumpUnk03 *cameraExt = (RWbaclumpUnk03 *)((char *)arg1 + _rpClumpCameraExtOffset);

    (void)(cameraExt->unk04.unk04->unk00 = cameraExt->unk04.unk00,
           cameraExt->unk04.unk00->unk04 = cameraExt->unk04.unk04);
    (void)(cameraExt->unk04.unk04 = 0, cameraExt->unk04.unk00 = 0);
    cameraExt->unk00 = 0;
    return arg0;
}

int RpAtomicRegisterPlugin(int dataSize, unsigned int pluginId, RWCBPluginDefaultConstructor constructor,
                           RWCBPluginDefaultDestructor destructor, RWCBPluginDefaultCopy copier)
{
    int offset = _rwPluginRegistryAddPlugin(&atomicTKList, dataSize, pluginId, constructor, destructor, copier);

    return offset;
}

int RpClumpRegisterPlugin(int size, unsigned int pluginID, RWCBPluginDefaultConstructor constructor,
                          RWCBPluginDefaultDestructor destructor, RWCBPluginDefaultCopy copier)
{
    int pluginOffset;

    pluginOffset = _rwPluginRegistryAddPlugin(&clumpTKList, size, pluginID, constructor, destructor, copier);
    return pluginOffset;
}

int RpAtomicRegisterPluginStream(unsigned int pluginID, RWCBStreamRead readCB, RWCBStreamWrite writeCB,
                                 RWCBStreamSize getSizeCB)
{
    int offset = _rwPluginRegistryAddPluginStream(&atomicTKList, pluginID, readCB, writeCB, getSizeCB);
    return offset;
}

int RpAtomicSetStreamAlwaysCallBack(unsigned int arg0, RWCBSkinAtomicAlways arg1)
{
    int result = _rwPluginRegistryAddPlgnStrmlwysCB(&atomicTKList, arg0, arg1);
    return result;
}

int RpAtomicSetStreamRightsCallBack(unsigned int pluginID, RWCBSkinAtomicRights rightsCB)
{
    int result;

    result = _rwPluginRegistryAddPlgnStrmRightsCB(&atomicTKList, pluginID, rightsCB);
    return result;
}

int RpClumpRegisterPluginStream(unsigned int pluginId, RWCBStreamRead readCallBack, RWCBStreamWrite writeCallBack,
                                RWCBStreamSize getSizeCallBack)
{
    int offset = _rwPluginRegistryAddPluginStream(&clumpTKList, pluginId, readCallBack, writeCallBack,
                                                  getSizeCallBack);
    return offset;
}

int RpAtomicGetPluginOffset(unsigned int arg0)
{
    int found = _rwPluginRegistryGetPluginOffset(&atomicTKList, arg0);
    return found;
}

RWbaclumpUnk00 *RpAtomicSetFrame(RWbaclumpUnk00 *arg0, RWbaframeUnk00 *arg1)
{
    _rwObjectHasFrameSetFrame(arg0, arg1);
    arg0->unk00.unk00[3] |= 1;
    return arg0;
}
