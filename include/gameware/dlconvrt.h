#ifndef GAMEWARE_DLCONVRT_H
#define GAMEWARE_DLCONVRT_H

#include "gameware/baimage.h"

typedef unsigned int (*RWCBDlConvert)(RWbaimageUnk01 *);
typedef void (*RWCBDlUnconvert)(RWbaimageUnk01 *, unsigned int);

int _rwDlFindMSB(int arg0);
int _rwDlRGBToPixel(void *arg0, void *arg1, int arg2);
int _rwDlPixelToRGB(void *arg0, void *arg1, int arg2);
int _rwDlRasterSetFromImage(void *arg0, void *arg1, int arg2);
int _rwDlImageGetFromRaster(void *arg0, void *arg1, int arg2);
int _rwDlImageFindRasterFormat(void *arg0, void *arg1, int arg2);

#endif
