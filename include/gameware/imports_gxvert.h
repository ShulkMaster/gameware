#ifndef GAMEWARE_IMPORTS_GXVERT_H
#define GAMEWARE_IMPORTS_GXVERT_H

typedef union PPCWGPipe {
    unsigned char u8;
    unsigned short u16;
    unsigned int u32;
    unsigned long long u64;
    signed char s8;
    short s16;
    int s32;
    long long s64;
    float f32;
    double f64;
} PPCWGPipe;

volatile PPCWGPipe GXWGFifo : 0xCC008000;

static inline void GXPosition3f32(const float arg0, const float arg1, const float arg2)
{
    GXWGFifo.f32 = arg0;
    GXWGFifo.f32 = arg1;
    GXWGFifo.f32 = arg2;
}

static inline void GXColor4u8(const unsigned char arg0, const unsigned char arg1, const unsigned char arg2,
                              const unsigned char arg3)
{
    GXWGFifo.u8 = arg0;
    GXWGFifo.u8 = arg1;
    GXWGFifo.u8 = arg2;
    GXWGFifo.u8 = arg3;
}

static inline void GXTexCoord2f32(const float arg0, const float arg1)
{
    GXWGFifo.f32 = arg0;
    GXWGFifo.f32 = arg1;
}

static inline void GXPosition2s16(const short arg0, const short arg1)
{
    GXWGFifo.s16 = arg0;
    GXWGFifo.s16 = arg1;
}

#endif
