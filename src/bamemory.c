#include "gameware/bamemory.h"
#include "gameware/badevice.h"
#include "gameware/version.h"

void *malloc(unsigned int arg0);
void free(void *arg0);
void *realloc(void *arg0, unsigned int arg1);
void *calloc(unsigned int arg0, unsigned int arg1);
void *memset(void *arg0, int arg1, unsigned int arg2);
void *memcpy(void *arg0, const void *arg1, unsigned int arg2);

#ifdef GW_PLATFORM_GCN
enum {
    stkBlockAlign = 32
};
#endif

#ifdef GW_PLATFORM_PS2
enum {
    stkBlockAlign = 16
};
#endif

static int FreeListsEnabled = 1;
static RWbamemoryUnk01 _freeListList;
static RWbamemoryUnk00 *_masterFreeListPtr;
static int _freeListModuleOpen;
static RWbamemoryUnk00 _masterFreeList;

static RWbamemoryUnk00 *FreeListCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                                       RWbamemoryUnk00 *arg4, unsigned int arg5);
static void _RwFreeListFree(RWbamemoryUnk00 *arg0);

static inline void fn_listInit(RWbamemoryUnk01 *arg0)
{
    (void)(arg0->unk00 = arg0, arg0->unk04 = arg0);
}

static inline void fn_linkClear(RWbamemoryUnk01 *arg0)
{
    (void)(arg0->unk04 = 0, arg0->unk00 = 0);
}

static inline void fn_linkRemove(RWbamemoryUnk01 *arg0)
{
    (void)(arg0->unk04->unk00 = arg0->unk00, arg0->unk00->unk04 = arg0->unk04);
}

static inline void fn_linkAdd(RWbamemoryUnk01 *arg0, RWbamemoryUnk01 *arg1)
{
    (void)(arg1->unk00 = arg0->unk00, arg1->unk04 = arg0, arg0->unk00->unk04 = arg1, arg0->unk00 = arg1);
}

static inline void fn_detach(RWbamemoryUnk00 *arg0)
{
    (void)(arg0->unk1C.unk04->unk00 = arg0->unk1C.unk00, arg0->unk1C.unk00->unk04 = arg0->unk1C.unk04);
}

void _rwFreeListEnable(int arg0)
{
    FreeListsEnabled = arg0;
}

static int _rwFreeListModuleOpen(void)
{
    fn_listInit(&_freeListList);
    _freeListModuleOpen = 1;
    _masterFreeListPtr = FreeListCreate(sizeof(RWbamemoryUnk00), 16, stkBlockAlign, 0, &_masterFreeList, 0x40000);
    if (_masterFreeListPtr == 0) {
        _freeListModuleOpen = 0;
        return 0;
    }
    (void)(_masterFreeListPtr->unk1C.unk04->unk00 = _masterFreeListPtr->unk1C.unk00,
           _masterFreeListPtr->unk1C.unk00->unk04 = _masterFreeListPtr->unk1C.unk04);
    return 1;
}

static void _rwFreeListModuleClose(void)
{
    RWbamemoryUnk01 *walk;
    RWbamemoryUnk01 *head;
    RWbamemoryUnk00 *list;

    walk = _freeListList.unk00;
    head = &_freeListList;
    while (walk != head) {
        list = (RWbamemoryUnk00 *)((unsigned char *)walk - 0x1C);
        RwFreeListDestroy(list);
        walk = _freeListList.unk00;
        head = &_freeListList;
    }
    RwFreeListDestroy(_masterFreeListPtr);
    _masterFreeListPtr = 0;
    _freeListModuleOpen = 0;
}

static RWbamemoryUnk00 *FreeListCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3,
                                       RWbamemoryUnk00 *arg4, unsigned int arg5)
{
    unsigned int stride;
    unsigned int bytes;
    unsigned char *block;
    RWbamemoryUnk01 *walk;

    if (FreeListsEnabled == 0) {
        arg3 = 0;
    }
    if (arg2 == 0) {
        arg2 = stkBlockAlign;
    }
    if (arg4 == 0) {
        if (_masterFreeListPtr != 0) {
            arg4 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(_masterFreeListPtr, arg5 & 0xFF0000);
        } else {
            arg4 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(sizeof(RWbamemoryUnk00),
                                                                                     arg5 & 0xFF0000);
        }
        if (arg4 == 0) {
            return 0;
        }
        arg4->unk18 = 2;
    } else {
        arg4->unk18 = 3;
    }
    stride = (arg2 - 1 + arg0) & ~(arg2 - 1);
    bytes = (arg1 + 7) & ~7;
    bytes >>= 3;
    arg4->unk00 = stride;
    arg4->unk04 = arg1;
    arg4->unk0C = arg2;
    arg4->unk08 = bytes;
    fn_listInit(&arg4->unk10);
    for (; arg3 != 0; arg3--) {
        block = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes + 8 + arg1 * stride + arg2 - 1,
                                                                                   arg5);
        if (block == 0) {
            _RwFreeListFree(arg4);
            return 0;
        }
        walk = (RWbamemoryUnk01 *)block;
        fn_linkClear(walk);
        fn_linkAdd(&arg4->unk10, walk);
        memset(block + 8, 0, bytes);
    }
    fn_linkAdd(&_freeListList, &arg4->unk1C);
    return arg4;
}

