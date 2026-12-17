#include "gameware/rpmatfx.h"
#include "gameware/babinary.h"
#include "gameware/babintex.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/baimage.h"
#include "gameware/baimras.h"
#include "gameware/baraster.h"
#include "gameware/baresamp.h"
#include "gameware/effectPipesGcn.h"
#include "gameware/multiTexGcn.h"
#include "gameware/imports.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

static RWbamemoryUnk00 _rpMatFXMaterialDataFreeList;
static unsigned int _rpMatFXMaterialDataFreeListBlockSize = 0x80;
static unsigned int _rpMatFXMaterialDataFreeListPreallocBlocks = 1;
RWrpmatfxUnk02 MatFXInfo = {0, 0, 0};
static int MatFXWorldSectorDataOffset;
static int MatFXAtomicDataOffset;
int MatFXMaterialDataOffset;

RWrpmatfxUnk00 *MatFXGetData(RWbamateriUnk00 *arg0, int arg1)
{
    RWrpmatfxUnk01 *data = *(RWrpmatfxUnk01 **)((char *)arg0 + MatFXMaterialDataOffset);
    unsigned char i;

    for (i = 0; i < 2; i++) {
        if (arg1 == data->unk00[i].unk14) {
            return &data->unk00[i];
        }
    }
    return 0;
}

static RWrpmatfxUnk00 *MatFXGetConstData(RWbamateriUnk00 *arg0, int arg1)
{
    RWrpmatfxUnk01 *data = *(RWrpmatfxUnk01 **)((char *)arg0 + MatFXMaterialDataOffset);
    unsigned char i;

    for (i = 0; i < 2; i++) {
        if (arg1 == data->unk00[i].unk14) {
            return &data->unk00[i];
        }
    }
    return 0;
}

static void *MatFXClose(void *arg0, int arg1, int arg2)
{
    MatFXInfo.unk04 -= 1;
    if (MatFXInfo.unk04 == 0) {
        _rpMatFXPipelinesDestroy();
    }
    if (MatFXInfo.unk08 != 0) {
        RwFreeListDestroy(MatFXInfo.unk08);
        MatFXInfo.unk08 = 0;
    }
    return arg0;
}

static void *MatFXOpen(void *arg0, int arg1, int arg2)
{
    if (MatFXInfo.unk04 == 0) {
        MatFXInfo.unk08 = RwFreeListCreateAndPreallocateSpace(
            sizeof(RWrpmatfxUnk01), _rpMatFXMaterialDataFreeListBlockSize, 4, _rpMatFXMaterialDataFreeListPreallocBlocks,
            &_rpMatFXMaterialDataFreeList, 0x40120);
        if (MatFXInfo.unk08 == 0) {
            arg0 = 0;
            return arg0;
        }
        if (_rpMatFXPipelinesCreate() == 0) {
            arg0 = 0;
            return arg0;
        }
    }
    MatFXInfo.unk04 += 1;
    return arg0;
}

static void *MatFXMaterialConstructor(void *arg0, int arg1, int arg2)
{
    *(RWrpmatfxUnk01 **)((char *)arg0 + MatFXMaterialDataOffset) = 0;
    return arg0;
}

static RWrpmatfxUnk01 *MatFXMaterialDataClean(RWrpmatfxUnk01 *arg0)
{
    unsigned char i;

    for (i = 0; i < 2; i++) {
        switch (arg0->unk00[i].unk14) {
        case 1: {
            RWrpmatfxUnk03 *bump = &arg0->unk00[i].unk00.bump;

            if (bump->unk04 != 0) {
                RwTextureDestroy(bump->unk04);
            }
            if (bump->unk08 != 0) {
                RwTextureDestroy(bump->unk08);
            }
            break;
        }
        case 2: {
            RWrpmatfxUnk04 *env = &arg0->unk00[i].unk00.envmap;

            if (env->unk04 != 0) {
                RwTextureDestroy(env->unk04);
            }
            break;
        }
        case 4: {
            RWrpmatfxUnk05 *dual = &arg0->unk00[i].unk00.dual;

            if (dual->unk00 != 0) {
                RwTextureDestroy(dual->unk00);
            }
            break;
        }
        case 5: {
            RWrpmatfxUnk06 *uv = &arg0->unk00[i].unk00.uv;

            uv->unk00 = 0;
            uv->unk04 = 0;
            break;
        }
        case 0:
        case 3:
            break;
        }
    }
    memset(arg0, 0, sizeof(RWrpmatfxUnk01));
    return arg0;
}

