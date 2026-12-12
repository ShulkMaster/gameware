#ifndef GAMEWARE_INSTANCEWORLD_H
#define GAMEWARE_INSTANCEWORLD_H

#include "gameware/baresour.h"
#include "gameware/basector.h"
#include "gameware/baworld.h"

RWbaresourUnk03 *_rwDlWorldSectorInstanceOptimized(RWbaworldUnk00 *arg0, RWbasectorUnk01 *arg1, void *arg2,
                                                   RWbaresourUnk03 **arg3);
RWbaresourUnk03 *_rwDlWorldSectorInstanceFast(RWbaworldUnk00 *arg0, RWbasectorUnk01 *arg1, void *arg2,
                                              RWbaresourUnk03 **arg3);

#endif
