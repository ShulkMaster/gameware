#ifndef GAMEWARE_P2DEFINE_H
#define GAMEWARE_P2DEFINE_H

#include "gameware/p2core.h"

unsigned int *RxPipelineNodeFindOutputByName(RWp2coreUnk02 *arg0, char *arg1);
RWp2coreUnk02 *RxPipelineNodeFindInput(RWp2coreUnk02 *arg0);
RWp2coreUnk01 *RxLockedPipeUnlock(RWp2coreUnk01 *arg0);
RWp2coreUnk01 *RxPipelineLock(RWp2coreUnk01 *arg0);
RWp2coreUnk02 *RxPipelineFindNodeByName(RWp2coreUnk01 *arg0, char *arg1, RWp2coreUnk02 *arg2, int *arg3);
RWp2coreUnk01 *RxLockedPipeAddFragment(RWp2coreUnk01 *arg0, unsigned int *arg1, RWp2coreUnk03 *arg2, ...);
RWp2coreUnk01 *RxLockedPipeAddPath(RWp2coreUnk01 *arg0, unsigned int *arg1, RWp2coreUnk02 *arg2);

#endif
