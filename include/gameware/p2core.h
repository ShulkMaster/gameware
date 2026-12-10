#ifndef GAMEWARE_P2CORE_H
#define GAMEWARE_P2CORE_H

#include "gameware/bamemory.h"
#include "gameware/p2renderstate.h"
#include "gameware/p2heap.h"

typedef struct RWp2coreUnk00 {
    RWbamemoryUnk00 *unk00;
    RWp2renderstateUnk00 unk04;
    int unk30;
    int unk34;
    unsigned int unk38;
    struct RWp2coreUnk01 *unk3C;
    struct RWp2coreUnk01 *unk40;
    struct RWp2coreUnk01 *unk44;
    struct RWp2coreUnk01 *unk48;
    struct RWp2coreUnk01 *unk4C;
    struct RWp2coreUnk01 *unk50;
    struct RWp2coreUnk01 *unk54;
    struct RWp2coreUnk01 *unk58;
    struct RWp2coreUnk01 *unk5C;
} RWp2coreUnk00;

typedef struct RWp2coreUnk04 {
    unsigned char unk00[0xC];
} RWp2coreUnk04;

typedef struct RWp2coreUnk05 {
    void *unk00;
    RWp2heapUnk01 *unk04;
} RWp2coreUnk05;

typedef struct RWp2coreUnk02 {
    struct RWp2coreUnk03 *unk00;
    unsigned int unk04;
    unsigned int *unk08;
    unsigned char unk0C[0x10];
    RWp2coreUnk04 *unk1C;
    void *unk20;
    unsigned int unk24;
} RWp2coreUnk02;

typedef unsigned int (*RWCBNodeRun)(RWp2coreUnk02 *, RWp2coreUnk05 *);
typedef void (*RWCBDefRelease)(struct RWp2coreUnk03 *);
typedef void (*RWCBNodeTeardown)(RWp2coreUnk02 *);

typedef struct RWp2coreUnk03 {
    unsigned char unk00[4];
    RWCBNodeRun unk04;
    unsigned char unk08[4];
    RWCBDefRelease unk0C;
    unsigned char unk10[4];
    RWCBNodeTeardown unk14;
    unsigned char unk18[0x20];
    int unk38;
    int unk3C;
} RWp2coreUnk03;

typedef struct RWp2coreUnk01 {
    int unk00;
    unsigned int unk04;
    RWp2coreUnk02 *unk08;
    unsigned char unk0C[4];
    int unk10;
    struct RWp2altmdlUnk02 *unk14;
    unsigned char unk18[8];
    void *unk20;
    unsigned int unk24;
    unsigned char unk28[4];
    unsigned int unk2C;
    int unk30;
} RWp2coreUnk01;

extern unsigned int _rxHeapInitialSize;
extern unsigned int _rxPipelineMaxNodes;
extern int RxPipelineInstanced;
extern RWp2heapUnk01 *_rxHeapGlobal;

int _rxPipelineClose(void);
int _rxPipelineOpen(void);
RWp2coreUnk02 *PipelineNodeDestroy(RWp2coreUnk02 *arg0, RWp2coreUnk01 *arg1);
RWp2heapUnk01 *RxHeapGetGlobalHeap(void);
RWp2coreUnk01 *RxPipelineExecute(RWp2coreUnk01 *arg0, void *arg1, int arg2);
RWp2coreUnk01 *RxPipelineCreate(void);
void _rxPipelineDestroy(RWp2coreUnk01 *arg0);

#endif
