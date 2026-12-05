#ifndef GAMEWARE_BATKBIN_H
#define GAMEWARE_BATKBIN_H

#include "gameware/batkreg.h"

int _rwPluginRegistryAddPluginStream(RWbatkregUnk00 *arg0, unsigned int arg1, RWCBStreamRead arg2,
                                     RWCBStreamWrite arg3, RWCBStreamSize arg4);
int _rwPluginRegistryAddPlgnStrmlwysCB(RWbatkregUnk00 *arg0, unsigned int arg1, RWCBSkinAtomicAlways arg2);
int _rwPluginRegistryAddPlgnStrmRightsCB(RWbatkregUnk00 *arg0, unsigned int arg1, RWCBSkinAtomicRights arg2);
RWbatkregUnk00 *_rwPluginRegistryReadDataChunks(RWbatkregUnk00 *arg0, void *arg1, void *arg2);
RWbatkregUnk00 *_rwPluginRegistryInvokeRights(RWbatkregUnk00 *arg0, unsigned int arg1, void *arg2, int arg3);
int _rwPluginRegistryGetSize(RWbatkregUnk00 *arg0, void *arg1);
RWbatkregUnk00 *_rwPluginRegistryWriteDataChunks(RWbatkregUnk00 *arg0, void *arg1, void *arg2);
RWbatkregUnk00 *_rwPluginRegistrySkipDataChunks(RWbatkregUnk00 *arg0, void *arg1);

#endif
