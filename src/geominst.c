#include "gameware/geominst.h"

float fmodf(float arg0, float arg1);

unsigned int rwGCNPosGetSize(RWvtxdescUnk00 *arg0)
{
    unsigned int comps;
    unsigned int bytes;
    unsigned int format;

    comps = arg0->unk04 & 1;
    if (comps == 1) {
        comps = 3;
    } else if (comps == 0) {
        comps = 2;
    }
    format = (arg0->unk04 >> 1) & 7;
    switch (format) {
    case 0:
    case 1:
        bytes = comps;
        break;
    case 2:
    case 3:
        bytes = comps * 2;
        break;
    case 4:
        bytes = comps * 4;
        break;
    default:
        bytes = 0;
        break;
    }
    return bytes;
}

unsigned int rwGCNNrmGetSize(RWvtxdescUnk00 *arg0)
{
    unsigned int bytes;
    unsigned int format;

    format = (arg0->unk04 >> 10) & 7;
    switch (format) {
    case 1:
        bytes = 3;
        break;
    case 3:
        bytes = 6;
        break;
    case 4:
        bytes = 12;
        break;
    default:
        bytes = 0;
        break;
    }
    return bytes;
}

unsigned int rwGCNClrGetSize(RWvtxdescUnk00 *arg0, unsigned char arg1)
{
    unsigned int bytes;
    unsigned int format;

    format = (arg0->unk04 >> (4 * arg1 + 14)) & 7;
    switch (format) {
    case 0:
    case 3:
        bytes = 2;
        break;
    case 1:
    case 4:
        bytes = 3;
        break;
    case 2:
    case 5:
        bytes = 4;
        break;
    default:
        bytes = 0;
        break;
    }
    return bytes;
}

unsigned int rwGCNTexGetSize(RWvtxdescUnk00 *arg0, unsigned char arg1)
{
    unsigned int bytes;
    unsigned int comps;
    unsigned int format;

    bytes = 0;
    switch (arg1) {
    case 0:
        comps = (arg0->unk04 >> 21) & 1;
        format = (arg0->unk04 >> 22) & 7;
        break;
    case 1:
        comps = arg0->unk08 & 1;
        format = (arg0->unk08 >> 1) & 7;
        break;
    case 2:
        comps = (arg0->unk08 >> 9) & 1;
        format = (arg0->unk08 >> 10) & 7;
        break;
    case 3:
        comps = (arg0->unk08 >> 18) & 1;
        format = (arg0->unk08 >> 19) & 7;
        break;
    case 4:
        comps = (arg0->unk08 >> 27) & 1;
        format = (arg0->unk08 >> 28) & 7;
        break;
    case 5:
        comps = (arg0->unk0C >> 5) & 1;
        format = (arg0->unk0C >> 6) & 7;
        break;
    case 6:
        comps = (arg0->unk0C >> 14) & 1;
        format = (arg0->unk0C >> 15) & 7;
        break;
    case 7:
        comps = (arg0->unk0C >> 23) & 1;
        format = (arg0->unk0C >> 24) & 7;
        break;
    default:
        return 0;
    }
    if (comps == 1) {
        comps = 2;
    } else if (comps == 0) {
        comps = 1;
    }
    switch (format) {
    case 0:
    case 1:
        bytes = comps;
        break;
    case 2:
    case 3:
        bytes = comps * 2;
        break;
    case 4:
        bytes = comps * 4;
        break;
    default:
        bytes = 0;
        break;
    }
    return bytes;
}

