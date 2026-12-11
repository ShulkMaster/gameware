#ifndef GAMEWARE_NODEGAMECUBEATOMICALLINONE_H
#define GAMEWARE_NODEGAMECUBEATOMICALLINONE_H

#include "gameware/gcpipe.h"
#include "gameware/p2core.h"

RWp2coreUnk01 *_rpDlAtomicPipelineCreate(int arg0, int arg1, RWCBAllInOneInstance arg2, RWCBAllInOneReinstance arg3,
                                         RWCBAllInOneLighting arg4, RWCBAllInOneRender arg5);
void *_rxGCAtomicDefaultLightingCallback(void *arg0, RWgcpipeUnk00 *arg1);
void *_rxGCAtomicDefaultReinstanceCallback(void *arg0, RWgcpipeUnk00 *arg1);

#endif
