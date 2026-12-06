#include "gameware/baresour.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/resmem.h"
#include "gameware/version.h"

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
RWbaresourUnk00 resourcesModule;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static RWbaresourUnk00 resourcesModule;
#endif

static RWbaresourUnk02 *ResourcesInit(RWbaresourUnk02 *arg0, unsigned int arg1)
{
    RWbaerrUnk01 nomem;
    RWbaerrUnk01 noheap;
    RWbaresourUnk01 *first;
    RWbaresourUnk01 *second;

    if (arg1 != 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        arg0->unk0C = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg1, 0x4040B);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        arg0->unk0C = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg1);
#endif
        if (arg0->unk0C == 0) {
            nomem.unk00 = 1;
            nomem.unk04 = _rwerror(0x80000013, arg1);
            RwErrorSet(&nomem);
            return 0;
        }
        if (_rwResHeapInit(arg0->unk0C, arg1) == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk0C);
            noheap.unk00 = 1;
            noheap.unk04 = _rwerror(0xC, 0);
            RwErrorSet(&noheap);
            return 0;
        }
    } else {
        arg0->unk0C = 0;
    }
    arg0->unk10.unk00 = &arg0->unk10;
    first = &arg0->unk10;
    arg0->unk10.unk04 = first;
    arg0->unk18.unk00 = &arg0->unk18;
    second = &arg0->unk18;
    arg0->unk18.unk04 = second;
    arg0->unk24 = &arg0->unk10;
    arg0->unk20 = &arg0->unk18;
    arg0->unk00 = arg1;
    arg0->unk04 = 0;
    arg0->unk08 = 0;
    return arg0;
}

void *_rwResourcesOpen(void *arg0, int arg1, int arg2)
{
    unsigned int capacity;

    resourcesModule.unk00 = arg1;
    capacity = ((RWbadeviceUnk01 *)&RwEngineInstance[stkEnginePhase])->unk04;
    if (ResourcesInit((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00], capacity) == 0) {
        return 0;
    }
    resourcesModule.unk04 += 1;
    return arg0;
}

