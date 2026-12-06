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
    stkEngineMemory = 0x134,
    stkEnginePhase = 0x150
};
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
enum {
    stkEngineMemory = 0x130,
    stkEnginePhase = 0x14C
};
#endif

typedef struct RWbadeviceUnk00 {
    RWbamemoryUnk02 unk00;
    RWCBFreeListAlloc unk10;
    RWCBFreeListFree unk14;
} RWbadeviceUnk00;

typedef struct RWbadeviceUnk01 {
    int unk00;
} RWbadeviceUnk01;

unsigned int _rwGetNumEngineInstances(void);

#endif
