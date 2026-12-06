#include "gameware/babinary.h"
#include "gameware/bastream.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

void *memcpy(void *arg0, const void *arg1, unsigned int arg2);
unsigned int RwStreamRead(RWbastreamUnk02 *arg0, void *arg1, unsigned int arg2);
RWbastreamUnk02 *RwStreamWrite(RWbastreamUnk02 *arg0, const void *arg1, unsigned int arg2);
void *RwMemLittleEndian32(void *arg0, unsigned int arg1);
void *RwMemNative32(void *arg0, unsigned int arg1);

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static int ChunkIsComplex(const RWbabinaryUnk00 *arg0)
{
    int nested;

    nested = 0;
    switch (arg0->unk00) {
    case 0x1:
        nested = 0;
        break;
    case 0x2:
        nested = 0;
        break;
    case 0x3:
        nested = 0;
        break;
    case 0x5:
        nested = 1;
        break;
    case 0x6:
        nested = 1;
        break;
    case 0x7:
        nested = 1;
        break;
    case 0x8:
        nested = 1;
        break;
    case 0x9:
        nested = 1;
        break;
    case 0xA:
        nested = 1;
        break;
    case 0xB:
        nested = 1;
        break;
    case 0xD:
        nested = 0;
        break;
    case 0xE:
        nested = 1;
        break;
    case 0xF:
        nested = 1;
        break;
    case 0x10:
        nested = 1;
        break;
    case 0x12:
        nested = 1;
        break;
    case 0x13:
        nested = 0;
        break;
    case 0x14:
        nested = 1;
        break;
    case 0x1A:
        nested = 1;
        break;
    default:
        nested = 0;
        break;
    }
    return nested;
}
#endif

int _rwStreamReadChunkHeader(void *arg0, unsigned int *arg1, unsigned int *arg2, unsigned int *arg3,
                             unsigned int *arg4)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbabinaryUnk00 decoded;
#endif
    RWbabinaryUnk01 wire;
    int full = RwStreamRead(arg0, &wire, sizeof(wire)) == sizeof(wire);

    if (full == 0) {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000001A);
        RwErrorSet(&err);
        return 0;
    }
#ifdef GW_PLATFORM_GCN
    RwMemNative32(&wire, sizeof(wire));
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    decoded.unk00 = wire.unk00;
    decoded.unk04 = wire.unk04;
    if ((wire.unk08 & 0xFFFF0000) == 0) {
        decoded.unk08 = wire.unk08 << 8;
        decoded.unk0C = 0;
    } else {
        decoded.unk08 = (0x30000 + ((wire.unk08 >> 14) & 0x3FF00)) | ((wire.unk08 >> 16) & 0x3F);
        decoded.unk0C = wire.unk08 & 0xFFFF;
    }
    decoded.unk10 = ChunkIsComplex(&decoded);
    if (arg1 != 0) {
        *arg1 = decoded.unk00;
    }
    if (arg2 != 0) {
        *arg2 = decoded.unk04;
    }
    if (arg4 != 0) {
        *arg4 = decoded.unk0C;
    }
    if (arg3 != 0) {
        *arg3 = decoded.unk08;
    }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    if (arg1 != 0) {
        *arg1 = wire.unk00;
    }
    if (arg2 != 0) {
        *arg2 = wire.unk04;
    }
    if ((wire.unk08 & 0xFFFF0000) == 0) {
        if (arg3) {
            *arg3 = wire.unk08 << 8;
        }
        if (arg4) {
            *arg4 = 0;
        }
    } else {
        if (arg3) {
            *arg3 = (0x30000 + ((wire.unk08 >> 14) & 0x3FF00)) | ((wire.unk08 >> 16) & 0x3F);
        }
        if (arg4) {
            *arg4 = wire.unk08 & 0xFFFF;
        }
    }
#endif
    return 1;
}

void *_rwStreamWriteVersionedChunkHeader(void *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                                         unsigned int arg4)
{
    void *written;
    RWbabinaryUnk01 wire;

    wire.unk00 = arg1;
    wire.unk04 = arg2;
    wire.unk08 = (arg4 & 0xFFFF) | ((((arg3 - 0x30000) & 0x3FF00) << 14) | ((arg3 & 0x3F) << 16));
    RwMemLittleEndian32(&wire, sizeof(wire));
    written = RwStreamWrite(arg0, &wire, sizeof(wire));
    return written;
}

