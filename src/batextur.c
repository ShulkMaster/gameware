#include "gameware/batextur.h"
#include "gameware/baerr.h"
#include "gameware/badevice.h"
#include "gameware/baimras.h"
#include "gameware/baresamp.h"
#include "gameware/palquant.h"
#include "gameware/rwstring.h"

void *memcpy(void *arg0, const void *arg1, unsigned int arg2);

RWbatkregUnk00 textureTKList = {sizeof(RWbatexturUnk01), sizeof(RWbatexturUnk01)};
RWbatkregUnk00 texDictTKList = {sizeof(RWbatexturUnk00), sizeof(RWbatexturUnk00)};
static unsigned int _rwTextureFreeListBlockSize = 0x80;
static unsigned int _rwTextureFreeListPreallocBlocks = 1;
static unsigned int _rwTexDictionaryFreeListBlockSize = 5;
static unsigned int _rwTexDictionaryFreeListPreallocBlocks = 1;
static RWbamemoryUnk00 _rwTextureFreeList;
static RWbamemoryUnk00 _rwTexDictionaryFreeList;
static RWbatexturUnk00 *dummyTexDict;
static RWbatexturUnk03 textureModule;

static char CalculateIndexCharacter(unsigned char arg0)
{
    static const char character[] = "0123456789abcdef";
    int result;
    int valid;
    char digit;

    result = 0;
    valid = 0;
    if (arg0 != 0 && arg0 < 16) {
        valid = 1;
    }
    if (valid != 0) {
        digit = character[arg0];
    } else {
        digit = 0;
    }
    result = digit;
    return result;
}

static int TextureDefaultMipmapName(char *arg0, char *arg1, unsigned char arg2, int arg3)
{
    char suffix[3];

    suffix[0] = 'm';
    suffix[1] = CalculateIndexCharacter(arg2);
    suffix[2] = 0;
    if (suffix[1] != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10(arg0, suffix);
        if (arg1 != 0 && arg1[0] != 0) {
            ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10(arg1, suffix);
        }
    }
    return 1;
}

static int PalettizeImage(RWbaimageUnk00 **arg0, int arg1)
{
    RWbaimageUnk01 palette[256];
    RWpalquantUnk04 quant;
    RWbaimageUnk00 *made;

    if (RwPalQuantInit(&quant) == 0) {
        return 0;
    }
    RwPalQuantAddImage(&quant, *arg0, 1.0f);
    RwPalQuantResolvePalette(palette, 1 << arg1, &quant);
    made = RwImageCreate((*arg0)->unk04, (*arg0)->unk08, arg1);
    if (made != 0) {
        RwImageAllocatePixels(made);
        RwPalQuantMatchImage(made->unk14, made->unk10, made->unk0C, 0, &quant, *arg0);
        memcpy(made->unk18, palette, (1 << arg1) * sizeof(RWbaimageUnk01));
        RwImageDestroy(*arg0);
        *arg0 = made;
    } else {
        return 0;
    }
    RwPalQuantTerm(&quant);
    return 1;
}

static int PalettizeMipmaps(RWbaimageUnk01 *arg0, RWbaimageUnk00 *arg1, RWbaimageUnk00 **arg2, int arg3, int arg4)
{
    RWpalquantUnk04 quant;
    RWbaimageUnk00 *made;
    RWbaimageUnk00 *source;
    unsigned int *first;
    unsigned int *other;
    int level;
    int entry;

    if (arg2[0]->unk18 != 0) {
        for (level = 1; level < arg3; level++) {
            first = (unsigned int *)arg2[0]->unk18;
            other = (unsigned int *)arg2[level]->unk18;
            if (first == 0 || other == 0) {
                level = 0x40;
                break;
            }
            for (entry = 0; entry < (1 << arg4); entry++) {
                if (first[entry] != other[entry]) {
                    level = 0x40;
                    break;
                }
            }
        }
        if (level == arg3) {
            memcpy(arg0, arg2[0]->unk18, (1 << arg2[0]->unk0C) * sizeof(RWbaimageUnk01));
            return 1;
        }
    }
    if (RwPalQuantInit(&quant) == 0) {
        return 0;
    }
    for (level = 0; level < arg3; level++) {
        RwPalQuantAddImage(&quant, arg2[level], 1.0f);
    }
    RwPalQuantResolvePalette(arg0, 1 << arg4, &quant);
    for (level = 0; level < arg3; level++) {
        source = arg2[level];
        made = RwImageCreate(source->unk04, source->unk08, arg4);
        if (made == 0) {
            return 0;
        }
        RwImageAllocatePixels(made);
        RwPalQuantMatchImage(made->unk14, made->unk10, made->unk0C, 0, &quant, source);
        made->unk18 = arg0;
        arg2[level] = made;
        if (source != arg1) {
            RwImageDestroy(source);
        }
    }
    RwPalQuantTerm(&quant);
    return 1;
}

