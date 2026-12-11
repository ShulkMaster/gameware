#ifndef GAMEWARE_VTXFMT_H
#define GAMEWARE_VTXFMT_H

#include "gameware/bageomet.h"
#include "gameware/gcpipe.h"

typedef struct RWvtxfmtUnk00 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02[8];
    unsigned char unk0A;
    unsigned char unk0B;
    unsigned char unk0C;
    unsigned char unk0D;
    unsigned char unk0E[8];
    unsigned short unk16;
} RWvtxfmtUnk00;

typedef struct RWvtxfmtUnk01 {
    RWvtxfmtUnk00 *unk00;
} RWvtxfmtUnk01;

typedef struct RWvtxfmtUnk02 {
    int unk00;
    int unk04;
} RWvtxfmtUnk02;

extern int _rpDlGeomVtxFmtOffset;
extern int _rpDlWorldVtxFmtOffset;

void _rwDlVtxFmtSetup(RWvtxfmtUnk00 *arg0, RWgcpipeUnk00 *arg1);
RWvtxfmtUnk00 *_rpGameCubeVtxFmtGetDefault(void);
int _rpDlVtxFmtPluginAttach(void);
void RpGameCubeVtxFmtSetPosition(RWvtxfmtUnk00 *arg0, int arg1, unsigned char arg2);
void RpGameCubeVtxFmtSetNormal(RWvtxfmtUnk00 *arg0, int arg1, int arg2);
void RpGameCubeVtxFmtSetTexCoord(RWvtxfmtUnk00 *arg0, int arg1, int arg2, unsigned char arg3);
void RpGameCubeVtxFmtInit(RWvtxfmtUnk00 *arg0);
RWvtxfmtUnk00 *RpGameCubeVtxFmtCreate(void);
void RpGameCubeVtxFmtDestroy(RWvtxfmtUnk00 *arg0);
void RpGameCubeGeometrySetVtxFmt(RWbageometUnk00 *arg0, RWvtxfmtUnk00 *arg1);

#endif
