#include "gameware/rphanim.h"
#include "gameware/babinfrm.h"
#include "gameware/badevice.h"
#include "gameware/stdkey.h"
#include "gameware/version.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);
int RtAnimRegisterInterpolationScheme(const RWrtanimUnk01 *arg0);
RWrtanimUnk02 *RtAnimInterpolatorCreate(int arg0, int arg1);
void RtAnimInterpolatorDestroy(RWrtanimUnk02 *arg0);
void *memset(void *arg0, int arg1, unsigned int arg2);

static unsigned int _rpHAnimHierarchyFreeListBlockSize = 0x80;
static unsigned int _rpHAnimHierarchyFreeListPreallocBlocks = 1;
static RWbamemoryUnk00 _rpHAnimHierarchyFreeList;
RWrphanimUnk00 RpHAnimAtomicGlobals;

static void *HAnimOpen(void *arg0, int arg1, int arg2)
{
    RWrtanimUnk01 scheme;

    RpHAnimAtomicGlobals.unk04 =
        RwFreeListCreateAndPreallocateSpace(sizeof(RWrphanimUnk01), _rpHAnimHierarchyFreeListBlockSize, 4,
                                            _rpHAnimHierarchyFreeListPreallocBlocks, &_rpHAnimHierarchyFreeList,
                                            0x4011E);
    if (RpHAnimAtomicGlobals.unk04 == 0) {
        arg0 = 0;
    }
    scheme.unk00 = 1;
    scheme.unk04 = 0x24;
    scheme.unk08 = 0x24;
#ifdef GW_PLATFORM_GCN
    scheme.unk0C = RpHAnimKeyFrameApply;
    scheme.unk10 = RpHAnimKeyFrameBlend;
    scheme.unk14 = RpHAnimKeyFrameInterpolate;
    scheme.unk18 = RpHAnimKeyFrameAdd;
    scheme.unk1C = RpHAnimKeyFrameMulRecip;
#endif
#ifdef GW_PLATFORM_PS2
    scheme.unk0C = 0;
    scheme.unk10 = 0;
    scheme.unk14 = 0;
    scheme.unk18 = 0;
    scheme.unk1C = 0;
#endif
    scheme.unk20 = RpHAnimKeyFrameStreamRead;
#ifdef GW_PLATFORM_GCN
    scheme.unk24 = RpHAnimKeyFrameStreamWrite;
#endif
#ifdef GW_PLATFORM_PS2
    scheme.unk24 = 0;
#endif
    scheme.unk28 = RpHAnimKeyFrameStreamGetSize;
    scheme.unk2C = 0;
    RtAnimRegisterInterpolationScheme(&scheme);
    return arg0;
}

static void *HAnimClose(void *arg0, int arg1, int arg2)
{
    if (RpHAnimAtomicGlobals.unk04 != 0) {
        RwFreeListDestroy(RpHAnimAtomicGlobals.unk04);
        RpHAnimAtomicGlobals.unk04 = 0;
    }
    return arg0;
}

static void *HAnimConstructor(void *arg0, int arg1, int arg2)
{
    RWrphanimUnk02 *ext = (RWrphanimUnk02 *)((unsigned char *)arg0 + RpHAnimAtomicGlobals.unk00);

    ext->unk04 = 0;
    ext->unk00 = -1;
    return arg0;
}

static void *HAnimDestructor(void *arg0, int arg1, int arg2)
{
    RWrphanimUnk02 *ext = (RWrphanimUnk02 *)((unsigned char *)arg0 + RpHAnimAtomicGlobals.unk00);
    RWrphanimUnk01 *owned;
    int index;

    if (ext->unk04 != 0) {
        owned = ext->unk04;
        index = 0;
        while (index < owned->unk04) {
            /* retail loads this field and discards the value before clearing it */
            (void)owned->unk10[index].unk0C;
            owned->unk10[index].unk0C = 0;
            index++;
        }
        if (owned->unk14 == arg0) {
            RpHAnimHierarchyDestroy(owned);
        }
        ext->unk04 = 0;
    }
    ext->unk00 = -1;
    return arg0;
}

