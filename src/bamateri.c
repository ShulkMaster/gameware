#include "gameware/bamateri.h"
#include "gameware/babinary.h"
#include "gameware/babintex.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/bamemory.h"
#include "gameware/bastream.h"
#include "gameware/batkbin.h"
#include "gameware/version.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

static RWbatkregUnk00 materialTKList = {0x1C, 0x1C};
static RWbamateriUnk02 defaultSurfaceProperties = {1.0f, 1.0f, 1.0f};
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static RWbamemoryUnk00 _rpMaterialFreeList;
static unsigned int _rpMaterialFreeListBlockSize = 0x100;
static unsigned int _rpMaterialFreeListPreallocBlocks = 1;
#endif
static RWbamateriUnk03 materialModule;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static unsigned int lastSeenRightsPluginId;
static int lastSeenExtraData;
#endif

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void *_rpReadMaterialRights(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    if (RwStreamReadInt32(arg0, (int *)&lastSeenRightsPluginId, 4) == 0) {
        return 0;
    }
    if (arg1 == 8 && RwStreamReadInt32(arg0, &lastSeenExtraData, 4) == 0) {
        return 0;
    }
    return arg0;
}

void *_rpWriteMaterialRights(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbamateriUnk00 *owner = arg2;

    if (RwStreamWriteInt32(arg0, (const int *)&owner->unk08->unk2C, 4) == 0) {
        return 0;
    }
    if (RwStreamWriteInt32(arg0, &owner->unk08->unk30, 4) == 0) {
        return 0;
    }
    return arg0;
}

int _rpSizeMaterialRights(void *arg0, int arg1, int arg2)
{
    RWbamateriUnk00 *owner = arg0;

    if (owner->unk08 != 0) {
        if (owner->unk08->unk2C != 0) {
            return 8;
        }
    }
    return 0;
}

void _rpMaterialSetDefaultSurfaceProperties(RWbamateriUnk02 *arg0)
{
    if (arg0 == 0) {
        defaultSurfaceProperties.unk00 = 1.0f;
        defaultSurfaceProperties.unk08 = 1.0f;
        defaultSurfaceProperties.unk04 = 1.0f;
        return;
    }
    defaultSurfaceProperties = *arg0;
}
#endif

