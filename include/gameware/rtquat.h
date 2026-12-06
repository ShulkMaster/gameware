#ifndef GAMEWARE_RTQUAT_H
#define GAMEWARE_RTQUAT_H

#include "gameware/bavector.h"

typedef struct RWrtquatUnk00 {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
} RWrtquatUnk00;

typedef RWrtquatUnk00 *(*RWCBQuatFromDiagDomMatrix)(RWrtquatUnk00 *, RWbavectorUnk03 *);

int RtQuatConvertFromMatrix(RWrtquatUnk00 *arg0, RWbavectorUnk03 *arg1);

#endif