unsigned int _rwGCNVtxFmtInstPos3D(void *arg0, RWgeominstUnk00 *arg1, unsigned int arg2, float arg3, int arg4, unsigned int arg5,
                                   RWgeominstUnk00 *arg6)
{
    unsigned int bytes;
    float baseX;
    float baseY;
    float baseZ;
    unsigned char *u8Out;
    signed char *s8Out;
    unsigned short *u16Out;
    short *s16Out;
    RWgeominstUnk00 *f32Out;
    int u8At;
    int s8At;
    int u16At;
    int s16At;
    int f32At;

    bytes = 0;
    if (arg6 != 0) {
        baseX = arg6->unk00 - fmodf(arg6->unk00, 1.0f / arg3);
        baseY = arg6->unk04 - fmodf(arg6->unk04, 1.0f / arg3);
        baseZ = arg6->unk08 - fmodf(arg6->unk08, 1.0f / arg3);
    } else {
        baseX = 0.0f;
        baseY = 0.0f;
        baseZ = 0.0f;
    }
    switch (arg2) {
    case 0:
        if (arg5 == 0) {
            arg5 = 3;
        }
        u8Out = arg0;
        u8At = 0;
        while (u8At < arg4) {
            u8Out[0] = (int)(arg3 * (arg1->unk00 - baseX));
            u8Out[1] = (int)(arg3 * (arg1->unk04 - baseY));
            u8Out[2] = (int)(arg3 * (arg1->unk08 - baseZ));
            arg1 = arg1 + 1;
            u8Out = u8Out + arg5;
            u8At = u8At + 1;
        }
        bytes = 3 * arg4;
        break;
    case 1:
        if (arg5 == 0) {
            arg5 = 3;
        }
        s8Out = arg0;
        s8At = 0;
        while (s8At < arg4) {
            s8Out[0] = (int)(arg3 * (arg1->unk00 - baseX));
            s8Out[1] = (int)(arg3 * (arg1->unk04 - baseY));
            s8Out[2] = (int)(arg3 * (arg1->unk08 - baseZ));
            arg1 = arg1 + 1;
            s8Out = s8Out + arg5;
            s8At = s8At + 1;
        }
        bytes = 3 * arg4;
        break;
    case 2:
        if (arg5 == 0) {
            arg5 = 6;
        }
        u16Out = arg0;
        u16At = 0;
        while (u16At < arg4) {
            u16Out[0] = (int)(arg3 * (arg1->unk00 - baseX));
            (void)u16Out[0];
            u16Out[1] = (int)(arg3 * (arg1->unk04 - baseY));
            (void)u16Out[1];
            u16Out[2] = (int)(arg3 * (arg1->unk08 - baseZ));
            (void)u16Out[2];
            arg1 = arg1 + 1;
            u16Out = (void *)((char *)u16Out + arg5);
            u16At = u16At + 1;
        }
        bytes = 6 * arg4;
        break;
    case 3:
        if (arg5 == 0) {
            arg5 = 6;
        }
        s16Out = arg0;
        s16At = 0;
        while (s16At < arg4) {
            s16Out[0] = (int)(arg3 * (arg1->unk00 - baseX));
            (void)s16Out[0];
            s16Out[1] = (int)(arg3 * (arg1->unk04 - baseY));
            (void)s16Out[1];
            s16Out[2] = (int)(arg3 * (arg1->unk08 - baseZ));
            (void)s16Out[2];
            arg1 = arg1 + 1;
            s16Out = (void *)((char *)s16Out + arg5);
            s16At = s16At + 1;
        }
        bytes = 6 * arg4;
        break;
    case 4:
        if (arg5 == 0) {
            arg5 = 12;
        }
        f32Out = arg0;
        f32At = 0;
        while (f32At < arg4) {
            *f32Out = *arg1;
            (void)f32Out->unk00;
            (void)f32Out->unk04;
            (void)f32Out->unk08;
            arg1 = arg1 + 1;
            f32Out = (void *)((char *)f32Out + arg5);
            f32At = f32At + 1;
        }
        bytes = 12 * arg4;
        break;
    }
    return bytes;
}

