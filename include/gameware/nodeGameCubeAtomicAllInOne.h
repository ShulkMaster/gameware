#ifndef GAMEWARE_NODEGAMECUBEATOMICALLINONE_H
#define GAMEWARE_NODEGAMECUBEATOMICALLINONE_H

#include "gameware/gcpipe.h"
#include "gameware/p2core.h"
#include "gameware/baframe.h"
#include "gameware/basector.h"

typedef struct RWnodeGameCubeAtomicAllInOneUnk00 {
    unsigned char unk00[0xC];
    RWbaframeUnk01 unk0C;
    RWbasectorUnk01 *unk14;
} RWnodeGameCubeAtomicAllInOneUnk00;

RWp2coreUnk01 *_rpDlAtomicPipelineCreate(int arg0, int arg1, RWCBAllInOneInstance arg2, RWCBAllInOneReinstance arg3,
                                         RWCBAllInOneLighting arg4, RWCBAllInOneRender arg5);
void *_rxGCAtomicDefaultInstanceCallback(void *arg0, RWgcpipeUnk00 *arg1);
void *_rxGCAtomicDefaultLightingCallback(void *arg0, RWgcpipeUnk00 *arg1);
void *_rxGCAtomicDefaultReinstanceCallback(void *arg0, RWgcpipeUnk00 *arg1);
RWp2coreUnk03 *RxNodeDefinitionGetGameCubeAtomicAllInOne(void);

#endif
