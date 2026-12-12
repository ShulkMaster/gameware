#ifndef GAMEWARE_BAWOROBJ_H
#define GAMEWARE_BAWOROBJ_H

#include "gameware/baframe.h"
#include "gameware/bacamera.h"
#include "gameware/baclump.h"
#include "gameware/balight.h"
#include "gameware/bamemory.h"
#include "gameware/baworld.h"

typedef struct RWbaworobjUnk00 {
    int unk00;
    int unk04;
} RWbaworobjUnk00;

typedef struct RWbaworobjUnk01 {
    RWbamemoryUnk00 *unk00;
    RWbamemoryUnk00 *unk04;
    int unk08;
} RWbaworobjUnk01;

typedef struct RWbaworobjUnk02 {
    RWbasectorUnk01 **unk00;
    int unk04;
    int unk08;
} RWbaworobjUnk02;

typedef struct RWbaworobjUnk03 {
    RWbaworobjUnk02 unk00;
    RWbaworldUnk00 *unk0C;
    RWCBCameraBeginUpdate unk10;
    RWCBCameraEndUpdate unk14;
    RWCBSync unk18;
} RWbaworobjUnk03;

typedef struct RWbaworobjUnk04 {
    RWbaframeUnk01 unk00;
    void *unk08;
    RWbaframeUnk01 unk0C;
    RWbasectorUnk01 *unk14;
} RWbaworobjUnk04;

typedef struct RWbaworobjUnk05 {
    RWbaworldUnk00 *unk00;
    RWCBSync unk04;
} RWbaworobjUnk05;

typedef struct RWbaworobjUnk06 {
    RWbaworldUnk00 *unk00;
    int unk04;
} RWbaworobjUnk06;

typedef struct RWbaworobjUnk07 {
    RWbavectorUnk02 unk00;
    RWbavectorUnk02 unk0C;
} RWbaworobjUnk07;

int _rpTieDestroy(RWbaframeUnk01 *arg0);
int _rpLightTieDestroy(RWbaframeUnk01 *arg0);
int _rpWorldObjRegisterExtensions(void);
RWbaworldUnk00 *RpWorldAddCamera(RWbaworldUnk00 *arg0, RWbacameraUnk04 *arg1);
RWbaworldUnk00 *RpWorldRemoveCamera(RWbaworldUnk00 *arg0, RWbacameraUnk04 *arg1);
RWbaworldUnk00 *RwCameraGetWorld(RWbacameraUnk04 *arg0);
RWbaworldUnk00 *RpWorldAddAtomic(RWbaworldUnk00 *arg0, RWbaclumpUnk00 *arg1);
RWbaworldUnk00 *RpWorldRemoveAtomic(RWbaworldUnk00 *arg0, RWbaclumpUnk00 *arg1);
RWbaworldUnk00 *RpAtomicGetWorld(RWbaclumpUnk00 *arg0);
RWbaworldUnk00 *RpWorldAddClump(RWbaworldUnk00 *arg0, RWbaclumpUnk01 *arg1);
RWbaworldUnk00 *RpWorldRemoveClump(RWbaworldUnk00 *arg0, RWbaclumpUnk01 *arg1);
RWbaworldUnk00 *RpClumpGetWorld(RWbaclumpUnk01 *arg0);
RWbaworldUnk00 *RpWorldAddLight(RWbaworldUnk00 *arg0, RWbalightUnk03 *arg1);
RWbaworldUnk00 *RpWorldRemoveLight(RWbaworldUnk00 *arg0, RWbalightUnk03 *arg1);
RWbaworldUnk00 *RpLightGetWorld(RWbalightUnk03 *arg0);

#endif
