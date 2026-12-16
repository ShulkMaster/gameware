#ifndef GAMEWARE_BARESOUR_H
#define GAMEWARE_BARESOUR_H

#include "gameware/version.h"
#include "gameware/batkreg.h"
#include "gameware/bamemory.h"

typedef struct RWbaresourUnk02 {
    unsigned int unk00;
    int unk04;
    int unk08;
    void *unk0C;
    RWbamemoryUnk01 unk10;
    RWbamemoryUnk01 unk18;
    RWbamemoryUnk01 *unk20;
    RWbamemoryUnk01 *unk24;
} RWbaresourUnk02;

struct RWbaresourUnk03;

typedef void (*RWCBResEntryWaitDone)(struct RWbaresourUnk03 *);

typedef struct RWbaresourUnk03 {
    RWbamemoryUnk01 unk00;
    int unk08;
    void *unk0C;
    struct RWbaresourUnk03 **unk10;
    RWCBResEntryWaitDone unk14;
} RWbaresourUnk03;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
extern RWbatkregUnk02 resourcesModule;
#endif

void *_rwResourcesOpen(void *arg0, int arg1, int arg2);
void *_rwResourcesClose(void *arg0, int arg1, int arg2);
int RwResourcesFreeResEntry(RWbaresourUnk03 *arg0);
void _rwResourcesPurge(void);
RWbaresourUnk03 *RwResourcesAllocateResEntry(void *arg0, RWbaresourUnk03 **arg1, int arg2, RWCBResEntryWaitDone arg3);
int RwResourcesSetArenaSize(unsigned int arg0);
int RwResourcesEmptyArena(void);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void RwResourcesUseResEntry(RWbaresourUnk03 *arg0);
#endif

#endif