void *_rwResourcesClose(void *arg0, int arg1, int arg2)
{
    RwResourcesEmptyArena();
    _rwResHeapClose(((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk0C);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(
        ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk0C);
    ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk0C = 0;
    resourcesModule.unk04 -= 1;
    return arg0;
}

int RwResourcesFreeResEntry(RWbaresourUnk03 *arg0)
{
    RWbaresourUnk01 *prior;

    if (arg0->unk14 != 0) {
        arg0->unk14(arg0);
    }
    if (arg0->unk10 != 0) {
        *arg0->unk10 = 0;
    }
    if (arg0->unk00.unk00 != 0) {
        arg0->unk00.unk04->unk00 = arg0->unk00.unk00;
        prior = arg0->unk00.unk04;
        arg0->unk00.unk00->unk04 = prior;
        ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk04 -= arg0->unk08;
        _rwResHeapFree(arg0);
    } else {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
    }
    return 1;
}

void _rwResourcesPurge(void)
{
    RWbaresourUnk01 *recent;
    RWbaresourUnk01 *old;
    RWbaresourUnk01 *tail;
    RWbaresourUnk01 *lead;

    recent = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24;
    old = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk20;
    if (old->unk00 != old) {
        if (recent->unk00 == recent) {
            recent->unk00 = old->unk00;
            recent->unk00->unk04 = recent;
            recent->unk04 = old->unk04;
            recent->unk04->unk00 = recent;
            (void)(old->unk00 = old, old->unk04 = old);
        } else {
            tail = recent->unk04;
            lead = old->unk00;
            tail->unk00 = lead;
            lead->unk04 = tail;
            tail = old->unk04;
            tail->unk00 = recent;
            recent->unk04 = tail;
            (void)(old->unk00 = old, old->unk04 = old);
        }
    }
    ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24 = old;
    ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk20 = recent;
    ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk08 = 0;
}

RWbaresourUnk03 *RwResourcesAllocateResEntry(void *arg0, RWbaresourUnk03 **arg1, int arg2, RWCBResEntryWaitDone arg3)
{
    RWbaresourUnk01 *anchor;
    RWbaresourUnk03 *item;
    int full;
    RWbaresourUnk01 *oldest;
    RWbaerrUnk01 exhausted;

    for (full = 0; !full;) {
        item = _rwResHeapAlloc(((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk0C,
                               sizeof(RWbaresourUnk03) + arg2);
        if (item) {
            (void)(item->unk00.unk00 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00,
                   item->unk00.unk04 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24,
                   ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00->unk04 = &item->unk00,
                   ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00 = &item->unk00);
            item->unk0C = arg0;
            item->unk08 = arg2;
            item->unk10 = arg1;
            item->unk14 = arg3;
            ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk04 += arg2;
            if (arg1 != 0) {
                *arg1 = item;
            }
            return item;
        }
        oldest = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk20->unk04;
        anchor = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk20;
        if (oldest != anchor) {
            item = (RWbaresourUnk03 *)oldest;
            RwResourcesFreeResEntry(item);
            continue;
        }
        oldest = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk04;
        anchor = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24;
        if (oldest != anchor) {
            item = (RWbaresourUnk03 *)oldest;
            ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk08 += item->unk08;
            RwResourcesFreeResEntry(item);
            continue;
        }
        full = 1;
    }
    if (arg1 != 0) {
        *arg1 = 0;
    }
    exhausted.unk00 = 1;
    exhausted.unk04 = _rwerror(0xC, arg2);
    RwErrorSet(&exhausted);
    return 0;
}

int RwResourcesSetArenaSize(unsigned int arg0)
{
    if (resourcesModule.unk04 == 0) {
        ((RWbadeviceUnk01 *)&RwEngineInstance[stkEnginePhase])->unk04 = arg0;
        return 1;
    } else {
        RWbaresourUnk02 *block;
        RWbaerrUnk01 nomem;
        RWbaerrUnk01 noheap;

        block = (RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00];
        block->unk00 = arg0;
        RwResourcesEmptyArena();
        _rwResHeapClose(block->unk0C);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(block->unk0C);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        block->unk0C = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0, 0x3040B);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        block->unk0C = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0);
#endif
        if (block->unk0C == 0) {
            block->unk00 = 0;
            nomem.unk00 = 1;
            nomem.unk04 = _rwerror(0x80000013, arg0);
            RwErrorSet(&nomem);
            return 0;
        }
        if (_rwResHeapInit(block->unk0C, arg0) == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(block->unk0C);
            noheap.unk00 = 1;
            noheap.unk04 = _rwerror(0xC, 0);
            RwErrorSet(&noheap);
            return 0;
        }
        return 1;
    }
}

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void RwResourcesUseResEntry(RWbaresourUnk03 *arg0)
{
    RWbaresourUnk01 *prior;

    if (arg0->unk00.unk00 == 0) {
        return;
    }
    arg0->unk00.unk04->unk00 = arg0->unk00.unk00;
    prior = arg0->unk00.unk04;
    arg0->unk00.unk00->unk04 = prior;
    arg0->unk00.unk00 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00;
    arg0->unk00.unk04 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24;
    ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00->unk04 = &arg0->unk00;
    ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00 = &arg0->unk00;
}
#endif

int RwResourcesEmptyArena(void)
{
    RWbaresourUnk01 *walk;
    RWbaresourUnk01 *stop;
    RWbaresourUnk01 *victim;

    ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk10.unk04->unk00 =
        ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk18.unk00;
    walk = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk10.unk00;
    stop = &((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk18;
    while (walk != stop) {
        victim = walk;
        walk = walk->unk00;
        RwResourcesFreeResEntry((RWbaresourUnk03 *)victim);
    }
    (void)(((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk10.unk00 =
               &((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk10,
           ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk10.unk04 =
               &((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk10);
    (void)(((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk18.unk00 =
               &((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk18,
           ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk18.unk04 =
               &((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk18);
    ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk08 = 0;
    return 1;
}
