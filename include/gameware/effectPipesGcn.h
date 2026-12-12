#ifndef GAMEWARE_EFFECTPIPESGCN_H
#define GAMEWARE_EFFECTPIPESGCN_H

#include "gameware/bamateri.h"
#include "gameware/bamesh.h"
#include "gameware/basector.h"
#include "gameware/baclump.h"
#include "gameware/bavector.h"
#include "gameware/gcpipe.h"
#include "gameware/ibuffer.h"
#include "gameware/rpmatfx.h"
#include "gameware/vtxfmt.h"

typedef struct RWeffectPipesGcnUnk00 {
    int unk00;
    RWbamateriUnk00 *unk04;
    int unk08;
} RWeffectPipesGcnUnk00;

extern RWvtxfmtUnk00 *_rpGCMatFXVtxFmtNBT;

void _rpDlMatFXStateCacheInit(void);
void _rpDlMatFXMeshRender(RWbameshUnk05 *arg0, RWibufferUnk00 *arg1, void *arg2, RWbavectorUnk03 *arg3,
                          RWgcpipeUnk00 *arg4);
void *_rpGCMatFXAtomicInstanceCallBack(void *arg0, RWgcpipeUnk00 *arg1);
void *_rpGCMatFXAtomicReinstanceCallBack(void *arg0, RWgcpipeUnk00 *arg1);
void *_rpGCMatFXRenderCallback(void *arg0, RWgcpipeUnk00 *arg1);
int _rpMatFXPipelinesCreate(void);
int _rpMatFXPipelinesDestroy(void);
RWbaclumpUnk00 *_rpMatFXPipelineAtomicSetup(RWbaclumpUnk00 *arg0);
RWbasectorUnk01 *_rpMatFXPipelineWorldSectorSetup(RWbasectorUnk01 *arg0);
int _rpMatFXSetupDualRenderState(RWrpmatfxUnk05 *arg0, int arg1);
RWbatexturUnk00 *_rpMatFXSetupBumpMapTexture(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1);

#endif
