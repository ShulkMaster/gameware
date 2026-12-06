#ifndef GAMEWARE_P2CORE_H
#define GAMEWARE_P2CORE_H

#include "gameware/bamemory.h"
#include "gameware/p2renderstate.h"

typedef struct RWp2coreUnk00 {
    RWbamemoryUnk00 *unk00;
    RWp2renderstateUnk00 unk04;
} RWp2coreUnk00;

typedef struct RWp2coreUnk01 {
    unsigned char unk00[0x2C];
    unsigned int unk2C;
    int unk30;
} RWp2coreUnk01;

int _rxPipelineOpen(void);
int _rxPipelineClose(void);

#endif