int RwStreamFindChunk(void *arg0, unsigned int arg1, unsigned int *arg2, unsigned int *arg3)
{
    unsigned int id;
    unsigned int payload;
    unsigned int stamp;

    while (_rwStreamReadChunkHeader(arg0, &id, &payload, &stamp, 0) != 0) {
        if (id == arg1) {
            if (stamp < stkStreamOldest) {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(0x80000004);
                RwErrorSet(&err);
                return 0;
            }
            if (stamp > stkStreamNewest) {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(0x80000004);
                RwErrorSet(&err);
                return 0;
            }
            stamp < 0x35000;
            if (arg2 != 0) {
                *arg2 = payload;
            }
            if (arg3 != 0) {
                *arg3 = stamp;
            }
            return 1;
        }
        if (RwStreamSkip(arg0, payload) == 0) {
            return 0;
        }
    }
    return 0;
}

void *RwMemLittleEndian32(void *arg0, unsigned int arg1)
{
    unsigned int *word = arg0;

    arg1 /= sizeof(word[0]);
    while (arg1 != 0) {
        word[0] = (word[0] << 24) | (((word[0] << 8) & 0xFF0000UL) | ((word[0] >> 24) | ((word[0] >> 8) & 0xFF00UL)));
        word++;
        arg1--;
    }
    return arg0;
}

void *RwMemLittleEndian16(void *arg0, unsigned int arg1)
{
    unsigned short *half = arg0;

    arg1 /= sizeof(half[0]);
    while (arg1 != 0) {
        half[0] = (half[0] >> 8) | (half[0] << 8);
        half++;
        arg1--;
    }
    return arg0;
}

void *RwMemNative32(void *arg0, unsigned int arg1)
{
    unsigned int *word = arg0;

    arg1 /= sizeof(word[0]);
    while (arg1 != 0) {
        word[0] = (word[0] << 24) | (((word[0] << 8) & 0xFF0000UL) | ((word[0] >> 24) | ((word[0] >> 8) & 0xFF00UL)));
        word++;
        arg1--;
    }
    return arg0;
}

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void *RwMemFloat32ToReal(void *arg0, unsigned int arg1)
{
    float *real = arg0;

    arg1 /= sizeof(real[0]);
    while (arg1 != 0) {
        real++;
        arg1--;
    }
    return arg0;
}
#endif

void *RwStreamWriteReal(void *arg0, const float *arg1, unsigned int arg2)
{
    unsigned int step;
    unsigned char swapped[0x100];

    while (arg2 != 0) {
        step = arg2 >= sizeof(swapped) ? sizeof(swapped) : arg2;
        memcpy(swapped, arg1, step);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        RwMemFloat32ToReal(swapped, step);
#endif
        RwMemLittleEndian32(swapped, step);
        if (RwStreamWrite(arg0, swapped, step) == 0) {
            return 0;
        }
        arg2 -= step;
        arg1 = (const float *)((const unsigned char *)arg1 + step);
    }
    return arg0;
}

void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2)
{
    unsigned int step;
    unsigned char swapped[0x100];

    while (arg2 != 0) {
        step = arg2 >= sizeof(swapped) ? sizeof(swapped) : arg2;
        memcpy(swapped, arg1, step);
        RwMemLittleEndian32(swapped, step);
        if (RwStreamWrite(arg0, swapped, step) == 0) {
            return 0;
        }
        arg2 -= step;
        arg1 = (const int *)((const unsigned char *)arg1 + step);
    }
    return arg0;
}

void *RwStreamReadReal(void *arg0, float *arg1, unsigned int arg2)
{
    if (RwStreamRead(arg0, arg1, arg2) == 0) {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000001A);
        RwErrorSet(&err);
        return 0;
    }
#ifdef GW_PLATFORM_GCN
    RwMemNative32(arg1, arg2);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RwMemFloat32ToReal(arg1, arg2);
#endif
    return arg0;
}

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2)
{
    if (RwStreamRead(arg0, arg1, arg2) == 0) {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000001A);
        RwErrorSet(&err);
        return 0;
    }
#ifdef GW_PLATFORM_GCN
    RwMemNative32(arg1, arg2);
#endif
    return arg0;
}
