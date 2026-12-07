#include "gameware/rtanim.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"

static unsigned int _rtAnimAnimationFreeListBlockSize = 0x80;
static unsigned int _rtAnimAnimationFreeListPreallocBlocks = 1;
RWbamemoryUnk00 RtAnimAnimationFreeListSpace;
RWrtanimUnk01 RtAnimInterpolatorInfoBlock[16];
RWbamemoryUnk00 *RtAnimAnimationFreeList;
int RtAnimInterpolatorInfoBlockNumEntries;

static void *AnimOpen(void *arg0, int arg1, int arg2)
{
    RtAnimAnimationFreeList =
        RwFreeListCreateAndPreallocateSpace(0x18, _rtAnimAnimationFreeListBlockSize, 4,
                                            _rtAnimAnimationFreeListPreallocBlocks, &RtAnimAnimationFreeListSpace,
                                            0x4001B);
    if (RtAnimAnimationFreeList == 0) {
        arg0 = 0;
    }
    return arg0;
}

static void *AnimClose(void *arg0, int arg1, int arg2)
{
    RtAnimInterpolatorInfoBlockNumEntries = 0;
    if (RtAnimAnimationFreeList != 0) {
        RwFreeListDestroy(RtAnimAnimationFreeList);
        RtAnimAnimationFreeList = 0;
    }
    return arg0;
}

int RtAnimInitialize(void)
{
    int attached = RwEngineRegisterPlugin(0, 0x1B7, AnimOpen, AnimClose) > 0;

    return attached;
}

int RtAnimRegisterInterpolationScheme(const RWrtanimUnk01 *arg0)
{
    int slot;
    RWbaerrUnk01 clashErr;
    RWbaerrUnk01 fullErr;

    if (RtAnimInterpolatorInfoBlockNumEntries < 16) {
        slot = 0;
        while (slot < RtAnimInterpolatorInfoBlockNumEntries) {
            if (arg0->unk00 == (RtAnimInterpolatorInfoBlock + slot)->unk00) {
                clashErr.unk00 = 0x1B7;
                clashErr.unk04 = _rwerror(0);
                RwErrorSet(&clashErr);
                return 0;
            }
            slot = slot + 1;
        }
        *(RtAnimInterpolatorInfoBlock + RtAnimInterpolatorInfoBlockNumEntries) = *arg0;
        RtAnimInterpolatorInfoBlockNumEntries = RtAnimInterpolatorInfoBlockNumEntries + 1;
        return 1;
    } else {
        fullErr.unk00 = 0x1B7;
        fullErr.unk04 = _rwerror(1);
        RwErrorSet(&fullErr);
        return 0;
    }
}

RWrtanimUnk02 *RtAnimInterpolatorCreate(int arg0, int arg1)
{
    RWrtanimUnk02 *created;
    void *storage;

    storage =
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0 * arg1 + sizeof(RWrtanimUnk02), 0x3001B);
    created = storage;

    created->unk2C = arg0;
    created->unk00 = 0;
    created->unk08 = 0;
    created->unk04 = 0.0f;
    created->unk0C = 0;
    created->unk14 = -1.0f;
    created->unk10 = 0;
    created->unk18 = 0;
    created->unk1C = 0;
    created->unk24 = arg1;
    created->unk28 = -1;
    created->unk20 = arg1;
    created->unk30 = 0;
    created->unk34 = 0;
    created->unk38 = created;
    created->unk3C = 0;
    created->unk44 = 0;
    created->unk40 = 0;
    created->unk48 = 0;
    return created;
}

void RtAnimInterpolatorDestroy(RWrtanimUnk02 *arg0)
{
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
}
