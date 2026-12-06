#include "gameware/bastream.h"
#include "gameware/badevice.h"
#include "gameware/bafsys.h"
#include "gameware/bamemory.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

void *memcpy(void *arg0, const void *arg1, unsigned int arg2);

typedef struct RWbastreamUnk07 {
    FILE *unk00;
} RWbastreamUnk07;

static RWbastreamUnk00 streamModule;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static unsigned int _rwStreamFreeListBlockSize = 0x10;
static unsigned int _rwStreamFreeListPreallocBlocks = 1;
static RWbamemoryUnk00 _rwStreamFreeList;
#endif

void *_rwStreamModuleOpen(void *arg0, int arg1, int arg2)
{
    streamModule.unk00 = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00 = RwFreeListCreateAndPreallocateSpace(
        sizeof(RWbastreamUnk02), _rwStreamFreeListBlockSize, 4, _rwStreamFreeListPreallocBlocks, &_rwStreamFreeList,
        0x40404);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00 =
        RwFreeListCreate(sizeof(RWbastreamUnk02), 10, 0);
#endif
    if (((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00 == 0) {
        return 0;
    }
    streamModule.unk04 += 1;
    return arg0;
}

void *_rwStreamModuleClose(void *arg0, int arg1, int arg2)
{
    if (((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00 != 0) {
        RwFreeListDestroy(((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00);
    }
    streamModule.unk04 -= 1;
    return arg0;
}

static RWbastreamUnk02 *StreamFileInitialize(RWbastreamUnk02 *arg0, void *arg1)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbastreamUnk07 view;

    view.unk00 = arg1;
    if (((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk28(view.unk00) == -1) {
        return 0;
    }
#endif
    arg0->unk0C.handle = arg1;
    return arg0;
}

static RWbastreamUnk02 *StreamFileNameInitialize(RWbastreamUnk02 *arg0, int arg1, void *arg2)
{
    RWbastreamUnk02 *result = 0;
    FILE *file = 0;
    const char *name = arg2;

    switch (arg1) {
    case 1:
        file = ((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk04(name, "rb");
        break;
    case 2:
        file = ((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk04(name, "wb");
        break;
    case 3:
        file = ((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk04(name, "ab");
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0xD);
        RwErrorSet(&err);
        break;
    }
    }
    if (file != 0) {
        arg0->unk0C.handle = file;
        result = arg0;
    } else {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000002, name);
        RwErrorSet(&err);
    }
    return result;
}

static RWbastreamUnk02 *StreamMemoryInitialize(RWbastreamUnk02 *arg0, int arg1, void *arg2)
{
    RWbastreamUnk02 *result = 0;
    RWbastreamUnk03 *block = arg2;

    switch (arg1) {
    case 1:
        arg0->unk0C.span.unk00 = 0;
        arg0->unk0C.span.unk04 = block->unk04;
        arg0->unk0C.span.unk08 = block->unk00;
        result = arg0;
        break;
    case 2:
        arg0->unk0C.span.unk00 = 0;
        arg0->unk0C.span.unk04 = 0;
        arg0->unk0C.span.unk08 = 0;
        result = arg0;
        break;
    case 3:
        arg0->unk0C.span.unk00 = block->unk04;
        arg0->unk0C.span.unk04 = block->unk04;
        arg0->unk0C.span.unk08 = block->unk00;
        result = arg0;
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0xD);
        RwErrorSet(&err);
        break;
    }
    }
    return result;
}

static RWbastreamUnk02 *StreamCustomInitialize(RWbastreamUnk02 *arg0, void *arg1)
{
    memcpy(&arg0->unk0C.hooks, arg1, sizeof(RWbastreamUnk04));
    return arg0;
}

RWbastreamUnk02 *_rwStreamInitialize(RWbastreamUnk02 *arg0, int arg1, int arg2, int arg3, void *arg4)
{
    RWbastreamUnk02 *ready = 0;

    if (arg0 == 0) {
        return ready;
    }
    arg0->unk00 = arg2;
    arg0->unk04 = arg3;
    arg0->unk20 = arg1;
    switch (arg2) {
    case 1:
        ready = StreamFileInitialize(arg0, arg4);
        break;
    case 2:
        ready = StreamFileNameInitialize(arg0, arg3, arg4);
        break;
    case 3:
        ready = StreamMemoryInitialize(arg0, arg3, arg4);
        break;
    case 4:
        ready = StreamCustomInitialize(arg0, arg4);
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0xE);
        RwErrorSet(&err);
        break;
    }
    }
    return ready;
}

unsigned int RwStreamRead(RWbastreamUnk02 *arg0, void *arg1, unsigned int arg2)
{
    switch (arg0->unk00) {
    case 2:
    case 1: {
        FILE *file;
        unsigned int got;

        file = arg0->unk0C.handle;
        got = ((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk0C(arg1, 1, arg2, file);

        if (got != arg2) {
            if (((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk1C(file) != 0) {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(5);
                RwErrorSet(&err);
            } else {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(0x8000001A);
                RwErrorSet(&err);
            }
        }
        return got;
    }
    case 3: {
        RWbastreamUnk05 *span = &arg0->unk0C.span;

        if (arg2 > span->unk04 - span->unk00) {
            RWbaerrUnk01 err;

            arg2 = span->unk04 - span->unk00;
            err.unk00 = 1;
            err.unk04 = _rwerror(5);
            RwErrorSet(&err);
        }
        memcpy(arg1, span->unk08 + span->unk00, arg2);
        span->unk00 = span->unk00 + arg2;
        return arg2;
    }
    case 4:
        return arg0->unk0C.hooks.unk04(arg0->unk0C.hooks.unk10, arg1, arg2);
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0xE);
        RwErrorSet(&err);
        return 0;
    }
    }
}

RWbastreamUnk02 *RwStreamWrite(RWbastreamUnk02 *arg0, const void *arg1, unsigned int arg2)
{
    switch (arg0->unk00) {
    case 1:
    case 2: {
        FILE *file;
        unsigned int put;

        file = arg0->unk0C.handle;
        put = ((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk10(arg1, 1, arg2, file);

        if (put != arg2) {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(0x8000001C);
            RwErrorSet(&err);
            return 0;
        }
        return arg0;
    }
    case 3: {
        RWbastreamUnk05 *span = &arg0->unk0C.span;

        if (span->unk08 == 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            span->unk08 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(0x200, 0x30404);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            span->unk08 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(0x200);
#endif
            if (span->unk08 == 0) {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(0x80000013, 0x200);
                RwErrorSet(&err);
                return 0;
            }
            span->unk04 = 0x200;
        }
        if (span->unk04 - span->unk00 < arg2) {
            unsigned char *grown;
            unsigned int size;

            if (0x200 > arg2) {
                size = span->unk04 + 0x200;
            } else {
                size = arg2 + span->unk04;
            }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(span->unk08, size, 0x1030404);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(span->unk08, size);
#endif
            if (grown == 0) {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(0x80000013, size - span->unk04);
                RwErrorSet(&err);
                return 0;
            }
            span->unk08 = grown;
            span->unk04 = size;
        }
        memcpy(span->unk08 + span->unk00, arg1, arg2);
        span->unk00 = span->unk00 + arg2;
        return arg0;
    }
    case 4:
        if (arg0->unk0C.hooks.unk08(arg0->unk0C.hooks.unk10, arg1, arg2) != 0) {
            return arg0;
        }
        return 0;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0xE);
        RwErrorSet(&err);
        return 0;
    }
    }
}

RWbastreamUnk02 *RwStreamSkip(RWbastreamUnk02 *arg0, unsigned int arg1)
{
    if (arg1 == 0) {
        return arg0;
    }
    switch (arg0->unk00) {
    case 2:
    case 1: {
        FILE *file;
        RWbastreamUnk02 *result;

        file = arg0->unk0C.handle;
        if (((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk20(file, arg1, 1) != 0) {
            if (((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk1C(file) != 0) {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(5);
                RwErrorSet(&err);
            }
            result = 0;
        } else {
            result = arg0;
        }
        return result;
    }
    case 3: {
        RWbastreamUnk05 *span = &arg0->unk0C.span;

        if (span->unk00 + arg1 > span->unk04) {
            RWbaerrUnk01 err;

            span->unk00 = span->unk04;
            err.unk00 = 1;
            err.unk04 = _rwerror(5);
            RwErrorSet(&err);
            return 0;
        }
        span->unk00 += arg1;
        return arg0;
    }
    case 4:
        if (arg0->unk0C.hooks.unk0C(arg0->unk0C.hooks.unk10, arg1) != 0) {
            return arg0;
        }
        return 0;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0xE);
        RwErrorSet(&err);
        return 0;
    }
    }
}

int RwStreamClose(RWbastreamUnk02 *arg0, void *arg1)
{
    int result;

    switch (arg0->unk00) {
    case 1:
        result = 1;
        break;
    case 2:
        result = ((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk08(arg0->unk0C.handle) == 0 ? 1 : 0;
        break;
    case 3: {
        RWbastreamUnk03 *block = arg1;

        if (arg0->unk04 != 1 && arg1 != 0) {
            block->unk00 = arg0->unk0C.span.unk08;
            block->unk04 = arg0->unk0C.span.unk00;
        }
        result = 1;
        break;
    }
    case 4:
        if (arg0->unk0C.hooks.unk00 != 0) {
            arg0->unk0C.hooks.unk00(arg0->unk0C.hooks.unk10);
        }
        result = 1;
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0xE);
        RwErrorSet(&err);
        return 0;
    }
    }
    if (arg0->unk20 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
            ((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00, arg0);
    }
    return result;
}

RWbastreamUnk02 *RwStreamOpen(int arg0, int arg1, void *arg2)
{
    RWbastreamUnk02 *entry;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    entry = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00, 0x30404);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    entry = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00);
#endif
    if (_rwStreamInitialize(entry, 1, arg0, arg1, arg2) == 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
            ((RWbastreamUnk01 *)&RwEngineInstance[streamModule.unk00])->unk00, entry);
        entry = 0;
    }
    return entry;
}