static void *MatFXMaterialDestructor(void *arg0, int arg1, int arg2)
{
    RWrpmatfxUnk01 *data = *(RWrpmatfxUnk01 **)((char *)arg0 + MatFXMaterialDataOffset);

    if (data != 0) {
        MatFXMaterialDataClean(data);
        ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk14(MatFXInfo.unk08, data);
        *(RWrpmatfxUnk01 **)((char *)arg0 + MatFXMaterialDataOffset) = 0;
    }
    return arg0;
}

static RWrpmatfxUnk01 *MatFXMaterialGetData(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk01 *data = *(RWrpmatfxUnk01 **)((char *)arg0 + MatFXMaterialDataOffset);

    if (data == 0) {
        data = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk10(MatFXInfo.unk08, 0x30120);
        if (data == 0) {
            return 0;
        }
        memset(data, 0, sizeof(RWrpmatfxUnk01));
        *(RWrpmatfxUnk01 **)((char *)arg0 + MatFXMaterialDataOffset) = data;
    }
    return data;
}

static void *MatFXMaterialCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWbamateriUnk00 *from = arg1;
    RWbamateriUnk00 *to = arg0;
    RWrpmatfxUnk01 *source = *(RWrpmatfxUnk01 **)((char *)from + MatFXMaterialDataOffset);
    RWrpmatfxUnk01 *target;
    RWbamateriUnk00 *result;
    unsigned char i;

    if ((void *)0 == source) {
        return 0;
    }
    target = MatFXMaterialGetData(to);
    if (target == 0) {
        return 0;
    }
    result = RpMatFXMaterialSetEffects(to, source->unk30);
    for (i = 0; i < 2; i++) {
        int kind = source->unk00[i].unk14;

        switch (kind) {
        case 1: {
            RWrpmatfxUnk03 *src = &source->unk00[i].unk00.bump;
            RWrpmatfxUnk03 *dst = &target->unk00[i].unk00.bump;
            RWbaframeUnk00 *frame = RpMatFXMaterialGetBumpMapFrame(from);
            float scale = RpMatFXMaterialGetBumpMapCoefficient(from);

            result = RpMatFXMaterialSetBumpMapFrame(to, frame);
            result = RpMatFXMaterialSetBumpMapCoefficient(to, scale);
            dst->unk04 = src->unk04;
            dst->unk08 = src->unk08;
            if (dst->unk04 != 0) {
                (void)(dst->unk04->unk54++, dst->unk04);
            }
            if (dst->unk08 != 0) {
                (void)(dst->unk08->unk54++, dst->unk08);
            }
            break;
        }
        case 2: {
            RWbatexturUnk00 *tex = RpMatFXMaterialGetEnvMapTexture(from);
            RWbaframeUnk00 *frame = RpMatFXMaterialGetEnvMapFrame(from);
            float scale = RpMatFXMaterialGetEnvMapCoefficient(from);
            int alpha = RpMatFXMaterialGetEnvMapFrameBufferAlpha(from);

            if (tex != 0) {
                result = RpMatFXMaterialSetEnvMapTexture(to, tex);
            }
            result = RpMatFXMaterialSetEnvMapFrame(to, frame);
            result = RpMatFXMaterialSetEnvMapFrameBufferAlpha(to, alpha);
            result = RpMatFXMaterialSetEnvMapCoefficient(to, scale);
            break;
        }
        case 4: {
            RWbatexturUnk00 *tex = RpMatFXMaterialGetDualTexture(from);
            int srcMode;
            int dstMode;

            RpMatFXMaterialGetDualBlendModes(from, &srcMode, &dstMode);
            if (tex != 0) {
                result = RpMatFXMaterialSetDualTexture(to, tex);
            }
            result = RpMatFXMaterialSetDualBlendModes(to, srcMode, dstMode);
            break;
        }
        case 5: {
            RWbavectorUnk03 *first;
            RWbavectorUnk03 *second;

            from = RpMatFXMaterialGetUVTransformMatrices(from, &first, &second);
            to = RpMatFXMaterialSetUVTransformMatrices(to, first, second);
            break;
        }
        case 0:
        case 3:
            break;
        }
    }
    return arg0;
}

void *_rpMatFXStreamWriteTexture(void *arg0, RWbatexturUnk00 *arg1)
{
    int present = 0 != arg1;

    if (RwStreamWriteInt32(arg0, &present, 4) == 0) {
        return 0;
    }
    if (present != 0 && RwTextureStreamWrite(arg1, arg0) == 0) {
        return 0;
    }
    return arg0;
}

