#ifndef GAMEWARE_BABINARY_H
#define GAMEWARE_BABINARY_H

#include "gameware/version.h"

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
enum {
    stkStreamOldest = 0x34000,
    stkStreamNewest = GW_RW_VERSION_3_6_0_3
};
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
enum {
    stkStreamOldest = 0x31000,
    stkStreamNewest = GW_RW_VERSION_3_2_0_0
};
#endif

typedef struct RWbabinaryUnk00 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    int unk10;
} RWbabinaryUnk00;

typedef struct RWbabinaryUnk01 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
} RWbabinaryUnk01;

int _rwStreamReadChunkHeader(void *arg0, unsigned int *arg1, unsigned int *arg2, unsigned int *arg3,
                             unsigned int *arg4);
void *_rwStreamWriteVersionedChunkHeader(void *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                                         unsigned int arg4);
int RwStreamFindChunk(void *arg0, unsigned int arg1, unsigned int *arg2, unsigned int *arg3);
void *RwMemLittleEndian32(void *arg0, unsigned int arg1);
void *RwMemLittleEndian16(void *arg0, unsigned int arg1);
void *RwMemNative32(void *arg0, unsigned int arg1);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void *RwMemFloat32ToReal(void *arg0, unsigned int arg1);
#endif
void *RwStreamWriteReal(void *arg0, const float *arg1, unsigned int arg2);
void *RwStreamReadReal(void *arg0, float *arg1, unsigned int arg2);

#endif