static RWbaimageUnk00 *TextureImageReadAndSize(char *arg0, char *arg1, int arg2, int *arg3, int *arg4, int *arg5,
                                               int *arg6)
{
    char name[0x100];
    char mask[0x100];
    RWbaerrUnk01 nameErr;
    RWbaerrUnk01 maskErr;
    RWbaerrUnk01 formatErr;
    RWbaimageUnk00 *image;
    RWbaimageUnk00 *wide;
    RWbaimageUnk00 *sized;
    char *type;
    int depth;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(name, arg0, 0x100);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) >= 0x100) {
        nameErr.unk00 = 1;
        nameErr.unk04 = _rwerror(0x8000001E, arg0, 0x100, 0x100 - 1, arg0[0x100 - 1]);
        RwErrorSet(&nameErr);
        name[0x100 - 1] = 0;
    }
    type = RwImageFindFileType(arg0);
    if (type != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10(name, type);
    }
    mask[0] = 0;
    if (arg1 != 0 && arg1[0] != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(mask, arg1, 0x100);
        if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x100) {
            maskErr.unk00 = 1;
            maskErr.unk04 = _rwerror(0x8000001E, arg1, 0x100, 0x100 - 1, arg1[0x100 - 1]);
            RwErrorSet(&maskErr);
            mask[0x100 - 1] = 0;
        }
        type = RwImageFindFileType(arg1);
        if (type != 0) {
            ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10(mask, type);
        }
    }
    image = RwImageReadMaskedImage(name, mask);
    if (image == 0) {
        return 0;
    }
    if ((*arg3 == 0 || *arg4 == 0) && RwImageFindRasterFormat(image, arg2, arg3, arg4, arg5, arg6) == 0) {
        RwImageDestroy(image);
        formatErr.unk00 = 1;
        formatErr.unk04 = _rwerror(0x80000009);
        RwErrorSet(&formatErr);
        return 0;
    }
    if (image->unk04 != *arg3 || image->unk08 != *arg4) {
        depth = image->unk0C;
        if (depth != 32) {
            wide = image;
            image = RwImageCreate(wide->unk04, wide->unk08, 32);
            if (image == 0) {
                RwImageDestroy(wide);
                return 0;
            }
            if (RwImageAllocatePixels(image) == 0) {
                RwImageDestroy(image);
                RwImageDestroy(wide);
                return 0;
            }
            RwImageCopy(image, wide);
            RwImageDestroy(wide);
        }
        sized = RwImageCreate(*arg3, *arg4, 32);
        if (sized == 0) {
            RwImageDestroy(image);
            return 0;
        }
        if (RwImageAllocatePixels(sized) == 0) {
            RwImageDestroy(sized);
            RwImageDestroy(image);
            return 0;
        }
        RwImageResample(sized, image);
        RwImageDestroy(image);
        image = sized;
        if (depth == 4) {
            PalettizeImage(&image, depth);
        } else if (depth == 8) {
            PalettizeImage(&image, depth);
        }
    }
    return image;
}

