#ifndef GAMEWARE_DLBRKPT_H
#define GAMEWARE_DLBRKPT_H

enum {
    stkQueueMinimum = 16
};

typedef void (*RWCBRwDlBreakPtCallback)(void);
typedef void (*RWCBBreakPtReached)(void *);

typedef struct RWdlbrkptUnk00 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    void *unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    struct RWdlbrkptUnk01 *unk1C;
} RWdlbrkptUnk00;

typedef struct RWdlbrkptUnk01 {
    void *unk00;
    unsigned char unk04;
    unsigned char unk05;
    RWCBBreakPtReached unk08;
    void *unk0C;
} RWdlbrkptUnk01;

void MWY_GCN_RW_ActivateGxBreakPtQueue(void);
void MWY_GCN_RW_SetGxBreakPtCallback(RWCBRwDlBreakPtCallback arg0);
void MWY_GCN_RW_InsertGxDrawDoneCallback(RWCBBreakPtReached arg0, void *arg1);
void MWY_GCN_RW_ActivateGxBreakPt(void *arg0);
void MWY_GCN_RW_RestartFromGxBreakPtCurrent(void);
void MWY_GCN_RW_InsertRwGxBreakPt(void *arg0);
void MWY_GCN_RW_NoteRwGxBreakPt(void *arg0);

#endif
