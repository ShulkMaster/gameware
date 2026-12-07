#ifndef GAMEWARE_BACAMERA_H
#define GAMEWARE_BACAMERA_H

#include "gameware/babbox.h"
#include "gameware/bamemory.h"
#include "gameware/baraster.h"
#include "gameware/batkreg.h"
#include "gameware/batypehf.h"
#include "gameware/bavector.h"
#include "gameware/version.h"

typedef struct RWbacameraUnk00 {
    int unk00;
    int unk04;
} RWbacameraUnk00;

typedef struct RWbacameraUnk01 {
    RWbamemoryUnk00 *unk00;
} RWbacameraUnk01;

typedef struct RWbacameraUnk02 {
    float unk00;
    float unk04;
} RWbacameraUnk02;

typedef struct RWbacameraUnk03 {
    RWbavectorUnk02 unk00;
    float unk0C;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
} RWbacameraUnk03;

struct RWbacameraUnk04;

typedef struct RWbacameraUnk04 *(*RWCBCameraBeginUpdate)(struct RWbacameraUnk04 *);
typedef struct RWbacameraUnk04 *(*RWCBCameraEndUpdate)(struct RWbacameraUnk04 *);

typedef struct RWbacameraUnk04 {
    RWbatypehfUnk00 unk00;
    int unk14;
    RWCBCameraBeginUpdate unk18;
    RWCBCameraEndUpdate unk1C;
    RWbavectorUnk03 unk20;
    RWbarasterUnk00 *unk60;
    RWbarasterUnk00 *unk64;
    RWbacameraUnk02 unk68;
    float unk70;
    float unk74;
    float unk78;
    float unk7C;
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    float unk90;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbacameraUnk03 unk94[6];
    RWbabboxUnk00 unk10C;
    RWbavectorUnk02 unk124[8];
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    unsigned char unk94[4];
    RWbacameraUnk03 unk98[6];
    RWbabboxUnk00 unk110;
    RWbavectorUnk02 unk128[8];
#endif
} RWbacameraUnk04;

typedef struct RWbacameraUnk05 {
    RWbavectorUnk02 unk00;
    float unk0C;
} RWbacameraUnk05;

typedef struct RWbacameraUnk06 {
    float unk00;
} RWbacameraUnk06;

extern RWbatkregUnk00 cameraTKList;

void *_rwCameraClose(void *arg0, int arg1, int arg2);
void *_rwCameraOpen(void *arg0, int arg1, int arg2);
RWbacameraUnk04 *RwCameraEndUpdate(RWbacameraUnk04 *arg0);
RWbacameraUnk04 *RwCameraBeginUpdate(RWbacameraUnk04 *arg0);
RWbacameraUnk04 *RwCameraSetNearClipPlane(RWbacameraUnk04 *arg0, float arg1);
RWbacameraUnk04 *RwCameraSetFarClipPlane(RWbacameraUnk04 *arg0, float arg1);
int RwCameraFrustumTestSphere(RWbacameraUnk04 *arg0, RWbacameraUnk05 *arg1);
RWbacameraUnk04 *RwCameraClear(RWbacameraUnk04 *arg0, void *arg1, int arg2);
RWbacameraUnk04 *RwCameraShowRaster(RWbacameraUnk04 *arg0, void *arg1, int arg2);
RWbacameraUnk04 *RwCameraSetProjection(RWbacameraUnk04 *arg0, int arg1);
RWbacameraUnk04 *RwCameraSetViewWindow(RWbacameraUnk04 *arg0, RWbacameraUnk02 *arg1);
int RwCameraRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RwCameraDestroy(RWbacameraUnk04 *arg0);
RWbacameraUnk04 *RwCameraCreate(void);

#endif
