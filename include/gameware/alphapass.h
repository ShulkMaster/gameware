#ifndef GAMEWARE_ALPHAPASS_H
#define GAMEWARE_ALPHAPASS_H

#include "gameware/bamateri.h"
#include "gameware/batextur.h"
#include "gameware/gcpipe.h"

typedef struct RWalphapassUnk00 {
    int unk00;
    int unk04;
} RWalphapassUnk00;

typedef struct RWalphapassUnk01 {
    RWbatexturUnk00 *unk00;
    RWbatexturUnk00 *unk04;
} RWalphapassUnk01;

extern unsigned int alphaPassPluginOffset;

RWbatexturUnk00 *RpMaterialGetAlphaPassTexture(RWbamateriUnk00 *arg0);
RWbatexturUnk00 *RpMaterialSetAlphaPassTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1);
RWbatexturUnk00 *RpMaterialGetDualAlphaPassTexture(RWbamateriUnk00 *arg0);
RWbatexturUnk00 *RpMaterialSetDualAlphaPassTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1);
void _rxGCTevAlphaPassSetup(RWgcpipeUnk00 *arg0);
void _rxGCTevAlphaMultiPassSetup(RWgcpipeUnk00 *arg0);
void _rxGCTevAlphaMultiPassCleanup(RWgcpipeUnk00 *arg0);
void SetFirstTextureAlphaPassWithAlphaComp(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1, RWgcpipeUnk00 *arg2);
void SetSingleTextureAlphaPassWithAlphaComp(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1, RWgcpipeUnk00 *arg2);
void _rxGCTevAlphaPassCleanup(RWgcpipeUnk00 *arg0);
int RpMatGCAlphaPassAttach(void);

#endif