void *_rpMatFXStreamReadTexture(void *arg0, RWbatexturUnk00 **arg1)
{
    int present;
    RWbaerrUnk01 err;

    if (RwStreamReadInt32(arg0, &present, 4) == 0) {
        return 0;
    }
    if (present != 0) {
        if (RwStreamFindChunk(arg0, 6, 0, 0) == 0) {
            return 0;
        }
        RwErrorGet(&err);
        *arg1 = RwTextureStreamRead(arg0);
        if (*arg1 == 0) {
            RwErrorGet(&err);
            if (err.unk04 != stkCleared && (int)err.unk04 != 0x16) {
                RwErrorSet(&err);
                return 0;
            }
        }
    } else {
        *arg1 = 0;
    }
    return arg0;
}

int _rpMatFXStreamSizeTexture(RWbatexturUnk00 *arg0)
{
    int size = 4;

    if (arg0 != 0) {
        size += RwTextureStreamGetSize(arg0) + 12;
    }
    return size;
}

static void *MatFXMaterialStreamWrite(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWrpmatfxUnk01 *data;
    unsigned char i;
    int word;
    int kind;
    float scale;
    RWrpmatfxUnk03 *bump;
    RWrpmatfxUnk05 *dual;
    RWrpmatfxUnk04 *env;
    RWbamateriUnk00 *material;

    material = arg2;
    data = *(RWrpmatfxUnk01 **)((char *)material + MatFXMaterialDataOffset);
    word = data->unk30;
    if (RwStreamWriteInt32(arg0, &word, 4) == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        kind = data->unk00[i].unk14;
        if (RwStreamWriteInt32(arg0, &kind, 4) == 0) {
            return 0;
        }
        switch (kind) {
        case 0:
            break;
        case 1:
            bump = &data->unk00[i].unk00.bump;
            scale = -bump->unk0C;
            if (RwStreamWriteReal(arg0, &scale, 4) == 0) {
                return 0;
            }
            if (_rpMatFXStreamWriteTexture(arg0, bump->unk04) == 0) {
                return 0;
            }
            if (_rpMatFXStreamWriteTexture(arg0, bump->unk08) == 0) {
                return 0;
            }
            break;
        case 2:
            env = &data->unk00[i].unk00.envmap;
            if (RwStreamWriteReal(arg0, &env->unk08, 4) == 0) {
                return 0;
            }
            word = env->unk0C;
            if (RwStreamWriteInt32(arg0, &word, 4) == 0) {
                return 0;
            }
            if (_rpMatFXStreamWriteTexture(arg0, env->unk04) == 0) {
                return 0;
            }
            break;
        case 4:
            dual = &data->unk00[i].unk00.dual;
            word = dual->unk04;
            if (RwStreamWriteInt32(arg0, &word, 4) == 0) {
                return 0;
            }
            word = dual->unk08;
            if (RwStreamWriteInt32(arg0, &word, 4) == 0) {
                return 0;
            }
            if (_rpMatFXStreamWriteTexture(arg0, dual->unk00) == 0) {
                return 0;
            }
            break;
        case 3:
            break;
        case 5:
            break;
        }
    }
    return arg0;
}

