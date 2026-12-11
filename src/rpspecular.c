#include "gameware/rpspecular.h"
#include "gameware/babinary.h"
#include "gameware/babintex.h"
#include "gameware/badevice.h"
#include "gameware/bageomet.h"
#include "gameware/baimras.h"
#include "gameware/bamateri.h"
#include "gameware/bastream.h"
#include "gameware/version.h"

float powf(float arg0, float arg1);

#ifdef GW_PLATFORM_GCN
extern unsigned char *ImagePixels;

enum {
    stkPhongDepth = 32,
    stkPhongStride = 0x200,
    stkPhongRasterFlags = 0x604,
    stkPhongAddressing = 0x1100
};
#endif

#ifdef GW_PLATFORM_PS2
extern unsigned char ImagePixels[];

enum {
    stkPhongDepth = 8,
    stkPhongStride = 0x80,
    stkPhongRasterFlags = 0x2504,
    stkPhongAddressing = 0x3300
};

static RWbaimageUnk01 stkGreyRamp[256];
#endif

int SpecularGeometryOffset;
static RWbaimageUnk00 *Image;
static unsigned int SpecularInstances;
int SpecularMaterialOffset = -1;
RWbatexturUnk00 *PhongTextures[3] = {0};
float PhongCoefficients[3] = {10.0f, 25.0f, 40.0f};

static void specskin_close_images(void)
{
    int slot;

    if (Image != 0) {
        RwImageDestroy(Image);
    }
    for (slot = 0; slot < 3; slot++) {
        if (PhongTextures[slot] != 0) {
            RwTextureDestroy(PhongTextures[slot]);
        }
    }
}

static void *SpecularClose(void *arg0, int arg1, int arg2)
{
    if (--SpecularInstances == 0) {
        specskin_close_images();
    }
    return arg0;
}

static int CreatePhongImage(unsigned int arg0, float arg1)
{
    unsigned int col;
    unsigned int row;
    unsigned char *texel;
    float sx;
    float sy;
    float height;
    float shade;
    int level;
    unsigned char grey;

    texel = ImagePixels;
    for (row = 0; row < 128; row++) {
        for (col = 0; col < 128; col++) {
            sx = ((float)col / 127.0f) * 2.0f - 1.0f;
            sy = ((float)row / 127.0f) * 2.0f - 1.0f;
            if (1.0f - sx * sx - sy * sy > 0.0f) {
                height = 1.0f - sx * sx - sy * sy;
            } else {
                height = 0.0f;
            }
#ifdef GW_PLATFORM_GCN
            shade = powf(height, arg1 * 0.5f);
#endif
#ifdef GW_PLATFORM_PS2
            shade = powf(height, 0.5f * (2.0f + arg1));
#endif
            level = (int)(shade * 254.99f) + 1;
            grey = (level > 255) ? 255 : (unsigned char)level;
#ifdef GW_PLATFORM_GCN
            texel[0] = grey;
            texel[1] = grey;
            texel[2] = grey;
            texel[3] = 255;
            texel += 4;
#endif
#ifdef GW_PLATFORM_PS2
            texel[0] = grey;
            texel += 1;
#endif
        }
    }
    if (RwRasterSetFromImage(PhongTextures[arg0]->unk00, Image) == 0) {
        return 0;
    }
    return 1;
}

static int specskin_open_images(void)
{
    unsigned int slot;
    RWbarasterUnk00 *canvas;

    Image = RwImageCreate(128, 128, stkPhongDepth);
    if (Image == 0) {
        return 0;
    }
    (void)(Image->unk10 = stkPhongStride, Image);
    (void)(Image->unk14 = ImagePixels, Image);
    for (slot = 0; slot < 3; slot++) {
        canvas = RwRasterCreate(128, 128, stkPhongDepth, stkPhongRasterFlags);
        if (canvas == 0) {
            return 0;
        }
        PhongTextures[slot] = RwTextureCreate(canvas);
        if (PhongTextures[slot] == 0) {
            return 0;
        }
        (void)(PhongTextures[slot]->unk50 = (PhongTextures[slot]->unk50 & 0xFFFFFF00) | 2, PhongTextures[slot]);
        (void)(PhongTextures[slot]->unk50 = (PhongTextures[slot]->unk50 & 0xFFFF00FF) | stkPhongAddressing, PhongTextures[slot]);
    }
#ifdef GW_PLATFORM_PS2
    for (slot = 0; slot < 256; slot++) {
        stkGreyRamp[slot].unk00 = slot;
        stkGreyRamp[slot].unk01 = slot;
        stkGreyRamp[slot].unk02 = slot;
        stkGreyRamp[slot].unk03 = 255;
    }
    Image->unk18 = stkGreyRamp;
#endif
    for (slot = 0; slot < 3; slot++) {
        CreatePhongImage(slot, PhongCoefficients[slot]);
    }
    return 1;
}

static void *SpecularOpen(void *arg0, int arg1, int arg2)
{
    if (SpecularInstances++ == 0) {
        specskin_open_images();
    }
    return arg0;
}

