#include "gameware/rpskin.h"
#include "gameware/babinary.h"
#include "gameware/baclump.h"
#include "gameware/badevice.h"
#include "gameware/bageomet.h"
#include "gameware/bamemory.h"
#include "gameware/bastream.h"
#include "gameware/bsplit.h"
#include "gameware/skingcn.h"
#include "gameware/skingcng.h"
#include "gameware/skinstream.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
void *memcpy(void *arg0, const void *arg1, unsigned int arg2);
void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

static RWbamemoryUnk00 _rpSkinFreeList;
static int _rpSkinFreeListBlockSize = 0x14;
static int _rpSkinFreeListPreallocBlocks = 1;

static int MatfxPluginIsAttached(void)
{
    return RwEngineGetPluginOffset(0x120) != -1;
}

static int ToonPluginIsAttached(void)
{
    return RwEngineGetPluginOffset(0x12E) != -1;
}

static RWbaclumpUnk00 *SkinAtomicAttachBestPipeForAttachedPlugins(RWbaclumpUnk00 *arg0, int arg1)
{
    if (!MatfxPluginIsAttached() && arg1 == 2) {
        arg1 = 1;
    } else if (!ToonPluginIsAttached() && arg1 == 3) {
        arg1 = 1;
    }
    return _rpSkinPipelinesAttach(arg0, arg1);
}

static RWbaclumpUnk00 *SkinAtomicSetup(RWbaclumpUnk00 *arg0, int arg1)
{
    RWbageometUnk00 *model;
    RWrpskinUnk00 *rig;
    RWbaclumpUnk00 *attached;

    model = arg0->unk18;
    if (model != 0) {
        rig = RpSkinGeometryGetSkin(model);
        if (rig != 0) {
            attached = SkinAtomicAttachBestPipeForAttachedPlugins(arg0, arg1);
        }
    }
    return arg0;
}

static void SkinFindMaxWeights(RWrpskinUnk00 *arg0, RWrpskinUnk02 *arg1, unsigned int arg2)
{
    unsigned int v;
    unsigned int w;

    arg0->unk10 = 1;
    for (v = 0; v < arg2; v++) {
        for (w = arg0->unk10; w < 4; w++) {
            if (arg1[v].unk00[w] != 0) {
                arg0->unk10 += 1;
                if (arg0->unk10 == 4) {
                    return;
                }
            } else {
                break;
            }
        }
    }
}

static void SkinFindNumUsedBones(RWrpskinUnk00 *arg0, unsigned int *arg1, RWrpskinUnk02 *arg2, unsigned char *arg3,
                                 unsigned int *arg4, unsigned int arg5)
{
    unsigned int v;
    unsigned int w;
    unsigned int seen;
    unsigned int bone;
    int fresh;

    *arg4 = 0;
    for (v = 0; v < arg5; v++) {
        for (w = 0; w < arg0->unk10; w++) {
            if (arg2[v].unk00[w] != 0) {
                fresh = 1;
                bone = (unsigned char)(arg1[v] >> (w * 8));
                for (seen = 0; seen < *arg4; seen++) {
                    if (bone == arg3[seen]) {
                        fresh = 0;
                        break;
                    }
                }
                if (fresh != 0) {
                    arg3[*arg4] = bone;
                    *arg4 += 1;
                }
            }
        }
    }
}

