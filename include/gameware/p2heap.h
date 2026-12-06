#ifndef GAMEWARE_P2HEAP_H
#define GAMEWARE_P2HEAP_H

typedef struct RWp2heapUnk00 {
    unsigned int unk00;
    struct RWp2heapUnk02 *unk04;
} RWp2heapUnk00;

typedef struct RWp2heapUnk01 {
    unsigned int unk00;
    struct RWp2heapUnk03 *unk04;
    struct RWp2heapUnk02 *unk08;
    RWp2heapUnk00 *unk0C;
    unsigned int unk10;
    unsigned int unk14;
    int unk18;
} RWp2heapUnk01;

typedef struct RWp2heapUnk02 {
    struct RWp2heapUnk02 *unk00;
    struct RWp2heapUnk02 *unk04;
    unsigned int unk08;
    RWp2heapUnk00 *unk0C;
    unsigned char unk10[0x10];
} RWp2heapUnk02;

typedef struct RWp2heapUnk03 {
    RWp2heapUnk02 *unk00;
    unsigned int unk04;
    struct RWp2heapUnk03 *unk08;
} RWp2heapUnk03;

void RxHeapFree(RWp2heapUnk01 *arg0, void *arg1);
int _rxHeapReset(RWp2heapUnk01 *arg0);
void RxHeapDestroy(RWp2heapUnk01 *arg0);
RWp2heapUnk01 *RxHeapCreate(unsigned int arg0);

#endif
