#ifndef GAMEWARE_NBTGEN_H
#define GAMEWARE_NBTGEN_H

#include "gameware/gcpipe.h"
#include "gameware/vtxfmt.h"

typedef struct RWnbtGenUnk00 {
    unsigned char *unk00;
    unsigned char *unk04;
    unsigned char *unk08;
    unsigned char *unk0C;
    unsigned char *unk10;
    unsigned char *unk14;
    unsigned char *unk18;
    unsigned char unk1C;
    unsigned char unk1D;
    unsigned char unk1E;
} RWnbtGenUnk00;

void _rpGameCubeMTPipeDataCalcNBTs(RWgcpipeUnk00 *arg0, RWvtxfmtUnk00 *arg1, int arg2);
int _rpGameCubeMTPipeDataQueryNBTs(RWgcpipeUnk00 *arg0);
void CalcNBT(RWnbtGenUnk00 *arg0);

#endif
