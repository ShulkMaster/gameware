#ifndef GAMEWARE_RPSKIN_H
#define GAMEWARE_RPSKIN_H

#include "gameware/version.h"
#include "gameware/bsplit.h"

typedef struct RWrpskinUnk00 {
    unsigned int unk00;
#ifdef GW_PLATFORM_GCN
    unsigned char unk04[0x2C];
#endif
#ifdef GW_PLATFORM_PS2
    unsigned char unk04[0x28];
#endif
    RWbsplitUnk00 split;
} RWrpskinUnk00;

#endif