static RWbatexturUnk01 *TextureDefaultNormalRead(char *arg0, char *arg1)
{
    RWbaimageUnk01 palette[256];
    char name[0x100];
    char mask[0x100];
    RWbaerrUnk01 nameErr;
    RWbaerrUnk01 maskErr;
    RWbaimageUnk00 *image;
    int width;
    int height;
    int depth;
    int format;
    RWbarasterUnk00 *raster;
    RWbatexturUnk01 *texture;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(name, arg0, 0x100);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) >= 0x100) {
        nameErr.unk00 = 1;
        nameErr.unk04 = _rwerror(0x8000001E, arg0, 0x100, 0x100 - 1, arg0[0x100 - 1]);
        RwErrorSet(&nameErr);
        name[0x100 - 1] = 0;
    }
    mask[0] = 0;
    if (arg1 != 0 && arg1[0] != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(mask, arg1, 0x100);
        if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x100) {
            maskErr.unk00 = 1;
            maskErr.unk04 = _rwerror(0x8000001E, arg1, 0x100, 0x100 - 1, arg1[0x100 - 1]);
            RwErrorSet(&maskErr);
            mask[0x100 - 1] = 0;
        }
    }
    RwTextureGenerateMipmapName(name, mask, 0, 4);
    width = 0;
    height = 0;
    image = TextureImageReadAndSize(name, mask, 4, &width, &height, &depth, &format);
    if (image == 0) {
        return 0;
    }
    raster = RwRasterCreate(width, height, depth, format);
    if (raster == 0) {
        RwImageDestroy(image);
        return 0;
    }
    if ((((unsigned char)raster->unk23 << 8) & 0x6000) != 0) {
        if ((((unsigned char)raster->unk23 << 8) & 0x4000) != 0) {
            PalettizeMipmaps(palette, 0, &image, 1, 4);
        } else {
            PalettizeMipmaps(palette, 0, &image, 1, 8);
        }
        image->unk18 = palette;
    }
    RwImageGammaCorrect(image);
    if (RwRasterSetFromImage(raster, image) == 0) {
        RwRasterDestroy(raster);
        RwImageDestroy(image);
        return 0;
    }
    RwImageDestroy(image);
    texture = RwTextureCreate(raster);
    if (texture == 0) {
        RwRasterDestroy(raster);
        return 0;
    }
    RwTextureSetName(texture, arg0);
    if (arg1 != 0) {
        RwTextureSetMaskName(texture, arg1);
    } else {
        RwTextureSetMaskName(texture, "");
    }
    return texture;
}

