#include "gameware/p2heap.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

enum {
    stkEntryStep = 0x20,
    stkStartAlign = 0x7F,
    stkSpanAlign = 0x1F,
    stkMinHeap = 0x400,
    stkMinSpan = 0x80
};

static RWp2heapUnk00 *HeapFreeBlocksNewEntry(RWp2heapUnk01 *arg0)
{
    RWp2heapUnk00 *walk;
    RWp2heapUnk00 *table;
    unsigned int live;

    table = arg0->unk0C;
    live = arg0->unk14;
    if (arg0->unk10 <= live) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                    ->unk00.unk08(arg0->unk0C, (arg0->unk10 = arg0->unk10 + stkEntryStep) * sizeof(RWp2heapUnk00),
                                  0x1030409);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                    ->unk00.unk08(arg0->unk0C, (arg0->unk10 = arg0->unk10 + stkEntryStep) * sizeof(RWp2heapUnk00));
#endif
        if (table == 0) {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000013, arg0->unk10 * sizeof(RWp2heapUnk00));
            RwErrorSet(&err);
            arg0->unk10 = arg0->unk10 - stkEntryStep;
        } else {
            if (table != arg0->unk0C && live != 0) {
                walk = table;
                do {
                    walk->unk04->unk0C = walk;
                } while ((walk = walk + 1, live = live - 1) != 0);
            }
            arg0->unk0C = table;
        }
    }
    if (table != 0) {
        table = table + arg0->unk14++;
    }
    return table;
}

static void HeapFreeBlocksDeleteEntry(RWp2heapUnk01 *arg0, RWp2heapUnk00 *arg1)
{
    if (arg0->unk0C + (arg0->unk14 - 1) != arg1) {
        *arg1 = *(arg0->unk0C + (arg0->unk14 - 1));
        arg1->unk04->unk0C = arg1;
    }
    arg0->unk14 = arg0->unk14 - 1;
}

static RWp2heapUnk03 *HeapSuperBlockCreate(unsigned int arg0)
{
    RWp2heapUnk03 *span;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    span = ((RWbadeviceUnk05 *)RwEngineInstance)
               ->unk134.unk00.unk00(arg0 + (sizeof(RWp2heapUnk03) + stkStartAlign), 0x1040409);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    span = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
               ->unk00.unk00(arg0 + (sizeof(RWp2heapUnk03) + stkStartAlign));
#endif
    if (span != 0) {
        span->unk00 = (RWp2heapUnk02 *)(((unsigned int)(span + 1) + stkStartAlign) & ~stkStartAlign);
        span->unk04 = arg0;
        span->unk08 = 0;
    }
    return span;
}