unsigned int _rwGCNVtxFmtInstNrm(void *arg0, RWgeominstUnk00 *arg1, unsigned int arg2, int arg3, unsigned int arg4)
{
    short *s16Out;
    RWgeominstUnk00 *f32Out;
    signed char *s8Out;
    unsigned int bytes;
    float s8Scale;
    float s16Scale;
    int s8At;
    int s16At;
    int f32At;

    bytes = 0;
    switch (arg2) {
    case 0:
    case 2:
        break;
    case 1:
        s8Scale = 64.0f;
        if (arg4 == 0) {
            arg4 = 3;
        }
        s8Out = arg0;
        s8At = 0;
        while (s8At < arg3) {
            s8Out[0] = (int)(arg1->unk00 * s8Scale);
            s8Out[1] = (int)(arg1->unk04 * s8Scale);
            s8Out[2] = (int)(arg1->unk08 * s8Scale);
            arg1 = arg1 + 1;
            s8Out = s8Out + arg4;
            s8At = s8At + 1;
        }
        bytes = 3 * arg3;
        break;
    case 3:
        s16Scale = 16384.0f;
        if (arg4 == 0) {
            arg4 = 6;
        }
        s16Out = arg0;
        s16At = 0;
        while (s16At < arg3) {
            s16Out[0] = (int)(arg1->unk00 * s16Scale);
            s16Out[1] = (int)(arg1->unk04 * s16Scale);
            s16Out[2] = (int)(arg1->unk08 * s16Scale);
            arg1 = arg1 + 1;
            s16Out = (void *)((char *)s16Out + arg4);
            s16At = s16At + 1;
        }
        bytes = 6 * arg3;
        break;
    case 4:
        if (arg4 == 0) {
            arg4 = 12;
        }
        f32Out = arg0;
        f32At = 0;
        while (f32At < arg3) {
            *f32Out = *arg1;
            (void)f32Out->unk00;
            (void)f32Out->unk04;
            arg1 = arg1 + 1;
            f32Out = (void *)((char *)f32Out + arg4);
            f32At = f32At + 1;
        }
        bytes = 12 * arg3;
        break;
    }
    return bytes;
}

unsigned int _rwGCNVtxFmtInstNrmCmp(void *arg0, signed char *arg1, unsigned int arg2, int arg3, unsigned int arg4)
{
    short *s16Out;
    RWgeominstUnk00 *f32Out;
    signed char *s8Out;
    unsigned int bytes;
    float s8Scale;
    float s16Scale;
    int s8At;
    int s16At;
    int f32At;
    RWgeominstUnk00 s8Unpacked;
    RWgeominstUnk00 s16Unpacked;
    RWgeominstUnk00 f32Unpacked;

    bytes = 0;
    switch (arg2) {
    case 0:
    case 2:
        break;
    case 1:
        s8Scale = 64.0f;
        if (arg4 == 0) {
            arg4 = 3;
        }
        s8Out = arg0;
        s8At = 0;
        while (s8At < arg3) {
            s8Unpacked.unk00 = 0.0078125f * arg1[0];
            s8Unpacked.unk04 = 0.0078125f * arg1[1];
            s8Unpacked.unk08 = 0.0078125f * arg1[2];
            s8Out[0] = (int)(s8Unpacked.unk00 * s8Scale);
            s8Out[1] = (int)(s8Unpacked.unk04 * s8Scale);
            s8Out[2] = (int)(s8Unpacked.unk08 * s8Scale);
            arg1 = arg1 + 4;
            s8Out = s8Out + arg4;
            s8At = s8At + 1;
        }
        bytes = 3 * arg3;
        break;
    case 3:
        s16Scale = 16384.0f;
        if (arg4 == 0) {
            arg4 = 6;
        }
        s16Out = arg0;
        s16At = 0;
        while (s16At < arg3) {
            s16Unpacked.unk00 = 0.0078125f * arg1[0];
            s16Unpacked.unk04 = 0.0078125f * arg1[1];
            s16Unpacked.unk08 = 0.0078125f * arg1[2];
            s16Out[0] = (int)(s16Unpacked.unk00 * s16Scale);
            s16Out[1] = (int)(s16Unpacked.unk04 * s16Scale);
            s16Out[2] = (int)(s16Unpacked.unk08 * s16Scale);
            arg1 = arg1 + 4;
            s16Out = (void *)((char *)s16Out + arg4);
            s16At = s16At + 1;
        }
        bytes = 6 * arg3;
        break;
    case 4:
        if (arg4 == 0) {
            arg4 = 12;
        }
        f32Out = arg0;
        f32At = 0;
        while (f32At < arg3) {
            f32Unpacked.unk00 = 0.0078125f * arg1[0];
            f32Unpacked.unk04 = 0.0078125f * arg1[1];
            f32Unpacked.unk08 = 0.0078125f * arg1[2];
            *f32Out = f32Unpacked;
            (void)f32Out->unk00;
            (void)f32Out->unk04;
            arg1 = arg1 + 4;
            f32Out = (void *)((char *)f32Out + arg4);
            f32At = f32At + 1;
        }
        bytes = 12 * arg3;
        break;
    }
    return bytes;
}

