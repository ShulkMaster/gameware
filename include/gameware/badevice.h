#ifndef GAMEWARE_BADEVICE_H
#define GAMEWARE_BADEVICE_H

#include "gameware/version.h"
#include "gameware/bamemory.h"

#ifdef GW_PLATFORM_GCN
extern char *RwEngineInstance;
#endif

#ifdef GW_PLATFORM_PS2
extern char RwEngineInstance[];
#endif

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
enum {
    stkEngineMemory = 0x134
};
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
enum {
    stkEngineMemory = 0x130
};
#endif

typedef struct RWbadeviceUnk00 {
    RWCBMalloc unk00;
    RWCBFree unk04;
    RWCBRealloc unk08;
    RWCBCalloc unk0C;
    RWCBFreeListAlloc unk10;
    RWCBFreeListFree unk14;
} RWbadeviceUnk00;

unsigned int _rwGetNumEngineInstances(void);

#endif
