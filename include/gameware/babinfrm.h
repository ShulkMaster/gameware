#ifndef GAMEWARE_BABINFRM_H
#define GAMEWARE_BABINFRM_H

#include "gameware/baframe.h"

typedef struct RWbabinfrmUnk00 {
    RWbaframeUnk00 **unk00;
    int unk04;
} RWbabinfrmUnk00;

typedef struct RWbabinfrmUnk01 {
    RWbavectorUnk02 unk00[4];
    int unk30;
    unsigned char unk34[4];
} RWbabinfrmUnk01;

int RwFrameRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3);
RWbabinfrmUnk00 *_rwFrameListDeinitialize(RWbabinfrmUnk00 *arg0);
RWbabinfrmUnk00 *_rwFrameListStreamRead(void *arg0, RWbabinfrmUnk00 *arg1);

#endif
