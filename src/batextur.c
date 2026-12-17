#include "gameware/batextur.h"
#include "gameware/version.h"
#include "gameware/baerr.h"
#include "gameware/badevice.h"
#include "gameware/baimras.h"
#include "gameware/baresamp.h"
#include "gameware/palquant.h"
#include "gameware/rwstring.h"
#include "gameware/imports.h"

RWbatkregUnk00 textureTKList = {sizeof(RWbatexturUnk00), sizeof(RWbatexturUnk00)};
RWbatkregUnk00 texDictTKList = {sizeof(RWbatexturUnk01), sizeof(RWbatexturUnk01)};
static RWbatkregUnk02 textureModule;
static RWbatexturUnk01 *dummyTexDict;

static char CalculateIndexCharacter(unsigned char arg0)
{
    static const char character[] = "0123456789abcdef";
    char picked;
    int inRange;

    picked = 0;
    inRange = 0;
    if (arg0 > 0 && arg0 < 16) {
        inRange = 1;
    }
    picked = inRange ? character[arg0] : 0;
    return picked;
}

static int TextureDefaultMipmapName(char *arg0, char *arg1, unsigned char arg2, int arg3)
{
    char tail[3];

    tail[0] = 'm';
    tail[1] = CalculateIndexCharacter(arg2);
    tail[2] = 0;
    if (tail[1] != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10(arg0, tail);
        if (arg1 != 0 && arg1[0] != 0) {
            ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10(arg1, tail);
        }
    }
    return 1;
}

#ifdef GW_PLATFORM_GCN
static int PalettizeImage(RWbaimageUnk00 **arg0, int arg1)
{
    RWbaimageUnk01 colors[256];
    RWpalquantUnk04 quantizer;
    RWbaimageUnk00 *indexed;

    if (RwPalQuantInit(&quantizer) == 0) {
        return 0;
    }
    RwPalQuantAddImage(&quantizer, *arg0, 1.0f);
    RwPalQuantResolvePalette(colors, 1 << arg1, &quantizer);
    indexed = RwImageCreate((*arg0)->unk04, (*arg0)->unk08, arg1);
    if (indexed != 0) {
        RwImageAllocatePixels(indexed);
        RwPalQuantMatchImage(indexed->unk14, indexed->unk10, indexed->unk0C, 0, &quantizer, *arg0);
        memcpy(indexed->unk18, colors, (1 << arg1) * sizeof(RWbaimageUnk01));
        RwImageDestroy(*arg0);
        *arg0 = indexed;
    } else {
        return 0;
    }
    RwPalQuantTerm(&quantizer);
    return 1;
}

static int PalettizeMipmaps(RWbaimageUnk01 *arg0, RWbaimageUnk00 *arg1, RWbaimageUnk00 **arg2, int arg3, int arg4)
{
    RWpalquantUnk04 quantizer;
    RWbaimageUnk00 *indexed;
    RWbaimageUnk00 *original;
    unsigned int *basePal;
    unsigned int *mipPal;
    int mip;
    int slot;

    if (arg2[0]->unk18 != 0) {
        for (mip = 1; mip < arg3; mip++) {
            basePal = (unsigned int *)arg2[0]->unk18;
            mipPal = (unsigned int *)arg2[mip]->unk18;
            if (basePal == 0 || mipPal == 0) {
                mip = 0x40;
                break;
            }
            for (slot = 0; slot < (1 << arg4); slot++) {
                if (basePal[slot] != mipPal[slot]) {
                    mip = 0x40;
                    break;
                }
            }
        }
        if (mip == arg3) {
            memcpy(arg0, arg2[0]->unk18, (1 << arg2[0]->unk0C) * sizeof(RWbaimageUnk01));
            return 1;
        }
    }
    if (RwPalQuantInit(&quantizer) == 0) {
        return 0;
    }
    for (mip = 0; mip < arg3; mip++) {
        RwPalQuantAddImage(&quantizer, arg2[mip], 1.0f);
    }
    RwPalQuantResolvePalette(arg0, 1 << arg4, &quantizer);
    for (mip = 0; mip < arg3; mip++) {
        original = arg2[mip];
        indexed = RwImageCreate(original->unk04, original->unk08, arg4);
        if (indexed != 0) {
            RwImageAllocatePixels(indexed);
            RwPalQuantMatchImage(indexed->unk14, indexed->unk10, indexed->unk0C, 0, &quantizer, original);
            (void)(indexed->unk18 = arg0, indexed);
            arg2[mip] = indexed;
            if (original != arg1) {
                RwImageDestroy(original);
            }
        } else {
            return 0;
        }
    }
    RwPalQuantTerm(&quantizer);
    return 1;
}

