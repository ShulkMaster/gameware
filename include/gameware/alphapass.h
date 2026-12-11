#ifndef GAMEWARE_ALPHAPASS_H
#define GAMEWARE_ALPHAPASS_H

#include "gameware/bamateri.h"
#include "gameware/batextur.h"
#include "gameware/gcpipe.h"

RWbatexturUnk00 *RpMaterialGetAlphaPassTexture(RWbamateriUnk00 *arg0);
void SetSingleTextureAlphaPassWithAlphaComp(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1, RWgcpipeUnk00 *arg2);
void _rxGCTevAlphaPassCleanup(RWgcpipeUnk00 *arg0);

#endif
