#include "gameware/p2define.h"
#include "gameware/p2dep.h"
#include "gameware/p2altmdl.h"
#include "gameware/bapipe.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/rwstring.h"
#include "gameware/version.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
void *memcpy(void *arg0, const void *arg1, unsigned int arg2);
void *__va_arg(RWbaerrUnk02 *arg0, int arg1);

enum {
    stkSlotsPerNode = 0x20,
    stkMaxClusters = 0x20
};

static RWp2defineUnk00 gMemoryLimits = {0, 0};

void *StalacTiteAlloc(unsigned int arg0)
{
    RWbaerrUnk01 err;

    arg0 = (arg0 + 3) & 0xFFFFFFFC;
    gMemoryLimits.unk00 = gMemoryLimits.unk00 - arg0;
    if (gMemoryLimits.unk00 < gMemoryLimits.unk04) {
        gMemoryLimits.unk00 = gMemoryLimits.unk00 + arg0;
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000013, arg0);
        RwErrorSet(&err);
        return 0;
    }
    return gMemoryLimits.unk00;
}

void *StalacMiteAlloc(unsigned int arg0)
{
    RWbaerrUnk01 err;

    arg0 = (arg0 + 3) & 0xFFFFFFFC;
    gMemoryLimits.unk04 += arg0;
    if (gMemoryLimits.unk04 > gMemoryLimits.unk00) {
        gMemoryLimits.unk04 -= arg0;
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000013, arg0);
        RwErrorSet(&err);
        return 0;
    }
    return gMemoryLimits.unk04 - arg0;
}

unsigned int PipelineCalcNumUniqueClusters(RWp2coreUnk01 *arg0)
{
    unsigned int found;
    RWp2coreUnk10 *floor;
    RWp2coreUnk10 *next;
    unsigned int n;
    unsigned int j;
    RWp2coreUnk03 *spec;
    RWp2coreUnk10 *seen;

    found = 0;
    next = 0;
    for (;;) {
        floor = next;
        next = (RWp2coreUnk10 *)0xFFFFFFFF;
        for (n = 0; n < arg0->unk04; n++) {
            spec = arg0->unk08[n].unk00;
            for (j = 0; j < spec->unk20.unk00; j++) {
                seen = spec->unk20.unk04[j].unk00;
                if (seen > floor && seen < next) {
                    next = seen;
                }
            }
        }
        if (next == (RWp2coreUnk10 *)0xFFFFFFFF) {
            break;
        }
        found++;
    }
    return found;
}

static int ReallocAndFixupSuperBlock(RWp2coreUnk01 *arg0, unsigned int arg1)
{
    unsigned int i;
    unsigned int total;
    int shift;
    unsigned char *moved;
    unsigned char *old;
    RWbaerrUnk01 err;

    old = arg0->unk20;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    moved = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(old, arg1, 0x1040409);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    moved = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(old, arg1);
#endif
    if (moved != 0) {
        total = arg0->unk04;
        shift = moved - old;
        arg0->unk20 = moved;
        arg0->unk24 = arg1;
        arg0->unk08 = arg0->unk20;
        (void *)0 == arg0->unk14 ? 0 : (arg0->unk14 = (RWp2altmdlUnk02 *)((unsigned char *)arg0->unk14 + shift));
        (void *)0 == arg0->unk1C ? 0 : (arg0->unk1C = (RWp2depUnk04 *)((unsigned char *)arg0->unk1C + shift));
        for (i = 0; i < total; i++) {
            (void *)0 == arg0->unk08[i].unk08 ? 0
                : (arg0->unk08[i].unk08 = (unsigned int *)((unsigned char *)arg0->unk08[i].unk08 + shift));
            (void *)0 == arg0->unk08[i].unk0C ? 0
                : (arg0->unk08[i].unk0C = (RWp2depUnk03 **)((unsigned char *)arg0->unk08[i].unk0C + shift));
            (void *)0 == arg0->unk08[i].unk10 ? 0
                : (arg0->unk08[i].unk10 = (unsigned int *)((unsigned char *)arg0->unk08[i].unk10 + shift));
            (void *)0 == arg0->unk08[i].unk14 ? 0 : (arg0->unk08[i].unk14 = (unsigned char *)arg0->unk08[i].unk14 + shift);
            (void *)0 == arg0->unk08[i].unk18 ? 0
                : (arg0->unk08[i].unk18 = (unsigned int *)((unsigned char *)arg0->unk08[i].unk18 + shift));
            (void *)0 == arg0->unk08[i].unk1C ? 0
                : (arg0->unk08[i].unk1C = (RWp2coreUnk04 *)((unsigned char *)arg0->unk08[i].unk1C + shift));
        }
    } else {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000013, arg1);
        RwErrorSet(&err);
        return 0;
    }
    return 1;
}

