#include "gameware/baresamp.h"
#include "gameware/version.h"

static void ImageResampleGetSpan(RWbaimageUnk00 *arg0, int arg1, int arg2, int arg3, float *arg4)
{
    float extent;
    unsigned char *texel;
    float weight;

    extent = (1.0f / 65536.0f) * (arg2 - arg1);
    texel = arg0->unk14 + (arg3 >> 16) * arg0->unk10 + (arg1 >> 16) * 4;
    if ((arg1 >> 16) == (arg2 >> 16)) {
        arg4[0] = (1.0f / 255.0f) * texel[0];
        arg4[1] = (1.0f / 255.0f) * texel[1];
        arg4[2] = (1.0f / 255.0f) * texel[2];
        arg4[3] = (1.0f / 255.0f) * texel[3];
        weight = (1.0f / 65536.0f) * (arg2 - arg1);
        arg4[0] *= weight;
        arg4[1] *= weight;
        arg4[2] *= weight;
        arg4[3] *= weight;
    } else {
        int edge;
        float sample[4];

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        edge = ((arg1 >> 16) + 1) * 0x10000;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        edge = 65536.0f * ((arg1 >> 16) + 1);
#endif
        arg4[0] = (1.0f / 255.0f) * texel[0];
        arg4[1] = (1.0f / 255.0f) * texel[1];
        arg4[2] = (1.0f / 255.0f) * texel[2];
        arg4[3] = (1.0f / 255.0f) * texel[3];
        weight = (1.0f / 65536.0f) * (edge - arg1);
        arg4[0] *= weight;
        arg4[1] *= weight;
        arg4[2] *= weight;
        arg4[3] *= weight;
        texel += 4;
        for (; (edge >> 16) != (arg2 >> 16); edge = edge + 0x10000) {
            sample[0] = (1.0f / 255.0f) * texel[0];
            sample[1] = (1.0f / 255.0f) * texel[1];
            sample[2] = (1.0f / 255.0f) * texel[2];
            sample[3] = (1.0f / 255.0f) * texel[3];
            arg4[0] += sample[0];
            arg4[1] += sample[1];
            arg4[2] += sample[2];
            arg4[3] += sample[3];
            texel += 4;
        }
        sample[0] = (1.0f / 255.0f) * texel[0];
        sample[1] = (1.0f / 255.0f) * texel[1];
        sample[2] = (1.0f / 255.0f) * texel[2];
        sample[3] = (1.0f / 255.0f) * texel[3];
        weight = (1.0f / 65536.0f) * (arg2 - edge);
        sample[0] *= weight;
        sample[1] *= weight;
        sample[2] *= weight;
        sample[3] *= weight;
        arg4[0] += sample[0];
        arg4[1] += sample[1];
        arg4[2] += sample[2];
        arg4[3] += sample[3];
    }
    weight = 1.0f / extent;
    arg4[0] *= weight;
    arg4[1] *= weight;
    arg4[2] *= weight;
    arg4[3] *= weight;
}

