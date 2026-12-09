#include "gameware/dlbrkpt.h"
#include "gameware/badevice.h"
#include "dolphin/gx.h"
#include "dolphin/os.h"

void *memset(void *arg0, int arg1, unsigned int arg2);

int RwGxBreakPt_bQInitialized;
RWCBRwDlBreakPtCallback RwGxBreakPt_Callback;
GXBreakPtCallback RwGxBreakPt_PreviousCallback;
GXDrawDoneCallback RwGxDrawDone_PreviousCallback;
int _RwGxBreakPtInitialQueueSize = 16;
RWdlbrkptUnk00 RwGxBreakPt_Q;

static void MWY_GCN_RW_GxBreakPtCallback_ForRW(void *arg0)
{
    RWCBRwDlBreakPtCallback notify;

    (void)arg0;
    notify = RwGxBreakPt_Callback;
    if (notify != 0) {
        notify();
    }
}

static int i_SkipInactiveGxBreakPts(void)
{
    RWdlbrkptUnk01 *item;
    int size;
    int pos;
    int left;

    left = RwGxBreakPt_Q.unk10;
    pos = RwGxBreakPt_Q.unk14;
    size = RwGxBreakPt_Q.unk0C;
    item = RwGxBreakPt_Q.unk1C + pos;
    for (; left > 0 && item->unk04 == 0; left -= 1) {
        pos += 1;
        if (pos >= size) {
            pos -= size;
        }
        item = RwGxBreakPt_Q.unk1C + pos;
    }
    RwGxBreakPt_Q.unk10 = left;
    RwGxBreakPt_Q.unk14 = pos;
    return left;
}

static void i_AdvanceToNextGxBreakPt(void)
{
    RWdlbrkptUnk01 *item;
    int pos;
    int left;

    left = i_SkipInactiveGxBreakPts();
    if (left != 0) {
        pos = RwGxBreakPt_Q.unk14;
        item = RwGxBreakPt_Q.unk1C + pos;
        RwGxBreakPt_Q.unk03 = 1;
        RwGxBreakPt_Q.unk04 = item->unk00;
        RwGxBreakPt_Q.unk08 = pos;
        GXEnableBreakPt(item->unk00);
        return;
    }
    RwGxBreakPt_Q.unk03 = 0;
    GXDisableBreakPt();
}

static int i_FindGxBreakPt(void *arg0)
{
    RWdlbrkptUnk01 *item;
    int size;
    int pos;
    int left;
    int match;

    match = -1;
    left = RwGxBreakPt_Q.unk10;
    pos = RwGxBreakPt_Q.unk14;
    size = RwGxBreakPt_Q.unk0C;
    item = RwGxBreakPt_Q.unk1C + pos;
    for (; left != 0; left -= 1) {
        if (item->unk00 == arg0) {
            if (match < 0) {
                match = pos;
            }
            if (item->unk04 == 0) {
                return pos;
            }
        }
        pos += 1;
        if (pos >= size) {
            pos -= size;
        }
        item = RwGxBreakPt_Q.unk1C + pos;
    }
    return match;
}

static void MWY_GCN_RW_GxDrawDoneCallback_General(void)
{
    RWdlbrkptUnk01 *item;
    int pos;

    if (RwGxBreakPt_Q.unk18 > 0) {
        if (RwGxBreakPt_Q.unk01 != 0) {
            if (RwGxBreakPt_Q.unk03 != 0) {
                pos = RwGxBreakPt_Q.unk14;
                item = RwGxBreakPt_Q.unk1C + pos;
                item->unk08(item->unk0C);
                MWY_GCN_RW_RestartFromGxBreakPtCurrent();
            }
        }
    }
    RwGxBreakPt_Q.unk18 -= 1;
}

