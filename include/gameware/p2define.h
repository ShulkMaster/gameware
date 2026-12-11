#ifndef GAMEWARE_P2DEFINE_H
#define GAMEWARE_P2DEFINE_H

#include "gameware/p2core.h"

typedef struct RWp2defineUnk00 {
    unsigned char *unk00;
    unsigned char *unk04;
} RWp2defineUnk00;

typedef struct RWp2defineUnk01 {
    RWp2coreUnk01 *unk00;
    unsigned int unk04;
} RWp2defineUnk01;

void *StalacTiteAlloc(unsigned int arg0);
void *StalacMiteAlloc(unsigned int arg0);
unsigned int PipelineCalcNumUniqueClusters(RWp2coreUnk01 *arg0);
unsigned int *RxPipelineNodeFindOutputByName(RWp2coreUnk02 *arg0, char *arg1);
unsigned int *RxPipelineNodeFindOutputByIndex(RWp2coreUnk02 *arg0, unsigned int arg1);
RWp2coreUnk02 *RxPipelineNodeFindInput(RWp2coreUnk02 *arg0);
RWp2coreUnk01 *RxLockedPipeUnlock(RWp2coreUnk01 *arg0);
RWp2coreUnk01 *RxPipelineLock(RWp2coreUnk01 *arg0);
RWp2coreUnk02 *RxPipelineFindNodeByName(RWp2coreUnk01 *arg0, char *arg1, RWp2coreUnk02 *arg2, int *arg3);
RWp2coreUnk01 *RxLockedPipeAddFragment(RWp2coreUnk01 *arg0, unsigned int *arg1, RWp2coreUnk03 *arg2, ...);
RWp2coreUnk01 *RxLockedPipeAddPath(RWp2coreUnk01 *arg0, unsigned int *arg1, RWp2coreUnk02 *arg2);

#endif