static int SkinCreateSkinData(RWrpskinUnk00 *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                              unsigned char *arg4, RWrpskinUnk02 *arg5, unsigned int *arg6, RWbavectorUnk03 *arg7)
{
    unsigned int total;
    unsigned int n;
    unsigned int listBytes;
    unsigned int indexBytes;
    unsigned int weightBytes;

    total = arg3 * 20 + arg1 * 64 + arg2 + 15;
#ifdef GW_PLATFORM_GCN
    arg0->unk48 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(total, 0x30116);
    if (arg0->unk48 == 0) {
        return 0;
    }
    memset(arg0->unk48, 0, total);
#endif
#ifdef GW_PLATFORM_PS2
    arg0->unk44 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(total, 0x30116);
    if (arg0->unk44 == 0) {
        return 0;
    }
    memset(arg0->unk44, 0, total);
#endif
    arg0->unk00 = arg1;
    arg0->unk04 = arg2;
#ifdef GW_PLATFORM_GCN
    arg0->unk08 = arg0->unk48;
#endif
#ifdef GW_PLATFORM_PS2
    arg0->unk08 = arg0->unk44;
#endif
    arg0->unk0C = (unsigned char *)(((unsigned int)arg0->unk08 + arg2 + 15) & ~15);
    arg0->unk14 = (unsigned int *)(arg0->unk0C + arg1 * 64);
    arg0->unk18 = (RWrpskinUnk02 *)(arg0->unk14 + arg3);
    if (arg4 != 0) {
        if (arg2 != 0) {
            listBytes = arg2;
            memcpy(arg0->unk08, arg4, listBytes);
        }
    }
    if (arg7 != 0) {
        n = arg0->unk00;
        while (n-- != 0) {
            ((RWbavectorUnk03 *)arg0->unk0C)[n] = arg7[n];
        }
    }
    if (arg6 != 0) {
        indexBytes = arg3 * 4;
        memcpy(arg0->unk14, arg6, indexBytes);
    }
    if (arg5 != 0) {
        weightBytes = arg3 * 16;
        memcpy(arg0->unk18, arg5, weightBytes);
    }
    return 1;
}

static RWrpskinUnk00 *SkinCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                                 RWrpskinUnk02 *arg4, unsigned int *arg5, RWbavectorUnk03 *arg6)
{
    RWrpskinUnk00 *rig;
    unsigned char list[256];

    rig = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(_rpSkinGlobals.unk18, 0x30116);
    memset(rig, 0, sizeof(RWrpskinUnk00));
    if (arg3 == 0) {
        SkinFindMaxWeights(rig, arg4, arg0);
    }
    if (arg2 == 0) {
        SkinFindNumUsedBones(rig, arg5, arg4, list, &arg2, arg0);
    }
    if (SkinCreateSkinData(rig, arg1, arg2, arg0, list, arg4, arg5, arg6) == 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(_rpSkinGlobals.unk18, rig);
        return 0;
    }
    return rig;
}

static void *SkinOpen(void *arg0, int arg1, int arg2)
{
    unsigned int kinds;
    int made;
    unsigned int bytes;

    if (_rpSkinGlobals.unk20 == 0) {
        kinds = 1;
        if (MatfxPluginIsAttached()) {
            kinds = kinds | 2;
        }
        if (ToonPluginIsAttached()) {
            kinds = kinds | 4;
        }
        made = _rpSkinPipelinesCreate(kinds);
        _rpSkinGlobals.unk18 = RwFreeListCreateAndPreallocateSpace(sizeof(RWrpskinUnk00), _rpSkinFreeListBlockSize, 4,
                                                                   _rpSkinFreeListPreallocBlocks, &_rpSkinFreeList,
                                                                   0x40116);
        bytes = 0x400F;
        _rpSkinGlobals.unk10 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x40116);
        memset(_rpSkinGlobals.unk10, 0, bytes);
        _rpSkinGlobals.unk0C = (RWbavectorUnk03 *)(((unsigned int)_rpSkinGlobals.unk10 + 15) & ~15);
    }
    _rpSkinGlobals.unk20 += 1;
    return arg0;
}

static void *SkinClose(void *arg0, int arg1, int arg2)
{
    int gone;

    _rpSkinGlobals.unk20 -= 1;
    if (_rpSkinGlobals.unk20 == 0) {
        gone = _rpSkinPipelinesDestroy();
        RwFreeListDestroy(_rpSkinGlobals.unk18);
        _rpSkinGlobals.unk18 = 0;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(_rpSkinGlobals.unk10);
        _rpSkinGlobals.unk10 = 0;
    }
    return arg0;
}

static void *SkinGeometryConstructor(void *arg0, int arg1, int arg2)
{
    *(RWrpskinUnk00 **)((unsigned char *)arg0 + _rpSkinGlobals.unk08) = 0;
    return arg0;
}

static void *SkinGeometryDestructor(void *arg0, int arg1, int arg2)
{
    RWbageometUnk00 *model;
    RWrpskinUnk00 *rig;

    model = arg0;
    rig = *(RWrpskinUnk00 **)((unsigned char *)model + _rpSkinGlobals.unk08);
    if (rig != 0) {
        _rpSkinDeinitialize(model);
        *(RWrpskinUnk00 **)((unsigned char *)model + _rpSkinGlobals.unk08) = RpSkinDestroy(rig);
    }
    return arg0;
}

