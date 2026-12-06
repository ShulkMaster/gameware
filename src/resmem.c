#include "gameware/resmem.h"
#include "gameware/version.h"

enum {
    stkHeaderSize = 0x20,
    stkAlignMask = 0x1F,
    stkSplitMin = 0x40
};

static void splitBlock(RWresmemUnk00 *arg0, unsigned int arg1)
{
    RWresmemUnk00 *rest = (RWresmemUnk00 *)((unsigned int)arg0 + arg1 + stkHeaderSize);

    if (arg0->unk04 != 0 && (~arg0->unk04->unk10 & 1) != 0) {
        rest->unk04 = arg0->unk04->unk04;
        rest->unk0C = arg0->unk04->unk0C + (arg0->unk0C - arg1);
    } else {
        rest->unk04 = arg0->unk04;
        rest->unk0C = arg0->unk0C - arg1 - stkHeaderSize;
    }
    arg0->unk04 = rest;
    rest->unk10 = 0;
    rest->unk08 = arg0;
    if (rest->unk04 != 0) {
        rest->unk04->unk08 = rest;
    }
    arg0->unk0C = arg1;
    rest->unk00 = arg0->unk00;
}

int _rwResHeapInit(void *arg0, unsigned int arg1)
{
    unsigned int hi;
    unsigned int lo;
    int room;
    RWresmemUnk00 *blk;
    RWresmemUnk01 *pool;

    pool = arg0;
    lo = ((unsigned int)arg0 + sizeof(*pool) + stkAlignMask) & ~stkAlignMask;
    hi = ((unsigned int)arg0 + arg1) & ~stkAlignMask;
    room = hi - lo - stkHeaderSize;
    if (room < stkHeaderSize) {
        return 0;
    }
    blk = (RWresmemUnk00 *)lo;
    blk->unk00 = pool;
    blk->unk04 = 0;
    blk->unk08 = 0;
    blk->unk10 = 0;
    blk->unk0C = room;
    pool->unk00 = blk;
    pool->unk04 = blk;
    return 1;
}

int _rwResHeapClose(void *arg0)
{
    return 1;
}

void _rwResHeapFree(void *arg0)
{
    RWresmemUnk00 *blk;
    RWresmemUnk00 *lower;
    RWresmemUnk00 *upper;

    blk = (RWresmemUnk00 *)((unsigned int)arg0 - stkHeaderSize);
    blk->unk10 = 0;
    lower = blk->unk08;
    upper = blk->unk04;
    if (blk->unk00->unk04 == 0 || blk < blk->unk00->unk04) {
        blk->unk00->unk04 = blk;
    }
    if (lower != 0) {
        if ((~lower->unk10 & 1) != 0) {
            lower->unk04 = upper;
            if (upper != 0) {
                upper->unk08 = lower;
            }
            lower->unk0C = lower->unk0C + (stkHeaderSize + blk->unk0C);
            blk = lower;
        }
    }
    if (upper != 0) {
        if ((~upper->unk10 & 1) != 0) {
            blk->unk04 = upper->unk04;
            if (upper->unk04 != 0) {
                upper->unk04->unk08 = blk;
            }
            blk->unk0C = blk->unk0C + (stkHeaderSize + upper->unk0C);
        }
    }
}

void *_rwResHeapAlloc(void *arg0, unsigned int arg1)
{
    RWresmemUnk00 *walk;
    RWresmemUnk00 *hit;
    RWresmemUnk01 *pool;

    pool = arg0;
    arg1 = arg1 + stkAlignMask;
    arg1 = arg1 & ~stkAlignMask;
    hit = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    for (walk = pool->unk04; walk && hit == 0; walk = walk->unk04) {
        if ((~walk->unk10 & 1) != 0) {
            if (walk->unk0C >= arg1) {
                hit = walk;
            }
        }
    }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    for (walk = pool->unk04; walk; walk = walk->unk04) {
        if ((~walk->unk10 & 1) != 0) {
            if (walk->unk0C >= arg1) {
                if (hit == 0 || walk->unk0C < hit->unk0C) {
                    hit = walk;
                }
            }
        }
    }
#endif
    if (hit == 0) {
        return 0;
    }
    if (hit->unk0C > arg1 + stkSplitMin) {
        splitBlock(hit, arg1);
    }
    if (hit == pool->unk04) {
        do {
            pool->unk04 = pool->unk04->unk04;
        } while (pool->unk04 != 0 && (pool->unk04->unk10 & 1) != 0);
    }
    hit->unk10 = 1;
    return (void *)((unsigned int)hit + stkHeaderSize);
}
