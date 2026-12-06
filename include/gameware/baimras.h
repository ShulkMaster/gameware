#ifndef GAMEWARE_BAIMRAS_H
#define GAMEWARE_BAIMRAS_H

#include "gameware/baimage.h"
#include "gameware/baraster.h"

RWbaimageUnk00 *RwImageSetFromRaster(RWbaimageUnk00 *arg0, RWbarasterUnk00 *arg1);
RWbarasterUnk00 *RwRasterSetFromImage(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1);
RWbaimageUnk00 *RwImageFindRasterFormat(RWbaimageUnk00 *arg0, int arg1, int *arg2, int *arg3, int *arg4, int *arg5);

#endif
