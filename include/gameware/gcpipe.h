#ifndef GAMEWARE_GCPIPE_H
#define GAMEWARE_GCPIPE_H

#include "gameware/version.h"
#include "gameware/baresour.h"
#include "gameware/balight.h"
#include "gameware/bamesh.h"

typedef struct RWgcpipeUnk00 {
    RWbaresourUnk03 *unk00;
    RWbameshUnk01 *unk04;
    int unk08;
    RWbalightUnk02 unk0C;
    int unk1C;
    unsigned int unk20;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    int unk24;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    unsigned int unk24;
    int unk28;
#endif
} RWgcpipeUnk00;

typedef void *(*RWCBAllInOneInstance)(void *, RWgcpipeUnk00 *);
typedef void *(*RWCBAllInOneReinstance)(void *, RWgcpipeUnk00 *);
typedef void *(*RWCBAllInOneLighting)(void *, RWgcpipeUnk00 *);
typedef void *(*RWCBAllInOneRender)(void *, RWgcpipeUnk00 *);

extern int _RwDlPreInstanceOptimize;

void _rxGCResEntryWaitDone(RWbaresourUnk03 *arg0);

#endif
