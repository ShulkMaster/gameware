#ifndef GAMEWARE_BALIGHT_H
#define GAMEWARE_BALIGHT_H

#include "gameware/batkreg.h"
#include "gameware/batypehf.h"
#include "gameware/bamemory.h"

typedef void *(*RWCBLightSync)(void *);

typedef struct RWbalightUnk00 {
    int unk00;
    int unk04;
} RWbalightUnk00;

typedef struct RWbalightUnk01 {
    RWbamemoryUnk00 *unk00;
} RWbalightUnk01;

typedef struct RWbalightUnk02 {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
} RWbalightUnk02;

typedef struct RWbalightUnk03 {
    RWbatypehfUnk00 unk00;
    RWCBLightSync unk10;
    float unk14;
    RWbalightUnk02 unk18;
    float unk28;
    RWbaframeUnk01 unk2C;
    RWbaframeUnk01 unk34;
    unsigned short unk3C;
} RWbalightUnk03;

RWbalightUnk03 *RpLightSetRadius(RWbalightUnk03 *arg0, float arg1);
RWbalightUnk03 *RpLightSetColor(RWbalightUnk03 *arg0, RWbalightUnk02 *arg1);
float RpLightGetConeAngle(RWbalightUnk03 *arg0);
RWbalightUnk03 *RpLightSetConeAngle(RWbalightUnk03 *arg0, float arg1);
int RpLightRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                          RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RpLightDestroy(RWbalightUnk03 *arg0);
RWbalightUnk03 *RpLightCreate(int arg0);
void *_rpLightClose(void *arg0, int arg1, int arg2);
void *_rpLightOpen(void *arg0, int arg1, int arg2);

#endif
