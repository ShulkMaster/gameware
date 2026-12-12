#include "gameware/dlconvrt.h"
#include "gameware/baerr.h"
#include "gameware/baimage.h"
#include "gameware/baraster.h"
#include "gameware/dlraster.h"
#include "gameware/palquant.h"
#include "gameware/imports.h"

int _rwDlFindMSB(int arg0)
{
    int msb = -1;

    while (arg0 != 0) {
        msb++;
        arg0 >>= 1;
    }

    return msb;
}

static unsigned int _rwDlConv8888To555(RWbaimageUnk01 *arg0)
{
    unsigned int pixel = ((arg0->unk02 >> 3) & 0x1F) | (((arg0->unk00 << 7) & 0x7C00) | 0x8000 | ((arg0->unk01 << 2) & 0x03E0));
    return pixel;
}

static unsigned int _rwDlConv8888To565(RWbaimageUnk01 *arg0)
{
    unsigned int rgb565;

    rgb565 = ((arg0->unk00 << 8) & 0xF800) | ((arg0->unk01 << 3) & 0x7E0) | ((arg0->unk02 >> 3) & 0x1F);
    return rgb565;
}

static unsigned int _rwDlConv8888To555or3444(RWbaimageUnk01 *arg0)
{
    unsigned int pixel;

    if (arg0->unk03 != 0xff) {
        pixel = ((arg0->unk02 >> 4) & 0xf) | ((arg0->unk01 & 0xf0) | (((arg0->unk03 << 7) & 0x7000) | ((arg0->unk00 << 4) & 0xf00)));
    } else {
        pixel = ((arg0->unk02 >> 3) & 0x1f) | (((arg0->unk00 << 7) & 0x7c00) | 0x8000 | ((arg0->unk01 << 2) & 0x3e0));
    }
    return pixel;
}

static unsigned int _rwDlConv8888ToDl888(RWbaimageUnk01 *arg0)
{
    unsigned int pixel;

    pixel = 0xFF000000 | (arg0->unk00 << 16) | (arg0->unk01 << 8) | arg0->unk02;
    return pixel;
}

static unsigned int _rwDlConv8888ToDl8888(RWbaimageUnk01 *arg0)
{
    unsigned int pixel;

    pixel = arg0->unk02 | ((arg0->unk01 << 8) | ((arg0->unk03 << 24) | (arg0->unk00 << 16)));
    return pixel;
}

int _rwDlRGBToPixel(void *arg0, void *arg1, int arg2)
{
    unsigned int pixel;
    RWbaimageUnk01 *color = arg1;

    switch (arg2 & 0xF00) {
    case 0x000:
        _rwDlRGBToPixel(&pixel, arg1, 0x200);
        break;
    case 0x400: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(2, "rwRASTERFORMATLUM8 not yet supported");
        RwErrorSet(&err);
        break;
    }
    case 0x100:
    case 0x300:
        pixel = _rwDlConv8888To555or3444(color);
        break;
    case 0xA00:
        pixel = _rwDlConv8888To555(color);
        break;
    case 0x200:
        pixel = _rwDlConv8888To565(color);
        break;
    case 0x500:
        pixel = _rwDlConv8888ToDl8888(color);
        break;
    case 0x600:
        pixel = _rwDlConv8888ToDl888(color);
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000D);
        RwErrorSet(&err);
        break;
    }
    }
    *(unsigned int *)arg0 = pixel;
    return 1;
}

static void _rwDlConv555To8888(RWbaimageUnk01 *arg0, unsigned int arg1)
{
    arg0->unk00 = (arg1 >> 7) & 0xF8;
    arg0->unk01 = (arg1 >> 2) & 0xF8;
    arg0->unk02 = (arg1 << 3) & 0xF8;
    arg0->unk03 = 0xFF;
}

