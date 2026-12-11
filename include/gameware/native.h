#ifndef GAMEWARE_NATIVE_H
#define GAMEWARE_NATIVE_H

#include "gameware/version.h"
#include "gameware/bageomet.h"
#include "gameware/basector.h"

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
typedef struct RWnativeUnk00 {
    unsigned char unk00[2];
    unsigned short unk02;
    unsigned short unk04;
    unsigned char unk06[2];
    unsigned int unk08;
    unsigned char *unk0C;
    unsigned char *unk10;
    unsigned char *unk14;
    unsigned char *unk18[8];
} RWnativeUnk00;

typedef struct RWnativeUnk01 {
    unsigned char unk00[4];
    unsigned char *unk04;
} RWnativeUnk01;
#endif

int _rpGeometryNativeSize(RWbageometUnk00 *arg0);
void *_rpGeometryNativeWrite(void *arg0, RWbageometUnk00 *arg1);
RWbageometUnk00 *_rpGeometryNativeRead(void *arg0, RWbageometUnk00 *arg1);
int _rpWorldSectorNativeSize(RWbasectorUnk01 *arg0);
void *_rpWorldSectorNativeWrite(void *arg0, RWbasectorUnk01 *arg1);
RWbasectorUnk01 *_rpWorldSectorNativeRead(void *arg0, RWbasectorUnk01 *arg1);

#endif