static void *SkinGeometryCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    return arg0;
}

static void *SkinAtomicConstructor(void *arg0, int arg1, int arg2)
{
    RWbaclumpUnk00 *inst;
    RWrpskinUnk01 *ext;

    inst = arg0;
    ext = (RWrpskinUnk01 *)((unsigned char *)inst + _rpSkinGlobals.unk04);
    memset(ext, 0, sizeof(*ext));
    return arg0;
}

static void *SkinAtomicDestructor(void *arg0, int arg1, int arg2)
{
    RWbaclumpUnk00 *inst;
    RWrpskinUnk01 *ext;

    inst = arg0;
    ext = (RWrpskinUnk01 *)((unsigned char *)inst + _rpSkinGlobals.unk04);
    if (ext->unk00 != 0) {
        ext->unk00 = 0;
    }
    return arg0;
}

static void *SkinAtomicCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWbaclumpUnk00 *source;
    RWbaclumpUnk00 *target;
    RWrpskinUnk01 *from;
    RWrpskinUnk01 *to;

    source = arg1;
    target = arg0;
    from = (RWrpskinUnk01 *)((unsigned char *)source + _rpSkinGlobals.unk04);
    to = (RWrpskinUnk01 *)((unsigned char *)target + _rpSkinGlobals.unk04);
    to->unk00 = from->unk00;
    return arg0;
}

static int SkinAtomicAlways(void *arg0, int arg1, int arg2)
{
    int mode;
    RWbaclumpUnk00 *inst;

    mode = 1;
    inst = arg0;
    if (MatfxPluginIsAttached() && *((unsigned char *)inst + RpAtomicGetPluginOffset(0x120)) != 0) {
        mode = 2;
    }
    inst = SkinAtomicSetup(inst, mode);
    return 1;
}

static int SkinAtomicRights(void *arg0, int arg1, int arg2, int arg3)
{
    RWbaclumpUnk00 *inst;
    unsigned int mode;

    inst = arg0;
    mode = arg3;
    inst = SkinAtomicSetup(inst, mode);
    return 1;
}

static int SkinGeometrySize(void *arg0, int arg1, int arg2)
{
    int total;
    RWbageometUnk00 *model;
    RWrpskinUnk00 *rig;
    int verts;

    total = 0;
    model = arg0;
    rig = *(RWrpskinUnk00 **)((unsigned char *)model + _rpSkinGlobals.unk08);
    if (rig != 0) {
        if ((model->unk08 & 0x01000000) == 0) {
            verts = model->unk14;
            total = 4;
            total += rig->unk04;
            total += verts * 4;
            total += verts * 16;
            total += rig->unk00 * 64;
            total += _rpSkinSplitDataStreamGetSize(rig);
        } else {
            total = _rpSkinGeometryNativeSize(model);
        }
    }
    return total;
}

#ifdef GW_PLATFORM_GCN
static void *SkinGeometryWrite(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbageometUnk00 *model;
    RWrpskinUnk00 *rig;
    int verts;
    unsigned int counts;
    void *status;

    model = arg2;
    rig = *(RWrpskinUnk00 **)((unsigned char *)model + _rpSkinGlobals.unk08);
    if (rig != 0) {
        if ((model->unk08 & 0x01000000) == 0) {
            verts = model->unk14;
            counts = (rig->unk00 & 0xFF) | (((rig->unk10 << 16) & 0xFF0000) | ((rig->unk04 << 8) & 0xFF00));
            status = RwStreamWriteInt32(arg0, (int *)&counts, 4);
            if (status == 0) {
                return 0;
            }
            status = RwStreamWrite(arg0, rig->unk08, rig->unk04);
            if (status == 0) {
                return 0;
            }
            status = RwStreamWriteInt32(arg0, (int *)rig->unk14, verts * 4);
            if (status == 0) {
                return 0;
            }
            status = RwStreamWriteReal(arg0, (float *)rig->unk18, verts * 16);
            if (status == 0) {
                return 0;
            }
            status = RwStreamWriteReal(arg0, (float *)rig->unk0C, rig->unk00 * 64);
            if (status == 0) {
                return 0;
            }
            status = _rpSkinSplitDataStreamWrite(arg0, rig);
            if (status == 0) {
                return 0;
            }
        } else {
            if (_rpSkinGeometryNativeWrite(arg0, model) == 0) {
                return 0;
            }
        }
    }
    return arg0;
}
#endif