RWbamemoryUnk00 *RwFreeListCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    return FreeListCreate(arg0, arg1, arg2, 1, 0, arg3);
}

RWbamemoryUnk00 *RwFreeListCreateAndPreallocateSpace(unsigned int arg0, unsigned int arg1, unsigned int arg2,
                                                     unsigned int arg3, RWbamemoryUnk00 *arg4, unsigned int arg5)
{
    return FreeListCreate(arg0, arg1, arg2, arg3, arg4, arg5);
}

static void _RwFreeListFree(RWbamemoryUnk00 *arg0)
{
    RWbamemoryUnk01 *walk;
    RWbamemoryUnk01 *head;

    walk = arg0->unk10.unk00;
    head = &arg0->unk10;
    while (walk != head) {
        fn_linkRemove(walk);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(walk);
        walk = arg0->unk10.unk00;
        head = &arg0->unk10;
    }
    if ((arg0->unk18 & 1) == 0) {
        if (_masterFreeListPtr == arg0 || _masterFreeListPtr == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
        } else {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(_masterFreeListPtr, arg0);
        }
    }
}

int RwFreeListDestroy(RWbamemoryUnk00 *arg0)
{
    fn_detach(arg0);
    _RwFreeListFree(arg0);
    return 1;
}

void *_rwFreeListAllocReal(RWbamemoryUnk00 *arg0, unsigned int arg1)
{
    unsigned int at;
    unsigned char *found;
    unsigned char *bits;
    RWbamemoryUnk01 *walk;
    unsigned int bit;
    unsigned int bytes;
    RWbamemoryUnk01 *head;
    RWbamemoryUnk01 *added;
    unsigned int left;
    void *block;
    unsigned char *start;
    unsigned char *first;
    unsigned char byte;
    unsigned char probe;

    found = 0;
    bytes = arg0->unk08;
    walk = arg0->unk10.unk00;
    head = &arg0->unk10;
    while (walk != head && found == 0) {
        bits = (unsigned char *)walk + 8;
        left = arg0->unk04;
        for (at = 0; at < bytes; at++) {
            byte = bits[at];
            if (byte != 0xFF) {
                for (bit = 0; bit < 8 && left != 0; bit++, left--) {
                    probe = 0x80 >> bit;
                    if ((byte & probe) == 0) {
                        bits[at] = probe | bits[at];
                        start = (unsigned char *)walk + bytes + arg0->unk0C + 7;
                        start = (unsigned char *)((unsigned int)start & ~(arg0->unk0C - 1));
                        found = start + arg0->unk00 * ((at << 3) + bit);
                        break;
                    }
                }
            } else {
                left -= 8;
            }
            if (found != 0) {
                break;
            }
        }
        walk = walk->unk00;
    }
    if (found == 0) {
        block = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(
            bytes + 8 + arg0->unk04 * arg0->unk00 + arg0->unk0C - 1, arg1);
        if (block == 0) {
            return 0;
        }
        memset((unsigned char *)block + 8, 0, bytes);
        added = block;
        fn_linkAdd(&arg0->unk10, added);
        ((unsigned char *)block)[8] = 0x80;
        first = (unsigned char *)block + bytes + arg0->unk0C + 7;
        first = (unsigned char *)((unsigned int)first & ~(arg0->unk0C - 1));
        found = first;
    }
    return found;
}

static int FreeListBlockIsEmpty(unsigned char *arg0, unsigned int arg1)
{
    unsigned int at;
    unsigned int acc;

    acc = 0;
    for (at = 0; at < arg1; at++) {
        acc += arg0[at];
    }
    return acc == 0;
}

