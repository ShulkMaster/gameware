#ifndef GAMEWARE_RPMATFX_H
#define GAMEWARE_RPMATFX_H

#include "gameware/batextur.h"
#include "gameware/bavector.h"

typedef struct RWrpmatfxUnk05 {
    RWbatexturUnk00 *unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
} RWrpmatfxUnk05;

typedef struct RWrpmatfxUnk06 {
    RWbavectorUnk03 *unk00;
    RWbavectorUnk03 *unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
} RWrpmatfxUnk06;

typedef union RWrpmatfxUnk00 {
    RWrpmatfxUnk05 dual;
    RWrpmatfxUnk06 uv;
} RWrpmatfxUnk00;

typedef struct RWrpmatfxUnk01 {
    RWrpmatfxUnk00 unk00[2];
    int unk30;
} RWrpmatfxUnk01;

extern int MatFXMaterialDataOffset;

void *_rpMatFXStreamWriteTexture(void *arg0, RWbatexturUnk00 *arg1);
void *_rpMatFXStreamReadTexture(void *arg0, RWbatexturUnk00 **arg1);
int _rpMatFXStreamSizeTexture(RWbatexturUnk00 *arg0);
RWbatexturUnk00 *_rpMatFXTextureMaskCreate(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1);

#endif