static void *SpecularGeometryConstructor(void *arg0, int arg1, int arg2)
{
    ((RWrpspecularUnk00 *)((unsigned char *)arg0 + SpecularGeometryOffset))->unk00 = 0;
    ((RWrpspecularUnk00 *)((unsigned char *)arg0 + SpecularGeometryOffset))->unk04 = -1;
    return arg0;
}

static void *SpecularGeometryDestructor(void *arg0, int arg1, int arg2)
{
    RWrpspecularUnk00 *ext;

    ext = (RWrpspecularUnk00 *)((unsigned char *)arg0 + SpecularGeometryOffset);
    if (ext->unk00 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(ext->unk00);
    }
    return arg0;
}

static void *SpecularGeometryCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWrpspecularUnk00 *to;
    RWrpspecularUnk00 *from;

    to = (RWrpspecularUnk00 *)((unsigned char *)arg0 + SpecularGeometryOffset);
    from = (RWrpspecularUnk00 *)((unsigned char *)arg1 + SpecularGeometryOffset);
    if (to->unk00 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(to->unk00);
    }
    to->unk00 = from->unk00;
    to->unk04 = from->unk04;
    return arg0;
}

static void *SpecularMaterialConstructor(void *arg0, int arg1, int arg2)
{
    static const RWbaimageUnk01 whiteColor = {0xFF, 0xFF, 0xFF, 0xFF};

    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk08 = 0;
    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk0C = 0;
    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk00 = 0;
    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk04 = 0;
    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk1C = 0;
    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk20 = 0.0f;
    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk24 = whiteColor;
    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk28 = 0.0f;
    ((RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset))->unk2C = 0;
    return arg0;
}

static void *SpecularMaterialDestructor(void *arg0, int arg1, int arg2)
{
    return arg0;
}

static void *SpecularMaterialCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWrpspecularUnk01 *to;
    RWrpspecularUnk01 *from;

    to = (RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset);
    from = (RWrpspecularUnk01 *)((unsigned char *)arg1 + SpecularMaterialOffset);
    to->unk04 = from->unk04;
    to->unk00 = from->unk00;
    to->unk08 = from->unk08;
    to->unk20 = from->unk20;
    to->unk24 = from->unk24;
    to->unk2C = from->unk2C;
    return arg0;
}

static void *SpecularMaterialStreamWrite(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWrpspecularUnk01 *ext;
    int present;

    ext = (RWrpspecularUnk01 *)((unsigned char *)arg2 + SpecularMaterialOffset);
    present = ext->unk08 != 0;
    if (RwStreamWrite(arg0, &present, 4) == 0) {
        return 0;
    }
    if (present != 0) {
        if (RwTextureStreamWrite(ext->unk08, arg0) == 0) {
            return 0;
        }
    }
    return arg0;
}

static void *SpecularMaterialStreamRead(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWrpspecularUnk01 *ext;
    int present;
    unsigned int length;

    ext = (RWrpspecularUnk01 *)((unsigned char *)arg2 + SpecularMaterialOffset);
    if (RwStreamRead(arg0, &present, 4) != 4) {
        return 0;
    }
    if (present != 0) {
        if (RwStreamFindChunk(arg0, 6, &length, 0) == 0) {
            return 0;
        }
        ext->unk08 = RwTextureStreamRead(arg0);
        if (ext->unk08 == 0) {
            return 0;
        }
    }
    return arg0;
}

static int SpecularMaterialStreamGetSize(void *arg0, int arg1, int arg2)
{
    int total;
    RWrpspecularUnk01 *ext;

    total = 4;
    ext = (RWrpspecularUnk01 *)((unsigned char *)arg0 + SpecularMaterialOffset);
    if (ext->unk08 != 0) {
        total += 12 + RwTextureStreamGetSize(ext->unk08);
    }
    return total;
}

int RpSpecularPluginAttach(void)
{
    int streamed;

    if (RwEngineRegisterPlugin(0, 0xFF, SpecularOpen, SpecularClose) < 0) {
        return 0;
    }
    SpecularGeometryOffset = RpGeometryRegisterPlugin(8, 0x1FF, SpecularGeometryConstructor,
                                                      SpecularGeometryDestructor, SpecularGeometryCopy);
    if (SpecularGeometryOffset < 0) {
        return 0;
    }
    SpecularMaterialOffset = RpMaterialRegisterPlugin(0x30, 0x1FF, SpecularMaterialConstructor,
                                                      SpecularMaterialDestructor, SpecularMaterialCopy);
    if (SpecularMaterialOffset < 0) {
        return 0;
    }
#ifdef GW_PLATFORM_GCN
    streamed = RpMaterialRegisterPluginStream(0x1FF, SpecularMaterialStreamRead, SpecularMaterialStreamWrite,
                                              SpecularMaterialStreamGetSize);
#endif
#ifdef GW_PLATFORM_PS2
    streamed = RpMaterialRegisterPluginStream(0x1FF, SpecularMaterialStreamRead, 0, SpecularMaterialStreamGetSize);
#endif
    if (streamed < 0) {
        return 0;
    }
    return 1;
}
