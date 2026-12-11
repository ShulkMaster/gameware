#ifndef GAMEWARE_BAMESH_H
#define GAMEWARE_BAMESH_H

#include "gameware/version.h"
#include "gameware/bamateri.h"
#include "gameware/bamatlst.h"
#include "gameware/bamemory.h"

typedef struct RWbameshUnk00 {
    int unk00;
    int unk04;
} RWbameshUnk00;

typedef struct RWbameshUnk01 {
    unsigned int unk00;
    unsigned short unk04;
    unsigned short unk06;
    unsigned int unk08;
    unsigned int unk0C;
} RWbameshUnk01;

typedef struct RWbameshUnk02 {
    short unk00;
    unsigned char unk02[2];
    RWbamemoryUnk00 *unk04;
    unsigned char unk08[0x20];
    unsigned char unk28[8];
} RWbameshUnk02;

typedef struct RWbameshUnk04 {
    unsigned short unk00;
    unsigned short unk02;
    unsigned short unk04;
    RWbamateriUnk00 *unk08;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned short unk0C;
    unsigned short unk0E;
    unsigned short unk10;
    unsigned short unk12;
#endif
} RWbameshUnk04;

typedef struct RWbameshUnk03 {
    unsigned int unk00;
    unsigned int unk04;
    RWbameshUnk04 *unk08;
} RWbameshUnk03;

typedef struct RWbameshUnk05 {
    unsigned short *unk00;
    unsigned int unk04;
    RWbamateriUnk00 *unk08;
} RWbameshUnk05;

typedef struct RWbameshUnk06 {
    unsigned char unk00;
    unsigned char unk01[7];
    unsigned int unk08;
} RWbameshUnk06;

typedef RWbameshUnk05 *(*RWCBSortPolygonsInTriListMesh)(RWbameshUnk05 *, RWbameshUnk01 *, void *);

extern RWbameshUnk00 meshModule;

void _rpMeshHeaderDestroy(RWbameshUnk01 *arg0);
RWbameshUnk01 *_rpMeshHeaderCreate(unsigned int arg0);
void *_rpMeshClose(void *arg0, int arg1, int arg2);
void *_rpMeshOpen(void *arg0, int arg1, int arg2);
RWbameshUnk03 *_rpBuildMeshCreate(unsigned int arg0);
int _rpBuildMeshDestroy(RWbameshUnk03 *arg0);
int _rpMeshDestroy(RWbameshUnk01 *arg0);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
RWbameshUnk03 *_rpBuildMeshAddTriangle(RWbameshUnk03 *arg0, RWbamateriUnk00 *arg1, int arg2, int arg3, int arg4,
                                       unsigned short arg5, unsigned short arg6, unsigned short arg7,
                                       unsigned short arg8);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWbameshUnk03 *_rpBuildMeshAddTriangle(RWbameshUnk03 *arg0, RWbamateriUnk00 *arg1, int arg2, int arg3, int arg4);
#endif
RWbameshUnk01 *_rpMeshHeaderForAllMeshes(RWbameshUnk01 *arg0, RWCBSortPolygonsInTriListMesh arg1, void *arg2);
void *_rpMeshWrite(RWbameshUnk01 *arg0, void *arg1, void *arg2, RWbamatlstUnk00 *arg3);
RWbameshUnk01 *_rpMeshRead(void *arg0, void *arg1, RWbamatlstUnk00 *arg2);
int _rpMeshSize(RWbameshUnk01 *arg0, RWbameshUnk06 *arg1);

#endif