static RWbatexturUnk01 *TextureDefaultMipmapRead(char *arg0, char *arg1)
{
    RWbaimageUnk01 palette[256];
    char name[0x100];
    char mask[0x100];
    RWbaimageUnk00 *images[16];
    RWbaerrUnk01 nameErr;
    RWbaerrUnk01 maskErr;
    RWbaerrUnk01 levelNameErr;
    RWbaerrUnk01 levelMaskErr;
    int width;
    int height;
    int depth;
    int format;
    int request;
    int levels;
    int level;
    RWbarasterUnk00 *raster;
    RWbatexturUnk01 *texture;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(name, arg0, 0x100);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) >= 0x100) {
        nameErr.unk00 = 1;
        nameErr.unk04 = _rwerror(0x8000001E, arg0, 0x100, 0x100 - 1, arg0[0x100 - 1]);
        RwErrorSet(&nameErr);
        name[0x100 - 1] = 0;
    }
    mask[0] = 0;
    if (arg1 != 0 && arg1[0] != 0) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(mask, arg1, 0x100);
        if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x100) {
            maskErr.unk00 = 1;
            maskErr.unk04 = _rwerror(0x8000001E, arg1, 0x100, 0x100 - 1, arg1[0x100 - 1]);
            RwErrorSet(&maskErr);
            mask[0x100 - 1] = 0;
        }
    }
    request = 4;
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk1C != 0) {
        request = request | 0x8000;
        if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk20 != 0) {
            request = request | 0x1000;
        }
    }
    RwTextureGenerateMipmapName(name, mask, 0, request);
    width = 0;
    height = 0;
    images[0] = TextureImageReadAndSize(name, mask, request, &width, &height, &depth, &format);
    if (images[0] == 0) {
        return 0;
    }
    raster = RwRasterCreate(width, height, depth, format);
    if (raster == 0) {
        RwImageDestroy(images[0]);
        return 0;
    }
    if ((format & 0x8000) != 0) {
        if ((format & 0x1000) != 0) {
            if (RwRasterSetFromImage(raster, images[0]) == 0) {
                RwRasterDestroy(raster);
                RwImageDestroy(images[0]);
                return 0;
            }
            RwImageDestroy(images[0]);
        } else {
            levels = RwRasterGetNumLevels(raster);
            for (level = 1; level < levels; level++) {
                ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(name, arg0, 0x100);
                if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) >= 0x100) {
                    levelNameErr.unk00 = 1;
                    levelNameErr.unk04 = _rwerror(0x8000001E, arg0, 0x100, 0x100 - 1, arg0[0x100 - 1]);
                    RwErrorSet(&levelNameErr);
                    name[0x100 - 1] = 0;
                }
                mask[0] = 0;
                if (arg1 != 0 && arg1[0] != 0) {
                    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(mask, arg1, 0x100);
                    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x100) {
                        levelMaskErr.unk00 = 1;
                        levelMaskErr.unk04 = _rwerror(0x8000001E, arg1, 0x100, 0x100 - 1, arg1[0x100 - 1]);
                        RwErrorSet(&levelMaskErr);
                        mask[0x100 - 1] = 0;
                    }
                }
                RwTextureGenerateMipmapName(name, mask, level, request);
                RwRasterLock(raster, level, 5);
                width = raster->unk0C;
                height = raster->unk10;
                depth = raster->unk14;
                format = ((unsigned char)raster->unk23 << 8) | raster->unk20;
                RwRasterUnlock(raster);
                images[level] = TextureImageReadAndSize(name, mask, request, &width, &height, &depth, &format);
                if (images[level] == 0) {
                    while (--level >= 0) {
                        RwImageDestroy(images[level]);
                    }
                    RwRasterDestroy(raster);
                    return 0;
                }
            }
            if ((((unsigned char)raster->unk23 << 8) & 0x6000) != 0) {
                if ((((unsigned char)raster->unk23 << 8) & 0x4000) != 0) {
                    PalettizeMipmaps(palette, 0, images, levels, 4);
                } else {
                    PalettizeMipmaps(palette, 0, images, levels, 8);
                }
                RwImageGammaCorrect(images[0]);
            } else {
                for (level = 0; level < levels; level++) {
                    RwImageGammaCorrect(images[level]);
                }
            }
            for (level = 0; level < levels; level++) {
                if (RwRasterLock(raster, level, 5) != 0) {
                    if (RwRasterSetFromImage(raster, images[level]) == 0) {
                        for (; level < levels; level++) {
                            RwImageDestroy(images[level]);
                        }
                        RwRasterDestroy(raster);
                        return 0;
                    }
                    RwRasterUnlock(raster);
                }
                RwImageDestroy(images[level]);
            }
        }
    } else {
        RwImageGammaCorrect(images[0]);
        if (RwRasterSetFromImage(raster, images[0]) == 0) {
            RwRasterDestroy(raster);
            RwImageDestroy(images[0]);
            return 0;
        }
        RwImageDestroy(images[0]);
    }
    texture = RwTextureCreate(raster);
    if (texture == 0) {
        RwRasterDestroy(raster);
        return 0;
    }
    RwTextureSetName(texture, arg0);
    if (arg1 != 0) {
        RwTextureSetMaskName(texture, arg1);
    } else {
        RwTextureSetMaskName(texture, "");
    }
    return texture;
}

static RWbatexturUnk01 *TextureDefaultRead(char *arg0, char *arg1)
{
    RWbatexturUnk01 *texture;

    texture = 0;
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk1C != 0) {
        texture = TextureDefaultMipmapRead(arg0, arg1);
    } else {
        texture = TextureDefaultNormalRead(arg0, arg1);
    }
    return texture;
}