static void *MatFXMaterialStreamRead(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbamateriUnk00 *material = arg2;
    RWrpmatfxUnk01 *data = MatFXMaterialGetData(material);
    int effects;
    unsigned char i;

    if (data == 0) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &effects, 4) == 0) {
        return 0;
    }
    RpMatFXMaterialSetEffects(material, effects);
    for (i = 0; i < 2; i++) {
        int kind;

        if (RwStreamReadInt32(arg0, &kind, 4) == 0) {
            return 0;
        }
        switch (kind) {
        case 1: {
            float scale;
            RWbatexturUnk00 *map = 0;
            RWbatexturUnk00 *combined = 0;
            RWrpmatfxUnk03 *bump = &data->unk00[i].unk00.bump;

            if (RwStreamReadReal(arg0, &scale, 4) == 0) {
                return 0;
            }
            if (_rpMatFXStreamReadTexture(arg0, &map) == 0) {
                return 0;
            }
            if (_rpMatFXStreamReadTexture(arg0, &combined) == 0) {
                if (map != 0) {
                    RwTextureDestroy(map);
                }
                return 0;
            }
            if (map != 0) {
                RWbarasterUnk00 *raster;
                int width;
                float span;

                bump->unk04 = map;
                bump->unk08 = combined;
                raster = bump->unk04->unk00;
                width = raster->unk0C;
                span = width;
                bump->unk10 = 1.0f / span;
            } else if (combined != 0) {
                RpMatFXMaterialSetBumpMapTexture(material, combined);
                RwTextureDestroy(combined);
            } else {
                bump->unk04 = 0;
                bump->unk08 = 0;
            }
            RpMatFXMaterialSetBumpMapCoefficient(material, scale);
            break;
        }
        case 2: {
            float scale;
            int alpha;
            RWbatexturUnk00 *tex = 0;

            if (RwStreamReadReal(arg0, &scale, 4) == 0) {
                return 0;
            }
            if (RwStreamReadInt32(arg0, &alpha, 4) == 0) {
                return 0;
            }
            if (_rpMatFXStreamReadTexture(arg0, &tex) == 0) {
                return 0;
            }
            if (tex != 0) {
                RpMatFXMaterialSetEnvMapTexture(material, tex);
                RwTextureDestroy(tex);
            }
            RpMatFXMaterialSetEnvMapCoefficient(material, scale);
            RpMatFXMaterialSetEnvMapFrameBufferAlpha(material, alpha);
            break;
        }
        case 4: {
            RWbatexturUnk00 *tex = 0;
            int modes[2];

            if (RwStreamReadInt32(arg0, modes, 8) == 0) {
                return 0;
            }
            if (_rpMatFXStreamReadTexture(arg0, &tex) == 0) {
                return 0;
            }
            if (tex != 0) {
                RpMatFXMaterialSetDualTexture(material, tex);
                RwTextureDestroy(tex);
            }
            RpMatFXMaterialSetDualBlendModes(material, modes[0], modes[1]);
            break;
        }
        case 0:
        case 3:
        case 5:
            break;
        }
    }
    return arg0;
}

static int MatFXMaterialStreamGetSize(void *arg0, int arg1, int arg2)
{
    RWbamateriUnk00 *material = arg0;
    RWrpmatfxUnk01 *data = *(RWrpmatfxUnk01 **)((char *)material + MatFXMaterialDataOffset);
    int total;
    unsigned char i;

    if (data == 0 || data->unk30 == 0) {
        return 0;
    }
    total = 4;
    for (i = 0; i < 2; i++) {
        int kind = data->unk00[i].unk14;

        total += 4;
        switch (kind) {
        case 0:
            break;
        case 1:
            total += 4;
            total += _rpMatFXStreamSizeTexture(data->unk00[i].unk00.bump.unk04);
            total += _rpMatFXStreamSizeTexture(data->unk00[i].unk00.bump.unk08);
            break;
        case 2:
            total += 4;
            total += 4;
            total += _rpMatFXStreamSizeTexture(data->unk00[i].unk00.envmap.unk04);
            break;
        case 3:
            break;
        case 4:
            total += 8;
            total += _rpMatFXStreamSizeTexture(data->unk00[i].unk00.dual.unk00);
            break;
        case 5:
            break;
        }
    }
    return total;
}

static void *MatFXAtomicConstructor(void *arg0, int arg1, int arg2)
{
    int *enabled = (int *)((char *)arg0 + MatFXAtomicDataOffset);

    *enabled = 0;
    return arg0;
}

static void *MatFXAtomicDestructor(void *arg0, int arg1, int arg2)
{
    int *enabled = (int *)((char *)arg0 + MatFXAtomicDataOffset);

    *enabled = 0;
    return arg0;
}

static void *MatFXAtomicCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWbaclumpUnk00 *source = arg1;
    RWbaclumpUnk00 *target = arg0;
    int *from = (int *)((char *)source + MatFXAtomicDataOffset);
    int *to = (int *)((char *)target + MatFXAtomicDataOffset);

    if (*from != 0) {
        *to = 1;
    }
}

static void *MatFXAtomicStreamWrite(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    int *enabled = (int *)((char *)arg2 + MatFXAtomicDataOffset);
    int word = *enabled;
    void *written = RwStreamWriteInt32(arg0, &word, 4);

    return written;
}

static void *MatFXAtomicStreamRead(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbaclumpUnk00 *atomic;
    int enabled;

    atomic = arg2;
    if (RwStreamReadInt32(arg0, &enabled, 4) == 0) {
        return 0;
    }
    if (enabled != 0) {
        RpMatFXAtomicEnableEffects(atomic);
    }
    return arg0;
}