static void _rwDlConv565To8888(RWbaimageUnk01 *arg0, unsigned int arg1)
{
    arg0->unk00 = (arg1 >> 8) & 0xF8;
    arg0->unk01 = (arg1 >> 3) & 0xFC;
    arg0->unk02 = (arg1 << 3) & 0xF8;
    arg0->unk03 = 0xFF;
}

static void _rwDlConv1555To8888(RWbaimageUnk01 *arg0, unsigned int arg1)
{
    if ((arg1 & 0x8000) != 0) {
        arg0->unk00 = (arg1 >> 7) & 0xF8;
        arg0->unk01 = (arg1 >> 2) & 0xF8;
        arg0->unk02 = (arg1 << 3) & 0xF8;
        arg0->unk03 = 0xFF;
    } else {
        arg0->unk00 = (arg1 >> 4) & 0xF0;
        arg0->unk01 = arg1 & 0xF0;
        arg0->unk02 = (arg1 << 4) & 0xF0;
        arg0->unk03 = 0;
    }
}

static void _rwDlConv4444To8888(RWbaimageUnk01 *arg0, unsigned int arg1)
{
    if (arg1 & 0x8000) {
        arg0->unk00 = (arg1 >> 7) & 0xF8;
        arg0->unk01 = (arg1 >> 2) & 0xF8;
        arg0->unk02 = (arg1 << 3) & 0xF8;
        arg0->unk03 = 0xFF;
    } else {
        arg0->unk00 = (arg1 >> 4) & 0xF0;
        arg0->unk01 = arg1 & 0xF0;
        arg0->unk02 = (arg1 << 4) & 0xF0;
        arg0->unk03 = (arg1 >> 7) & 0xE0;
    }
}

static void _rwDlConvDl888To8888(RWbaimageUnk01 *arg0, unsigned int arg1)
{
    arg0->unk03 = 0xFF;
    arg0->unk00 = arg1 >> 16 & 0xFF;
    arg0->unk01 = arg1 >> 8 & 0xFF;
    arg0->unk02 = arg1 & 0xFF;
}

static void _rwDlConvDl8888To8888(RWbaimageUnk01 *arg0, unsigned int arg1)
{
    arg0->unk03 = (arg1 >> 24) & 0xFF;
    arg0->unk00 = (arg1 >> 16) & 0xFF;
    arg0->unk01 = (arg1 >> 8) & 0xFF;
    arg0->unk02 = arg1 & 0xFF;
}

int _rwDlPixelToRGB(void *arg0, void *arg1, int arg2)
{
    RWbaimageUnk01 *dst = arg0;
    unsigned int value = *(unsigned int *)arg1;

    switch (arg2 & 0xF00) {
    case 0x000:
        _rwDlPixelToRGB(dst, arg1, 0x200);
        break;
    case 0x400: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(2, "rwRASTERFORMATLUM8 not yet supported");
        RwErrorSet(&err);
        break;
    }
    case 0xA00:
        _rwDlConv555To8888(dst, value);
        break;
    case 0x100:
        _rwDlConv1555To8888(dst, value);
        break;
    case 0x200:
        _rwDlConv565To8888(dst, value);
        break;
    case 0x300:
        _rwDlConv4444To8888(dst, value);
        break;
    case 0x600:
        _rwDlConvDl888To8888(dst, value);
        break;
    case 0x500:
        _rwDlConvDl8888To8888(dst, value);
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000D);
        RwErrorSet(&err);
        break;
    }
    }
    return 1;
}

static RWCBDlUnconvert _rwDlSelectUnconvertFn(unsigned int arg0)
{
    RWCBDlUnconvert unconvert = 0;

    switch (arg0 & 0xF00) {
    case 0x400: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(2, "rwRASTERFORMATLUM8 not yet supported");
        RwErrorSet(&err);
        break;
    }
    case 0xA00:
        unconvert = _rwDlConv555To8888;
        break;
    case 0x200:
        unconvert = _rwDlConv565To8888;
        break;
    case 0x100:
        unconvert = _rwDlConv1555To8888;
        break;
    case 0x300:
        unconvert = _rwDlConv4444To8888;
        break;
    case 0x500:
        unconvert = _rwDlConvDl8888To8888;
        break;
    case 0x600:
        unconvert = _rwDlConvDl888To8888;
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000D);
        RwErrorSet(&err);
        break;
    }
    }
    return unconvert;
}