unsigned int _rwGCNVtxFmtInstNBT(void *arg0, RWgeominstUnk00 *arg1, unsigned int arg2, int arg3, unsigned int arg4)
{
    short *s16Out;
    RWgeominstUnk00 *f32Out;
    signed char *s8Out;
    unsigned int bytes;
    float s8Scale;
    float s16Scale;
    int s8At;
    int s16At;
    int f32At;

    bytes = 0;
    switch (arg2) {
    case 0:
    case 2:
        break;
    case 1:
        s8Scale = 64.0f;
        if (arg4 == 0) {
            arg4 = 3;
        }
        s8Out = arg0;
        s8At = 0;
        while (s8At < arg3) {
            s8Out[0] = (int)(arg1->unk00 * s8Scale);
            s8Out[1] = (int)(arg1->unk04 * s8Scale);
            s8Out[2] = (int)(arg1->unk08 * s8Scale);
            arg1 = arg1 + 1;
            s8Out = s8Out + arg4;
            s8At = s8At + 1;
        }
        bytes = 3 * arg3;
        break;
    case 3:
        s16Scale = 16384.0f;
        if (arg4 == 0) {
            arg4 = 6;
        }
        s16Out = arg0;
        s16At = 0;
        while (s16At < arg3) {
            s16Out[0] = (int)(arg1->unk00 * s16Scale);
            s16Out[1] = (int)(arg1->unk04 * s16Scale);
            s16Out[2] = (int)(arg1->unk08 * s16Scale);
            arg1 = arg1 + 1;
            s16Out = (void *)((char *)s16Out + arg4);
            s16At = s16At + 1;
        }
        bytes = 6 * arg3;
        break;
    case 4:
        if (arg4 == 0) {
            arg4 = 12;
        }
        f32Out = arg0;
        f32At = 0;
        while (f32At < arg3) {
            *f32Out = *arg1;
            (void)f32Out->unk00;
            (void)f32Out->unk04;
            arg1 = arg1 + 1;
            f32Out = (void *)((char *)f32Out + arg4);
            f32At = f32At + 1;
        }
        bytes = 36 * arg3;
        break;
    }
    return bytes;
}