static int MatFXAtomicStreamGetSize(void *arg0, int arg1, int arg2)
{
    int *enabled = (int *)((char *)arg0 + MatFXAtomicDataOffset);

    if (*enabled == 0) {
        return 0;
    }
    return 4;
}

static void *MatFXWorldSectorConstructor(void *arg0, int arg1, int arg2)
{
    int *enabled = (int *)((char *)arg0 + MatFXWorldSectorDataOffset);

    *enabled = 0;
    return arg0;
}

static void *MatFXWorldSectorDestructor(void *arg0, int arg1, int arg2)
{
    int *enabled = (int *)((char *)arg0 + MatFXWorldSectorDataOffset);

    *enabled = 0;
    return arg0;
}

static void *MatFXWorldSectorCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWbasectorUnk01 *source = arg1;
    RWbasectorUnk01 *target = arg0;
    int *from = (int *)((char *)source + MatFXWorldSectorDataOffset);
    int *to = (int *)((char *)target + MatFXWorldSectorDataOffset);

    if (*from != 0) {
        *to = 1;
    }
}

static void *MatFXWorldSectorStreamWrite(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    int *enabled = (int *)((char *)arg2 + MatFXWorldSectorDataOffset);
    int word = *enabled;
    void *written = RwStreamWriteInt32(arg0, &word, 4);

    return written;
}

static void *MatFXWorldSectorStreamRead(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbasectorUnk01 *sector;
    int enabled;

    sector = arg2;
    if (RwStreamReadInt32(arg0, &enabled, 4) == 0) {
        return 0;
    }
    if (enabled != 0) {
        RpMatFXWorldSectorEnableEffects(sector);
    }
    return arg0;
}

static int MatFXWorldSectorStreamGetSize(void *arg0, int arg1, int arg2)
{
    int *enabled = (int *)((char *)arg0 + MatFXWorldSectorDataOffset);

    if (*enabled == 0) {
        return 0;
    }
    return 4;
}

static void GenBumpedTextureName(char *arg0, RWbatexturUnk00 *arg1, RWbatexturUnk00 *arg2)
{
    const char *src[2];
    int count = 0;
    char *out = arg0;
    int k;

    if (arg1 != 0) {
        src[0] = arg1->unk10;
        src[1] = arg2->unk10;
    } else {
        src[0] = src[1] = arg2->unk10;
    }
    while (count < 30 && (*src[0] != 0 || *src[1] != 0)) {
        for (k = 0; k < 2; k++) {
            if (*src[k] != 0) {
                *out++ = *src[k]++;
                count++;
            }
        }
    }
    *out = 0;
}

RWbatexturUnk00 *_rpMatFXTextureMaskCreate(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1)
{
    RWbarasterUnk00 *maskSource;
    RWbarasterUnk00 *baseSource = 0;
    RWbarasterUnk00 *raster;
    RWbaimageUnk00 *maskImage;
    RWbaimageUnk00 *baseImage;
    RWbatexturUnk00 *mask;
    int maskWidth;
    int maskHeight;
    int width;
    int height;
    int x;
    int y;
    int filter;
    int outWidth;
    int outHeight;
    int outDepth;
    int outFormat;
    int wrap;
    RWbaimageUnk00 *scaled;
    int format;

    maskSource = arg1->unk00;
    maskWidth = maskSource->unk0C;
    maskHeight = maskSource->unk10;
    maskImage = RwImageCreate(maskWidth, maskHeight, 32);
    RwImageAllocatePixels(maskImage);
    RwImageSetFromRaster(maskImage, maskSource);
    if (arg0 != 0) {
        baseSource = arg0->unk00;
        width = baseSource->unk0C;
        height = baseSource->unk10;
        baseImage = RwImageCreate(width, height, 32);
        RwImageAllocatePixels(baseImage);
        RwImageSetFromRaster(baseImage, baseSource);
    } else {
        width = maskSource->unk0C;
        height = maskSource->unk10;
        baseImage = RwImageCreate(width, height, 32);
        RwImageAllocatePixels(baseImage);
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                *(int *)(baseImage->unk14 + baseImage->unk10 * y + x * 4) = -1;
            }
        }
    }
    if (width != maskWidth || height != maskHeight) {
        scaled = RwImageCreate(width, height, 32);
        RwImageAllocatePixels(scaled);
        RwImageResample(scaled, maskImage);
        RwImageDestroy(maskImage);
        maskImage = scaled;
    }
    RwImageMakeMask(maskImage);
    RwImageApplyMask(baseImage, maskImage);
    RwImageFindRasterFormat(baseImage, 4, &outWidth, &outHeight, &outDepth, &outFormat);
    if (arg0 != 0) {
        format = (unsigned char)baseSource->unk23 << 8;
    } else {
        format = (unsigned char)maskSource->unk23 << 8;
    }
    if (format & 0x8000) {
        outFormat |= 0x9000;
    }
    raster = RwRasterCreate(outWidth, outHeight, outDepth, outFormat);
    RwRasterSetFromImage(raster, baseImage);
    mask = RwTextureCreate(raster);
    if (arg0 != 0) {
        filter = (unsigned char)arg0->unk50;
        wrap = ((arg0->unk50 & 0xF00) >> 8) == ((arg0->unk50 & 0xF000) >> 12) ? (arg0->unk50 & 0xF000) >> 12 : 0;
    } else {
        filter = (unsigned char)arg1->unk50;
        wrap = ((arg1->unk50 & 0xF00) >> 8) == ((arg1->unk50 & 0xF000) >> 12) ? (arg1->unk50 & 0xF000) >> 12 : 0;
    }
    (void)(mask->unk50 = (mask->unk50 & ~0xFF00) | (((wrap << 8) & 0xF00) | ((wrap << 12) & 0xF000)), mask);
    (void)(mask->unk50 = (mask->unk50 & ~0xFF) | (unsigned char)filter, mask);
    RwImageDestroy(baseImage);
    RwImageDestroy(maskImage);
    {
        char name[32] = {0};

        GenBumpedTextureName(name, arg0, arg1);
        RwTextureSetName(mask, name);
    }
    return mask;
}

