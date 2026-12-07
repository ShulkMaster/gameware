#ifndef GAMEWARE_VBUFFER_H
#define GAMEWARE_VBUFFER_H

#include "gameware/vtxdesc.h"

typedef struct RWvbufferUnk00 {
    unsigned char *unk00;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
} RWvbufferUnk00;

typedef struct RWvbufferUnk01 {
    unsigned short unk00;
    unsigned short unk02;
    unsigned int unk04;
    unsigned int unk08;
    RWvbufferUnk00 unk0C[1];
} RWvbufferUnk01;

unsigned int _rwGCNVertexBufferHeaderGetSize(RWvtxdescUnk00 *arg0);
unsigned int _rwGCNVertexBufferGetSize(RWvtxdescUnk00 *arg0, unsigned int *arg1);
void _rwGCNVertexBufferInitialize(RWvtxdescUnk00 *arg0, RWvbufferUnk01 *arg1, unsigned int *arg2, unsigned char *arg3);

#endif