static void _rwDlImage4GetFromRaster(RWbaimageUnk00 *arg0, RWbarasterUnk00 *arg1)
{
    RWCBDlUnconvert unconvert;
    int row;
    int col;
    unsigned char *dst;
    unsigned char *src;
    unsigned short colour;

    unconvert = _rwDlSelectUnconvertFn((arg1->unk23 & 0xFF) << 8);
    switch (arg1->unk14) {
    case 4:
        for (row = 0; row < 16; row++) {
            colour = arg1->unk08[row];
            unconvert(&arg0->unk18[row], colour);
        }
        for (row = 0; row < arg1->unk10; row++) {
            dst = arg0->unk14 + arg0->unk10 * row;
            src = arg1->unk04 + arg1->unk18 * row;
            col = 0;
            while (col < arg1->unk0C) {
                *dst = src[0] >> 4 & 0xF;
                dst++;
                *dst = src[0] & 0xF;
                dst++;
                src++;
                col += 2;
            }
        }
        break;
    case 8:
    case 16:
    case 32: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(2, "Conversion from 8/16/32bit rasters to 4bit images is not supported");
        RwErrorSet(&err);
        break;
    }
    case 24:
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        break;
    }
    }
}

static void _rwDlImage8GetFromRaster(RWbaimageUnk00 *arg0, RWbarasterUnk00 *arg1)
{
    RWCBDlUnconvert unconvertFn = _rwDlSelectUnconvertFn((arg1->unk23 & 0xFF) << 8);

    switch (arg1->unk14) {
    case 4: {
        int i;
        unsigned char *src;
        unsigned char *dst;
        int col;

        for (i = 0; i < 16; i++) {
            unsigned short pixel = arg1->unk08[i];

            unconvertFn(arg0->unk18 + i, pixel);
        }
        for (i = 0; i < arg1->unk10; i++) {
            dst = arg0->unk14 + arg0->unk10 * i;
            src = arg1->unk04 + arg1->unk18 * i;
            for (col = 0; col < arg1->unk0C; col += 2) {
                *dst = (*src >> 4) & 0xF;
                dst++;
                *dst = *src & 0xF;
                dst++;
                src++;
            }
        }
        break;
    }
    case 8: {
        int i;
        unsigned char *src;
        unsigned char *dst;
        int col;

        for (i = 0; i < 256; i++) {
            unsigned short pixel = arg1->unk08[i];

            unconvertFn(arg0->unk18 + i, pixel);
        }
        for (i = 0; i < arg1->unk10; i++) {
            src = arg1->unk04 + arg1->unk18 * i;
            dst = arg0->unk14 + arg0->unk10 * i;
            for (col = 0; col < arg1->unk0C; col++) {
                *dst = *src;
                dst++;
                src++;
            }
        }
        break;
    }
    case 16:
    case 32: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(2, "Conversion from 16/32bit rasters to 8bit images is not supported");
        RwErrorSet(&err);
        break;
    }
    case 24:
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        break;
    }
    }
}

