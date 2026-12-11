#ifndef GAMEWARE_SKINGCN_H
#define GAMEWARE_SKINGCN_H

#include "gameware/baclump.h"
#include "gameware/bageomet.h"
#include "gameware/bamemory.h"
#include "gameware/bavector.h"
#include "gameware/gcpipe.h"
#include "gameware/p2core.h"
#include "gameware/rphanim.h"
#include "gameware/rpskin.h"
#include "gameware/vbuffer.h"
#include "gameware/vtxfmt.h"
#include "gameware/version.h"

typedef struct RWskingcnUnk00 {
    int unk00;
    int unk04;
    int unk08;
    RWbavectorUnk03 *unk0C;
    void *unk10;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned char unk14[0x4];
    RWbamemoryUnk00 *unk18;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbamemoryUnk00 *unk14;
    unsigned char unk18[0x4];
#endif
    unsigned char unk1C[0x4];
    int unk20;
    RWp2coreUnk01 *unk24[2];
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned char unk2C[0x10];
#endif
} RWskingcnUnk00;

typedef struct RWskingcnUnk01 {
    char unk00 : 1;
    char unk01 : 1;
    char unk02 : 1;
    char unk03 : 1;
    char unk04 : 1;
} RWskingcnUnk01;

typedef struct RWskingcnUnk02 {
    void *unk00;
    void *unk04;
    void *unk08;
    void *unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
} RWskingcnUnk02;

extern RWskingcnUnk00 _rpSkinGlobals;

int _rpSkinVertexBuffersUpdate(RWrpskinUnk00 *arg0, RWbaclumpUnk00 *arg1, RWvbufferUnk01 *arg2, RWgcpipeUnk00 *arg3);
void _rpSkinMatrixBlendUpdate(RWbavectorUnk03 *arg0, RWrpskinUnk00 *arg1, RWbavectorUnk03 *arg2, RWrphanimUnk01 *arg3);
void _rpSkinBlendBodyP(RWrpskinUnk00 *arg0, RWbavectorUnk03 *arg1, void *arg2, void *arg3, RWvtxfmtUnk00 *arg4, int arg5);
void _rpSkinBlendBodyPN(RWrpskinUnk00 *arg0, RWbavectorUnk03 *arg1, void *arg2, void *arg3, void *arg4, void *arg5,
                        RWvtxfmtUnk00 *arg6, int arg7);
void *_rpSkinInstanceCallback(void *arg0, RWgcpipeUnk00 *arg1);
void *_rpSkinAtomicReinstanceCallBack(void *arg0, RWgcpipeUnk00 *arg1);
void _rpSkinLoadMatrix(RWbavectorUnk03 *arg0, unsigned int arg1, int arg2);
void _rpSkinLoadMatrixPalette(RWrpskinUnk00 *arg0, int arg1, int arg2);
void *_rpSkinRenderCallback(void *arg0, RWgcpipeUnk00 *arg1);
RWbageometUnk00 *_rpSkinInitialize(RWbageometUnk00 *arg0);
RWbageometUnk00 *_rpSkinDeinitialize(RWbageometUnk00 *arg0);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWp2coreUnk01 *_rpSkinPipelineCreate(int arg0, RWCBAllInOneReinstance arg1, RWCBAllInOneRender arg2);
#endif

#endif