static void ImageResampleGetAvgPixel(RWbaimageUnk00 *arg0, int arg1, int arg2, int arg3, int arg4, float *arg5)
{
    float weight;
    float extent;

    extent = (1.0f / 65536.0f) * (arg4 - arg3);
    if ((arg3 >> 16) == (arg4 >> 16)) {
        ImageResampleGetSpan(arg0, arg1, arg2, arg3, arg5);
        weight = (1.0f / 65536.0f) * (arg4 - arg3);
        arg5[0] *= weight;
        arg5[1] *= weight;
        arg5[2] *= weight;
        arg5[3] *= weight;
    } else {
        int edge;
        float sample[4];

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        edge = ((arg3 >> 16) + 1) * 0x10000;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        edge = 65536.0f * ((arg3 >> 16) + 1);
#endif
        ImageResampleGetSpan(arg0, arg1, arg2, arg3, arg5);
        weight = (1.0f / 65536.0f) * (edge - arg3);
        arg5[0] *= weight;
        arg5[1] *= weight;
        arg5[2] *= weight;
        arg5[3] *= weight;
        for (; (edge >> 16) != (arg4 >> 16); edge = edge + 0x10000) {
            ImageResampleGetSpan(arg0, arg1, arg2, edge, sample);
            arg5[0] = sample[0] + arg5[0];
            arg5[1] = sample[1] + arg5[1];
            arg5[2] = sample[2] + arg5[2];
            arg5[3] = sample[3] + arg5[3];
        }
        ImageResampleGetSpan(arg0, arg1, arg2, edge, sample);
        weight = (1.0f / 65536.0f) * (arg4 - edge);
        sample[0] *= weight;
        sample[1] *= weight;
        sample[2] *= weight;
        sample[3] *= weight;
        arg5[0] += sample[0];
        arg5[1] += sample[1];
        arg5[2] += sample[2];
        arg5[3] += sample[3];
    }
    weight = 1.0f / extent;
    arg5[0] *= weight;
    arg5[1] *= weight;
    arg5[2] *= weight;
    arg5[3] *= weight;
}

RWbaimageUnk00 *RwImageResample(RWbaimageUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    int col;
    int line;
    int u;
    int stepU;
    int v;
    int stepV;
    unsigned char *strip;
    int cols;
    int inCols;
    int rows;
    int inRows;
    int level;
    float mean[4];

    cols = arg0->unk04;
    rows = arg0->unk08;
    inCols = arg1->unk04;
    inRows = arg1->unk08;
    arg0->unk00 = arg0->unk00 | (arg1->unk00 & 2);
    stepU = 65536.0f * ((float)inCols / cols);
    stepV = 65536.0f * ((float)inRows / rows);
    v = 0;
    line = 0;
    while (line < rows) {
        strip = &arg0->unk14[arg0->unk10 * line];
        u = 0;
        col = 0;
        while (col < cols) {
            ImageResampleGetAvgPixel(arg1, u, u + stepU - 1, v, v + stepV - 1, mean);
            level = 0.5f + 255.0f * mean[0];
            (strip + 4 * col)[0] = level;
            level = 0.5f + 255.0f * mean[1];
            (strip + 4 * col)[1] = level;
            level = 0.5f + 255.0f * mean[2];
            (strip + 4 * col)[2] = level;
            level = 0.5f + 255.0f * mean[3];
            (strip + 4 * col)[3] = level;
            u = u + stepU;
            col++;
        }
        v = v + stepV;
        line++;
    }
    return arg0;
}

static inline void fn_dropImage(RWbaimageUnk00 *arg0)
{
    RwImageFreePixels(arg0);
    RwImageDestroy(arg0);
}

RWbaimageUnk00 *RwImageCreateResample(RWbaimageUnk00 *arg0, int arg1, int arg2)
{
    RWbaimageUnk00 *made;
    RWbaimageUnk00 *wide;

    made = RwImageCreate(arg1, arg2, 32);
    if (made == 0) {
        return 0;
    }
    if (RwImageAllocatePixels(made) == 0) {
        RwImageDestroy(made);
        return 0;
    }
    if (arg0->unk0C != 32) {
        wide = RwImageCreate(arg0->unk04, arg0->unk08, 32);
        if (wide == 0) {
            fn_dropImage(made);
            return 0;
        }
        if (RwImageAllocatePixels(wide) == 0) {
            RwImageDestroy(wide);
            fn_dropImage(made);
            return 0;
        }
        RwImageCopy(wide, arg0);
        if (RwImageResample(made, wide) == 0) {
            fn_dropImage(wide);
            fn_dropImage(made);
            return 0;
        }
        fn_dropImage(wide);
    } else if (RwImageResample(made, arg0) == 0) {
        fn_dropImage(made);
        return 0;
    }
    return made;
}
