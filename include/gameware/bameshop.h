#ifndef GAMEWARE_BAMESHOP_H
#define GAMEWARE_BAMESHOP_H

#include "gameware/bamemory.h"
#include "gameware/bamesh.h"

typedef RWbameshUnk01 *(*RWCBRpBuildMeshGenerateDefaultTriStrip)(RWbameshUnk03 *, void *);

typedef struct RWbameshopUnk00 {
    RWbameshUnk01 unk00;
    RWCBRpBuildMeshGenerateDefaultTriStrip unk10;
    void *unk14;
} RWbameshopUnk00;

typedef struct RWbameshopUnk01 {
    unsigned short unk00;
    unsigned short unk02;
    struct RWbameshopUnk02 *unk04;
    struct RWbameshopUnk02 *unk08;
    struct RWbameshopUnk01 *unk0C;
} RWbameshopUnk01;

typedef struct RWbameshopUnk02 {
    unsigned int unk00;
    RWbameshopUnk01 *unk04[3];
    struct RWbameshopUnk02 *unk10;
    struct RWbameshopUnk02 *unk14;
    int unk18;
    int unk1C;
    unsigned char unk20;
} RWbameshopUnk02;

typedef struct RWbameshopUnk03 {
    RWbamemoryUnk00 *unk00;
    RWbamemoryUnk00 *unk04;
} RWbameshopUnk03;

typedef struct RWbameshopUnk04 {
    unsigned short *unk00;
    unsigned int unk04;
    unsigned int unk08;
    struct RWbameshopUnk04 *unk0C;
} RWbameshopUnk04;

RWbameshUnk01 *RpBuildMeshGenerateDefaultTriStrip(RWbameshUnk03 *arg0, void *arg1);
RWbameshUnk01 *_rpTriListMeshGenerate(RWbameshUnk03 *arg0, void *arg1);
RWbameshUnk01 *_rpMeshOptimise(RWbameshUnk03 *arg0, unsigned int arg1);

#endif