static int LockPipelineExpandData(RWp2coreUnk01 *arg0, RWp2coreUnk01 *arg1)
{
    int i;
    unsigned int *slots;
    RWp2coreUnk04 *marks;
    RWbaerrUnk01 err;

    if (arg0 != arg1) {
        for (i = arg1->unk04 - 1; i >= 0; i--) {
            memcpy(&arg0->unk08[i], &arg1->unk08[i], sizeof(RWp2coreUnk02));
            arg0->unk08[i].unk0C = 0;
            arg0->unk08[i].unk10 = 0;
            arg0->unk08[i].unk14 = 0;
            arg0->unk08[i].unk18 = 0;
            if (arg0->unk08[i].unk24 != 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                arg0->unk08[i].unk20 =
                    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0->unk08[i].unk24, 0x30409);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                arg0->unk08[i].unk20 =
                    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0->unk08[i].unk24);
#endif
                if (arg0->unk08[i].unk20 == 0) {
                    err.unk00 = 1;
                    err.unk04 = _rwerror(0x80000013, arg0->unk08[i].unk24);
                    RwErrorSet(&err);
                    return 0;
                }
                memcpy(arg0->unk08[i].unk20, arg1->unk08[i].unk20, arg0->unk08[i].unk24);
            }
        }
        arg0->unk04 = arg1->unk04;
    }
    slots = (unsigned int *)(arg0->unk08 + ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38);
    for (i = arg1->unk04 - 1; i >= 0; i--) {
        arg0->unk08[i].unk08 = slots + i * stkSlotsPerNode;
        if (arg1->unk08[i].unk08 != 0) {
            memcpy(arg0->unk08[i].unk08, arg1->unk08[i].unk08, stkSlotsPerNode * sizeof(unsigned int));
        }
    }
    marks = (RWp2coreUnk04 *)(slots + ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 *
                                          stkSlotsPerNode);
    for (i = 0; i < arg1->unk04; i++) {
        marks[i].unk00 = 0;
        marks[i].unk04 = 0;
        marks[i].unk08 = 0;
        arg0->unk08[i].unk1C = &marks[i];
    }
    return 1;
}

static unsigned int CalcNodesOutputsCompactedMemSize(RWp2coreUnk01 *arg0)
{
    unsigned int bytes;
    unsigned int n;

    bytes = arg0->unk04 * sizeof(RWp2coreUnk02);
    for (n = 0; n < arg0->unk04; n++) {
        bytes += arg0->unk08->unk04 * sizeof(unsigned int);
    }
    return bytes;
}

static unsigned int CalcUnlockPersistentMemSize(RWp2coreUnk01 *arg0, unsigned int arg1)
{
    unsigned int bytes;
    unsigned int n;
    RWp2coreUnk02 *cur;

    bytes = 0;
    bytes += arg1 * sizeof(RWp2depUnk03);
    bytes += arg1 * sizeof(RWp2depUnk04);
    bytes += arg0->unk04 * arg1 * sizeof(RWp2depUnk03 *);
    bytes += arg0->unk04 * (arg1 + 1) * sizeof(unsigned int);
    for (n = 0; n < arg0->unk04; n++) {
        cur = &arg0->unk08[n];
        if (cur->unk00->unk34 != 0) {
            bytes += cur->unk00->unk34;
        }
        bytes += cur->unk00->unk20.unk00 * sizeof(unsigned int);
    }
    bytes = sizeof(RWp2altmdlUnk02) + (arg1 - 1) * sizeof(RWp2altmdlUnk01) + bytes;
    return bytes;
}

