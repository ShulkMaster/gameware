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

int _rwStreamReadChunkHeader(void *arg0, unsigned int *arg1, unsigned int *arg2, unsigned int *arg3,
                             unsigned int *arg4);
void *_rwStreamWriteVersionedChunkHeader(void *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                                         unsigned int arg4);
int RwStreamFindChunk(void *arg0, unsigned int arg1, unsigned int *arg2, unsigned int *arg3);

#endif