static void *SkinGeometryRead(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbageometUnk00 *model;
    unsigned int width;
    unsigned int counts;
    void *status;
    unsigned int bones;
    unsigned int refs;
    unsigned int verts;
    RWrpskinUnk00 *rig;
    unsigned int m;
    unsigned int want;

    model = arg2;
    if ((model->unk08 & 0x01000000) == 0) {
        status = RwStreamReadInt32(arg0, (int *)&counts, 4);
        if (status == 0) {
            return 0;
        }
        bones = counts & 0xFF;
        refs = (counts >> 8) & 0xFF;
        width = (counts >> 16) & 0xFF;
        verts = model->unk14;
        if (width == 0) {
            rig = SkinCreate(verts, bones, bones, 4, 0, 0, 0);
            if (rig == 0) {
                return 0;
            }
        } else {
            rig = SkinCreate(verts, bones, refs, width, 0, 0, 0);
            if (rig == 0) {
                return 0;
            }
            want = refs;
            if (want != RwStreamRead(arg0, rig->unk08, want)) {
                return 0;
            }
        }
        status = RwStreamReadInt32(arg0, (int *)rig->unk14, verts * 4);
        if (status == 0) {
            return 0;
        }
        status = RwStreamReadReal(arg0, (float *)rig->unk18, verts * 16);
        if (status == 0) {
            return 0;
        }
        if (width == 0) {
            for (m = 0; m < rig->unk00; m++) {
                status = RwStreamSkip(arg0, 4);
                if (status == 0) {
                    return 0;
                }
                status = RwStreamReadReal(arg0, (float *)(rig->unk0C + m * 64), 64);
                if (status == 0) {
                    return 0;
                }
            }
            SkinFindMaxWeights(rig, rig->unk18, verts);
            SkinFindNumUsedBones(rig, rig->unk14, rig->unk18, rig->unk08, &rig->unk04, verts);
        } else {
            rig->unk10 = width;
            status = RwStreamReadReal(arg0, (float *)rig->unk0C, rig->unk00 * 64);
            if (status == 0) {
                return 0;
            }
            status = _rpSkinSplitDataStreamRead(arg0, rig);
            if (status == 0) {
                return 0;
            }
        }
        model = RpSkinGeometrySetSkin(model, rig);
    } else {
        if (_rpSkinGeometryNativeRead(arg0, model) == 0) {
            return 0;
        }
    }
    return arg0;
}

static void *SkinAtomicRead(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbaclumpUnk00 *inst;
    RWbageometUnk00 *model;
    RWrpskinUnk00 *rig;
    unsigned int bones;
    void *status;
    unsigned int verts;
    unsigned int m;

    inst = arg2;
    model = inst->unk18;
    rig = RpSkinGeometryGetSkin(model);
    if (rig == 0) {
        status = RwStreamReadInt32(arg0, (int *)&bones, 4);
        if (status == 0) {
            return 0;
        }
        verts = model->unk14;
        rig = SkinCreate(verts, bones, bones, 4, 0, 0, 0);
        status = RwStreamSkip(arg0, 4);
        if (status == 0) {
            return 0;
        }
        status = RwStreamReadInt32(arg0, (int *)rig->unk14, verts * 4);
        if (status == 0) {
            return 0;
        }
        status = RwStreamReadReal(arg0, (float *)rig->unk18, verts * 16);
        if (status == 0) {
            return 0;
        }
        for (m = 0; m < rig->unk00; m++) {
            status = RwStreamSkip(arg0, 12);
            if (status == 0) {
                return 0;
            }
            status = RwStreamReadReal(arg0, (float *)(rig->unk0C + m * 64), 64);
            if (status == 0) {
                return 0;
            }
        }
        SkinFindMaxWeights(rig, rig->unk18, verts);
        SkinFindNumUsedBones(rig, rig->unk14, rig->unk18, rig->unk08, &rig->unk04, verts);
        model = RpSkinGeometrySetSkin(model, rig);
    } else {
        status = RwStreamSkip(arg0, arg4);
        if (status == 0) {
            return 0;
        }
    }
    return arg0;
}