static int _NodeCreate(RWp2coreUnk01 *arg0, RWp2coreUnk02 *arg1, RWp2coreUnk03 *arg2)
{
    int good;
    unsigned int outs;
    RWp2coreUnk04 *mark;
    unsigned int *slot;
    RWbaerrUnk01 manyOuts;
    RWbaerrUnk01 manyClusters;
    RWbaerrUnk01 manyNodes;

    good = 1;
    outs = arg2->unk20.unk0C;
    memset(arg1, 0, sizeof(*arg1));
    if (outs > stkSlotsPerNode) {
        manyOuts.unk00 = 1;
        manyOuts.unk04 = _rwerror(0x29);
        RwErrorSet(&manyOuts);
        good = 0;
    }
    if (arg2->unk20.unk00 > stkMaxClusters) {
        manyClusters.unk00 = 1;
        manyClusters.unk04 = _rwerror(0x28);
        RwErrorSet(&manyClusters);
        good = 0;
    }
    if (_rxPipelineMaxNodes != ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38) {
    }
    if (outs >= ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38) {
        manyNodes.unk00 = 1;
        manyNodes.unk04 = _rwerror(0x2A);
        RwErrorSet(&manyNodes);
        good = 0;
    }
    if (good != 0) {
        slot = (unsigned int *)(arg0->unk08 + ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38);
        slot = slot + arg0->unk04 * stkSlotsPerNode;
        arg1->unk08 = slot;
        arg1->unk04 = outs;
        for (outs = 0; outs < arg1->unk04; outs++) {
            *slot = 0xFFFFFFFF;
            slot++;
        }
        slot = (unsigned int *)(arg0->unk08 + ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38);
        mark = (RWp2coreUnk04 *)(slot + ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 *
                                            stkSlotsPerNode);
        mark = mark + arg0->unk04;
        mark->unk00 = 0;
        mark->unk04 = 0;
        mark->unk08 = 0;
        arg1->unk1C = mark;
        arg1->unk20 = 0;
        arg1->unk24 = 0;
        arg1->unk00 = arg2;
        arg0->unk04 += 1;
    }
    return good;
}

static void PipelineTallyInputs(RWp2coreUnk01 *arg0)
{
    RWp2coreUnk02 *cur;
    unsigned int n;
    int left;
    unsigned int *link;
    int more;

    cur = arg0->unk08;
    for (n = 0; n < arg0->unk04; n++) {
        if (cur->unk00 != 0) {
            cur->unk1C->unk04 = 0;
            cur->unk1C->unk00 = 0;
        }
        cur++;
    }
    cur = arg0->unk08;
    for (n = 0; n < arg0->unk04; n++) {
        if (cur->unk00 != 0 && cur->unk04 != 0) {
            left = cur->unk04;
            link = cur->unk08;
            do {
                if ((int)*link != -1) {
                    arg0->unk08[*link].unk1C->unk00 += 1;
                }
                link++;
                more = --left;
            } while (more != 0);
        }
        cur++;
    }
}

