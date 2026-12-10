#ifndef GAMEWARE_VTOOLS_H
#define GAMEWARE_VTOOLS_H

#include "gameware/geominst.h"
#include "gameware/vbuffer.h"

typedef struct RWvtoolsUnk00 {
    unsigned int unk00[26];
    void *unk68[26];
} RWvtoolsUnk00;

void _rwGCNVertexBufferFill(RWvtxdescUnk00 *arg0, RWvbufferUnk01 *arg1, RWvtoolsUnk00 *arg2, int arg3,
                            RWgeominstUnk00 *arg4);

#endif
