#ifndef GAMEWARE_BAMEMORY_H
#define GAMEWARE_BAMEMORY_H

#include "gameware/version.h"

typedef struct RWbamemoryUnk00 {
    unsigned char unk00[0x24];
} RWbamemoryUnk00;

typedef void (*RWCBFree)(void *);
typedef void *(*RWCBCalloc)(unsigned int, unsigned int);
typedef RWbamemoryUnk00 *(*RWCBFreeListFree)(RWbamemoryUnk00 *, void *);
typedef void (*RWCBUsedBlock)(void *, void *);

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
typedef void *(*RWCBMalloc)(unsigned int, unsigned int);
typedef void *(*RWCBRealloc)(void *, unsigned int, unsigned int);
typedef void *(*RWCBFreeListAlloc)(RWbamemoryUnk00 *, unsigned int);
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
typedef void *(*RWCBMalloc)(unsigned int);
typedef void *(*RWCBRealloc)(void *, unsigned int);
typedef void *(*RWCBFreeListAlloc)(RWbamemoryUnk00 *);
#endif

RWbamemoryUnk00 *RwFreeListCreateAndPreallocateSpace(unsigned int arg0, unsigned int arg1, unsigned int arg2,
                                                     unsigned int arg3, RWbamemoryUnk00 *arg4, unsigned int arg5);
int RwFreeListDestroy(RWbamemoryUnk00 *arg0);
RWbamemoryUnk00 *RwFreeListForAllUsed(RWbamemoryUnk00 *arg0, RWCBUsedBlock arg1, void *arg2);

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void *_rwFreeListAllocReal(RWbamemoryUnk00 *arg0, unsigned int arg1);
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWbamemoryUnk00 *RwFreeListCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2);
#endif

#endif