static void PipelineTopSort(RWp2defineUnk01 *arg0, unsigned int arg1)
{
    unsigned int at;
    unsigned int want;
    unsigned int col;
    RWp2coreUnk02 *cur;
    RWp2coreUnk02 *here;
    RWp2coreUnk02 *target;
    unsigned int *atSlots;
    unsigned int *wantSlots;
    RWp2coreUnk04 *atMark;
    RWp2coreUnk04 *wantMark;
    unsigned int k;
    unsigned int succ;
    unsigned int hold;
    RWp2coreUnk04 markCopy;
    RWp2coreUnk02 nodeCopy;

    at = arg0->unk04;
    want = arg1;
    if (at != want) {
        atSlots = arg0->unk00->unk08[at].unk08;
        wantSlots = arg0->unk00->unk08[want].unk08;
        for (k = 0; k < stkSlotsPerNode; k++) {
            hold = atSlots[k];
            atSlots[k] = wantSlots[k];
            wantSlots[k] = hold;
        }
        arg0->unk00->unk08[at].unk08 = wantSlots;
        arg0->unk00->unk08[want].unk08 = atSlots;
        atMark = arg0->unk00->unk08[at].unk1C;
        wantMark = arg0->unk00->unk08[want].unk1C;
        markCopy = *atMark;
        *atMark = *wantMark;
        *wantMark = markCopy;
        arg0->unk00->unk08[at].unk1C = wantMark;
        arg0->unk00->unk08[want].unk1C = atMark;
        nodeCopy = arg0->unk00->unk08[at];
        arg0->unk00->unk08[at] = arg0->unk00->unk08[want];
        arg0->unk00->unk08[want] = nodeCopy;
        for (k = 0; k < arg0->unk00->unk04; k++) {
            cur = &arg0->unk00->unk08[k];
            for (col = 0; col < cur->unk04; col++) {
                if (at == cur->unk08[col]) {
                    cur->unk08[col] = want;
                } else if (want == cur->unk08[col]) {
                    cur->unk08[col] = at;
                }
            }
        }
    }
    here = &arg0->unk00->unk08[arg0->unk04];
    arg0->unk04 = arg0->unk04 + 1;
    if (here->unk04 != 0) {
        for (at = 0; at < here->unk04; at++) {
            succ = here->unk08[at];
            if (succ != 0xFFFFFFFF) {
                target = &arg0->unk00->unk08[succ];
                target->unk1C->unk04 += 1;
                if (target->unk1C->unk00 == target->unk1C->unk04) {
                    PipelineTopSort(arg0, succ);
                }
            }
        }
    }
}

static unsigned int PipelineNode2Index(RWp2coreUnk01 *arg0, RWp2coreUnk02 *arg1)
{
    int at;

    at = arg1 - arg0->unk08;
    if (arg0->unk08 + at == arg1 && at < arg0->unk04) {
        return at;
    }
    return 0xFFFFFFFF;
}

static RWp2coreUnk01 *PipelineUnlockTopSort(RWp2coreUnk01 *arg0)
{
    unsigned int n;
    RWp2defineUnk01 walk;
    RWbaerrUnk01 fedHead;
    RWbaerrUnk01 orphan;
    RWbaerrUnk01 cycle;

    walk.unk00 = arg0;
    walk.unk04 = 0;
    PipelineTallyInputs(arg0);
    if (arg0->unk08[arg0->unk28].unk1C->unk00 != 0) {
        fedHead.unk00 = 1;
        fedHead.unk04 = _rwerror(0x24);
        RwErrorSet(&fedHead);
        return 0;
    }
    for (n = 0; n < arg0->unk04; n++) {
        if (n != arg0->unk28 && arg0->unk08[n].unk1C->unk00 == 0) {
            orphan.unk00 = 1;
            orphan.unk04 = _rwerror(0x22);
            RwErrorSet(&orphan);
            return 0;
        }
    }
    PipelineTopSort(&walk, arg0->unk28);
    for (n = 0; n < arg0->unk04; n++) {
        if (arg0->unk08[n].unk1C->unk00 != arg0->unk08[n].unk1C->unk04) {
            cycle.unk00 = 1;
            cycle.unk04 = _rwerror(0x1C);
            RwErrorSet(&cycle);
            return 0;
        }
    }
    arg0->unk28 = 0;
    return arg0;
}

unsigned int *RxPipelineNodeFindOutputByIndex(RWp2coreUnk02 *arg0, unsigned int arg1)
{
    if (arg0 != 0 && arg0->unk00 != 0 && arg1 < arg0->unk04) {
        return &arg0->unk08[arg1];
    }
    return 0;
}

RWp2coreUnk02 *RxPipelineNodeFindInput(RWp2coreUnk02 *arg0)
{
    if (arg0 != 0 && arg0->unk00 != 0) {
        return arg0;
    }
    return 0;
}