static void _rwDlImage32GetFromRaster(RWbaimageUnk00 *arg0, RWbarasterUnk00 *arg1)
{
    RWCBDlUnconvert unconvert = _rwDlSelectUnconvertFn((arg1->unk23 & 0xFF) << 8);

    switch (arg1->unk14) {
    case 4: {
        RWbaimageUnk01 palette[16];
        int y;

        for (y = 0; y < 16; y++) {
            unsigned short entry = arg1->unk08[y];

            unconvert(&palette[y], entry);
        }
        for (y = 0; y < arg1->unk10; y++) {
            RWbaimageUnk01 *dst = (RWbaimageUnk01 *)(arg0->unk14 + arg0->unk10 * y);
            unsigned char *src = arg1->unk04 + arg1->unk18 * y;
            int x;

            for (x = 0; x < arg1->unk0C; x += 2) {
                *dst = palette[(*src >> 4) & 0xF];
                dst++;
                *dst = palette[*src & 0xF];
                dst++;
                src++;
            }
        }
        break;
    }
    case 8: {
        RWbaimageUnk01 palette[256];
        int y;

        for (y = 0; y < 256; y++) {
            unsigned short entry = arg1->unk08[y];

            unconvert(&palette[y], entry);
        }
        for (y = 0; y < arg1->unk10; y++) {
            unsigned char *src = arg1->unk04 + arg1->unk18 * y;
            RWbaimageUnk01 *dst = (RWbaimageUnk01 *)(arg0->unk14 + arg0->unk10 * y);
            int x;

            for (x = 0; x < arg1->unk0C; x++) {
                *dst = palette[*src];
                dst++;
                src++;
            }
        }
        break;
    }
    case 16: {
        int y;

        for (y = 0; y < arg1->unk10; y++) {
            int x;
            unsigned short *src = (unsigned short *)(arg1->unk04 + arg1->unk18 * y);
            RWbaimageUnk01 *dst = (RWbaimageUnk01 *)(arg0->unk14 + arg0->unk10 * y);

            for (x = 0; x < arg1->unk0C; x++) {
                unconvert(dst, *src);
                dst++;
                src++;
            }
        }
        break;
    }
    case 24: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        break;
    }
    case 32: {
        int y;

        for (y = 0; y < arg1->unk10; y++) {
            int x;
            unsigned int *src = (unsigned int *)(arg1->unk04 + arg1->unk18 * y);
            RWbaimageUnk01 *dst = (RWbaimageUnk01 *)(arg0->unk14 + arg0->unk10 * y);

            for (x = 0; x < arg1->unk0C; x++) {
                unconvert(dst, *src);
                dst++;
                src++;
            }
        }
        break;
    }
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        break;
    }
    }
}

int _rwDlImageGetFromRaster(void *arg0, void *arg1, int arg2)
{
    RWbaimageUnk00 *image = arg0;
    RWbarasterUnk00 *raster = arg1;
    int ownPixelLock = 0;
    int ownPaletteLock = 0;
    int format;

    if ((raster->unk22 & 2) == 0) {
        RwRasterLock(raster, 0, 2);
        ownPixelLock = 1;
    }
    format = (unsigned char)raster->unk23 << 8;
    if ((format & 0x6000) != 0 && (raster->unk22 & 8) == 0) {
        RwRasterLockPalette(raster, 2);
        ownPaletteLock = 1;
    }
    switch (image->unk0C) {
    case 4:
        _rwDlImage4GetFromRaster(image, raster);
        break;
    case 8:
        _rwDlImage8GetFromRaster(image, raster);
        break;
    case 32:
        _rwDlImage32GetFromRaster(image, raster);
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000008);
        RwErrorSet(&err);
        break;
    }
    }
    if (ownPaletteLock == 1) {
        RwRasterUnlockPalette(raster);
    }
    if (ownPixelLock == 1) {
        RwRasterUnlock(raster);
    }
    return 1;
}

