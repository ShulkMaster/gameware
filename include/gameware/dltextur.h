#ifndef GAMEWARE_DLTEXTUR_H
#define GAMEWARE_DLTEXTUR_H

#include "gameware/batextur.h"

extern int _RwGameCubeTextureExtOffset;

void _rwDlTextureCacheInit(void);
void _rwDlTexturePluginAttach(void);
void _rwDlTextureSet(RWbatexturUnk00 *arg0, int arg1);
void RwGameCubeTextureSetLOD(RWbatexturUnk00 *arg0, float arg1, int arg2, int arg3, int arg4);

#endif