static void HeapSuperBlockDestroy(RWp2heapUnk03 *arg0)
{
    if (arg0 == 0) {
        return;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
}

static int HeapSuperBlockReset(RWp2heapUnk03 *arg0, RWp2heapUnk03 *arg1, RWp2heapUnk01 *arg2)
{
    RWp2heapUnk02 *body;
    RWp2heapUnk02 *link;
    RWp2heapUnk00 *slot;
    RWp2heapUnk02 *trail;
    RWp2heapUnk02 *lead;

    slot = HeapFreeBlocksNewEntry(arg2);
    if (slot != 0) {
        lead = arg0->unk00;
        body = lead + 1;
        trail = (RWp2heapUnk02 *)((unsigned int)arg0->unk00 + arg0->unk04) - 1;
        lead->unk00 = 0;
        lead->unk04 = 0;
        lead->unk08 = 0;
        lead->unk0C = 0;
        *trail = *lead;
        lead->unk04 = body;
        body->unk00 = lead;
        body->unk04 = trail;
        trail->unk00 = body;
        body->unk08 = (unsigned int)trail - (unsigned int)(body + 1);
        body->unk0C = slot;
        slot->unk04 = body;
        slot->unk00 = body->unk08;
        if (arg1 != 0) {
            link = (RWp2heapUnk02 *)((unsigned int)arg1->unk00 + arg1->unk04) - 1;
            link->unk04 = lead;
            lead->unk00 = link;
        }
        return 1;
    }
    return 0;
}

void RxHeapFree(RWp2heapUnk01 *arg0, void *arg1)
{
    RWp2heapUnk00 *slot;
    int above;
    int below;
    RWp2heapUnk02 *blk;

    blk = (RWp2heapUnk02 *)((unsigned int)arg1 - sizeof(RWp2heapUnk02));
    below = blk->unk00 != 0 && blk->unk00->unk0C != 0;
    above = blk->unk04 != 0 && blk->unk04->unk0C != 0;
    if (below != 0) {
        if (above != 0) {
            HeapFreeBlocksDeleteEntry(arg0, blk->unk04->unk0C);
            blk->unk00->unk08 += blk->unk08 + blk->unk04->unk08 + 2 * sizeof(RWp2heapUnk02);
            blk->unk00->unk0C->unk00 = blk->unk00->unk08;
            blk->unk00->unk04 = blk->unk04->unk04;
            if (blk->unk04->unk04 != 0) {
                blk->unk04->unk04->unk00 = blk->unk00;
            }
        } else {
            blk->unk00->unk08 += sizeof(RWp2heapUnk02) + blk->unk08;
            blk->unk00->unk0C->unk00 = blk->unk00->unk08;
            blk->unk00->unk04 = blk->unk04;
            if (blk->unk04 != 0) {
                blk->unk04->unk00 = blk->unk00;
            }
        }
    } else if (above != 0) {
        blk->unk08 += sizeof(RWp2heapUnk02) + blk->unk04->unk08;
        blk->unk0C = blk->unk04->unk0C;
        blk->unk04->unk0C->unk04 = blk;
        blk->unk04->unk0C->unk00 = blk->unk08;
        blk->unk04 = blk->unk04->unk04;
        if (blk->unk04 != 0) {
            blk->unk04->unk00 = blk;
        }
    } else {
        slot = HeapFreeBlocksNewEntry(arg0);
        if (slot != 0) {
            slot->unk04 = blk;
            slot->unk00 = blk->unk08;
            blk->unk0C = slot;
        }
    }
}

int _rxHeapReset(RWp2heapUnk01 *arg0)
{
    RWp2heapUnk03 *done;
    RWp2heapUnk03 *span;

    done = 0;
    arg0->unk14 = 0;
    for (span = arg0->unk04->unk08; span != 0; span = span->unk08) {
        if (HeapSuperBlockReset(span, done, arg0) == 0) {
            return 0;
        }
        if (done == 0) {
            arg0->unk08 = span->unk00;
        }
        done = span;
    }
    span = arg0->unk04;
    if (HeapSuperBlockReset(span, done, arg0) == 0) {
        return 0;
    }
    if (done == 0) {
        arg0->unk08 = span->unk00;
    }
    arg0->unk18 = 0;
    return 1;
}

void RxHeapDestroy(RWp2heapUnk01 *arg0)
{
    RWp2heapUnk03 *after;
    RWp2heapUnk03 *span;

    if (arg0 == 0) {
        return;
    }
    if (arg0->unk0C != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk0C);
        arg0->unk0C = 0;
    }
    for (span = arg0->unk04; span != 0; span = after) {
        after = span->unk08;
        HeapSuperBlockDestroy(span);
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
    arg0 = 0;
}

RWp2heapUnk01 *RxHeapCreate(unsigned int arg0)
{
    int ready;
    RWp2heapUnk03 *span;
    RWp2heapUnk01 *made;

    if (arg0 < stkMinHeap) {
        arg0 = stkMinHeap;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(sizeof(RWp2heapUnk01), 0x40409);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(sizeof(RWp2heapUnk01));
#endif
    if (made != 0) {
        arg0 = (arg0 + stkSpanAlign) & ~stkSpanAlign;
        if (arg0 < stkMinSpan) {
            arg0 = stkMinSpan;
        }
        span = HeapSuperBlockCreate(arg0);
        if (span != 0) {
            made->unk00 = arg0;
            made->unk04 = span;
            made->unk0C = 0;
            made->unk10 = 0;
            made->unk14 = 0;
            made->unk18 = 1;
            if (made->unk18 == 0) {
                ready = 1;
            } else {
                ready = _rxHeapReset(made);
            }
            if (ready != 0) {
                return made;
            }
            HeapSuperBlockDestroy(span);
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(made);
    }
    return 0;
}