static RWCBDlConvert _rwDlSelectConvertFn(RWbarasterUnk00 *arg0)
{
    RWbaerrUnk01 lumErr;
    RWbaerrUnk01 badErr;
    RWCBDlConvert convert = 0;

    switch (((unsigned char)arg0->unk23 << 8) & 0xF00) {
    case 0x400:
        lumErr.unk00 = 1;
        lumErr.unk04 = _rwerror(2, "rwRASTERFORMATLUM8 not yet supported");
        RwErrorSet(&lumErr);
        break;
    case 0xA00:
        convert = _rwDlConv8888To555;
        break;
    case 0x200:
        convert = _rwDlConv8888To565;
        break;
    case 0x100:
    case 0x300:
        convert = _rwDlConv8888To555or3444;
        break;
    case 0x600:
        convert = _rwDlConv8888ToDl888;
        break;
    case 0x500:
        convert = _rwDlConv8888ToDl8888;
        break;
    default:
        badErr.unk00 = 1;
        badErr.unk04 = _rwerror(0x8000000D);
        RwErrorSet(&badErr);
        break;
    }
    return convert;
}

static RWbaimageUnk00 *_rwDolphinPalettizeImage(RWbaimageUnk00 *arg0, int arg1)
{
    RWbaimageUnk00 *indexed = RwImageCreate(arg0->unk04, arg0->unk08, arg1);
    RWpalquantUnk04 quant;

    if (indexed == 0) {
        return 0;
    }
    RwImageAllocatePixels(indexed);
    if (RwPalQuantInit(&quant) == 0) {
        return 0;
    }
    RwPalQuantAddImage(&quant, arg0, 1.0f);
    RwPalQuantResolvePalette(indexed->unk18, 1 << arg1, &quant);
    RwPalQuantMatchImage(indexed->unk14, indexed->unk10, indexed->unk0C, 0, &quant, arg0);
    RwPalQuantTerm(&quant);
    return indexed;
}

static void _rwDlRasterPalletized4SetFromImage(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    unsigned char *src;
    int row;
    int i;
    unsigned char *dst;
    int col;
    RWbaimageUnk00 *palettized;
    RWdlconvrtUnk00 *ext;
    unsigned short *palette;
    RWCBDlConvert convert;

    ext = (RWdlconvrtUnk00 *)((char *)arg0->unk00 + _RwGameCubeRasterExtOffset);
    convert = _rwDlSelectConvertFn(arg0);
    switch (arg1->unk0C) {
    case 4:
        for (row = 0; row < arg0->unk10; row++) {
            src = arg1->unk14 + arg1->unk10 * row;
            dst = arg0->unk04 + arg0->unk18 * row;
            for (col = 0; col < arg0->unk0C; col += 2) {
                *dst = (unsigned char)(((src[0] << 4) & 0xF0) | (src[1] & 0xF));
                src += 2;
                dst++;
            }
        }
        if (ext->unk33 == 0) {
            palette = arg0->unk08;
            for (i = 0; i < 16; i++) {
                palette[i] = convert(&arg1->unk18[i]);
            }
        }
        break;
    case 8:
    case 32:
        palettized = _rwDolphinPalettizeImage(arg1, arg0->unk14);
        if (palettized != 0) {
            _rwDlRasterPalletized4SetFromImage(arg0, palettized);
            RwImageDestroy(palettized);
        }
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000008);
        RwErrorSet(&err);
        break;
    }
    }
}

static void _rwDlRasterPalletized8SetFromImage(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    RWdlconvrtUnk00 *outerExt = (RWdlconvrtUnk00 *)((char *)arg0->unk00 + _RwGameCubeRasterExtOffset);
    RWCBDlConvert convertFn = _rwDlSelectConvertFn(arg0);

    switch (arg1->unk0C) {
    case 8:
    case 4: {
        int row;
        unsigned char *src;
        unsigned char *dst;
        int col;
        int i;
        RWdlconvrtUnk00 *rasterExt;
        unsigned short *palette;

        rasterExt = (RWdlconvrtUnk00 *)((char *)arg0->unk00 + _RwGameCubeRasterExtOffset);
        for (row = 0; row < arg0->unk10; row++) {
            src = arg1->unk14 + arg1->unk10 * row;
            dst = arg0->unk04 + arg0->unk18 * row;
            for (col = 0; col < arg0->unk0C; col++) {
                *dst = *src;
                src++;
                dst++;
            }
        }
        if (rasterExt->unk33 == 0) {
            palette = arg0->unk08;
            for (i = 0; i < (1 << arg1->unk0C); i++) {
                palette[i] = convertFn(arg1->unk18 + i);
            }
        }
        break;
    }
    case 32: {
        RWbaimageUnk00 *palettized = _rwDolphinPalettizeImage(arg1, arg0->unk14);

        if (palettized != 0) {
            _rwDlRasterPalletized8SetFromImage(arg0, palettized);
            RwImageDestroy(palettized);
        }
        break;
    }
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000008);
        RwErrorSet(&err);
        break;
    }
    }
}