static void *HAnimCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWrphanimUnk02 *from = (RWrphanimUnk02 *)((unsigned char *)arg1 + RpHAnimAtomicGlobals.unk00);
    RWrphanimUnk02 *to = (RWrphanimUnk02 *)((unsigned char *)arg0 + RpHAnimAtomicGlobals.unk00);
    RWrphanimUnk01 *source;
    RWrphanimUnk01 *clone;
    int index;

    to->unk00 = from->unk00;
    if (from->unk04 != 0) {
        source = from->unk04;
        if ((source->unk00 & 1) == 0) {
            clone = RpHAnimHierarchyCreate(source->unk04, 0, 0, source->unk00, source->unk20->unk20);
            index = 0;
            while (index < clone->unk04) {
                clone->unk10[index].unk0C = 0;
                clone->unk10[index].unk08 = source->unk10[index].unk08;
                clone->unk10[index].unk04 = source->unk10[index].unk04;
                clone->unk10[index].unk00 = source->unk10[index].unk00;
                index++;
            }
            to->unk04 = clone;
            clone->unk14 = arg0;
        }
    }
    return arg0;
}

static void *HAnimWrite(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    int tag;
    int empty;
    int index;
    RWrphanimUnk02 *ext;
    RWrphanimUnk01 *owned;
    RWrphanimUnk03 *node;

    tag = 0x100;
    if (RwStreamWriteInt32(arg0, &tag, 4) == 0) {
        return 0;
    }
    ext = (RWrphanimUnk02 *)((unsigned char *)arg2 + RpHAnimAtomicGlobals.unk00);
    if (RwStreamWriteInt32(arg0, &ext->unk00, 4) == 0) {
        return 0;
    }
    owned = ext->unk04;
    if (owned != 0 && (owned->unk00 & 1) == 0) {
        if (RwStreamWriteInt32(arg0, &owned->unk04, 4) == 0) {
            return 0;
        }
        if (RwStreamWriteInt32(arg0, &owned->unk00, 4) == 0) {
            return 0;
        }
        if (RwStreamWriteInt32(arg0, &owned->unk20->unk20, 4) == 0) {
            return 0;
        }
        node = owned->unk10;
        index = 0;
        while (index < owned->unk04) {
            if (RwStreamWriteInt32(arg0, &node->unk00, 4) == 0) {
                return 0;
            }
            if (RwStreamWriteInt32(arg0, &node->unk04, 4) == 0) {
                return 0;
            }
            if (RwStreamWriteInt32(arg0, &node->unk08, 4) == 0) {
                return 0;
            }
            node++;
            index++;
        }
    } else {
        empty = 0;
        if (RwStreamWriteInt32(arg0, &empty, 4) == 0) {
            return 0;
        }
    }
    return arg0;
}

static void *HAnimRead(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    int count;
    int tag;
    int mode;
    int keySize;
    int index;
    RWrphanimUnk03 *node;
    RWrphanimUnk01 *owned;
    RWrphanimUnk02 *ext;
    void *raw;

    ext = (RWrphanimUnk02 *)((unsigned char *)arg2 + RpHAnimAtomicGlobals.unk00);
    if (RwStreamReadInt32(arg0, &tag, 4) == 0) {
        return 0;
    }
    if (tag != 0x100) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &ext->unk00, 4) == 0) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &count, 4) == 0) {
        return 0;
    }
    if (count > 0) {
        if (RwStreamReadInt32(arg0, &mode, 4) == 0) {
            return 0;
        }
        if (RwStreamReadInt32(arg0, &keySize, 4) == 0) {
            return 0;
        }
        owned = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(RpHAnimAtomicGlobals.unk04, 0x3011E);
        memset(owned, 0, sizeof(RWrphanimUnk01));
        if (owned != 0) {
            raw = 0;
            owned->unk20 = RtAnimInterpolatorCreate(count, keySize);
            owned->unk00 = mode;
            owned->unk14 = arg2;
            owned->unk04 = count;
            owned->unk18 = owned;
            if ((owned->unk00 & 2) != 0) {
                owned->unk08 = 0;
                owned->unk0C = 0;
            } else {
                raw = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(count * sizeof(RWbavectorUnk03) + 0xF, 0x3011E);
                owned->unk08 = (RWbavectorUnk03 *)(((unsigned int)raw + 0xF) & ~0xF);
                owned->unk0C = raw;
            }
            owned->unk10 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(count * sizeof(RWrphanimUnk03), 0x3011E);
            node = owned->unk10;
            index = 0;
            while (index < owned->unk04) {
                if (RwStreamReadInt32(arg0, &node->unk00, 4) == 0) {
                    return 0;
                }
                if (RwStreamReadInt32(arg0, &node->unk04, 4) == 0) {
                    return 0;
                }
                if (RwStreamReadInt32(arg0, &node->unk08, 4) == 0) {
                    return 0;
                }
                node->unk0C = 0;
                node++;
                index++;
            }
        }
        ext->unk04 = owned;
    }
    return arg0;
}