unsigned int _rwGCNVtxFmtInstNBTCmp(void *arg0, signed char *arg1, unsigned int arg2, int arg3, unsigned int arg4)
{
    short *s16Out;
    RWgeominstUnk00 *f32Out;
    signed char *s8Out;
    unsigned int bytes;
    float s8Scale;
    float s16Scale;
    int s8At;
    int s16At;
    int f32At;
    RWgeominstUnk00 s8Unpacked;
    RWgeominstUnk00 s16Unpacked;
    RWgeominstUnk00 f32Unpacked;

    bytes = 0;
    switch (arg2) {
    case 0:
    case 2:
        break;
    case 1:
        s8Scale = 64.0f;
        if (arg4 == 0) {
            arg4 = 3;
        }
        s8Out = arg0;
        s8At = 0;
        while (s8At < arg3) {
            s8Unpacked.unk00 = 0.0078125f * arg1[0];
            s8Unpacked.unk04 = 0.0078125f * arg1[1];
            s8Unpacked.unk08 = 0.0078125f * arg1[2];
            s8Out[0] = (int)(s8Unpacked.unk00 * s8Scale);
            s8Out[1] = (int)(s8Unpacked.unk04 * s8Scale);
            s8Out[2] = (int)(s8Unpacked.unk08 * s8Scale);
            arg1 = arg1 + 4;
            s8Out = s8Out + arg4;
            s8At = s8At + 1;
        }
        bytes = 3 * arg3;
        break;
    case 3:
        s16Scale = 16384.0f;
        if (arg4 == 0) {
            arg4 = 6;
        }
        s16Out = arg0;
        s16At = 0;
        while (s16At < arg3) {
            s16Unpacked.unk00 = 0.0078125f * arg1[0];
            s16Unpacked.unk04 = 0.0078125f * arg1[1];
            s16Unpacked.unk08 = 0.0078125f * arg1[2];
            s16Out[0] = (int)(s16Unpacked.unk00 * s16Scale);
            s16Out[1] = (int)(s16Unpacked.unk04 * s16Scale);
            s16Out[2] = (int)(s16Unpacked.unk08 * s16Scale);
            arg1 = arg1 + 4;
            s16Out = (void *)((char *)s16Out + arg4);
            s16At = s16At + 1;
        }
        bytes = 6 * arg3;
        break;
    case 4:
        if (arg4 == 0) {
            arg4 = 12;
        }
        f32Out = arg0;
        f32At = 0;
        while (f32At < arg3) {
            f32Unpacked.unk00 = 0.0078125f * arg1[0];
            f32Unpacked.unk04 = 0.0078125f * arg1[1];
            f32Unpacked.unk08 = 0.0078125f * arg1[2];
            *f32Out = f32Unpacked;
            (void)f32Out->unk00;
            (void)f32Out->unk04;
            arg1 = arg1 + 4;
            f32Out = (void *)((char *)f32Out + arg4);
            f32At = f32At + 1;
        }
        bytes = 36 * arg3;
        break;
    }
    return bytes;
}

unsigned int _rwGCNVtxFmtInstClr(void *arg0, RWgeominstUnk02 *arg1, unsigned int arg2, int arg3, unsigned int arg4)
{
    unsigned int bytes;
    unsigned short *rgb565Out;
    unsigned char *rgb8Out;
    unsigned short *rgba4Out;
    unsigned char *rgba6Out;
    RWgeominstUnk02 *rgba8Out;
    int rgb565At;
    int rgb8At;
    int rgba4At;
    int rgba6At;
    int rgba8At;

    bytes = 0;
    switch (arg2) {
    case 0:
        if (arg4 == 0) {
            arg4 = 2;
        }
        rgb565Out = arg0;
        rgb565At = 0;
        while (rgb565At < arg3) {
            *rgb565Out = ((unsigned short)arg1->unk02 >> 3 & 0x1F) |
                         (((unsigned short)arg1->unk00 << 8) & 0xF800 | ((unsigned short)arg1->unk01 << 3) & 0x7E0);
            arg1 = arg1 + 1;
            rgb565Out = (void *)((char *)rgb565Out + arg4);
            rgb565At = rgb565At + 1;
        }
        bytes = 2 * arg3;
        break;
    case 1:
        if (arg4 == 0) {
            arg4 = 3;
        }
        rgb8Out = arg0;
        rgb8At = 0;
        while (rgb8At < arg3) {
            rgb8Out[0] = arg1->unk00;
            rgb8Out[1] = arg1->unk01;
            rgb8Out[2] = arg1->unk02;
            arg1 = arg1 + 1;
            rgb8Out = rgb8Out + arg4;
            rgb8At = rgb8At + 1;
        }
        bytes = 3 * arg3;
        break;
    case 3:
        if (arg4 == 0) {
            arg4 = 2;
        }
        rgba4Out = arg0;
        rgba4At = 0;
        while (rgba4At < arg3) {
            *rgba4Out = ((unsigned short)arg1->unk03 >> 4 & 0xF) |
                        ((arg1->unk02 & 0xF0) | (((unsigned short)arg1->unk00 << 8) & 0xF000 |
                                                 ((unsigned short)arg1->unk01 << 4) & 0xF00));
            arg1 = arg1 + 1;
            rgba4Out = (void *)((char *)rgba4Out + arg4);
            rgba4At = rgba4At + 1;
        }
        bytes = 2 * arg3;
        break;
    case 4:
        if (arg4 == 0) {
            arg4 = 3;
        }
        rgba6Out = arg0;
        rgba6At = 0;
        while (rgba6At < arg3) {
            rgba6Out[0] = (arg1->unk00 & 0xFC) | (arg1->unk01 >> 6 & 0x3);
            rgba6Out[1] = (arg1->unk01 << 2 & 0xF0) | (arg1->unk02 >> 4 & 0xF);
            rgba6Out[2] = (arg1->unk02 << 4 & 0xC0) | (arg1->unk03 >> 2 & 0x3F);
            arg1 = arg1 + 1;
            rgba6Out = rgba6Out + arg4;
            rgba6At = rgba6At + 1;
        }
        bytes = 3 * arg3;
        break;
    case 2:
    case 5:
        if (arg4 == 0) {
            arg4 = 4;
        }
        rgba8Out = arg0;
        rgba8At = 0;
        while (rgba8At < arg3) {
            *rgba8Out = *arg1;
            arg1 = arg1 + 1;
            rgba8Out = (void *)((char *)rgba8Out + arg4);
            rgba8At = rgba8At + 1;
        }
        bytes = 4 * arg3;
        break;
    }
    return bytes;
}

