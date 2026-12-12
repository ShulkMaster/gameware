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
    struct RWgcpipeUnk01 *unk28;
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

typedef struct RWgcpipeUnk01 {
    RWCBAllInOneInstance unk00;
    RWCBAllInOneReinstance unk04;
    RWCBAllInOneLighting unk08;
    RWCBAllInOneRender unk0C;
} RWgcpipeUnk01;

typedef struct RWgcpipeUnk02 {
    char unk00 : 1;
    char unk01 : 1;
    char unk02 : 1;
    char unk03 : 1;
    char unk04 : 1;
} RWgcpipeUnk02;

typedef struct RWgcpipeUnk03 {
    unsigned char unk00[0x20];
    int (*unk20)(int, int);
    int (*unk24)(int, int *);
} RWgcpipeUnk03;

extern int _RwDlPreInstanceOptimize;

void *_rxGCDefaultRenderCallback(void *arg0, RWgcpipeUnk00 *arg1);
void _rxGameCubeAllInOneSetInstanceCallBack(RWp2coreUnk02 *arg0, RWCBAllInOneInstance arg1);
void _rxGameCubeAllInOneSetReinstanceCallBack(RWp2coreUnk02 *arg0, RWCBAllInOneReinstance arg1);
void _rxGameCubeAllInOneSetLightingCallBack(RWp2coreUnk02 *arg0, RWCBAllInOneLighting arg1);
void RxGameCubeAllInOneSetRenderCallBack(RWp2coreUnk02 *arg0, RWCBAllInOneRender arg1);

void RxGameCubePreInstanceSetOptimize(int arg0);
int RxGameCubePreInstanceGetOptimize(void);

void _rxGCResEntryWaitDone(RWbaresourUnk03 *arg0);

#endif
