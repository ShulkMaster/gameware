#include "gameware/p2core.h"
#include "gameware/p2altmdl.h"
#include "gameware/bapipe.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
void *memcpy(void *arg0, const void *arg1, unsigned int arg2);

enum {
    stkSlotsPerNode = 0x20
};

unsigned int _rxHeapInitialSize = 0x1000;
unsigned int _rxPipelineMaxNodes = 0x40;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static unsigned int _rxPipesFreeListBlockSize = 0x40;
static unsigned int _rxPipesFreeListPreallocBlocks = 1;
static RWbamemoryUnk00 _rxPipesFreeList;
#endif
RWp2heapUnk01 *_rxHeapGlobal;
int RxPipelineInstanced;

int _rxPipelineClose(void)
{
    if (RxPipelineInstanced != 0) {
        RwFreeListDestroy(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk00);
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk00 = 0;
        RxHeapDestroy(_rxHeapGlobal);
        _rxHeapGlobal = 0;
        RxPipelineInstanced = 0;
    }
    return 1;
}

int _rxPipelineOpen(void)
{
    if (RxPipelineInstanced == 0) {
        _rxHeapGlobal = RxHeapCreate(_rxHeapInitialSize);
        if (_rxHeapGlobal == 0) {
            return 0;
        }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk00 = RwFreeListCreateAndPreallocateSpace(
            sizeof(RWp2coreUnk01), _rxPipesFreeListBlockSize, 4, _rxPipesFreeListPreallocBlocks, &_rxPipesFreeList,
            0x40409);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk00 =
            RwFreeListCreate(sizeof(RWp2coreUnk01), 0x40, 4);
#endif
        if (((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk00 == 0) {
            RxHeapDestroy(_rxHeapGlobal);
            _rxHeapGlobal = 0;
            return 0;
        }
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 = _rxPipelineMaxNodes;
        RxRenderStateVectorSetDefaultRenderStateVector(
            &((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk04);
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk34 = 0;
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk30 = 0;
        RxPipelineInstanced = 1;
        return 1;
    }
    return 0;
}

static inline void fn_dropNodeData(RWp2coreUnk02 *arg0)
{
    if (arg0->unk20 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk20);
        arg0->unk20 = 0;
        arg0->unk24 = 0;
    }
}

static inline void fn_dropNodeDef(RWp2coreUnk02 *arg0)
{
    if (arg0->unk00->unk38 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk00);
        arg0->unk00 = 0;
    }
}

RWp2coreUnk02 *PipelineNodeDestroy(RWp2coreUnk02 *arg0, RWp2coreUnk01 *arg1)
{
    RWp2coreUnk04 *entry;
    RWp2coreUnk04 *nextEntry;
    unsigned int *nextSlot;
    unsigned int at;
    unsigned int *slot;
    unsigned int row;
    unsigned int col;

    if (arg1->unk00 == 0) {
        if (arg0->unk00->unk04.unk10 != 0) {
            arg0->unk00->unk04.unk10(arg0);
        }
        arg0->unk00->unk3C -= 1;
        if (arg0->unk00->unk3C == 0) {
            if (arg0->unk00->unk04.unk08 != 0) {
                arg0->unk00->unk04.unk08(arg0->unk00);
            }
            fn_dropNodeDef(arg0);
        }
        fn_dropNodeData(arg0);
        memset(arg0, 0, sizeof(*arg0));
    } else {
        fn_dropNodeData(arg0);
        if (arg0->unk00->unk3C == 0) {
            fn_dropNodeDef(arg0);
        }
        at = arg0 - arg1->unk08;
        if (at < arg1->unk04 - 1) {
            slot = (unsigned int *)(arg1->unk08 +
                                    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38);
            slot = slot + at * stkSlotsPerNode;
            nextSlot = &slot[stkSlotsPerNode];
            row = at;
            while (row < arg1->unk04 - 1) {
                memcpy(slot, nextSlot, stkSlotsPerNode * sizeof(*slot));
                slot = nextSlot;
                nextSlot = nextSlot + stkSlotsPerNode;
                row++;
            }
            slot = (unsigned int *)(arg1->unk08 +
                                    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38);
            entry = (RWp2coreUnk04 *)(slot + ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 *
                                                 stkSlotsPerNode);
            nextEntry = &entry[1];
            row = at;
            while (row < arg1->unk04 - 1) {
                memcpy(entry, nextEntry, sizeof(*entry));
                entry = nextEntry;
                nextEntry = nextEntry + 1;
                row++;
            }
            row = at;
            while (row < arg1->unk04 - 1) {
                memcpy(&arg1->unk08[row], &arg1->unk08[row + 1], sizeof(RWp2coreUnk02));
                arg1->unk08[row].unk08 -= stkSlotsPerNode;
                arg1->unk08[row].unk1C -= 1;
                row++;
            }
            row = 0;
            while (row < arg1->unk04 - 1) {
                col = 0;
                while (col < arg1->unk08[row].unk04) {
                    if (arg1->unk08[row].unk08[col] >= at) {
                        if (at == arg1->unk08[row].unk08[col]) {
                            arg1->unk08[row].unk08[col] = 0xFFFFFFFF;
                        } else {
                            arg1->unk08[row].unk08[col] -= 1;
                        }
                    }
                    col++;
                }
                row++;
            }
        }
    }
    arg1->unk04 = arg1->unk04 - 1;
    return arg0;
}

RWp2heapUnk01 *RxHeapGetGlobalHeap(void)
{
    return _rxHeapGlobal;
}

RWp2coreUnk01 *RxPipelineExecute(RWp2coreUnk01 *arg0, void *arg1, int arg2)
{
    RWp2coreUnk02 *head;
    unsigned int ran;
    RWp2coreUnk03 *def;

#ifdef GW_PLATFORM_GCN
    if (arg2 != 0) {
        _rxHeapGlobal->unk18 == 0 ? 1 : _rxHeapReset(_rxHeapGlobal);
    }
#endif
    _rxExecCtxGlobal.unk08 = 1;
    _rxExecCtxGlobal.unk00 = arg0;
    _rxExecCtxGlobal.unk10.unk00 = arg1;
#ifdef GW_PLATFORM_GCN
    _rxExecCtxGlobal.unk10.unk04 = RxHeapGetGlobalHeap();
#endif
    arg0->unk10 = 0;
    head = arg0->unk08;
    def = head->unk00;
    ran = def->unk04.unk00(head, &_rxExecCtxGlobal.unk10);
    if (ran == 0) {
        _rxExecCtxGlobal.unk08 = ran;
    }
    if (arg0->unk10 > 1) {
        arg0->unk10 = 2;
        _rxPacketDestroy(arg0->unk14);
    }
    _rxExecCtxGlobal.unk00 = 0;
    _rxExecCtxGlobal.unk10.unk00 = 0;
    _rxExecCtxGlobal.unk10.unk04 = 0;
    if (_rxExecCtxGlobal.unk08 != 0) {
        return arg0;
    } else {
        return 0;
    }
}

RWp2coreUnk01 *RxPipelineCreate(void)
{
    RWbaerrUnk01 err;
    RWp2coreUnk01 *made;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
               ->unk10(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk00, 0x30409);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
               ->unk10(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk00);
#endif
    if (made != 0) {
        memset(made, 0, sizeof(*made));
        made->unk00 = 0;
        return made;
    } else {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000013, sizeof(*made));
        RwErrorSet(&err);
        return 0;
    }
}

void _rxPipelineDestroy(RWp2coreUnk01 *arg0)
{
    unsigned int total;
    unsigned int done;
    RWp2coreUnk02 *walk;

    if (arg0 == 0) {
        return;
    }
    walk = arg0->unk08;
    total = arg0->unk04;
    done = 0;
    while (done < total) {
        PipelineNodeDestroy(walk, arg0);
        walk++;
        done++;
    }
    arg0->unk08 = 0;
    if (arg0->unk20 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk20);
        arg0->unk20 = 0;
        arg0->unk24 = 0;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
        ->unk14(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk00, arg0);
    arg0 = 0;
}
