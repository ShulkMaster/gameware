#ifndef GAMEWARE_BAMEMORY_H
#define GAMEWARE_BAMEMORY_H

#include "gameware/version.h"

typedef struct RWbamemoryUnk01 {
    struct RWbamemoryUnk01 *unk00;
    struct RWbamemoryUnk01 *unk04;
} RWbamemoryUnk01;

typedef struct RWbamemoryUnk00 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    int unk0C;
    RWbamemoryUnk01 unk10;
    unsigned int unk18;
    RWbamemoryUnk01 unk1C;
} RWbamemoryUnk00;

typedef struct RWbamemoryUnk03 {
    RWbamemoryUnk00 *unk00;
} RWbamemoryUnk03;

#ifdef GW_PLATFORM_GCN
enum {
    stkFreeListAlign = 4
};
#endif

#ifdef GW_PLATFORM_PS2
enum {
    stkFreeListAlign = 16
};
#endif

typedef void (*RWCBFree)(void *);
typedef void *(*RWCBCalloc)(unsigned int, unsigned int);
typedef RWbamemoryUnk00 *(*RWCBFreeListFree)(RWbamemoryUnk00 *, void *);
typedef void (*RWCBUsedBlock)(void *, void *);

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
typedef void *(*RWCBMalloc)(unsigned int, unsigned int);
typedef void *(*RWCBRealloc)(void *, unsigned int, unsigned int);
typedef void *(*RWCBFreeListAlloc)(RWbamemoryUnk00 *, unsigned int);
void _rwFreeListEnable(int arg0);
RWbamemoryUnk00 *RwFreeListCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3);
void *_rwFreeListAllocReal(RWbamemoryUnk00 *arg0, unsigned int arg1);
RWbamemoryUnk00 *_rwFreeListFreeReal(RWbamemoryUnk00 *arg0, void *arg1);
int RwFreeListPurge(RWbamemoryUnk00 *arg0);
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
typedef void *(*RWCBMalloc)(unsigned int);
typedef void *(*RWCBRealloc)(void *, unsigned int);
typedef void *(*RWCBFreeListAlloc)(RWbamemoryUnk00 *);
RWbamemoryUnk00 *RwFreeListCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2);
#endif

typedef struct RWbamemoryUnk02 {
    RWCBMalloc unk00;
    RWCBFree unk04;
    RWCBRealloc unk08;
    RWCBCalloc unk0C;
} RWbamemoryUnk02;

RWbamemoryUnk00 *RwFreeListCreateAndPreallocateSpace(unsigned int arg0, unsigned int arg1, unsigned int arg2,
                                                     unsigned int arg3, RWbamemoryUnk00 *arg4, unsigned int arg5);
int RwFreeListDestroy(RWbamemoryUnk00 *arg0);
RWbamemoryUnk00 *RwFreeListForAllUsed(RWbamemoryUnk00 *arg0, RWCBUsedBlock arg1, void *arg2);
int RwFreeListPurgeAllFreeLists(void);
int _rwMemoryOpen(RWbamemoryUnk02 *arg0);
void _rwMemoryClose(void);

#endif