static void MWY_GCN_RW_GxBreakPtCallback_General(void)
{
    RWdlbrkptUnk01 *item;
    int left;
    int pos;
    int moved;
    void *origin;
    int saved;

    saved = OSDisableInterrupts();
    RwGxBreakPt_Q.unk00 = 1;
    if (RwGxBreakPt_Q.unk03 != 0) {
        origin = RwGxBreakPt_Q.unk04;
    } else {
        origin = 0;
    }
    do {
        moved = 0;
        RwGxBreakPt_Q.unk01 = 0;
        RwGxBreakPt_Q.unk02 = 0;
        left = i_SkipInactiveGxBreakPts();
        if (left != 0) {
            pos = RwGxBreakPt_Q.unk14;
            item = RwGxBreakPt_Q.unk1C + pos;
            if (item->unk05 != 0) {
                if (RwGxBreakPt_Q.unk18 < 0) {
                    item->unk08(item->unk0C);
                    RwGxBreakPt_Q.unk02 = 1;
                }
                RwGxBreakPt_Q.unk18 += 1;
            } else {
                if (item->unk08 != 0) {
                    item->unk08(item->unk0C);
                } else {
                    RwGxBreakPt_Q.unk02 = 1;
                }
            }
            if (RwGxBreakPt_Q.unk02 != 0) {
                item->unk04 = 0;
                RwGxBreakPt_Q.unk02 = 0;
                i_AdvanceToNextGxBreakPt();
                moved = 1;
            } else {
                RwGxBreakPt_Q.unk01 = 1;
            }
        }
    } while (moved != 0 && origin == RwGxBreakPt_Q.unk04 && RwGxBreakPt_Q.unk03 != 0);
    RwGxBreakPt_Q.unk00 = 0;
    OSRestoreInterrupts(saved);
}

static RWdlbrkptUnk01 *i_MWY_GCN_RW_AppendGxBreakPtQueue(void *arg0, int arg1, RWCBBreakPtReached arg2, void *arg3)
{
    int used;
    int pos;
    int size;
    int first;
    RWdlbrkptUnk01 *item;

    item = 0;
    if (RwGxBreakPt_Q.unk0C > RwGxBreakPt_Q.unk10) {
        used = RwGxBreakPt_Q.unk10;
        first = RwGxBreakPt_Q.unk14;
        size = RwGxBreakPt_Q.unk0C;
        pos = first + used;
        RwGxBreakPt_Q.unk10 = used + 1;
        if (pos >= size) {
            pos -= size;
        }
        item = RwGxBreakPt_Q.unk1C + pos;
        item->unk00 = arg0;
        item->unk04 = arg1;
        item->unk08 = arg2;
        item->unk0C = arg3;
        item->unk05 = 0;
        if (arg1 != 0) {
            if (RwGxBreakPt_Q.unk03 == 0) {
                RwGxBreakPt_Q.unk03 = 1;
                RwGxBreakPt_Q.unk04 = arg0;
                RwGxBreakPt_Q.unk08 = pos;
                GXEnableBreakPt(arg0);
            }
        }
    }
    return item;
}

static void MWY_GCN_RW_AppendGxBreakPtQueue(void *arg0, int arg1, RWCBBreakPtReached arg2, void *arg3)
{
    int saved;

    saved = OSDisableInterrupts();
    i_MWY_GCN_RW_AppendGxBreakPtQueue(arg0, arg1, arg2, arg3);
    OSRestoreInterrupts(saved);
}

