#ifndef GAMEWARE_BAFRAME_H
#define GAMEWARE_BAFRAME_H

#include "gameware/bamemory.h"
#include "gameware/batkreg.h"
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
    struct RWbaframeUnk00 *unkA0;
} RWbaframeUnk00;

typedef struct RWbaframeUnk02 {
    int unk00;
    int unk04;
} RWbaframeUnk02;

typedef struct RWbaframeUnk03 {
    RWbamemoryUnk00 *unk00;
} RWbaframeUnk03;

typedef void *(*RWCBFrameObject)(void *, void *);
typedef RWbaframeUnk00 *(*RWCBFrameChild)(RWbaframeUnk00 *, void *);

extern RWbatkregUnk00 frameTKList;

void *_rwFrameOpen(void *arg0, int arg1, int arg2);
void *_rwFrameClose(void *arg0, int arg1, int arg2);
int RwFrameDirty(RWbaframeUnk00 *arg0);
void _rwFrameInit(RWbaframeUnk00 *arg0);
RWbaframeUnk00 *RwFrameCreate(void);
void _rwFrameDeInit(RWbaframeUnk00 *arg0);
int RwFrameDestroy(RWbaframeUnk00 *arg0);
int RwFrameDestroyHierarchy(RWbaframeUnk00 *arg0);
RWbaframeUnk00 *RwFrameUpdateObjects(RWbaframeUnk00 *arg0);
RWbavectorUnk03 *RwFrameGetLTM(RWbaframeUnk00 *arg0);
RWbaframeUnk00 *RwFrameGetRoot(RWbaframeUnk00 *arg0);
RWbaframeUnk00 *RwFrameAddChildNoUpdate(RWbaframeUnk00 *arg0, RWbaframeUnk00 *arg1);
RWbaframeUnk00 *RwFrameAddChild(RWbaframeUnk00 *arg0, RWbaframeUnk00 *arg1);
RWbaframeUnk00 *RwFrameRemoveChild(RWbaframeUnk00 *arg0);
RWbaframeUnk00 *RwFrameForAllChildren(RWbaframeUnk00 *arg0, RWCBFrameChild arg1, void *arg2);
RWbaframeUnk00 *RwFrameTranslate(RWbaframeUnk00 *arg0, RWbavectorUnk02 *arg1, int arg2);
RWbaframeUnk00 *RwFrameScale(RWbaframeUnk00 *arg0, RWbavectorUnk02 *arg1, int arg2);
RWbaframeUnk00 *RwFrameTransform(RWbaframeUnk00 *arg0, RWbavectorUnk03 *arg1, int arg2);
RWbaframeUnk00 *RwFrameRotate(RWbaframeUnk00 *arg0, RWbavectorUnk02 *arg1, float arg2, int arg3);
RWbaframeUnk00 *RwFrameSetIdentity(RWbaframeUnk00 *arg0);
RWbaframeUnk00 *RwFrameOrthoNormalize(RWbaframeUnk00 *arg0);
RWbaframeUnk00 *RwFrameForAllObjects(RWbaframeUnk00 *arg0, RWCBFrameObject arg1, void *arg2);
int RwFrameRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                          RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);

#endif