RWbamemoryUnk00 *_rwFreeListFreeReal(RWbamemoryUnk00 *arg0, void *arg1)
{
    unsigned int bytes;
    RWbamemoryUnk01 *walk;
    unsigned char *start;
    RWbamemoryUnk01 *head;
    unsigned char *bits;
    unsigned int slot;
    unsigned int at;
    unsigned char probe;

    bytes = arg0->unk08;
    walk = arg0->unk10.unk00;
    head = &arg0->unk10;
    while (walk != head) {
        start = (unsigned char *)walk + bytes + 8;
        if ((unsigned char *)arg1 >= start) {
            if ((unsigned char *)arg1 <= start + arg0->unk04 * arg0->unk00) {
                slot = ((unsigned char *)arg1 - start) / arg0->unk00;
                at = slot >> 3;
                probe = 0x80 >> (slot - (at << 3));
                bits = (unsigned char *)walk + 8;
                bits[at] &= (unsigned char)~probe;
                if ((arg0->unk18 & 2) != 0 && FreeListBlockIsEmpty(bits, bytes) != 0) {
                    fn_linkRemove(walk);
                    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(walk);
                }
                return arg0;
            }
        }
        walk = walk->unk00;
    }
    return 0;
}

int RwFreeListPurge(RWbamemoryUnk00 *arg0)
{
    unsigned int bytes;
    RWbamemoryUnk01 *walk;
    RWbamemoryUnk01 *after;
    RWbamemoryUnk01 *head;
    int dropped;
    unsigned char *bits;

    dropped = 0;
    bytes = arg0->unk08;
    walk = arg0->unk10.unk00;
    head = &arg0->unk10;
    while (walk != head) {
        bits = (unsigned char *)walk + 8;
        fn_linkRemove(walk);
        after = walk->unk00;
        if (FreeListBlockIsEmpty(bits, bytes) != 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(walk);
            dropped++;
        } else {
            fn_linkAdd(&arg0->unk10, walk);
        }
        walk = after;
    }
    return dropped * arg0->unk00;
}

RWbamemoryUnk00 *RwFreeListForAllUsed(RWbamemoryUnk00 *arg0, RWCBUsedBlock arg1, void *arg2)
{
    unsigned int bytes;
    RWbamemoryUnk01 *walk;
    RWbamemoryUnk01 *head;

    bytes = arg0->unk08;
    walk = arg0->unk10.unk00;
    head = &arg0->unk10;
    while (walk != head) {
        unsigned char *shadow;
        RWbamemoryUnk01 *after;
        unsigned char *bits;
        unsigned int at;
        unsigned int byte;
        unsigned int bit;
        unsigned char probe;
        unsigned char *start;
        unsigned char *item;

        bits = (unsigned char *)walk + 8;
        shadow = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x10000);
        if (shadow == 0) {
            return 0;
        }
        memcpy(shadow, bits, bytes);
        after = walk->unk00;
        for (at = 0; at < bytes; at++) {
            byte = shadow[at];
            if (byte != 0) {
                for (bit = 0; bit < 8; bit++) {
                    probe = 0x80 >> bit;
                    if ((byte & probe) != 0) {
                        start = (unsigned char *)walk + bytes + arg0->unk0C + 7;
                        start = (unsigned char *)((unsigned int)start & ~(arg0->unk0C - 1));
                        item = start + arg0->unk00 * ((at << 3) + bit);
                        arg1(item, arg2);
                    }
                }
            }
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(shadow);
        walk = after;
    }
    return arg0;
}

int RwFreeListPurgeAllFreeLists(void)
{
    int total;
    RWbamemoryUnk01 *walk;
    RWbamemoryUnk01 *head;
    RWbamemoryUnk00 *list;
    int gained;

    total = 0;
    walk = _freeListList.unk00;
    head = &_freeListList;
    while (walk != head) {
        list = (RWbamemoryUnk00 *)((unsigned char *)walk - 0x1C);
        gained = RwFreeListPurge(list);
        if (0 < gained) {
            total += gained;
        }
        walk = walk->unk00;
    }
    return total;
}

static void *HMalloc(unsigned int arg0, unsigned int arg1)
{
    return malloc(arg0);
}

static void *HRealloc(void *arg0, unsigned int arg1, unsigned int arg2)
{
    return realloc(arg0, arg1);
}

static void *HCalloc(unsigned int arg0, unsigned int arg1)
{
    return calloc(arg0, arg1);
}

int _rwMemoryOpen(RWbamemoryUnk02 *arg0)
{
    if (_rwFreeListModuleOpen() == 0) {
        return 0;
    }
    if (arg0 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00 = *arg0;
    } else {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00 = HMalloc;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04 = free;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08 = HRealloc;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk0C = HCalloc;
    }
    return 1;
}

void _rwMemoryClose(void)
{
    _rwFreeListModuleClose();
}