static void _rwDlRaster16SetFromImage(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    unsigned short palette[256];
    RWCBDlConvert convertFn = _rwDlSelectConvertFn(arg0);

    switch (arg1->unk0C) {
    case 8:
    case 4: {
        int row;
        unsigned char *src;
        unsigned short *dst;
        int col;

        for (row = 0; row < (1 << arg1->unk0C); row++) {
            palette[row] = convertFn(arg1->unk18 + row);
        }
        for (row = 0; row < arg0->unk10; row++) {
            src = arg1->unk14 + arg1->unk10 * row;
            dst = (unsigned short *)(arg0->unk04 + arg0->unk18 * row);
            for (col = 0; col < arg0->unk0C; col++) {
                *dst = palette[*src];
                dst++;
                src++;
            }
        }
        break;
    }
    case 32: {
        int row;
        unsigned short *dst;
        int col;
        unsigned char *src;

        for (row = 0; row < arg0->unk10; row++) {
            src = arg1->unk14 + arg1->unk10 * row;
            dst = (unsigned short *)(arg0->unk04 + arg0->unk18 * row);
            for (col = 0; col < arg0->unk0C; col++) {
                *dst = convertFn((RWbaimageUnk01 *)src);
                dst++;
                src += 4;
            }
        }
        break;
    }
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000008);
        RwErrorSet(&err);
        break;
    }
    }
}

static void _rwDlRaster32SetFromImage(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    unsigned int palette[256];
    RWCBDlConvert convertFn = _rwDlSelectConvertFn(arg0);

    switch (arg1->unk0C) {
    case 8:
    case 4: {
        int row;
        unsigned char *src;
        unsigned int *dst;
        int col;

        for (row = 0; row < (1 << arg1->unk0C); row++) {
            palette[row] = convertFn(arg1->unk18 + row);
        }
        for (row = 0; row < arg0->unk10; row++) {
            src = arg1->unk14 + arg1->unk10 * row;
            dst = (unsigned int *)(arg0->unk04 + arg0->unk18 * row);
            for (col = 0; col < arg0->unk0C; col++) {
                *dst = palette[*src];
                dst++;
                src++;
            }
        }
        break;
    }
    case 32: {
        int row;
        unsigned int *dst;
        int col;
        unsigned char *src;

        for (row = 0; row < arg0->unk10; row++) {
            src = arg1->unk14 + arg1->unk10 * row;
            dst = (unsigned int *)(arg0->unk04 + arg0->unk18 * row);
            for (col = 0; col < arg0->unk0C; col++) {
                *dst = convertFn((RWbaimageUnk01 *)src);
                dst++;
                src += 4;
            }
        }
        break;
    }
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000008);
        RwErrorSet(&err);
        break;
    }
    }
}

