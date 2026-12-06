#ifndef GAMEWARE_BAFRAME_H
#define GAMEWARE_BAFRAME_H

#include "gameware/bavector.h"

typedef struct RWbaframeUnk01 {
    struct RWbaframeUnk01 *unk00;
    struct RWbaframeUnk01 *unk04;
} RWbaframeUnk01;

typedef struct RWbaframeUnk00 {
    unsigned char unk00[3];
    unsigned char unk03;
    struct RWbaframeUnk00 *unk04;
    RWbaframeUnk01 unk08;
    RWbavectorUnk03 unk10;
    RWbavectorUnk03 unk50;
    RWbaframeUnk01 unk90;
    struct RWbaframeUnk00 *unk98;
    struct RWbaframeUnk00 *unk9C;
} RWbaframeUnk00;

typedef void *(*RWCBFrameObject)(void *, void *);

void RwFrameUpdateObjects(RWbaframeUnk00 *arg0);
RWbaframeUnk00 *RwFrameForAllObjects(RWbaframeUnk00 *arg0, RWCBFrameObject arg1, void *arg2);

#endif
