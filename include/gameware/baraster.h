#ifndef GAMEWARE_BARASTER_H
#define GAMEWARE_BARASTER_H

#include "gameware/bamemory.h"
#include "gameware/batkreg.h"

typedef struct RWbarasterUnk00 {
    struct RWbarasterUnk00 *unk00;
    unsigned char *unk04;
    unsigned short *unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    short unk1C;
    short unk1E;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24[4];
    int unk28;
    int unk2C;
    unsigned char unk30[4];
} RWbarasterUnk00;

typedef struct RWbarasterUnk01 {
    int unk00;
    int unk04;
} RWbarasterUnk01;

typedef struct RWbarasterUnk02 {
    RWbarasterUnk00 *unk00;
    unsigned char unk04[0x24];
    int unk28;
    RWbarasterUnk00 unk2C;
    RWbamemoryUnk00 *unk60;
} RWbarasterUnk02;

typedef struct RWbarasterUnk03 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
} RWbarasterUnk03;

RWbarasterUnk00 *RwRasterUnlock(RWbarasterUnk00 *arg0);
RWbarasterUnk00 *RwRasterUnlockPalette(RWbarasterUnk00 *arg0);
int RwRasterDestroy(RWbarasterUnk00 *arg0);
int RwRasterRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
unsigned short *RwRasterLockPalette(RWbarasterUnk00 *arg0, int arg1);
int RwRasterGetNumLevels(RWbarasterUnk00 *arg0);
RWbarasterUnk00 *RwRasterShowRaster(RWbarasterUnk00 *arg0, void *arg1, int arg2);
RWbarasterUnk00 *RwRasterSubRaster(RWbarasterUnk00 *arg0, RWbarasterUnk00 *arg1, RWbarasterUnk03 *arg2);
RWbarasterUnk00 *RwRasterCreate(int arg0, int arg1, int arg2, int arg3);
unsigned char *RwRasterLock(RWbarasterUnk00 *arg0, unsigned char arg1, int arg2);
void *_rwRasterClose(void *arg0, int arg1, int arg2);
void *_rwRasterOpen(void *arg0, int arg1, int arg2);

#endif