void MWY_GCN_RW_ActivateGxBreakPtQueue(void)
{
    GXBreakPtCallback oldBreak;
    GXDrawDoneCallback oldDone;
    int saved;

    saved = OSDisableInterrupts();
    if (RwGxBreakPt_bQInitialized == 0) {
        memset(&RwGxBreakPt_Q, 0, sizeof(RWdlbrkptUnk00));
        RwGxBreakPt_bQInitialized = 1;
        RwGxBreakPt_Q.unk0C = _RwGxBreakPtInitialQueueSize;
        if (RwGxBreakPt_Q.unk0C < stkQueueMinimum) {
            RwGxBreakPt_Q.unk0C = stkQueueMinimum;
        }
        RwGxBreakPt_Q.unk1C = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(
            sizeof(RWdlbrkptUnk01) * RwGxBreakPt_Q.unk0C, 0x40411);
        memset(RwGxBreakPt_Q.unk1C, 0, sizeof(RWdlbrkptUnk01) * RwGxBreakPt_Q.unk0C);
        oldBreak = GXSetBreakPtCallback(MWY_GCN_RW_GxBreakPtCallback_General);
        RwGxBreakPt_PreviousCallback = oldBreak;
        oldDone = GXSetDrawDoneCallback(MWY_GCN_RW_GxDrawDoneCallback_General);
        RwGxDrawDone_PreviousCallback = oldDone;
    }
    OSRestoreInterrupts(saved);
}

void MWY_GCN_RW_SetGxBreakPtCallback(RWCBRwDlBreakPtCallback arg0)
{
    MWY_GCN_RW_ActivateGxBreakPtQueue();
    RwGxBreakPt_Callback = arg0;
}

void MWY_GCN_RW_InsertGxDrawDoneCallback(RWCBBreakPtReached arg0, void *arg1)
{
    RWdlbrkptUnk01 *item;
    void *readAt;
    void *writeAt;
    int saved;

    saved = OSDisableInterrupts();
    GXSetDrawDone();
    GXGetFifoPtrs(GXGetCPUFifo(), &readAt, &writeAt);
    item = i_MWY_GCN_RW_AppendGxBreakPtQueue(writeAt, 1, arg0, arg1);
    item->unk05 = 1;
    OSRestoreInterrupts(saved);
}

void MWY_GCN_RW_ActivateGxBreakPt(void *arg0)
{
    RWdlbrkptUnk01 *item;
    int pos;
    int saved;

    saved = OSDisableInterrupts();
    pos = i_FindGxBreakPt(arg0);
    if (pos >= 0) {
        item = RwGxBreakPt_Q.unk1C + pos;
        item->unk04 = 1;
        if (RwGxBreakPt_Q.unk00 == 0) {
            if (RwGxBreakPt_Q.unk03 != 0) {
                if (RwGxBreakPt_Q.unk01 == 0) {
                    i_AdvanceToNextGxBreakPt();
                }
            }
        }
    }
    OSRestoreInterrupts(saved);
}

void MWY_GCN_RW_RestartFromGxBreakPtCurrent(void)
{
    RWdlbrkptUnk01 *item;
    void *origin;
    int saved;

    saved = OSDisableInterrupts();
    if (RwGxBreakPt_Q.unk00 != 0) {
        RwGxBreakPt_Q.unk02 = 1;
    } else if (RwGxBreakPt_Q.unk01 != 0) {
        if (RwGxBreakPt_Q.unk03 != 0) {
            origin = RwGxBreakPt_Q.unk04;
            item = RwGxBreakPt_Q.unk1C + RwGxBreakPt_Q.unk14;
            item->unk04 = 0;
            RwGxBreakPt_Q.unk01 = 0;
            i_AdvanceToNextGxBreakPt();
            if (origin == RwGxBreakPt_Q.unk04) {
                if (RwGxBreakPt_Q.unk03 != 0) {
                    MWY_GCN_RW_GxBreakPtCallback_General();
                }
            }
        }
    }
    OSRestoreInterrupts(saved);
}

void MWY_GCN_RW_InsertRwGxBreakPt(void *arg0)
{
    MWY_GCN_RW_AppendGxBreakPtQueue(arg0, 1, MWY_GCN_RW_GxBreakPtCallback_ForRW, (void *)RwGxBreakPt_Callback);
}

void MWY_GCN_RW_NoteRwGxBreakPt(void *arg0)
{
    MWY_GCN_RW_AppendGxBreakPtQueue(arg0, 0, MWY_GCN_RW_GxBreakPtCallback_ForRW, (void *)RwGxBreakPt_Callback);
}