static RWbarasterUnk00 *TextureRasterDefaultBuildMipmaps(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    RWbaimageUnk01 palette[256];
    RWbaimageUnk00 *images[16];
    int depth;
    int width;
    int height;
    int keep;
    int levels;
    int level;

    width = arg0->unk0C;
    height = arg0->unk10;
    depth = arg0->unk14;
    if (arg1 == 0) {
        images[0] = RwImageCreate(width, height, 32);
        if (images[0] != 0) {
            if (RwImageAllocatePixels(images[0]) == 0) {
                return 0;
            }
            RwImageSetFromRaster(images[0], arg0);
        }
    } else if (arg1->unk0C != 32) {
        images[0] = RwImageCreate(width, height, 32);
        if (images[0] != 0) {
            if (RwImageAllocatePixels(images[0]) == 0) {
                return 0;
            }
            RwImageCopy(images[0], arg1);
        }
    } else {
        images[0] = arg1;
    }
    if (images[0] == 0) {
        return 0;
    }
    keep = arg0->unk23 & 0x10;
    arg0->unk23 = arg0->unk23 & ~keep;
    levels = RwRasterGetNumLevels(arg0);
    for (level = 1; level < levels; level++) {
        images[level] = 0;
        if (RwRasterLock(arg0, level, 2) != 0) {
            images[level] = RwImageCreateResample(images[level - 1], arg0->unk0C, arg0->unk10);
            RwRasterUnlock(arg0);
        }
        if (images[level] == 0) {
            while (--level >= 0) {
                if (images[level] != arg1) {
                    RwImageDestroy(images[level]);
                }
            }
            arg0->unk23 = arg0->unk23 | keep;
            return 0;
        }
    }
    if ((((unsigned char)arg0->unk23 << 8) & 0x6000) != 0) {
        if ((((unsigned char)arg0->unk23 << 8) & 0x4000) != 0) {
            if (PalettizeMipmaps(palette, arg1, images, levels, 4) == 0) {
                for (level = 0; level < levels; level++) {
                    if (images[level] != arg1) {
                        RwImageDestroy(images[level]);
                    }
                    arg0->unk23 = arg0->unk23 | keep;
                    return 0;
                }
            }
        } else {
            if (PalettizeMipmaps(palette, arg1, images, levels, 8) == 0) {
                for (level = 0; level < levels; level++) {
                    if (images[level] != arg1) {
                        RwImageDestroy(images[level]);
                    }
                    arg0->unk23 = arg0->unk23 | keep;
                    return 0;
                }
            }
        }
        RwImageGammaCorrect(images[0]);
    } else {
        for (level = 0; level < levels; level++) {
            RwImageGammaCorrect(images[level]);
        }
    }
    for (level = 0; level < levels; level++) {
        if (RwRasterLock(arg0, level, 5) != 0) {
            RwRasterSetFromImage(arg0, images[level]);
            RwRasterUnlock(arg0);
        }
        if (images[level] != arg1) {
            RwImageDestroy(images[level]);
        }
    }
    arg0->unk23 = arg0->unk23 | keep;
    return arg0;
}

static int TextureAnnihilate(RWbatexturUnk01 *arg0)
{
    RWbamemoryUnk01 *prev;

    arg0->unk54 = arg0->unk54 + 1;
    _rwPluginRegistryDeInitObject(&textureTKList, arg0);
    if (arg0->unk04 != 0) {
        arg0->unk08.unk04->unk00 = arg0->unk08.unk00;
        prev = arg0->unk08.unk04;
        arg0->unk08.unk00->unk04 = prev;
    }
    if (arg0->unk00 != 0) {
        RwRasterDestroy(arg0->unk00);
        arg0->unk00 = 0;
    }
    arg0->unk54 = arg0->unk54 - 1;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08, arg0);
    return 1;
}

static int StringCompare(const char *arg0, const char *arg1)
{
    char left;
    char right;

    while (*arg0 != 0 && *arg1 != 0) {
        left = *arg0;
        right = *arg1;
        if (left >= 'a' && left <= 'z') {
            left -= 0x20;
        }
        if (right >= 'a' && right <= 'z') {
            right -= 0x20;
        }
        if (left != right) {
            return 0;
        }
        arg0++;
        arg1++;
    }
    if (*arg0 == *arg1) {
        return 1;
    }
    return 0;
}

static RWbatexturUnk01 *TextureDefaultFind(const char *arg0)
{
    RWbamemoryUnk01 *link;
    RWbatexturUnk00 *dict;
    RWbatexturUnk01 *found;
    RWbamemoryUnk01 *head;

    dict = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10;
    if (dict != 0) {
        found = RwTexDictionaryFindNamedTexture(dict, arg0);
        return found;
    }
    link = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00;
    head = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
    while (link != head) {
        dict = (RWbatexturUnk00 *)((unsigned char *)link - 0x10);
        found = RwTexDictionaryFindNamedTexture(dict, arg0);
        if (found != 0) {
            return found;
        }
        link = link->unk00;
    }
    return 0;
}

int RwTextureSetFindCallBack(RWCBTextureFind arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk18 = arg0;
    return 1;
}

int RwTextureSetReadCallBack(RWCBTextureRead arg0)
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

