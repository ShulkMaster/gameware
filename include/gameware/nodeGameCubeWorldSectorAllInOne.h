#ifndef GAMEWARE_NODEGAMECUBEWORLDSECTORALLINONE_H
#define GAMEWARE_NODEGAMECUBEWORLDSECTORALLINONE_H

#include "gameware/gcpipe.h"
#include "gameware/p2core.h"

RWp2coreUnk01 *_rpDlSectorPipelineCreate(unsigned int arg0, int arg1, RWCBAllInOneInstance arg2,
                                         RWCBAllInOneReinstance arg3, RWCBAllInOneLighting arg4,
                                         RWCBAllInOneRender arg5);
void *_rxGCSectorDefaultLightingCallback(void *arg0, RWgcpipeUnk00 *arg1);
void *_rxGCSectorDefaultInstanceCallback(void *arg0, RWgcpipeUnk00 *arg1);
RWp2coreUnk03 *RxNodeDefinitionGetGameCubeWorldSectorAllInOne(void);

#endif