static RWbaimageUnk00 *TextureImageReadAndSize(char *arg0, char *arg1, int arg2, int *arg3, int *arg4, int *arg5,
                                               int *arg6)
{
    char path[0x100];
    char maskPath[0x100];
    RWbaerrUnk01 longPath;
    RWbaerrUnk01 longMask;
    RWbaerrUnk01 badFormat;
    RWbaimageUnk00 *loaded;
    RWbaimageUnk00 *source;
    RWbaimageUnk00 *scaled;
    char *pathExt;
    char *maskExt;
    int bits;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(path, arg0, 0x100);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) >= 0x100) {
        longPath.unk00 = 1;
        longPath.unk04 = _rwerror(0x8000001E, arg0, 0x100, 0xFF, arg0[0xFF]);
        RwErrorSet(&longPath);
        path[0xFF] = 0;
    }
    pathExt = RwImageFindFileType(arg0);
    if (pathExt != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10(path, pathExt);
    }
    maskPath[0] = 0;
    if (arg1 != 0 && arg1[0] != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(maskPath, arg1, 0x100);
        if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x100) {
            longMask.unk00 = 1;
            longMask.unk04 = _rwerror(0x8000001E, arg1, 0x100, 0xFF, arg1[0xFF]);
            RwErrorSet(&longMask);
            maskPath[0xFF] = 0;
        }
        maskExt = RwImageFindFileType(arg1);
        if (maskExt != 0) {
            ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10(maskPath, maskExt);
        }
    }
    loaded = RwImageReadMaskedImage(path, maskPath);
    if (loaded == 0) {
        return 0;
    }
    if ((*arg3 == 0 || *arg4 == 0) && RwImageFindRasterFormat(loaded, arg2, arg3, arg4, arg5, arg6) == 0) {
        RwImageDestroy(loaded);
        badFormat.unk00 = 1;
        badFormat.unk04 = _rwerror(0x80000009);
        RwErrorSet(&badFormat);
        return 0;
    }
    if (loaded->unk04 != *arg3 || loaded->unk08 != *arg4) {
        bits = loaded->unk0C;
        if (bits != 32) {
            source = loaded;
            loaded = RwImageCreate(source->unk04, source->unk08, 32);
            if (loaded == 0) {
                RwImageDestroy(source);
                return 0;
            }
            if (RwImageAllocatePixels(loaded) == 0) {
                RwImageDestroy(loaded);
                RwImageDestroy(source);
                return 0;
            }
            RwImageCopy(loaded, source);
            RwImageDestroy(source);
        }
        scaled = RwImageCreate(*arg3, *arg4, 32);
        if (scaled == 0) {
            RwImageDestroy(loaded);
            return 0;
        }
        if (RwImageAllocatePixels(scaled) == 0) {
            RwImageDestroy(scaled);
            RwImageDestroy(loaded);
            return 0;
        }
        RwImageResample(scaled, loaded);
        RwImageDestroy(loaded);
        loaded = scaled;
        if (bits == 4) {
            PalettizeImage(&loaded, bits);
        } else if (bits == 8) {
            PalettizeImage(&loaded, bits);
        }
    }
    return loaded;
}