RWp2coreUnk01 *RxLockedPipeUnlock(RWp2coreUnk01 *arg0)
{
    RWbaerrUnk01 badHead;
    unsigned int clusters;
    unsigned int outTotal;
    unsigned int need;
    RWp2coreUnk04 *toMark;
    RWp2coreUnk04 *fromMark;
    unsigned int used;
    unsigned int span;
    unsigned int lockSize;
    unsigned int *nextSlot;
    int failed;
    unsigned int *packed;
    unsigned int undo;
    int i;
    RWp2coreUnk03 *spec;
    RWp2coreUnk02 *cur;
    RWp2coreUnk03 *finDef;
    RWp2coreUnk02 *finNode;
    RWp2coreUnk03 *undoDef;
    RWp2coreUnk02 *undoNode;
    RWbaerrUnk01 noPipe;
    RWbaerrUnk01 unlocked;

    if (arg0 != 0 && arg0->unk00 != 0) {
        if (arg0->unk04 != 0) {
            outTotal = 0;
            failed = 0;
            undo = 0;
            if (arg0->unk28 >= arg0->unk04 || arg0->unk08[arg0->unk28].unk00 == 0) {
                badHead.unk00 = 1;
                badHead.unk04 = _rwerror(0x24);
                RwErrorSet(&badHead);
                return 0;
            }
            clusters = PipelineCalcNumUniqueClusters(arg0);
            lockSize = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 * sizeof(RWp2coreUnk02) +
                       ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 * 0x80 +
                       ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 * sizeof(RWp2coreUnk04);
            need = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 * sizeof(RWp2coreUnk04);
            need += CalcNodesOutputsCompactedMemSize(arg0);
            need = arg0->unk04 * sizeof(RWp2depUnk00) + arg0->unk04 * clusters * sizeof(RWp2depUnk01) +
                   arg0->unk04 * clusters * sizeof(RWp2depUnk02) + need;
            need += CalcUnlockPersistentMemSize(arg0, clusters);
            used = lockSize;
            if (need > used) {
                used = need;
            }
            if (used > arg0->unk24 && ReallocAndFixupSuperBlock(arg0, used) == 0) {
                return 0;
            }
            gMemoryLimits.unk00 = (unsigned char *)arg0->unk20 + used;
            gMemoryLimits.unk04 = 0;
            arg0 = PipelineUnlockTopSort(arg0);
            if (arg0 == 0) {
                return 0;
            }
            nextSlot = (unsigned int *)(arg0->unk08 +
                                        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38);
            fromMark = (RWp2coreUnk04 *)(nextSlot + ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])
                                                            ->unk38 *
                                                        stkSlotsPerNode);
            fromMark = fromMark + (arg0->unk04 - 1);
            toMark = (RWp2coreUnk04 *)((unsigned char *)arg0->unk20 + used);
            toMark = toMark - 1;
            for (i = arg0->unk04 - 1; i >= 0; i--) {
                memcpy(toMark, fromMark, sizeof(RWp2coreUnk04));
                arg0->unk08[i].unk1C = toMark;
                fromMark--;
                toMark--;
            }
            packed = (unsigned int *)(arg0->unk08 + arg0->unk04);
            for (i = 0; i < arg0->unk04; i++) {
                if (arg0->unk08[i].unk04 == 0) {
                    arg0->unk08[i].unk08 = 0;
                } else {
                    memcpy(packed, nextSlot, arg0->unk08[i].unk04 * sizeof(unsigned int));
                    arg0->unk08[i].unk08 = packed;
                }
                nextSlot = nextSlot + stkSlotsPerNode;
                packed = packed + arg0->unk08[i].unk04;
                outTotal += arg0->unk08[i].unk04;
            }
            gMemoryLimits.unk04 = (unsigned char *)(nextSlot + outTotal);
            gMemoryLimits.unk00 = (unsigned char *)fromMark;
            if (_rxChaseDependencies(arg0) != 0) {
                return 0;
            }
            span = gMemoryLimits.unk04 - (unsigned char *)arg0->unk20;
            if (ReallocAndFixupSuperBlock(arg0, span) == 0) {
                goto relock;
            }
            for (i = 0; i < arg0->unk04; i++) {
                arg0->unk08[i].unk1C = 0;
            }
            for (i = arg0->unk04 - 1; i >= 0; i--) {
                spec = arg0->unk08[i].unk00;
                cur = &arg0->unk08[i];
                if (spec->unk3C++ == 0 && spec->unk04.unk04 != 0 && spec->unk04.unk04(spec) == 0) {
                    undo = arg0->unk04 - 1 - i;
                    failed = 1;
                    break;
                }
                if (spec->unk04.unk0C != 0 && spec->unk04.unk0C(cur) == 0) {
                    spec->unk3C -= 1;
                    if (spec->unk3C == 0 && spec->unk04.unk08 != 0) {
                        spec->unk04.unk08(spec);
                    }
                    undo = arg0->unk04 - 1 - i;
                    failed = 1;
                    break;
                }
            }
            if (failed == 0) {
                for (i = arg0->unk04 - 1; i >= 0; i--) {
                    finDef = arg0->unk08[i].unk00;
                    finNode = &arg0->unk08[i];
                    if (finDef->unk04.unk14 != 0 && finDef->unk04.unk14(finNode, arg0) == 0) {
                        undo = arg0->unk04;
                        failed = 1;
                        break;
                    }
                }
            }
            if (failed != 0) {
                for (i = arg0->unk04 - 1 - (undo - 1); i < arg0->unk04; i++) {
                    undoDef = arg0->unk08[i].unk00;
                    undoNode = &arg0->unk08[i];
                    if (undoDef->unk04.unk10 != 0) {
                        undoDef->unk04.unk10(undoNode);
                    }
                    undoDef->unk3C -= 1;
                    if (undoDef->unk3C == 0 && undoDef->unk04.unk08 != 0) {
                        undoDef->unk04.unk08(undoDef);
                    }
                }
                goto relock;
            }
        }
        arg0->unk00 = 0;
        return arg0;
    }
    if (arg0 == 0) {
        noPipe.unk00 = 1;
        noPipe.unk04 = _rwerror(0x80000016);
        RwErrorSet(&noPipe);
    } else {
        unlocked.unk00 = 1;
        unlocked.unk04 = _rwerror(0x34);
        RwErrorSet(&unlocked);
    }
    return 0;