#ifdef GW_PLATFORM_GCN
static void *SkinAtomicWrite(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    return arg0;
}
#endif

static int SkinAtomicGetSize(void *arg0, int arg1, int arg2)
{
    int total;

    total = 0;
#ifdef GW_PLATFORM_GCN
    total += _rpSkinAtomicNativeSize(arg0);
#endif
    return total;
}

int RpSkinPluginAttach(void)
{
    int status;

    _rpSkinGlobals.unk00 = RwEngineRegisterPlugin(0, 0x116, SkinOpen, SkinClose);
    _rpSkinGlobals.unk04 = RpAtomicRegisterPlugin(sizeof(RWrpskinUnk01), 0x116, SkinAtomicConstructor,
                                                  SkinAtomicDestructor, SkinAtomicCopy);
#ifdef GW_PLATFORM_GCN
    status = RpAtomicRegisterPluginStream(0x116, SkinAtomicRead, SkinAtomicWrite, SkinAtomicGetSize);
#endif
#ifdef GW_PLATFORM_PS2
    status = RpAtomicRegisterPluginStream(0x116, SkinAtomicRead, 0, SkinAtomicGetSize);
#endif
    status = RpAtomicSetStreamAlwaysCallBack(0x116, SkinAtomicAlways);
    status = RpAtomicSetStreamRightsCallBack(0x116, SkinAtomicRights);
    _rpSkinGlobals.unk08 = RpGeometryRegisterPlugin(sizeof(RWrpskinUnk00 *), 0x116, SkinGeometryConstructor,
                                                    SkinGeometryDestructor, SkinGeometryCopy);
#ifdef GW_PLATFORM_GCN
    status = RpGeometryRegisterPluginStream(0x116, SkinGeometryRead, SkinGeometryWrite, SkinGeometrySize);
#endif
#ifdef GW_PLATFORM_PS2
    status = RpGeometryRegisterPluginStream(0x116, SkinGeometryRead, 0, SkinGeometrySize);
#endif
    return 1;
}

RWbaclumpUnk00 *RpSkinAtomicSetHAnimHierarchy(RWbaclumpUnk00 *arg0, RWrphanimUnk01 *arg1)
{
    RWrpskinUnk01 *ext;

    ext = (RWrpskinUnk01 *)((unsigned char *)arg0 + _rpSkinGlobals.unk04);
    ext->unk00 = arg1;
    return arg0;
}

RWrpskinUnk00 *RpSkinGeometryGetSkin(RWbageometUnk00 *arg0)
{
    RWrpskinUnk00 *rig;

    rig = *(RWrpskinUnk00 **)((unsigned char *)arg0 + _rpSkinGlobals.unk08);
    return rig;
}

RWbageometUnk00 *RpSkinGeometrySetSkin(RWbageometUnk00 *arg0, RWrpskinUnk00 *arg1)
{
    RWrpskinUnk00 *prior;

    prior = *(RWrpskinUnk00 **)((unsigned char *)arg0 + _rpSkinGlobals.unk08);
    if (arg1 != prior) {
        if (prior != 0) {
            _rpSkinDeinitialize(arg0);
        }
        *(RWrpskinUnk00 **)((unsigned char *)arg0 + _rpSkinGlobals.unk08) = arg1;
        if (arg1 != 0) {
            if (_rpSkinInitialize(arg0) == 0) {
                return 0;
            }
        }
    }
    return arg0;
}

RWrpskinUnk00 *RpSkinDestroy(RWrpskinUnk00 *arg0)
{
#ifdef GW_PLATFORM_GCN
    if (arg0->unk48 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk48);
    }
#endif
#ifdef GW_PLATFORM_PS2
    if (arg0->unk44 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk44);
    }
#endif
    _rpSkinSplitDataDestroy(arg0);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(_rpSkinGlobals.unk18, arg0);
    arg0 = 0;
    return arg0;
}

RWbavectorUnk03 *RpSkinGetSkinToBoneMatrices(RWrpskinUnk00 *arg0)
{
    return (RWbavectorUnk03 *)arg0->unk0C;
}

RWbaclumpUnk00 *RpSkinAtomicSetType(RWbaclumpUnk00 *arg0, int arg1)
{
    arg0 = SkinAtomicAttachBestPipeForAttachedPlugins(arg0, arg1);
    return arg0;
}