int RpMatFXPluginAttach(void)
{
    int status;

    if (RwEngineRegisterPlugin(0, 0x120, MatFXOpen, MatFXClose) < 0) {
        return 0;
    }
    MatFXMaterialDataOffset = RpMaterialRegisterPlugin(sizeof(RWrpmatfxUnk01 *), 0x120, MatFXMaterialConstructor,
                                                       MatFXMaterialDestructor, MatFXMaterialCopy);
    if (MatFXMaterialDataOffset < 0) {
        return 0;
    }
    status = RpMaterialRegisterPluginStream(0x120, MatFXMaterialStreamRead, MatFXMaterialStreamWrite,
                                            MatFXMaterialStreamGetSize);
    if (status < 0) {
        return 0;
    }
    MatFXAtomicDataOffset = RpAtomicRegisterPlugin(4, 0x120, MatFXAtomicConstructor, MatFXAtomicDestructor,
                                                   MatFXAtomicCopy);
    if (MatFXAtomicDataOffset < 0) {
        return 0;
    }
    status = RpAtomicRegisterPluginStream(0x120, MatFXAtomicStreamRead, MatFXAtomicStreamWrite,
                                          MatFXAtomicStreamGetSize);
    if (status < 0) {
        return 0;
    }
    MatFXWorldSectorDataOffset = RpWorldSectorRegisterPlugin(4, 0x120, MatFXWorldSectorConstructor,
                                                             MatFXWorldSectorDestructor, MatFXWorldSectorCopy);
    if (MatFXWorldSectorDataOffset < 0) {
        return 0;
    }
    status = RpWorldSectorRegisterPluginStream(0x120, MatFXWorldSectorStreamRead, MatFXWorldSectorStreamWrite,
                                               MatFXWorldSectorStreamGetSize);
    if (status < 0) {
        return 0;
    }
    if (_rpMultiTexturePlatformPluginsAttach() == 0) {
        return 0;
    }
    return 1;
}

RWbaclumpUnk00 *RpMatFXAtomicEnableEffects(RWbaclumpUnk00 *arg0)
{
    int *enabled;

    enabled = (int *)((char *)arg0 + MatFXAtomicDataOffset);
    if (*enabled == 0) {
        if (_rpMatFXPipelineAtomicSetup(arg0) == 0) {
            return 0;
        }
        *enabled = 1;
    }
    return arg0;
}

int RpMatFXAtomicQueryEffects(RWbaclumpUnk00 *arg0)
{
    int *enabled = (int *)((char *)arg0 + MatFXAtomicDataOffset);

    return *enabled;
}