RWbatexturUnk01 *RwTextureSetRaster(RWbatexturUnk01 *arg0, RWbarasterUnk00 *arg1)
{
    if (arg1 != 0) {
        if (((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk20(arg0, arg1, 0) != 0) {
            return arg0;
        } else {
            return 0;
        }
    }
    arg0->unk00 = 0;
    return arg0;
}

RWbatexturUnk00 *RwTexDictionaryCreate(void)
{
    RWbatexturUnk00 *made;
    RWbamemoryUnk01 *link;
    RWbamemoryUnk01 *self;

    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C, 0x30016);
    if (made == 0) {
        return 0;
    }
    made->unk00 = 6;
    made->unk01 = 0;
    made->unk02 = 0;
    made->unk03 = 0;
    made->unk04 = 0;
    made->unk10.unk00 = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00;
    made->unk10.unk04 = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00->unk04 = &made->unk10;
    link = &made->unk10;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00 = link;
    made->unk08.unk00 = &made->unk08;
    self = &made->unk08;
    made->unk08.unk04 = self;
    _rwPluginRegistryInitObject(&texDictTKList, made);
    return made;
}

int RwTexDictionaryDestroy(RWbatexturUnk00 *arg0)
{
    RWbamemoryUnk01 *prev;

    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 == arg0) {
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 = 0;
    }
    RwTexDictionaryForAllTextures(arg0, (RWCBTextureEach)RwTextureDestroy, 0);
    _rwPluginRegistryDeInitObject(&texDictTKList, arg0);
    arg0->unk10.unk04->unk00 = arg0->unk10.unk00;
    prev = arg0->unk10.unk04;
    arg0->unk10.unk00->unk04 = prev;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C, arg0);
    return 1;
}

RWbatexturUnk00 *RwTexDictionaryForAllTextures(RWbatexturUnk00 *arg0, RWCBTextureEach arg1, void *arg2)
{
    RWbamemoryUnk01 *link;
    RWbamemoryUnk01 *next;
    RWbamemoryUnk01 *end;
    RWbatexturUnk01 *texture;

    end = &arg0->unk08;
    link = arg0->unk08.unk00;
    while (link != end) {
        next = link->unk00;
        texture = (RWbatexturUnk01 *)((unsigned char *)link - 8);
        if (arg1(texture, arg2) == 0) {
            break;
        }
        link = next;
    }
    return arg0;
}

RWbatexturUnk01 *RwTextureCreate(RWbarasterUnk00 *arg0)
{
    RWbatexturUnk01 *made;

    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08, 0x30006);
    if (made != 0) {
        made->unk04 = 0;
        made->unk10[0] = 0;
        made->unk30[0] = 0;
        made->unk00 = arg0;
        made->unk54 = 1;
        made->unk50 = 0;
        made->unk50 = (made->unk50 & 0xFFFF00FF) | 0x1100;
        made->unk50 = (made->unk50 & 0xFFFFFF00) | 1;
        _rwPluginRegistryInitObject(&textureTKList, made);
    }
    return made;
}

int RwTextureDestroy(RWbatexturUnk01 *arg0)
{
    int result;

    result = 1;
    arg0->unk54 = arg0->unk54 - 1;
    if (arg0->unk54 <= 0) {
        result = TextureAnnihilate(arg0);
    }
    return result;
}

RWbatexturUnk01 *RwTextureSetName(RWbatexturUnk01 *arg0, char *arg1)
{
    RWbaerrUnk01 err;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(arg0->unk10, arg1, 0x20);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x20) {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000001E, arg1, 0x20, 0x20 - 1, arg1[0x20 - 1]);
        RwErrorSet(&err);
        arg0->unk10[0x20 - 1] = 0;
    }
    return arg0;
}

RWbatexturUnk01 *RwTextureSetMaskName(RWbatexturUnk01 *arg0, char *arg1)
{
    RWbaerrUnk01 err;

    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(arg0->unk30, arg1, 0x20);
    if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg1) >= 0x20) {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000001E, arg1, 0x20, 0x20 - 1, arg1[0x20 - 1]);
        RwErrorSet(&err);
        arg0->unk30[0x20 - 1] = 0;
    }
    return arg0;
}

RWbatexturUnk01 *RwTexDictionaryAddTexture(RWbatexturUnk00 *arg0, RWbatexturUnk01 *arg1)
{
    RWbamemoryUnk01 *prev;
    RWbamemoryUnk01 *link;

    if (arg1->unk04 != 0) {
        arg1->unk08.unk04->unk00 = arg1->unk08.unk00;
        prev = arg1->unk08.unk04;
        arg1->unk08.unk00->unk04 = prev;
    }
    arg1->unk04 = arg0;
    arg1->unk08.unk00 = arg0->unk08.unk00;
    arg1->unk08.unk04 = &arg0->unk08;
    arg0->unk08.unk00->unk04 = &arg1->unk08;
    link = &arg1->unk08;
    arg0->unk08.unk00 = link;
    return arg1;
}