static RWbatexturUnk00 *TextureDefaultNormalRead(char *arg0, char *arg1)
{
    RWbaimageUnk01 colors[256];
    char path[0x100];
    char maskPath[0x100];
    RWbaerrUnk01 longPath;
    RWbaerrUnk01 longMask;
    RWbaimageUnk00 *loaded;
    int w;
    int h;
    int bits;
    int fmt;
    RWbarasterUnk00 *canvas;
    RWbatexturUnk00 *made;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(path, arg0, 0x100);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) >= 0x100) {
        longPath.unk00 = 1;
        longPath.unk04 = _rwerror(0x8000001E, arg0, 0x100, 0xFF, arg0[0xFF]);
        RwErrorSet(&longPath);
        path[0xFF] = 0;
    }
    maskPath[0] = 0;
    if (arg1 != 0 && arg1[0] != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(maskPath, arg1, 0x100);
        if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x100) {
            longMask.unk00 = 1;
            longMask.unk04 = _rwerror(0x8000001E, arg1, 0x100, 0xFF, arg1[0xFF]);
            RwErrorSet(&longMask);
            maskPath[0xFF] = 0;
        }
    }
    RwTextureGenerateMipmapName(path, maskPath, 0, 4);
    w = 0;
    h = 0;
    loaded = TextureImageReadAndSize(path, maskPath, 4, &w, &h, &bits, &fmt);
    if (loaded == 0) {
        return 0;
    }
    canvas = RwRasterCreate(w, h, bits, fmt);
    if (canvas == 0) {
        RwImageDestroy(loaded);
        return 0;
    }
    if ((((unsigned char)canvas->unk23 << 8) & 0x6000) != 0) {
        if ((((unsigned char)canvas->unk23 << 8) & 0x4000) != 0) {
            PalettizeMipmaps(colors, 0, &loaded, 1, 4);
        } else {
            PalettizeMipmaps(colors, 0, &loaded, 1, 8);
        }
        (void)(loaded->unk18 = colors, loaded);
    }
    RwImageGammaCorrect(loaded);
    if (RwRasterSetFromImage(canvas, loaded) == 0) {
        RwRasterDestroy(canvas);
        RwImageDestroy(loaded);
        return 0;
    }
    RwImageDestroy(loaded);
    made = RwTextureCreate(canvas);
    if (made == 0) {
        RwRasterDestroy(canvas);
        return 0;
    }
    RwTextureSetName(made, arg0);
    if (arg1 != 0) {
        RwTextureSetMaskName(made, arg1);
    } else {
        RwTextureSetMaskName(made, "");
    }
    return made;
}