int _rwDlRasterSetFromImage(void *arg0, void *arg1, int arg2)
{
    RWbaimageUnk00 *image = arg1;
    RWbarasterUnk00 *raster = arg0;
    int callerPixelLock = 0;
    int callerPaletteLock = 0;
    int format = (raster->unk23 & 0xFF) << 8;

    if (raster->unk22 & 4) {
        callerPixelLock = 1;
    }
    if (callerPixelLock == 0 && RwRasterLock(raster, 0, 5) == 0) {
        return 0;
    }
    if (format & 0x6000) {
        if (raster->unk22 & 0x10) {
            callerPaletteLock = 1;
        }
        if (callerPaletteLock == 0 && RwRasterLockPalette(raster, 5) == 0) {
            return 0;
        }
    }
    switch (raster->unk14) {
    case 4:
        _rwDlRasterPalletized4SetFromImage(raster, image);
        break;
    case 8:
        _rwDlRasterPalletized8SetFromImage(raster, image);
        break;
    case 16:
        _rwDlRaster16SetFromImage(raster, image);
        break;
    case 24: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        break;
    }
    case 32:
        _rwDlRaster32SetFromImage(raster, image);
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        break;
    }
    }
    if ((format & 0x6000) && callerPaletteLock == 0) {
        RwRasterUnlockPalette(raster);
    }
    if (callerPixelLock == 0) {
        RwRasterUnlock(raster);
    }
    return 1;
}

static int _rwDlImageFindFormat(RWbaimageUnk00 *arg0)
{
    int format;
    int hasAlpha = 0;
    int depth = arg0->unk0C;

    if (depth == 4 || depth == 8) {
        int width = arg0->unk04;
        int height = arg0->unk08;
        int y;
        unsigned char *row = arg0->unk14;
        RWbaimageUnk01 *palette = arg0->unk18;

        for (y = 0; y < height; y++) {
            int x;
            unsigned char *pixel = row;

            for (x = 0; x < width; x++) {
                if (palette[*pixel].unk03 != 0xFF) {
                    hasAlpha = 1;
                    if (palette[*pixel].unk03 > 0xF) {
                        format = 0x300;
                        if (depth == 4) {
                            format |= 0x4000;
                        } else {
                            format |= 0x2000;
                        }
                        return format;
                    }
                }
                pixel++;
            }
            row += arg0->unk10;
        }
    } else {
        int width = arg0->unk04;
        int height = arg0->unk08;
        int y;
        unsigned char *row = arg0->unk14;

        for (y = 0; y < height; y++) {
            int x;
            RWbaimageUnk01 *pixel = (RWbaimageUnk01 *)row;

            for (x = 0; x < width; x++) {
                if (pixel->unk03 != 0xFF) {
                    hasAlpha = 1;
                    if (pixel->unk03 > 0xF) {
                        format = 0x300;
                        return format;
                    }
                }
                pixel++;
            }
            row += arg0->unk10;
        }
    }

    if (hasAlpha) {
        format = 0x100;
    } else {
        format = 0x200;
    }
    if (depth == 4) {
        format |= 0x4000;
    } else if (depth == 8) {
        format |= 0x2000;
    }
    return format;
}

int _rwDlImageFindRasterFormat(void *arg0, void *arg1, int arg2)
{
    RWbarasterUnk00 *raster = arg0;
    RWbaimageUnk00 *image = arg1;
    int format;

    raster->unk20 = arg2 & 7;
    raster->unk14 = 0;
    switch (arg2 & 7) {
    case 0:
    case 4:
    case 5:
        raster->unk0C = image->unk04 > 0x400 ? 0x400 : image->unk04;
        raster->unk10 = image->unk08 > 0x400 ? 0x400 : image->unk08;
        if (arg2 & 0x8000) {
            raster->unk0C = 1 << _rwDlFindMSB(raster->unk0C);
            raster->unk10 = 1 << _rwDlFindMSB(raster->unk10);
        }
        format = _rwDlImageFindFormat(image);
        format |= arg2 & 0x9000;
        raster->unk23 = format >> 8;
        return 1;
    case 1:
    case 2:
        raster->unk23 = 0;
        raster->unk0C = image->unk04;
        raster->unk10 = image->unk08;
        return 1;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000D);
        RwErrorSet(&err);
        return 0;
    }
    }
}
