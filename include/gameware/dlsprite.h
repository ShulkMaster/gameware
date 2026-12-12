#ifndef GAMEWARE_DLSPRITE_H
#define GAMEWARE_DLSPRITE_H

#include "gameware/baimage.h"
#include "gameware/baraster.h"

extern int _RwDlStateCache[20];

int _rwDlRasterRender(void *arg0, void *arg1, int arg2);
int _rwDlRasterRenderFast(void *arg0, void *arg1, int arg2);
int _rwDlRasterRenderScaled(void *arg0, void *arg1, int arg2);
void _rwDlRasterCamera_ZClearRect(RWbarasterUnk00 *arg0, RWbarasterUnk03 *arg1, RWbaimageUnk01 *arg2, int arg3);
int _rwDlRasterClearRect(void *arg0, void *arg1, int arg2);
int _rwDlRasterClear(void *arg0, void *arg1, int arg2);
int _rwDlSetRasterContext(void *arg0, void *arg1, int arg2);

#endif