static RWbatexturUnk00 *TextureDefaultMipmapRead(char *arg0, char *arg1)
{
    RWbaimageUnk01 colors[256];
    char path[0x100];
    char maskPath[0x100];
    RWbaimageUnk00 *chain[16];
    RWbaerrUnk01 longPath;
    RWbaerrUnk01 longMask;
    RWbaerrUnk01 longMipPath;
    RWbaerrUnk01 longMipMask;
    int w;
    int h;
    int bits;
    int fmt;
    int flags;
    int count;
    int mip;
    RWbarasterUnk00 *canvas;
    RWbatexturUnk00 *made;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(path, arg0, 0x100);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) >= 0x100) {
        longPath.unk00 = 1;
        longPath.unk04 = _rwerror(0x8000001E, arg0, 0x100, 0xFF, arg0[0xFF]);
        RwErrorSet(&longPath);
        path[0xFF] = 0;
    }
    maskPath[0] = 0;
    if (arg1 != 0 && arg1[0] != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(maskPath, arg1, 0x100);
        if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x100) {
            longMask.unk00 = 1;
            longMask.unk04 = _rwerror(0x8000001E, arg1, 0x100, 0xFF, arg1[0xFF]);
            RwErrorSet(&longMask);
            maskPath[0xFF] = 0;
        }
    }
    flags = 4;
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk1C != 0) {
        flags = flags | 0x8000;
        if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk20 != 0) {
            flags = flags | 0x1000;
        }
    }
    RwTextureGenerateMipmapName(path, maskPath, 0, flags);
    w = 0;
    h = 0;
    chain[0] = TextureImageReadAndSize(path, maskPath, flags, &w, &h, &bits, &fmt);
    if (chain[0] == 0) {
        return 0;
    }
    canvas = RwRasterCreate(w, h, bits, fmt);
    if (canvas == 0) {
        RwImageDestroy(chain[0]);
        return 0;
    }
    if ((fmt & 0x8000) != 0) {
        if ((fmt & 0x1000) != 0) {
            if (RwRasterSetFromImage(canvas, chain[0]) == 0) {
                RwRasterDestroy(canvas);
                RwImageDestroy(chain[0]);
                return 0;
            }
            RwImageDestroy(chain[0]);
        } else {
            count = RwRasterGetNumLevels(canvas);
            for (mip = 1; mip < count; mip++) {
                ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(path, arg0, 0x100);
                if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) >= 0x100) {
                    longMipPath.unk00 = 1;
                    longMipPath.unk04 = _rwerror(0x8000001E, arg0, 0x100, 0xFF, arg0[0xFF]);
                    RwErrorSet(&longMipPath);
                    path[0xFF] = 0;
                }
                maskPath[0] = 0;
                if (arg1 != 0 && arg1[0] != 0) {
                    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(maskPath, arg1, 0x100);
                    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x100) {
                        longMipMask.unk00 = 1;
                        longMipMask.unk04 = _rwerror(0x8000001E, arg1, 0x100, 0xFF, arg1[0xFF]);
                        RwErrorSet(&longMipMask);
                        maskPath[0xFF] = 0;
                    }
                }
                RwTextureGenerateMipmapName(path, maskPath, mip, flags);
                RwRasterLock(canvas, mip, 5);
                w = canvas->unk0C;
                h = canvas->unk10;
                bits = canvas->unk14;
                fmt = ((unsigned char)canvas->unk23 << 8) | canvas->unk20;
                RwRasterUnlock(canvas);
                chain[mip] = TextureImageReadAndSize(path, maskPath, flags, &w, &h, &bits, &fmt);
                if (chain[mip] == 0) {
                    while (--mip >= 0) {
                        RwImageDestroy(chain[mip]);
                    }
                    RwRasterDestroy(canvas);
                    return 0;
                }
            }
            if ((((unsigned char)canvas->unk23 << 8) & 0x6000) != 0) {
                if ((((unsigned char)canvas->unk23 << 8) & 0x4000) != 0) {
                    PalettizeMipmaps(colors, 0, chain, count, 4);
                } else {
                    PalettizeMipmaps(colors, 0, chain, count, 8);
                }
                RwImageGammaCorrect(chain[0]);
            } else {
                for (mip = 0; mip < count; mip++) {
                    RwImageGammaCorrect(chain[mip]);
                }
            }
            for (mip = 0; mip < count; mip++) {
                if (RwRasterLock(canvas, mip, 5) != 0) {
                    if (RwRasterSetFromImage(canvas, chain[mip]) == 0) {
                        for (; mip < count; mip++) {
                            RwImageDestroy(chain[mip]);
                        }
                        RwRasterDestroy(canvas);
                        return 0;
                    }
                    RwRasterUnlock(canvas);
                }
                RwImageDestroy(chain[mip]);
            }
        }
    } else {
        RwImageGammaCorrect(chain[0]);
        if (RwRasterSetFromImage(canvas, chain[0]) == 0) {
            RwRasterDestroy(canvas);
            RwImageDestroy(chain[0]);
            return 0;
        }
        RwImageDestroy(chain[0]);
    }
    made = RwTextureCreate(canvas);
    if (made == 0) {
        RwRasterDestroy(canvas);
        return 0;
    }
    RwTextureSetName(made, arg0);
    if (arg1 != 0) {
        RwTextureSetMaskName(made, arg1);
    } else {
        RwTextureSetMaskName(made, "");
    }
    return made;
}

static RWbatexturUnk00 *TextureDefaultRead(char *arg0, char *arg1)
{
    RWbatexturUnk00 *made;

    made = 0;
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk1C != 0) {
        made = TextureDefaultMipmapRead(arg0, arg1);
    } else {
        made = TextureDefaultNormalRead(arg0, arg1);
    }
    return made;
}

