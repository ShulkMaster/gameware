#ifndef GAMEWARE_RPMATFX_H
#define GAMEWARE_RPMATFX_H

#include "gameware/baclump.h"
#include "gameware/baframe.h"
#include "gameware/bamateri.h"
#include "gameware/bamemory.h"
#include "gameware/basector.h"
#include "gameware/batextur.h"
#include "gameware/bavector.h"

typedef struct RWrpmatfxUnk03 {
    RWbaframeUnk00 *unk00;
    RWbatexturUnk00 *unk04;
    RWbatexturUnk00 *unk08;
    float unk0C;
    float unk10;
} RWrpmatfxUnk03;

typedef struct RWrpmatfxUnk04 {
    RWbaframeUnk00 *unk00;
    RWbatexturUnk00 *unk04;
    float unk08;
    int unk0C;
} RWrpmatfxUnk04;

typedef struct RWrpmatfxUnk05 {
    RWbatexturUnk00 *unk00;
    int unk04;
    int unk08;
} RWrpmatfxUnk05;

typedef struct RWrpmatfxUnk06 {
    RWbavectorUnk03 *unk00;
    RWbavectorUnk03 *unk04;
} RWrpmatfxUnk06;

typedef union RWrpmatfxUnk07 {
    RWrpmatfxUnk03 bump;
    RWrpmatfxUnk04 envmap;
    RWrpmatfxUnk05 dual;
    RWrpmatfxUnk06 uv;
} RWrpmatfxUnk07;

typedef struct RWrpmatfxUnk00 {
    RWrpmatfxUnk07 unk00;
    int unk14;
} RWrpmatfxUnk00;

typedef struct RWrpmatfxUnk01 {
    RWrpmatfxUnk00 unk00[2];
    int unk30;
} RWrpmatfxUnk01;

typedef struct RWrpmatfxUnk02 {
    int unk00;
    int unk04;
    RWbamemoryUnk00 *unk08;
} RWrpmatfxUnk02;

extern int MatFXMaterialDataOffset;
extern RWrpmatfxUnk02 MatFXInfo;

RWrpmatfxUnk00 *MatFXGetData(RWbamateriUnk00 *arg0, int arg1);
void *_rpMatFXStreamWriteTexture(void *arg0, RWbatexturUnk00 *arg1);
void *_rpMatFXStreamReadTexture(void *arg0, RWbatexturUnk00 **arg1);
int _rpMatFXStreamSizeTexture(RWbatexturUnk00 *arg0);
RWbatexturUnk00 *_rpMatFXTextureMaskCreate(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1);
int RpMatFXPluginAttach(void);
RWbaclumpUnk00 *RpMatFXAtomicEnableEffects(RWbaclumpUnk00 *arg0);
int RpMatFXAtomicQueryEffects(RWbaclumpUnk00 *arg0);
RWbasectorUnk01 *RpMatFXWorldSectorEnableEffects(RWbasectorUnk01 *arg0);
RWbamateriUnk00 *RpMatFXMaterialSetEffects(RWbamateriUnk00 *arg0, int arg1);
int RpMatFXMaterialGetEffects(RWbamateriUnk00 *arg0);
RWbamateriUnk00 *RpMatFXMaterialSetBumpMapTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1);
RWbamateriUnk00 *RpMatFXMaterialSetBumpMapFrame(RWbamateriUnk00 *arg0, RWbaframeUnk00 *arg1);
RWbamateriUnk00 *RpMatFXMaterialSetBumpMapCoefficient(RWbamateriUnk00 *arg0, float arg1);
RWbaframeUnk00 *RpMatFXMaterialGetBumpMapFrame(RWbamateriUnk00 *arg0);
float RpMatFXMaterialGetBumpMapCoefficient(RWbamateriUnk00 *arg0);
RWbamateriUnk00 *RpMatFXMaterialSetEnvMapTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1);
RWbamateriUnk00 *RpMatFXMaterialSetEnvMapFrame(RWbamateriUnk00 *arg0, RWbaframeUnk00 *arg1);
RWbamateriUnk00 *RpMatFXMaterialSetEnvMapFrameBufferAlpha(RWbamateriUnk00 *arg0, int arg1);
RWbamateriUnk00 *RpMatFXMaterialSetEnvMapCoefficient(RWbamateriUnk00 *arg0, float arg1);
RWbatexturUnk00 *RpMatFXMaterialGetEnvMapTexture(RWbamateriUnk00 *arg0);
RWbaframeUnk00 *RpMatFXMaterialGetEnvMapFrame(RWbamateriUnk00 *arg0);
int RpMatFXMaterialGetEnvMapFrameBufferAlpha(RWbamateriUnk00 *arg0);
float RpMatFXMaterialGetEnvMapCoefficient(RWbamateriUnk00 *arg0);
RWbamateriUnk00 *RpMatFXMaterialSetDualTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1);
RWbamateriUnk00 *RpMatFXMaterialSetDualBlendModes(RWbamateriUnk00 *arg0, int arg1, int arg2);
RWbatexturUnk00 *RpMatFXMaterialGetDualTexture(RWbamateriUnk00 *arg0);
RWbamateriUnk00 *RpMatFXMaterialGetDualBlendModes(RWbamateriUnk00 *arg0, int *arg1, int *arg2);
RWbamateriUnk00 *RpMatFXMaterialSetUVTransformMatrices(RWbamateriUnk00 *arg0, RWbavectorUnk03 *arg1,
                                                       RWbavectorUnk03 *arg2);
RWbamateriUnk00 *RpMatFXMaterialGetUVTransformMatrices(RWbamateriUnk00 *arg0, RWbavectorUnk03 **arg1,
                                                       RWbavectorUnk03 **arg2);

#endif