static int HAnimSize(void *arg0, int arg1, int arg2)
{
    RWrphanimUnk02 *ext = (RWrphanimUnk02 *)((unsigned char *)arg0 + RpHAnimAtomicGlobals.unk00);
    int bytes;
    int present = ext->unk00 != -1 || ext->unk04 != 0;

    if (present) {
        bytes = 4;
        bytes += 4;
        bytes += 4;
        if (ext->unk04 != 0 && (ext->unk04->unk00 & 1) == 0) {
            bytes += 4;
            bytes += 4;
            bytes += ext->unk04->unk04 * 12;
        }
        return bytes;
    }
    return 0;
}

int RpHAnimPluginAttach(void)
{
    int streamed;

    streamed = 0;
    if (RwEngineRegisterPlugin(0, 0x11E, HAnimOpen, HAnimClose) < 0) {
        return 0;
    }
    RpHAnimAtomicGlobals.unk00 = RwFrameRegisterPlugin(sizeof(RWrphanimUnk02), 0x11E, HAnimConstructor, HAnimDestructor, HAnimCopy);
#ifdef GW_PLATFORM_GCN
    streamed = RwFrameRegisterPluginStream(0x11E, HAnimRead, HAnimWrite, HAnimSize);
#endif
#ifdef GW_PLATFORM_PS2
    streamed = RwFrameRegisterPluginStream(0x11E, HAnimRead, 0, HAnimSize);
#endif
    return streamed >= 0 && RpHAnimAtomicGlobals.unk00 >= 0;
}

RWrphanimUnk01 *RpHAnimHierarchyCreate(int arg0, int *arg1, int *arg2, int arg3, int arg4)
{
    RWrphanimUnk01 *made;
    void *block;
    int index;

    block = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(RpHAnimAtomicGlobals.unk04, 0x3011E);
    made = block;
    made->unk20 = RtAnimInterpolatorCreate(arg0, arg4);
    made->unk00 = arg3;
    made->unk04 = arg0;
    made->unk14 = 0;
    if ((arg3 & 2) == 0) {
        block = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0 * sizeof(RWbavectorUnk03) + 0xF, 0x3011E);
        made->unk08 = (RWbavectorUnk03 *)(((unsigned int)block + 0xF) & ~0xF);
        made->unk0C = block;
    } else {
        made->unk08 = 0;
        made->unk0C = 0;
    }
    made->unk10 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0 * sizeof(RWrphanimUnk03), 0x3011E);
    index = 0;
    while (index < arg0) {
        made->unk10[index].unk0C = 0;
        if (arg2 != 0) {
            made->unk10[index].unk00 = arg2[index];
        }
        made->unk10[index].unk04 = index;
        if (arg1 != 0) {
            made->unk10[index].unk08 = arg1[index];
        }
        index++;
    }
    made->unk18 = made;
    return made;
}

RWrphanimUnk01 *RpHAnimHierarchyDestroy(RWrphanimUnk01 *arg0)
{
    RWbaframeUnk00 *parent = arg0->unk14;
    RWrphanimUnk02 *ext;

    if ((arg0->unk00 & 1) == 0) {
        if ((arg0->unk00 & 2) == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk0C);
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk10);
    }
    arg0->unk0C = 0;
    arg0->unk08 = 0;
    arg0->unk10 = 0;
    RtAnimInterpolatorDestroy(arg0->unk20);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(RpHAnimAtomicGlobals.unk04, arg0);
    arg0 = 0;
    if (parent != 0) {
        ext = (RWrphanimUnk02 *)((unsigned char *)parent + RpHAnimAtomicGlobals.unk00);
        ext->unk04 = 0;
    }
    return arg0;
}

RWrphanimUnk01 *RpHAnimFrameGetHierarchy(RWbaframeUnk00 *arg0)
{
    RWrphanimUnk02 *ext;
    RWrphanimUnk01 *found = 0;

    ext = (RWrphanimUnk02 *)((unsigned char *)arg0 + RpHAnimAtomicGlobals.unk00);
    found = ext->unk04;
    return found;
}