unsigned int _rwGCNVtxFmtInstTex(void *arg0, RWgeominstUnk01 *arg1, unsigned int arg2, float arg3, int arg4, unsigned int arg5)
{
    unsigned short *u16Out;
    short *s16Out;
    RWgeominstUnk01 *f32Out;
    unsigned int bytes;
    unsigned char *u8Out;
    signed char *s8Out;
    int u8At;
    int s8At;
    int u16At;
    int s16At;
    int f32At;

    bytes = 0;
    switch (arg2) {
    case 0:
        if (arg5 == 0) {
            arg5 = 2;
        }
        u8Out = arg0;
        u8At = 0;
        while (u8At < arg4) {
            u8Out[0] = (int)(arg1->unk00 * arg3);
            u8Out[1] = (int)(arg1->unk04 * arg3);
            arg1 = arg1 + 1;
            u8Out = u8Out + arg5;
            u8At = u8At + 1;
        }
        bytes = 2 * arg4;
        break;
    case 1:
        if (arg5 == 0) {
            arg5 = 2;
        }
        s8Out = arg0;
        s8At = 0;
        while (s8At < arg4) {
            s8Out[0] = (int)(arg1->unk00 * arg3);
            s8Out[1] = (int)(arg1->unk04 * arg3);
            arg1 = arg1 + 1;
            s8Out = s8Out + arg5;
            s8At = s8At + 1;
        }
        bytes = 2 * arg4;
        break;
    case 2:
        if (arg5 == 0) {
            arg5 = 4;
        }
        u16Out = arg0;
        u16At = 0;
        while (u16At < arg4) {
            u16Out[0] = (int)(arg1->unk00 * arg3);
            u16Out[1] = (int)(arg1->unk04 * arg3);
            arg1 = arg1 + 1;
            u16Out = (void *)((char *)u16Out + arg5);
            u16At = u16At + 1;
        }
        bytes = 4 * arg4;
        break;
    case 3:
        if (arg5 == 0) {
            arg5 = 4;
        }
        s16Out = arg0;
        s16At = 0;
        while (s16At < arg4) {
            s16Out[0] = (int)(arg1->unk00 * arg3);
            s16Out[1] = (int)(arg1->unk04 * arg3);
            arg1 = arg1 + 1;
            s16Out = (void *)((char *)s16Out + arg5);
            s16At = s16At + 1;
        }
        bytes = 4 * arg4;
        break;
    case 4:
        if (arg5 == 0) {
            arg5 = 8;
        }
        f32Out = arg0;
        f32At = 0;
        while (f32At < arg4) {
            *f32Out = *arg1;
            (void)f32Out->unk00;
            arg1 = arg1 + 1;
            f32Out = (void *)((char *)f32Out + arg5);
            f32At = f32At + 1;
        }
        bytes = 8 * arg4;
        break;
    }
    return bytes;
}