static RWbarasterUnk00 *TextureRasterDefaultBuildMipmaps(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    RWbaimageUnk01 colors[256];
    RWbaimageUnk00 *chain[16];
    int bits;
    int w;
    int h;
    int held;
    int count;
    int mip;

    w = arg0->unk0C;
    h = arg0->unk10;
    bits = arg0->unk14;
    if (arg1 == 0) {
        chain[0] = RwImageCreate(w, h, 32);
        if (chain[0] != 0) {
            if (RwImageAllocatePixels(chain[0]) == 0) {
                return 0;
            }
            RwImageSetFromRaster(chain[0], arg0);
        }
    } else if (arg1->unk0C != 32) {
        chain[0] = RwImageCreate(w, h, 32);
        if (chain[0] != 0) {
            if (RwImageAllocatePixels(chain[0]) == 0) {
                return 0;
            }
            RwImageCopy(chain[0], arg1);
        }
    } else {
        chain[0] = arg1;
    }
    if (chain[0] == 0) {
        return 0;
    }
    held = arg0->unk23 & 0x10;
    arg0->unk23 = arg0->unk23 & ~held;
    count = RwRasterGetNumLevels(arg0);
    for (mip = 1; mip < count; mip++) {
        chain[mip] = 0;
        if (RwRasterLock(arg0, mip, 2) != 0) {
            chain[mip] = RwImageCreateResample(chain[mip - 1], arg0->unk0C, arg0->unk10);
            RwRasterUnlock(arg0);
        }
        if (chain[mip] == 0) {
            while (--mip >= 0) {
                if (chain[mip] != arg1) {
                    RwImageDestroy(chain[mip]);
                }
            }
            arg0->unk23 |= held;
            return 0;
        }
    }
    if ((((unsigned char)arg0->unk23 << 8) & 0x6000) != 0) {
        if ((((unsigned char)arg0->unk23 << 8) & 0x4000) != 0) {
            if (PalettizeMipmaps(colors, arg1, chain, count, 4) == 0) {
                for (mip = 0; mip < count; mip++) {
                    if (chain[mip] != arg1) {
                        RwImageDestroy(chain[mip]);
                    }
                    arg0->unk23 |= held;
                    return 0;
                }
            }
        } else {
            if (PalettizeMipmaps(colors, arg1, chain, count, 8) == 0) {
                for (mip = 0; mip < count; mip++) {
                    if (chain[mip] != arg1) {
                        RwImageDestroy(chain[mip]);
                    }
                    arg0->unk23 |= held;
                    return 0;
                }
            }
        }
        RwImageGammaCorrect(chain[0]);
    } else {
        for (mip = 0; mip < count; mip++) {
            RwImageGammaCorrect(chain[mip]);
        }
    }
    for (mip = 0; mip < count; mip++) {
        if (RwRasterLock(arg0, mip, 5) != 0) {
            RwRasterSetFromImage(arg0, chain[mip]);
            RwRasterUnlock(arg0);
        }
        if (chain[mip] != arg1) {
            RwImageDestroy(chain[mip]);
        }
    }
    arg0->unk23 |= held;
    return arg0;
}
#endif
#ifdef GW_PLATFORM_PS2
static RWbatexturUnk00 *TextureDefaultRead(char *arg0, char *arg1)
{
    return 0;
}

static RWbarasterUnk00 *TextureRasterDefaultBuildMipmaps(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    return arg0;
}
#endif

static int TextureAnnihilate(RWbatexturUnk00 *arg0)
{
    RWbamemoryUnk01 *back;

    arg0->unk54 = arg0->unk54 + 1;
    _rwPluginRegistryDeInitObject(&textureTKList, arg0);
    if (arg0->unk04 != 0) {
        arg0->unk08.unk04->unk00 = arg0->unk08.unk00;
        back = arg0->unk08.unk04;
        arg0->unk08.unk00->unk04 = back;
    }
    if (arg0->unk00 != 0) {
        RwRasterDestroy(arg0->unk00);
        arg0->unk00 = 0;
    }
    arg0->unk54 = arg0->unk54 - 1;
    ((RWbadeviceUnk05 *)RwEngineInstance)
        ->unk134.unk14(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08, arg0);
    return 1;
}

static int StringCompare(const char *arg0, const char *arg1)
{
    char lhs;
    char rhs;

    for (; *arg0 && *arg1; arg0++, arg1++) {
        lhs = *arg0;
        rhs = *arg1;
        if (lhs >= 'a' && lhs <= 'z') {
            lhs -= 0x20;
        }
        if (rhs >= 'a' && rhs <= 'z') {
            rhs -= 0x20;
        }
        if (lhs != rhs) {
            return 0;
        }
    }
    if (*arg0 == *arg1) {
        return 1;
    } else {
        return 0;
    }
}

static RWbatexturUnk00 *TextureDefaultFind(const char *arg0)
{
    RWbamemoryUnk01 *walk;
    RWbatexturUnk01 *owner;
    RWbatexturUnk00 *hit;
    RWbamemoryUnk01 *stop;

    owner = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10;
    if (owner != 0) {
        hit = RwTexDictionaryFindNamedTexture(owner, arg0);
        return hit;
    }
    walk = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00;
    stop = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
    while (walk != stop) {
        owner = (RWbatexturUnk01 *)((unsigned char *)walk - GW_OFFSETOF(RWbatexturUnk01, unk10));
        hit = RwTexDictionaryFindNamedTexture(owner, arg0);
        if (hit) {
            return hit;
        }
        walk = walk->unk00;
    }
    return 0;
}

