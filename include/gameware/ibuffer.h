#ifndef GAMEWARE_IBUFFER_H
#define GAMEWARE_IBUFFER_H

#include "gameware/vtxdesc.h"

typedef struct RWibufferUnk00 {
    unsigned char *unk00;
    unsigned int unk04;
} RWibufferUnk00;

unsigned int _rwGCNDisplayListGetStride(RWvtxdescUnk00 *arg0);
unsigned int _rwGCNDisplayListGetSize(RWvtxdescUnk00 *arg0, unsigned int arg1, unsigned int arg2);
void _rwGCNDisplayListInitialize(RWibufferUnk00 *arg0, unsigned int arg1, unsigned int arg2, unsigned char *arg3);

#endif
