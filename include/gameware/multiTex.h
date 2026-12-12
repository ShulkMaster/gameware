#ifndef GAMEWARE_MULTITEX_H
#define GAMEWARE_MULTITEX_H

#include "gameware/batextur.h"
#include "gameware/multiTexEffect.h"

typedef struct RWmultiTexUnk00 {
    int unk00;
    int unk04;
} RWmultiTexUnk00;

typedef struct RWmultiTexUnk01 {
    int unk00;
    unsigned int unk04;
    int unk08;
    unsigned int unk0C;
} RWmultiTexUnk01;

typedef struct RWmultiTexUnk02 {
    RWmultiTexUnk01 *unk00;
    unsigned int unk04;
    RWbatexturUnk00 *unk08[8];
    unsigned char unk28[8];
    RWmultiTexEffectUnk01 *unk30;
    void *unk34;
} RWmultiTexUnk02;

extern RWmultiTexUnk00 _rpMultiTextureModule;

int _rpMultiTexturePluginAttach(void);
int _rpMaterialRegisterMultiTexturePlugin(int arg0, int arg1, int arg2);
RWmultiTexUnk02 *RpMultiTextureSetEffect(RWmultiTexUnk02 *arg0, RWmultiTexEffectUnk01 *arg1);
RWmultiTexEffectUnk01 *RpMultiTextureGetEffect(RWmultiTexUnk02 *arg0);
RWmultiTexUnk02 *RpMultiTextureSetTexture(RWmultiTexUnk02 *arg0, int arg1, RWbatexturUnk00 *arg2);
RWbatexturUnk00 *RpMultiTextureGetTexture(RWmultiTexUnk02 *arg0, int arg1);
void RpMultiTextureSetCoords(RWmultiTexUnk02 *arg0, int arg1, int arg2);
unsigned int RpMultiTextureGetCoords(RWmultiTexUnk02 *arg0, int arg1);
void *RpMaterialGetMultiTexture(void *arg0, int arg1);

#endif