int RwTextureSetFindCallBack(RWCBTextureDefaultFind arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk18 = arg0;
    return 1;
}

int RwTextureSetReadCallBack(RWCBTextureDefaultRead arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk14 = arg0;
    return 1;
}

int RwTextureSetMipmapping(int arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk1C = arg0;
    return 1;
}

int RwTextureGetMipmapping(void)
{
    return ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk1C;
}

int RwTextureSetAutoMipmapping(int arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk20 = arg0;
    return 1;
}

int RwTextureGetAutoMipmapping(void)
{
    return ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk20;
}

RWbatexturUnk00 *RwTextureSetRaster(RWbatexturUnk00 *arg0, RWbarasterUnk00 *arg1)
{
    if (arg1 != 0) {
        if (((RWbadeviceUnk05 *)RwEngineInstance)->unk48.unk20(arg0, arg1, 0) != 0) {
            return arg0;
        } else {
            return 0;
        }
    }
    arg0->unk00 = 0;
    return arg0;
}

static inline void fn_headerInit(RWbatexturUnk01 *arg0)
{
    arg0->unk00 = 6;
    arg0->unk01 = 0;
    arg0->unk02 = 0;
    arg0->unk03 = 0;
}

RWbatexturUnk01 *RwTexDictionaryCreate(void)
{
    RWbatexturUnk01 *made;
    RWbamemoryUnk01 *entry;
    RWbamemoryUnk01 *own;

    made = ((RWbadeviceUnk05 *)RwEngineInstance)
               ->unk134.unk10(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C, 0x30016);
    if (made == 0) {
        return 0;
    }
    fn_headerInit(made);
    made->unk04 = 0;
    made->unk10.unk00 = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00;
    made->unk10.unk04 = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00->unk04 = &made->unk10;
    entry = &made->unk10;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00 = entry;
    made->unk08.unk00 = &made->unk08;
    own = &made->unk08;
    made->unk08.unk04 = own;
    _rwPluginRegistryInitObject(&texDictTKList, made);
    return made;
}

int RwTexDictionaryDestroy(RWbatexturUnk01 *arg0)
{
    RWbamemoryUnk01 *back;

    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 == arg0) {
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 = 0;
    }
    RwTexDictionaryForAllTextures(arg0, (RWCBRwTextureDestroy)RwTextureDestroy, 0);
    _rwPluginRegistryDeInitObject(&texDictTKList, arg0);
    arg0->unk10.unk04->unk00 = arg0->unk10.unk00;
    back = arg0->unk10.unk04;
    arg0->unk10.unk00->unk04 = back;
    ((RWbadeviceUnk05 *)RwEngineInstance)
        ->unk134.unk14(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C, arg0);
    return 1;
}

RWbatexturUnk01 *RwTexDictionaryForAllTextures(RWbatexturUnk01 *arg0, RWCBRwTextureDestroy arg1, void *arg2)
{
    RWbamemoryUnk01 *walk;
    RWbamemoryUnk01 *after;
    RWbamemoryUnk01 *stop;
    RWbatexturUnk00 *item;

    stop = &arg0->unk08;
    walk = arg0->unk08.unk00;
    while (walk != stop) {
        after = walk->unk00;
        item = (RWbatexturUnk00 *)((unsigned char *)walk - GW_OFFSETOF(RWbatexturUnk00, unk08));
        if (arg1(item, arg2) == 0) {
            break;
        }
        walk = after;
    }
    return arg0;
}

RWbatexturUnk00 *RwTextureCreate(RWbarasterUnk00 *arg0)
{
    RWbatexturUnk00 *made;

    made = ((RWbadeviceUnk05 *)RwEngineInstance)
               ->unk134.unk10(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08, 0x30006);
    if (made != 0) {
        made->unk04 = 0;
        made->unk10[0] = 0;
        made->unk30[0] = 0;
        made->unk00 = arg0;
        made->unk54 = 1;
        made->unk50 = 0;
        (void)(made->unk50 = (made->unk50 & 0xFFFF00FF) | 0x1100, made);
        (void)(made->unk50 = (made->unk50 & 0xFFFFFF00) | 1, made);
        _rwPluginRegistryInitObject(&textureTKList, made);
    }
    return made;
}