void *_rpMaterialOpen(void *arg0, int arg1, int arg2)
{
    materialModule.unk00 = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00 =
        RwFreeListCreateAndPreallocateSpace(materialTKList.unk00, _rpMaterialFreeListBlockSize, 4,
                                            _rpMaterialFreeListPreallocBlocks, &_rpMaterialFreeList, 0x40007);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00 = RwFreeListCreate(materialTKList.unk00, 20, 0);
#endif
    if (((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00 == 0) {
        return 0;
    }
    materialModule.unk04 += 1;
    return arg0;
}

void *_rpMaterialClose(void *arg0, int arg1, int arg2)
{
    if (((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00 != 0) {
        RwFreeListDestroy(((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00);
        ((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00 = 0;
    }
    materialModule.unk04 -= 1;
    return arg0;
}

RWbamateriUnk00 *RpMaterialCreate(void)
{
    RWbamateriUnk00 *made;
    RWbamateriUnk01 white;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00, 0x30007);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00);
#endif
    if (made == 0) {
        return 0;
    }
    made->unk18 = 1;
    white.unk00 = 0xFF;
    white.unk01 = 0xFF;
    white.unk02 = 0xFF;
    white.unk03 = 0xFF;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    (void)(made->unk04 = white, made);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made->unk04 = white;
#endif
    made->unk00 = 0;
    made->unk08 = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    (void)(made->unk0C = defaultSurfaceProperties, made);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made->unk0C = defaultSurfaceProperties;
#endif
    _rwPluginRegistryInitObject(&materialTKList, made);
    return made;
}

int RpMaterialDestroy(RWbamateriUnk00 *arg0)
{
    if (arg0->unk18 == 1) {
        _rwPluginRegistryDeInitObject(&materialTKList, arg0);
        RpMaterialSetTexture(arg0, 0);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
            ((RWbamateriUnk04 *)&RwEngineInstance[materialModule.unk00])->unk00, arg0);
    } else {
        arg0->unk18 -= 1;
    }
    return 1;
}

RWbamateriUnk00 *RpMaterialSetTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1)
{
    if (arg1 != 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        (void)(arg1->unk54 += 1, arg1);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        arg1->unk50 += 1;
#endif
    }
    if (arg0->unk00 != 0) {
        RwTextureDestroy(arg0->unk00);
    }
    arg0->unk00 = arg1;
    return arg0;
}

int RpMaterialRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                             RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int offset = _rwPluginRegistryAddPlugin(&materialTKList, arg0, arg1, arg2, arg3, arg4);
    return offset;
}

int RpMaterialRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2,
                                   RWCBStreamSize arg3)
{
    int offset = _rwPluginRegistryAddPluginStream(&materialTKList, arg0, arg1, arg2, arg3);
    return offset;
}

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
int RpMaterialGetPluginOffset(unsigned int arg0)
{
    return _rwPluginRegistryGetPluginOffset(&materialTKList, arg0);
}
#endif

RWbamateriUnk00 *RpMaterialStreamRead(void *arg0)
{
    RWbamateriUnk05 rec;
    RWbaerrUnk01 innerErr;
    RWbaerrUnk01 outerErr;
    unsigned int bodyLen;
    unsigned int stamp;
    RWbamateriUnk00 *made;
    RWbamateriUnk01 saved;

    if (RwStreamFindChunk(arg0, 1, &bodyLen, &stamp) == 0) {
        return 0;
    }
    if (stamp >= stkStreamOldest) {
        if (stamp <= stkStreamNewest) {
            memset(&rec, 0, 0x1C);
            if (bodyLen != RwStreamRead(arg0, &rec, bodyLen)) {
                return 0;
            }
            saved = rec.unk04;
#ifdef GW_PLATFORM_GCN
            RwMemNative32(&rec, 0x1C);
#endif
            rec.unk04 = saved;
            made = RpMaterialCreate();
            if (made == 0) {
                return 0;
            }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            (void)(made->unk04 = rec.unk04, made);
            (void)(made->unk0C = rec.unk10, made);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            made->unk04 = rec.unk04;
            if (bodyLen <= (unsigned int)((char *)&rec.unk10 - (char *)&rec)) {
                made->unk0C = defaultSurfaceProperties;
            } else {
                RwMemFloat32ToReal(&rec.unk10, 12);
                made->unk0C = rec.unk10;
            }
#endif
            made->unk00 = 0;
            if (rec.unk0C != 0) {
                if (RwStreamFindChunk(arg0, 6, 0, &stamp) == 0) {
                    RpMaterialDestroy(made);
                    return 0;
                }
                if (stamp >= stkStreamOldest && stamp <= stkStreamNewest) {
                    made->unk00 = RwTextureStreamRead(arg0);
                } else {
                    RpMaterialDestroy(made);
                    innerErr.unk00 = 2;
                    innerErr.unk04 = _rwerror(0x80000004);
                    RwErrorSet(&innerErr);
                    return 0;
                }
            }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            lastSeenRightsPluginId = 0;
            lastSeenExtraData = 0;
#endif
            if (_rwPluginRegistryReadDataChunks(&materialTKList, arg0, made) == 0) {
                RpMaterialDestroy(made);
                return 0;
            }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            if (lastSeenRightsPluginId != 0) {
                _rwPluginRegistryInvokeRights(&materialTKList, lastSeenRightsPluginId, made, lastSeenExtraData);
            }
#endif
            return made;
        }
    }
    outerErr.unk00 = 2;
    outerErr.unk04 = _rwerror(0x80000004);
    RwErrorSet(&outerErr);
    return 0;
}
