#ifndef GAMEWARE_NODEGAMECUBEWORLDSECTORALLINONE_H
#define GAMEWARE_NODEGAMECUBEWORLDSECTORALLINONE_H

#include "gameware/gcpipe.h"
#include "gameware/p2core.h"
#include "gameware/baframe.h"
#include "gameware/balight.h"

typedef struct RWnodeGameCubeWorldSectorAllInOneUnk00 {
    RWbaframeUnk01 unk00;
    RWbalightUnk03 *unk08;
} RWnodeGameCubeWorldSectorAllInOneUnk00;

RWp2coreUnk01 *_rpDlSectorPipelineCreate(unsigned int arg0, int arg1, RWCBAllInOneInstance arg2,
                                         RWCBAllInOneReinstance arg3, RWCBAllInOneLighting arg4,
                                         RWCBAllInOneRender arg5);
void *_rxGCSectorDefaultLightingCallback(void *arg0, RWgcpipeUnk00 *arg1);
void *_rxGCSectorDefaultInstanceCallback(void *arg0, RWgcpipeUnk00 *arg1);
RWp2coreUnk03 *RxNodeDefinitionGetGameCubeWorldSectorAllInOne(void);

#endif