int RwTextureDestroy(RWbatexturUnk00 *arg0)
{
    int status;

    status = 1;
    arg0->unk54 = arg0->unk54 - 1;
    if (arg0->unk54 <= 0) {
        status = TextureAnnihilate(arg0);
    }
    return status;
}

RWbatexturUnk00 *RwTextureSetName(RWbatexturUnk00 *arg0, char *arg1)
{
    RWbaerrUnk01 tooLong;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(arg0->unk10, arg1, 0x20);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x20) {
        tooLong.unk00 = 1;
        tooLong.unk04 = _rwerror(0x8000001E, arg1, 0x20, 0x1F, arg1[0x1F]);
        RwErrorSet(&tooLong);
        arg0->unk10[0x1F] = 0;
    }
    return arg0;
}

RWbatexturUnk00 *RwTextureSetMaskName(RWbatexturUnk00 *arg0, char *arg1)
{
    RWbaerrUnk01 tooLong;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(arg0->unk30, arg1, 0x20);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x20) {
        tooLong.unk00 = 1;
        tooLong.unk04 = _rwerror(0x8000001E, arg1, 0x20, 0x1F, arg1[0x1F]);
        RwErrorSet(&tooLong);
        arg0->unk30[0x1F] = 0;
    }
    return arg0;
}

RWbatexturUnk00 *RwTexDictionaryAddTexture(RWbatexturUnk01 *arg0, RWbatexturUnk00 *arg1)
{
    RWbamemoryUnk01 *back;
    RWbamemoryUnk01 *entry;

    if (arg1->unk04 != 0) {
        arg1->unk08.unk04->unk00 = arg1->unk08.unk00;
        back = arg1->unk08.unk04;
        arg1->unk08.unk00->unk04 = back;
    }
    arg1->unk04 = arg0;
    arg1->unk08.unk00 = arg0->unk08.unk00;
    arg1->unk08.unk04 = &arg0->unk08;
    arg0->unk08.unk00->unk04 = &arg1->unk08;
    entry = &arg1->unk08;
    arg0->unk08.unk00 = entry;
    return arg1;
}

RWbatexturUnk00 *RwTexDictionaryRemoveTexture(RWbatexturUnk00 *arg0)
{
    RWbamemoryUnk01 *back;

    if (arg0->unk04 != 0) {
        arg0->unk04 = 0;
        arg0->unk08.unk04->unk00 = arg0->unk08.unk00;
        back = arg0->unk08.unk04;
        arg0->unk08.unk00->unk04 = back;
    }
    return arg0;
}

RWbatexturUnk00 *RwTexDictionaryFindNamedTexture(RWbatexturUnk01 *arg0, const char *arg1)
{
    RWbatexturUnk00 *item;
    RWbamemoryUnk01 *walk;
    RWbamemoryUnk01 *stop;

    walk = arg0->unk08.unk00;
    stop = &arg0->unk08;
    while (walk != stop) {
        item = (RWbatexturUnk00 *)((unsigned char *)walk - GW_OFFSETOF(RWbatexturUnk00, unk08));
        if (item->unk10 != 0 && StringCompare(item->unk10, arg1) != 0) {
            return item;
        }
        walk = walk->unk00;
    }
    return 0;
}

RWbatexturUnk01 *RwTexDictionarySetCurrent(RWbatexturUnk01 *arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 = arg0;
    return arg0;
}

RWbatexturUnk01 *RwTexDictionaryGetCurrent(void)
{
    return ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10;
}

int RwTextureGenerateMipmapName(char *arg0, char *arg1, unsigned char arg2, int arg3)
{
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk30 != 0) {
        return ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk30(arg0, arg1, arg2, arg3);
    }
    return 0;
}

RWbatexturUnk00 *RwTextureRead(char *arg0, char *arg1)
{
    RWbatexturUnk00 *hit;
    RWbaerrUnk01 withMask;
    RWbaerrUnk01 noMask;

    hit = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk18(arg0);
    if (hit != 0) {
        (void)(hit->unk54 += 1, hit);
        return hit;
    }
    hit = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk14(arg0, arg1);
    if (hit == 0) {
        if (arg1 != 0) {
            withMask.unk00 = 1;
            withMask.unk04 = _rwerror(0x16, arg0, arg1);
            RwErrorSet(&withMask);
        } else {
            noMask.unk00 = 1;
            noMask.unk04 = _rwerror(0x16, arg0, "(null)");
            RwErrorSet(&noMask);
        }
        return 0;
    }
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 != 0) {
        RwTexDictionaryAddTexture(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10, hit);
    }
    return hit;
}

int RwTextureRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                            RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int placed = _rwPluginRegistryAddPlugin(&textureTKList, arg0, arg1, arg2, arg3, arg4);

    return placed;
}

int RwTextureSetMipmapGenerationCallBack(RWCBTextureRasterDefaultBuildMipmaps arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk2C = arg0;
    return 1;
}

int RwTextureSetMipmapNameCallBack(RWCBTextureDefaultMipmapName arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk30 = arg0;
    return 1;
}

int RwTextureRasterGenerateMipmaps(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk2C(arg0, arg1) != 0) {
        return 1;
    }
    return 0;
}

static unsigned int _rwTextureFreeListBlockSize = 0x80;
static unsigned int _rwTextureFreeListPreallocBlocks = 1;
static unsigned int _rwTexDictionaryFreeListBlockSize = 5;
static unsigned int _rwTexDictionaryFreeListPreallocBlocks = 1;
static RWbamemoryUnk00 _rwTextureFreeList;
static RWbamemoryUnk00 _rwTexDictionaryFreeList;

void *_rwTextureClose(void *arg0, int arg1, int arg2)
{
    RWbamemoryUnk01 *walk;
    RWbamemoryUnk01 *stop;
    int pending;
    RWbatexturUnk01 *owner;
    RWbamemoryUnk01 *after;

    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk24 != 0) {
        ((RWbadeviceUnk05 *)RwEngineInstance)
            ->unk134.unk00.unk04(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk24);
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk24 = 0;
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk28 = 0;
    }
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 != 0 &&
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C != 0) {
        walk = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00;
        stop = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
        pending = walk != stop;
        while (walk != stop) {
            owner = (RWbatexturUnk01 *)((unsigned char *)walk - GW_OFFSETOF(RWbatexturUnk01, unk10));
            after = walk->unk00;
            if (owner == dummyTexDict) {
                RwTexDictionaryDestroy(dummyTexDict);
                dummyTexDict = 0;
                walk = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00;
                stop = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
                pending = walk != stop;
                break;
            }
            walk = after;
        }
    }
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 != 0) {
        RwFreeListDestroy(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08);
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 = 0;
    }
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C != 0) {
        RwFreeListDestroy(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C);
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C = 0;
    }
    textureModule.unk04 -= 1;
    return arg0;
}

void *_rwTextureOpen(void *arg0, int arg1, int arg2)
{
    RWbamemoryUnk01 *anchor;

    textureModule.unk00 = arg1;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 =
        RwFreeListCreateAndPreallocateSpace(textureTKList.unk00, _rwTextureFreeListBlockSize, 4,
                                            _rwTextureFreeListPreallocBlocks, &_rwTextureFreeList, 0x40006);
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 == 0) {
        return 0;
    }
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C =
        RwFreeListCreateAndPreallocateSpace(texDictTKList.unk00, _rwTexDictionaryFreeListBlockSize, 4,
                                            _rwTexDictionaryFreeListPreallocBlocks, &_rwTexDictionaryFreeList, 0x40408);
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C == 0) {
        RwFreeListDestroy(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08);
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 = 0;
        return 0;
    }
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00 =
        &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
    anchor = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk04 = anchor;
    textureModule.unk04 += 1;
    dummyTexDict = RwTexDictionaryCreate();
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 = dummyTexDict;
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 == 0) {
        RwFreeListDestroy(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C);
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C = 0;
        RwFreeListDestroy(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08);
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 = 0;
        return 0;
    }
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk1C = 0;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk20 = 0;
    RwTextureSetFindCallBack(TextureDefaultFind);
    RwTextureSetReadCallBack(TextureDefaultRead);
    RwTextureSetMipmapGenerationCallBack(TextureRasterDefaultBuildMipmaps);
    RwTextureSetMipmapNameCallBack(TextureDefaultMipmapName);
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk24 = 0;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk28 = 0;
    return arg0;
}
