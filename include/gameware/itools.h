#ifndef GAMEWARE_ITOOLS_H
#define GAMEWARE_ITOOLS_H

#include "gameware/geominst.h"
#include "gameware/ibuffer.h"

typedef struct RWitoolsUnk00 {
    void *unk00[26];
} RWitoolsUnk00;

void _rwGCNTriStripGetStats(unsigned short *arg0, unsigned int arg1, unsigned int *arg2, unsigned int *arg3, int arg4);
void _rwGCNInstanceIndicesCopy(unsigned short *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                               unsigned char *arg4);
void _rwGCNInstanceIndices(unsigned short *arg0, unsigned short *arg1, unsigned int arg2, int arg3, unsigned int arg4,
                           unsigned int arg5, int arg6, unsigned char *arg7);
void _rwGCNDisplayListFill(RWvtxdescUnk00 *arg0, RWibufferUnk00 *arg1, RWitoolsUnk00 *arg2, unsigned int arg3, int arg4,
                           unsigned int arg5, int arg6, unsigned char arg7, RWgeominstUnk00 *arg8);

#endif
