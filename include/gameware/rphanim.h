#ifndef GAMEWARE_RPHANIM_H
#define GAMEWARE_RPHANIM_H

#include "gameware/bamemory.h"
#include "gameware/baframe.h"
#include "gameware/bavector.h"
#include "gameware/rtanim.h"

typedef struct RWrphanimUnk00 {
    int unk00;
    RWbamemoryUnk00 *unk04;
} RWrphanimUnk00;

typedef struct RWrphanimUnk03 {
    int unk00;
    int unk04;
    int unk08;
    RWbaframeUnk00 *unk0C;
} RWrphanimUnk03;

typedef struct RWrphanimUnk01 {
    int unk00;
    int unk04;
    RWbavectorUnk03 *unk08;
    void *unk0C;
    RWrphanimUnk03 *unk10;
    RWbaframeUnk00 *unk14;
    struct RWrphanimUnk01 *unk18;
    unsigned char unk1C[4];
    RWrtanimUnk02 *unk20;
} RWrphanimUnk01;

typedef struct RWrphanimUnk02 {
    int unk00;
    RWrphanimUnk01 *unk04;
} RWrphanimUnk02;

extern RWrphanimUnk00 RpHAnimAtomicGlobals;

int RpHAnimPluginAttach(void);
RWrphanimUnk01 *RpHAnimHierarchyCreate(int arg0, int *arg1, int *arg2, int arg3, int arg4);
RWrphanimUnk01 *RpHAnimHierarchyDestroy(RWrphanimUnk01 *arg0);
RWrphanimUnk01 *RpHAnimFrameGetHierarchy(RWbaframeUnk00 *arg0);

#endif