relock:
    LockPipelineExpandData(arg0, arg0);
    return 0;
}

RWp2coreUnk01 *RxPipelineLock(RWp2coreUnk01 *arg0)
{
    unsigned int n;
    RWp2coreUnk06 *calls;
    unsigned int want;
    RWbaerrUnk01 err;

    if (arg0->unk00 == 0) {
        want = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 * sizeof(RWp2coreUnk02) +
               ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 * 0x80 +
               ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38 * sizeof(RWp2coreUnk04);
        if (arg0->unk08 != 0) {
            if (want > arg0->unk24 && ReallocAndFixupSuperBlock(arg0, want) == 0) {
                return 0;
            }
            if (LockPipelineExpandData(arg0, arg0) == 0) {
                return 0;
            }
        } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            arg0->unk20 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(want, 0x1030409);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            arg0->unk20 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(want);
#endif
            if (arg0->unk20 == 0) {
                err.unk00 = 1;
                err.unk04 = _rwerror(0x80000013, want);
                RwErrorSet(&err);
                return 0;
            }
            arg0->unk24 = want;
            arg0->unk08 = arg0->unk20;
        }
        arg0->unk00 = 1;
        if (arg0->unk08 != 0) {
            for (n = 0; n < arg0->unk04; n++) {
                calls = &arg0->unk08[n].unk00->unk04;
                if (calls->unk10 != 0) {
                    calls->unk10(&arg0->unk08[n]);
                }
                if (--arg0->unk08[n].unk00->unk3C == 0 && calls->unk08 != 0) {
                    calls->unk08(arg0->unk08[n].unk00);
                }
                arg0->unk08[n].unk0C = 0;
            }
        }
    }
    return arg0;
}

RWp2coreUnk02 *RxPipelineFindNodeByName(RWp2coreUnk01 *arg0, char *arg1, RWp2coreUnk02 *arg2, int *arg3)
{
    RWp2coreUnk02 *cur;
    int left;
    int usable;
    int named;
    int searchable;

    usable = 0;
    named = 0;
    if (arg0 != 0 && arg1 != 0) {
        named = 1;
    }
    if (named != 0 && arg0->unk04 != 0) {
        usable = 1;
    }
    searchable = usable;
    if (searchable != 0) {
        cur = arg0->unk08;
        left = arg0->unk04;
        if (arg2 != 0) {
            while (cur != arg2 && left > 0) {
                cur++;
                left--;
            }
            cur++;
            left--;
        }
        while (left > 0) {
            if (cur->unk00 != 0 &&
                ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk24(cur->unk00->unk00, arg1) == 0) {
                if (arg3 != 0) {
                    *arg3 = arg0->unk04 - left;
                }
                return cur;
            }
            cur++;
            left--;
        }
    }
    if (arg3 != 0) {
        *arg3 = -1;
    }
    return 0;
}