RWbasectorUnk01 *RpMatFXWorldSectorEnableEffects(RWbasectorUnk01 *arg0)
{
    int *enabled = (int *)((char *)arg0 + MatFXWorldSectorDataOffset);

    if (*enabled == 0) {
        if (_rpMatFXPipelineWorldSectorSetup(arg0) == 0) {
            return 0;
        }
        *enabled = 1;
    }
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialSetEffects(RWbamateriUnk00 *arg0, int arg1)
{
    RWrpmatfxUnk01 *data;

    data = MatFXMaterialGetData(arg0);
    if (data == 0) {
        return 0;
    }
    if (arg1 == 0 || (data->unk30 != 0 && data->unk30 != arg1)) {
        MatFXMaterialDataClean(data);
    }
    data->unk30 = arg1;
    switch (data->unk30) {
    case 0:
        break;
    case 1:
        data->unk00[0].unk14 = 1;
        break;
    case 2:
        data->unk00[0].unk14 = 2;
        break;
    case 3:
        data->unk00[0].unk14 = 1;
        data->unk00[1].unk14 = 2;
        break;
    case 4:
        data->unk00[0].unk14 = 4;
        RpMatFXMaterialSetDualBlendModes(arg0, 5, 6);
        break;
    case 5:
        data->unk00[0].unk14 = 5;
        break;
    case 6:
        data->unk00[0].unk14 = 5;
        data->unk00[1].unk14 = 4;
        RpMatFXMaterialSetDualBlendModes(arg0, 5, 6);
        break;
    }
    return arg0;
}

int RpMatFXMaterialGetEffects(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk01 *data = *(RWrpmatfxUnk01 **)((char *)arg0 + MatFXMaterialDataOffset);

    if (data == 0) {
        return 0;
    }
    return data->unk30;
}

RWbamateriUnk00 *RpMatFXMaterialSetBumpMapTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1)
{
    RWrpmatfxUnk03 *bump = &MatFXGetData(arg0, 1)->unk00.bump;
    RWbatexturUnk00 *base;
    RWbatexturUnk01 *dict;
    int skip;

    if (bump->unk08 != 0) {
        RwTextureDestroy(bump->unk08);
        bump->unk08 = 0;
    }
    if (bump->unk04 != 0) {
        RwTextureDestroy(bump->unk04);
        bump->unk04 = 0;
        bump->unk10 = 0.0f;
    }
    if (arg1 != 0) {
        RWbarasterUnk00 *source;

        bump->unk08 = arg1;
        (void)(bump->unk08->unk54++, bump->unk08);
        source = arg1->unk00;
        skip = source->unk0C == 0;
        base = arg0->unk00;
        if (skip == 0 && base != 0) {
            RWbarasterUnk00 *target = base->unk00;

            skip = target->unk0C == 0;
        }
        if (skip == 0) {
            char name[32] = {0};
            RWbarasterUnk00 *combined;

            GenBumpedTextureName(name, base, arg1);
            dict = RwTexDictionaryGetCurrent();
            bump->unk04 = 0;
            if (dict != 0) {
                bump->unk04 = RwTexDictionaryFindNamedTexture(dict, name);
            }
            if (bump->unk04 == 0) {
                bump->unk04 = _rpMatFXSetupBumpMapTexture(base, arg1);
                if (bump->unk04 == 0) {
                    return 0;
                }
                if (dict != 0) {
                    RwTexDictionaryAddTexture(dict, bump->unk04);
                }
            } else {
                (void)(bump->unk04->unk54++, bump->unk04);
            }
            combined = bump->unk04->unk00;
            bump->unk10 = 1.0f / combined->unk0C;
        }
    } else {
        RWbatexturUnk00 *tex = arg0->unk00;
        RWbarasterUnk00 *raster = tex->unk00;

        bump->unk10 = 1.0f / raster->unk0C;
    }
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialSetBumpMapFrame(RWbamateriUnk00 *arg0, RWbaframeUnk00 *arg1)
{
    RWrpmatfxUnk03 *bump;

    bump = &MatFXGetData(arg0, 1)->unk00.bump;
    bump->unk00 = arg1;
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialSetBumpMapCoefficient(RWbamateriUnk00 *arg0, float arg1)
{
    RWrpmatfxUnk03 *bump = &MatFXGetData(arg0, 1)->unk00.bump;

    bump->unk0C = -arg1;
    return arg0;
}

RWbaframeUnk00 *RpMatFXMaterialGetBumpMapFrame(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk03 *bump = &MatFXGetConstData(arg0, 1)->unk00.bump;

    return bump->unk00;
}

float RpMatFXMaterialGetBumpMapCoefficient(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk03 *bump = &MatFXGetConstData(arg0, 1)->unk00.bump;

    return -bump->unk0C;
}

RWbamateriUnk00 *RpMatFXMaterialSetEnvMapTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1)
{
    RWrpmatfxUnk04 *env = &MatFXGetData(arg0, 2)->unk00.envmap;

    (void)(arg1->unk54++, arg1);
    if (env->unk04 != 0) {
        RwTextureDestroy(env->unk04);
        env->unk04 = 0;
    }
    env->unk04 = arg1;
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialSetEnvMapFrame(RWbamateriUnk00 *arg0, RWbaframeUnk00 *arg1)
{
    RWrpmatfxUnk04 *env = &MatFXGetData(arg0, 2)->unk00.envmap;

    env->unk00 = arg1;
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialSetEnvMapFrameBufferAlpha(RWbamateriUnk00 *arg0, int arg1)
{
    RWrpmatfxUnk04 *env = &MatFXGetData(arg0, 2)->unk00.envmap;

    env->unk0C = arg1;
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialSetEnvMapCoefficient(RWbamateriUnk00 *arg0, float arg1)
{
    RWrpmatfxUnk04 *env = &MatFXGetData(arg0, 2)->unk00.envmap;

    env->unk08 = arg1;
    return arg0;
}

RWbatexturUnk00 *RpMatFXMaterialGetEnvMapTexture(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk04 *env;

    env = &MatFXGetConstData(arg0, 2)->unk00.envmap;
    return env->unk04;
}

RWbaframeUnk00 *RpMatFXMaterialGetEnvMapFrame(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk04 *env = &MatFXGetConstData(arg0, 2)->unk00.envmap;

    return env->unk00;
}

int RpMatFXMaterialGetEnvMapFrameBufferAlpha(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk04 *env = &MatFXGetConstData(arg0, 2)->unk00.envmap;

    return env->unk0C;
}

float RpMatFXMaterialGetEnvMapCoefficient(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk04 *env = &MatFXGetConstData(arg0, 2)->unk00.envmap;

    return env->unk08;
}

RWbamateriUnk00 *RpMatFXMaterialSetDualTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1)
{
    RWrpmatfxUnk05 *dual;

    dual = &MatFXGetData(arg0, 4)->unk00.dual;
    (void)(arg1->unk54++, arg1);
    if (dual->unk00 != 0) {
        RwTextureDestroy(dual->unk00);
        dual->unk00 = 0;
    }
    dual->unk00 = arg1;
    _rpMatFXSetupDualRenderState(dual, 2);
    _rpMatFXSetupDualRenderState(dual, 1);
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialSetDualBlendModes(RWbamateriUnk00 *arg0, int arg1, int arg2)
{
    RWrpmatfxUnk05 *dual;

    dual = &MatFXGetData(arg0, 4)->unk00.dual;
    dual->unk04 = arg1;
    dual->unk08 = arg2;
    _rpMatFXSetupDualRenderState(dual, 10);
    _rpMatFXSetupDualRenderState(dual, 11);
    return arg0;
}

RWbatexturUnk00 *RpMatFXMaterialGetDualTexture(RWbamateriUnk00 *arg0)
{
    RWrpmatfxUnk05 *dual = &MatFXGetConstData(arg0, 4)->unk00.dual;

    return dual->unk00;
}

RWbamateriUnk00 *RpMatFXMaterialGetDualBlendModes(RWbamateriUnk00 *arg0, int *arg1, int *arg2)
{
    RWrpmatfxUnk05 *dual = &MatFXGetConstData(arg0, 4)->unk00.dual;

    *arg1 = dual->unk04;
    *arg2 = dual->unk08;
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialSetUVTransformMatrices(RWbamateriUnk00 *arg0, RWbavectorUnk03 *arg1,
                                                       RWbavectorUnk03 *arg2)
{
    RWrpmatfxUnk06 *uv = &MatFXGetData(arg0, 5)->unk00.uv;

    uv->unk00 = arg1;
    uv->unk04 = arg2;
    return arg0;
}

RWbamateriUnk00 *RpMatFXMaterialGetUVTransformMatrices(RWbamateriUnk00 *arg0, RWbavectorUnk03 **arg1,
                                                       RWbavectorUnk03 **arg2)
{
    RWrpmatfxUnk06 *uv = &MatFXGetConstData(arg0, 5)->unk00.uv;

    if (arg1 != 0) {
        *arg1 = uv->unk00;
    }
    if (arg2 != 0) {
        *arg2 = uv->unk04;
    }
    return arg0;
}
