#ifndef GAMEWARE_GEOMINST_H
#define GAMEWARE_GEOMINST_H

#include "gameware/vtxdesc.h"

typedef struct RWgeominstUnk00 {
    float unk00;
    float unk04;
    float unk08;
} RWgeominstUnk00;

typedef struct RWgeominstUnk01 {
    float unk00;
    float unk04;
} RWgeominstUnk01;

typedef struct RWgeominstUnk02 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
} RWgeominstUnk02;

unsigned int rwGCNPosGetSize(RWvtxdescUnk00 *arg0);
unsigned int rwGCNNrmGetSize(RWvtxdescUnk00 *arg0);
unsigned int rwGCNClrGetSize(RWvtxdescUnk00 *arg0, unsigned char arg1);
unsigned int rwGCNTexGetSize(RWvtxdescUnk00 *arg0, unsigned char arg1);
unsigned int _rwGCNVtxFmtInstPos3D(void *arg0, RWgeominstUnk00 *arg1, unsigned int arg2, float arg3, int arg4, unsigned int arg5,
                                   RWgeominstUnk00 *arg6);
unsigned int _rwGCNVtxFmtInstNrm(void *arg0, RWgeominstUnk00 *arg1, unsigned int arg2, int arg3, unsigned int arg4);
unsigned int _rwGCNVtxFmtInstNrmCmp(void *arg0, signed char *arg1, unsigned int arg2, int arg3, unsigned int arg4);
unsigned int _rwGCNVtxFmtInstNBT(void *arg0, RWgeominstUnk00 *arg1, unsigned int arg2, int arg3, unsigned int arg4);
unsigned int _rwGCNVtxFmtInstNBTCmp(void *arg0, signed char *arg1, unsigned int arg2, int arg3, unsigned int arg4);
unsigned int _rwGCNVtxFmtInstClr(void *arg0, RWgeominstUnk02 *arg1, unsigned int arg2, int arg3, unsigned int arg4);
unsigned int _rwGCNVtxFmtInstTex(void *arg0, RWgeominstUnk01 *arg1, unsigned int arg2, float arg3, int arg4, unsigned int arg5);

#endif