RWp2coreUnk01 *RxLockedPipeAddFragment(RWp2coreUnk01 *arg0, unsigned int *arg1, RWp2coreUnk03 *arg2, ...)
{
    unsigned int made;
    unsigned int first;
    RWp2coreUnk02 *cur;
    unsigned int count;
    RWp2coreUnk03 *spec;
    RWp2coreUnk02 *prev;
#ifdef GW_PLATFORM_GCN
    RWbaerrUnk02 list;
#endif
#ifdef GW_PLATFORM_PS2
    char *list;
#endif
    RWbaerrUnk01 full;
    RWbaerrUnk01 noPipe;
    RWbaerrUnk01 unlocked;

    if (arg0 != 0 && arg0->unk00 != 0) {
        count = 0;
#ifdef GW_PLATFORM_GCN
        ((void)arg2, __builtin_va_info(&list));
#endif
#ifdef GW_PLATFORM_PS2
        list = (char *)__builtin_next_arg(arg2) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
#endif
        for (spec = arg2; spec != 0;) {
            count++;
#ifdef GW_PLATFORM_GCN
            spec = *(RWp2coreUnk03 **)__va_arg(&list, 1);
#endif
#ifdef GW_PLATFORM_PS2
            list += 8;
            spec = *(RWp2coreUnk03 **)(list - 8);
#endif
        }
        if (count != 0) {
            prev = 0;
            if (arg0->unk04 + count > ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk38) {
                full.unk00 = 1;
                full.unk04 = _rwerror(0x2A);
                RwErrorSet(&full);
                return 0;
            }
            first = arg0->unk04;
            made = 0;
#ifdef GW_PLATFORM_GCN
            ((void)arg2, __builtin_va_info(&list));
#endif
#ifdef GW_PLATFORM_PS2
            list = (char *)__builtin_next_arg(arg2) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
#endif
            for (spec = arg2; spec != 0;) {
                cur = &arg0->unk08[first + made];
                if (_NodeCreate(arg0, cur, spec) == 0) {
                    break;
                }
                if (prev != 0 &&
                    RxLockedPipeAddPath(arg0, RxPipelineNodeFindOutputByIndex(prev, 0), RxPipelineNodeFindInput(cur)) ==
                        0) {
                    PipelineNodeDestroy(cur, arg0);
                    break;
                }
                prev = cur;
                made++;
#ifdef GW_PLATFORM_GCN
                spec = *(RWp2coreUnk03 **)__va_arg(&list, 1);
#endif
#ifdef GW_PLATFORM_PS2
                list += 8;
                spec = *(RWp2coreUnk03 **)(list - 8);
#endif
            }
            if (made == count) {
                if (arg1 != 0) {
                    *arg1 = first;
                }
                return arg0;
            }
            while (made-- != 0) {
                PipelineNodeDestroy(&arg0->unk08[(first - 1) + (made + 1)], arg0);
            }
        }
    } else if (arg0 == 0) {
        noPipe.unk00 = 1;
        noPipe.unk04 = _rwerror(0x80000016);
        RwErrorSet(&noPipe);
    } else {
        unlocked.unk00 = 1;
        unlocked.unk04 = _rwerror(0x34);
        RwErrorSet(&unlocked);
    }
    return 0;
}

RWp2coreUnk01 *RxLockedPipeAddPath(RWp2coreUnk01 *arg0, unsigned int *arg1, RWp2coreUnk02 *arg2)
{
    unsigned int at;

    if (arg0 != 0 && arg0->unk00 != 0 && arg1 != 0 && *arg1 == 0xFFFFFFFF && arg2 != 0 && arg2->unk00 != 0) {
        at = PipelineNode2Index(arg0, arg2);
        if (at != 0xFFFFFFFF) {
            *arg1 = at;
            return arg0;
        }
    }
    if (0 != arg2->unk00) {
    }
    if (*arg1 != 0xFFFFFFFF) {
    }
    return 0;
}
