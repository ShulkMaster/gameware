#ifndef GAMEWARE_P2DEP_H
#define GAMEWARE_P2DEP_H

#include "gameware/p2core.h"

typedef struct RWp2depUnk00 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    struct RWp2depUnk01 *unk0C;
    RWp2coreUnk02 *unk10;
} RWp2depUnk00;

typedef struct RWp2depUnk01 {
    RWp2coreUnk10 *unk00;
    int unk04;
    unsigned int unk08;
    struct RWp2depUnk02 *unk0C;
    struct RWp2depUnk01 *unk10;
    RWp2depUnk00 *unk14;
    unsigned int unk18;
    unsigned int unk1C;
    RWp2coreUnk02 *unk20;
} RWp2depUnk01;

typedef struct RWp2depUnk02 {
    RWp2depUnk01 *unk00;
    struct RWp2depUnk02 *unk04;
    struct RWp2depUnk02 *unk08;
    struct RWp2depUnk02 *unk0C;
} RWp2depUnk02;

typedef struct RWp2depUnk03 {
    RWp2coreUnk10 *unk00;
    unsigned int unk04;
} RWp2depUnk03;

typedef struct RWp2depUnk04 {
    RWp2coreUnk10 *unk00;
    int unk04;
    unsigned int unk08;
} RWp2depUnk04;

typedef void (*RWCBClusterEnum)(RWp2coreUnk10 *arg0, unsigned int arg1, void *arg2);

unsigned int _rxChaseDependencies(RWp2coreUnk01 *arg0);

#endif
