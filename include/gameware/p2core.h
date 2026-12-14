#ifndef GAMEWARE_P2CORE_H
#define GAMEWARE_P2CORE_H

#include "gameware/bamemory.h"
#include "gameware/p2renderstate.h"
#include "gameware/p2heap.h"

enum {
    stkSlotsPerNode = 0x20
};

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
    unsigned int unk00;
    unsigned int unk04;
    struct RWp2depUnk00 *unk08;
} RWp2coreUnk04;

typedef struct RWp2coreUnk05 {
    void *unk00;
    RWp2heapUnk01 *unk04;
} RWp2coreUnk05;

typedef struct RWp2coreUnk02 {
    struct RWp2coreUnk03 *unk00;
    unsigned int unk04;
    unsigned int *unk08;
    struct RWp2depUnk03 **unk0C;
    unsigned int *unk10;
    void *unk14;
    unsigned int *unk18;
    RWp2coreUnk04 *unk1C;
    void *unk20;
    unsigned int unk24;
} RWp2coreUnk02;

typedef unsigned int (*RWCBNodeRun)(RWp2coreUnk02 *, RWp2coreUnk05 *);
typedef int (*RWCBDefSetup)(struct RWp2coreUnk03 *);
typedef void (*RWCBDefRelease)(struct RWp2coreUnk03 *);
typedef int (*RWCBNodeSetup)(RWp2coreUnk02 *);
typedef void (*RWCBNodeTeardown)(RWp2coreUnk02 *);
typedef int (*RWCBNodeFinish)(RWp2coreUnk02 *, struct RWp2coreUnk01 *);

typedef struct RWp2coreUnk06 {
    RWCBNodeRun unk00;
    RWCBDefSetup unk04;
    RWCBDefRelease unk08;
    RWCBNodeSetup unk0C;
    RWCBNodeTeardown unk10;
    RWCBNodeFinish unk14;
} RWp2coreUnk06;

typedef struct RWp2coreUnk10 {
    char *unk00;
    unsigned char unk04[4];
    unsigned int unk08;
} RWp2coreUnk10;

typedef struct RWp2coreUnk08 {
    RWp2coreUnk10 *unk00;
    int unk04;
    unsigned char unk08[4];
} RWp2coreUnk08;

typedef struct RWp2coreUnk09 {
    char *unk00;
    int *unk04;
    int unk08;
} RWp2coreUnk09;

typedef struct RWp2coreUnk07 {
    unsigned int unk00;
    RWp2coreUnk08 *unk04;
    int *unk08;
    unsigned int unk0C;
    RWp2coreUnk09 *unk10;
} RWp2coreUnk07;

typedef struct RWp2coreUnk03 {
    char *unk00;
    RWp2coreUnk06 unk04;
    unsigned char unk1C[4];
    RWp2coreUnk07 unk20;
    unsigned int unk34;
    int unk38;
    int unk3C;
} RWp2coreUnk03;

typedef struct RWp2coreUnk01 {
    int unk00;
    unsigned int unk04;
    RWp2coreUnk02 *unk08;
    unsigned int unk0C;
    int unk10;
    struct RWp2altmdlUnk02 *unk14;
    unsigned int unk18;
    struct RWp2depUnk04 *unk1C;
    void *unk20;
    unsigned int unk24;
    unsigned int unk28;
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