void RwTexDictionaryRemoveTexture(RWbatexturUnk01 *arg0)
{
    RWbamemoryUnk01 *prev;

    if (arg0->unk04 != 0) {
        arg0->unk04 = 0;
        arg0->unk08.unk04->unk00 = arg0->unk08.unk00;
        prev = arg0->unk08.unk04;
        arg0->unk08.unk00->unk04 = prev;
    }
}

RWbatexturUnk01 *RwTexDictionaryFindNamedTexture(RWbatexturUnk00 *arg0, const char *arg1)
{
    RWbamemoryUnk01 *link;
    RWbatexturUnk01 *texture;
    RWbamemoryUnk01 *end;

    link = arg0->unk08.unk00;
    end = &arg0->unk08;
    while (link != end) {
        texture = (RWbatexturUnk01 *)((unsigned char *)link - 8);
        if (texture->unk10 != 0 && StringCompare(texture->unk10, arg1) != 0) {
            return texture;
        }
        link = link->unk00;
    }
    return 0;
}

void RwTexDictionarySetCurrent(RWbatexturUnk00 *arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 = arg0;
}

RWbatexturUnk00 *RwTexDictionaryGetCurrent(void)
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

RWbatexturUnk01 *RwTextureRead(char *arg0, char *arg1)
{
    RWbatexturUnk01 *texture;
    RWbaerrUnk01 nullErr;
    RWbaerrUnk01 maskErr;

    texture = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk18(arg0);
    if (texture != 0) {
        texture->unk54 = texture->unk54 + 1;
        return texture;
    }
    texture = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk14(arg0, arg1);
    if (texture == 0) {
        if (arg1 != 0) {
            maskErr.unk00 = 1;
            maskErr.unk04 = _rwerror(0x16, arg0, arg1);
            RwErrorSet(&maskErr);
        } else {
            nullErr.unk00 = 1;
            nullErr.unk04 = _rwerror(0x16, arg0, "(null)");
            RwErrorSet(&nullErr);
        }
        return 0;
    }
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10 != 0) {
        RwTexDictionaryAddTexture(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk10, texture);
    }
    return texture;
}

int RwTextureRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                            RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int offset;

    offset = _rwPluginRegistryAddPlugin(&textureTKList, arg0, arg1, arg2, arg3, arg4);
    return offset;
}

int RwTextureSetMipmapGenerationCallBack(RWCBTextureMipmapGeneration arg0)
{
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk2C = arg0;
    return 1;
}

int RwTextureSetMipmapNameCallBack(RWCBTextureMipmapName arg0)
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

void *_rwTextureClose(void *arg0, int arg1, int arg2)
{
    RWbamemoryUnk01 *link;

    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk24 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk24);
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk24 = 0;
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk28 = 0;
    }
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 != 0 && ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C != 0) {
        link = ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00;
        while (link != &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00) {
            if ((RWbatexturUnk00 *)((unsigned char *)link - 0x10) == dummyTexDict) {
                RwTexDictionaryDestroy(dummyTexDict);
                dummyTexDict = 0;
                break;
            }
            link = link->unk00;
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
    RWbamemoryUnk01 *head;

    textureModule.unk00 = arg1;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 = RwFreeListCreateAndPreallocateSpace(textureTKList.unk00, _rwTextureFreeListBlockSize, 4,
        _rwTextureFreeListPreallocBlocks, &_rwTextureFreeList, 0x40006);
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 == 0) {
        return 0;
    }
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C = RwFreeListCreateAndPreallocateSpace(texDictTKList.unk00, _rwTexDictionaryFreeListBlockSize, 4,
        _rwTexDictionaryFreeListPreallocBlocks, &_rwTexDictionaryFreeList, 0x40408);
    if (((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk0C == 0) {
        RwFreeListDestroy(((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08);
        ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk08 = 0;
        return 0;
    }
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk00 = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
    head = &((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00;
    ((RWbatexturUnk02 *)&RwEngineInstance[textureModule.unk00])->unk00.unk04 = head;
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
