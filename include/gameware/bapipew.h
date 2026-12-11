#ifndef GAMEWARE_BAPIPEW_H
#define GAMEWARE_BAPIPEW_H

#include "gameware/p2core.h"

RWp2coreUnk01 *RpWorldSetDefaultSectorPipeline(RWp2coreUnk01 *arg0);
RWp2coreUnk01 *RpAtomicSetDefaultPipeline(RWp2coreUnk01 *arg0);
void _rpWorldPipelineClose(void);
int _rpWorldPipelineOpen(void);
int _rpWorldPipeAttach(void);

#endif
