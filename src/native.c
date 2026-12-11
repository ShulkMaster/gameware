#include "gameware/native.h"
#include "gameware/version.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/bastream.h"
#include "gameware/baworld.h"
#include "gameware/dltoken.h"
#include "gameware/gcpipe.h"
#include "gameware/ibuffer.h"
#include "gameware/vbuffer.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);
void DCFlushRange(void *arg0, unsigned int arg1);
void GXInvalidateVtxCache(void);

enum {
    stkNativeKind = 6,
    stkNativeFlag = 0x01000000
};

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static void _rpNativePointer2Offset(RWvbufferUnk01 *arg0, RWibufferUnk00 *arg1, unsigned int arg2)
{
    unsigned int origin;
    unsigned int k;

    origin = ((unsigned int)(arg1 + arg2) + 0x1F) & ~0x1F;
    k = 0;
    while (k < arg0->unk08) {
        arg0->unk0C[k].unk00 = (unsigned char *)((unsigned int)arg0->unk0C[k].unk00 - origin);
        (void)arg0->unk0C[k].unk00;
        k += 1;
    }
    k = 0;
    while (k < arg2) {
        arg1[k].unk00 = (unsigned char *)((unsigned int)arg1[k].unk00 - origin);
        (void)arg1[k].unk00;
        (void)arg1[k].unk04;
        k += 1;
    }
}

static void _rpNativeOffset2Pointer(RWvbufferUnk01 *arg0, RWibufferUnk00 *arg1, unsigned int arg2)
{
    unsigned int origin;
    unsigned int k;

    origin = ((unsigned int)(arg1 + arg2) + 0x1F) & ~0x1F;
    k = 0;
    while (k < arg0->unk08) {
        (void)arg0->unk0C[k].unk00;
        arg0->unk0C[k].unk00 = (unsigned char *)(origin + (unsigned int)arg0->unk0C[k].unk00);
        k += 1;
    }
    k = 0;
    while (k < arg2) {
        (void)arg1[k].unk04;
        (void)arg1[k].unk00;
        arg1[k].unk00 = (unsigned char *)(origin + (unsigned int)arg1[k].unk00);
        k += 1;
    }
}

static int _rpNativeSize(RWbaresourUnk03 *arg0, unsigned int arg1)
{
    int bytes;
    RWvbufferUnk01 *vbuf;
    RWibufferUnk00 *lists;

    bytes = 0;
    vbuf = (RWvbufferUnk01 *)(arg0 + 1);
    lists = (RWibufferUnk00 *)((unsigned char *)(vbuf + 1) + (vbuf->unk08 - 1) * sizeof(RWvbufferUnk00));
    bytes = arg0->unk08 - 0x1F + 0x18;
    return bytes;
}

static void *_rpNativeRead(void *arg0, void *arg1, RWbaresourUnk03 **arg2, unsigned int arg3)
{
    unsigned int stamp;
    unsigned int chunkLen;
    unsigned int headBytes;
    unsigned int dataBytes;
    int kind;
    unsigned int need;
    RWvbufferUnk01 *vbuf;
    RWibufferUnk00 *lists;
    unsigned char *payload;
    RWbaerrUnk01 outRange;
    RWbaerrUnk01 tooOld;

    if (RwStreamFindChunk(arg0, 1, &chunkLen, &stamp) == 0) {
        return 0;
    }
    if (stamp < stkStreamOldest || stamp > stkStreamNewest) {
        outRange.unk00 = 2;
        outRange.unk04 = _rwerror(0x80000004);
        RwErrorSet(&outRange);
        return 0;
    }
    if (stamp <= 0x34004) {
        tooOld.unk00 = 2;
        tooOld.unk04 = _rwerror(0x80000004);
        RwErrorSet(&tooOld);
        return 0;
    }
    if (RwStreamReadInt32(arg0, &kind, 4) == 0) {
        return 0;
    }
    if (kind != stkNativeKind) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, (int *)&headBytes, 4) == 0) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, (int *)&dataBytes, 4) == 0) {
        return 0;
    }
    need = sizeof(RWbaresourUnk03) + 0x1F + headBytes + dataBytes;
    *arg2 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(need, 0x3050D);
    vbuf = (RWvbufferUnk01 *)(*arg2 + 1);
    if (headBytes != RwStreamRead(arg0, vbuf, headBytes)) {
        return 0;
    }
    payload = (unsigned char *)(((unsigned int)vbuf + headBytes + 0x1F) & ~0x1F);
    if (dataBytes != RwStreamRead(arg0, payload, dataBytes)) {
        return 0;
    }
    lists = (RWibufferUnk00 *)((unsigned char *)(vbuf + 1) + (vbuf->unk08 - 1) * sizeof(RWvbufferUnk00));
    _rpNativeOffset2Pointer(vbuf, lists, arg3);
    (*arg2)->unk00.unk00 = 0;
    (*arg2)->unk00.unk04 = 0;
    (*arg2)->unk0C = arg1;
    (*arg2)->unk08 = chunkLen;
    (*arg2)->unk10 = arg2;
    (*arg2)->unk14 = _rxGCResEntryWaitDone;
    vbuf->unk00 = (unsigned short)_RwDlTokenCurrent;
    DCFlushRange(*arg2 + 1, (*arg2)->unk08);
    GXInvalidateVtxCache();
    return arg1;
}

static void *_rpNativeWrite(void *arg0, RWbaresourUnk03 *arg1, unsigned int arg2)
{
    int kind;
    unsigned int headBytes;
    unsigned int dataBytes;
    RWvbufferUnk01 *vbuf;
    RWibufferUnk00 *lists;
    unsigned int bodyLen;

    kind = stkNativeKind;
    vbuf = (RWvbufferUnk01 *)(arg1 + 1);
    lists = (RWibufferUnk00 *)((unsigned char *)(vbuf + 1) + (vbuf->unk08 - 1) * sizeof(RWvbufferUnk00));
    bodyLen = _rpNativeSize(arg1, arg2) - 0xC;
    if (_rwStreamWriteVersionedChunkHeader(arg0, 1, bodyLen, stkStreamNewest, 0xFFFF) == 0) {
        return 0;
    }
    if (RwStreamWriteInt32(arg0, &kind, 4) == 0) {
        return 0;
    }
    headBytes = sizeof(RWvbufferUnk01) + (vbuf->unk08 - 1) * sizeof(RWvbufferUnk00) + arg2 * sizeof(RWibufferUnk00);
    if (RwStreamWriteInt32(arg0, (int *)&headBytes, 4) == 0) {
        return 0;
    }
    dataBytes = arg1->unk08 - headBytes - 0x1F;
    if (RwStreamWriteInt32(arg0, (int *)&dataBytes, 4) == 0) {
        return 0;
    }
    _rpNativePointer2Offset(vbuf, lists, arg2);
    if (RwStreamWrite(arg0, vbuf, headBytes) == 0) {
        return 0;
    }
    _rpNativeOffset2Pointer(vbuf, lists, arg2);
    if (RwStreamWrite(arg0, lists[0].unk00, dataBytes) == 0) {
        return 0;
    }
    DCFlushRange(arg1 + 1, arg1->unk08);
    GXInvalidateVtxCache();
    return arg0;
}

int _rpGeometryNativeSize(RWbageometUnk00 *arg0)
{
    if ((arg0->unk08 & stkNativeFlag) != 0) {
        if (arg0->unk58 != 0) {
            return _rpNativeSize(arg0->unk58, arg0->unk54->unk04);
        }
    }
    return 0;
}

void *_rpGeometryNativeWrite(void *arg0, RWbageometUnk00 *arg1)
{
    if ((arg1->unk08 & stkNativeFlag) != 0) {
        _rpNativeWrite(arg0, arg1->unk58, arg1->unk54->unk04);
    }
    return arg0;
}

RWbageometUnk00 *_rpGeometryNativeRead(void *arg0, RWbageometUnk00 *arg1)
{
    RWbageometUnk00 *got = _rpNativeRead(arg0, arg1, &arg1->unk58, arg1->unk54->unk04);

    return got;
}

int _rpWorldSectorNativeSize(RWbasectorUnk01 *arg0)
{
    if ((RpWorldSectorGetWorld(arg0)->unk08 & stkNativeFlag) != 0) {
        if (arg0->unk34 != 0) {
            return _rpNativeSize(arg0->unk34, arg0->unk78->unk04);
        }
    }
    return 0;
}

void *_rpWorldSectorNativeWrite(void *arg0, RWbasectorUnk01 *arg1)
{
    RWbaworldUnk00 *scene;

    scene = RpWorldSectorGetWorld(arg1);
    if ((scene->unk08 & stkNativeFlag) != 0) {
        _rpNativeWrite(arg0, arg1->unk34, arg1->unk78->unk04);
    }
    return arg0;
}

RWbasectorUnk01 *_rpWorldSectorNativeRead(void *arg0, RWbasectorUnk01 *arg1)
{
    RWbasectorUnk01 *got = _rpNativeRead(arg0, arg1, &arg1->unk34, arg1->unk78->unk04);

    return got;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void *memset(void *arg0, int arg1, unsigned int arg2);

void *_rpGeometryNativeWrite(void *arg0, RWbageometUnk00 *arg1)
{
    static int id = stkNativeKind;
    int bodyLen;
    RWnativeUnk00 *head;
    RWnativeUnk01 *lists;
    unsigned int origin;
    RWnativeUnk00 copy;
    int k;
    unsigned int n;
    int headBytes;
    int dataBytes;

    if ((arg1->unk08 & stkNativeFlag) != 0) {
        head = (RWnativeUnk00 *)(arg1->unk64 + 1);
        lists = (RWnativeUnk01 *)(head + 1);
        origin = (unsigned int)(lists + arg1->unk60->unk04);
        origin = (origin + 0x1F) & ~0x1F;
        bodyLen = _rpGeometryNativeSize(arg1) - 12;
        memset(&copy, 0, sizeof(copy));
        if (head->unk0C != 0 && (head->unk08 & 2) == 0) {
            copy.unk0C = (unsigned char *)((unsigned int)head->unk0C - origin);
        }
        if (head->unk10 != 0 && (head->unk08 & 0x10) == 0) {
            copy.unk10 = (unsigned char *)((unsigned int)head->unk10 - origin);
        }
        if (head->unk14 != 0 && (head->unk08 & 8) == 0) {
            copy.unk14 = (unsigned char *)((unsigned int)head->unk14 - origin);
        }
        k = 0;
        while (head->unk18[k] != 0 && k < 8 && (head->unk08 & 0x84) == 0) {
            ((unsigned char **)&copy)[k + 6] = (unsigned char *)((unsigned int)head->unk18[k] - origin);
            k += 1;
        }
        n = arg1->unk60->unk04;
        while (n-- != 0) {
            lists->unk04 = (unsigned char *)((unsigned int)lists->unk04 - origin);
            lists += 1;
        }
        if (_rwStreamWriteVersionedChunkHeader(arg0, 1, bodyLen, stkStreamNewest, 0xFFFF) == 0) {
            return 0;
        }
        if (RwStreamWriteInt32(arg0, &id, 4) == 0) {
            return 0;
        }
        headBytes = sizeof(RWnativeUnk00) + arg1->unk60->unk04 * sizeof(RWnativeUnk01);
        if (RwStreamWriteInt32(arg0, &headBytes, 4) == 0) {
            return 0;
        }
        dataBytes = arg1->unk64->unk08 - (origin - (unsigned int)(arg1->unk64 + 1));
        if (RwStreamWriteInt32(arg0, &dataBytes, 4) == 0) {
            return 0;
        }
        copy.unk02 = head->unk02;
        if (RwStreamWrite(arg0, &copy, sizeof(copy)) == 0) {
            return 0;
        }
        if (RwStreamWrite(arg0, head + 1, headBytes - sizeof(RWnativeUnk00)) == 0) {
            return 0;
        }
        if (RwStreamWrite(arg0, (void *)origin, dataBytes) == 0) {
            return 0;
        }
        k = 0;
        while (head->unk18[k] != 0 && k < 8 && (head->unk08 & 0x84) == 0) {
            k += 1;
        }
        lists = (RWnativeUnk01 *)(head + 1);
        n = arg1->unk60->unk04;
        while (n-- != 0) {
            lists->unk04 = (unsigned char *)(origin + (unsigned int)lists->unk04);
            lists += 1;
        }
    }
    DCFlushRange(arg1->unk64 + 1, arg1->unk64->unk08);
    GXInvalidateVtxCache();
    return arg0;
}

RWbageometUnk00 *_rpGeometryNativeRead(void *arg0, RWbageometUnk00 *arg1)
{
    RWbaerrUnk01 outRange;
    unsigned int stamp;
    unsigned int chunkLen;
    int headBytes;
    int dataBytes;
    int kind;
    unsigned int need;
    RWnativeUnk00 *head;
    RWnativeUnk01 *lists;
    unsigned int origin;
    int k;
    unsigned int n;

    if (RwStreamFindChunk(arg0, 1, &chunkLen, &stamp) == 0) {
        return 0;
    }
    if (stamp < stkStreamOldest || stamp > stkStreamNewest) {
        outRange.unk00 = 2;
        outRange.unk04 = _rwerror(0x80000004);
        RwErrorSet(&outRange);
        return 0;
    }
    if (RwStreamReadInt32(arg0, &kind, 4) == 0) {
        return 0;
    }
    if (kind != stkNativeKind) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &headBytes, 4) == 0) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &dataBytes, 4) == 0) {
        return 0;
    }
    need = (((sizeof(RWbaresourUnk03) + headBytes + 0x1F) & ~0x1F) + 0x20) + dataBytes;
    arg1->unk64 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(need);
    head = (RWnativeUnk00 *)(arg1->unk64 + 1);
    if (headBytes != RwStreamRead(arg0, head, headBytes)) {
        return 0;
    }
    lists = (RWnativeUnk01 *)(head + 1);
    origin = ((unsigned int)(lists + arg1->unk60->unk04) + 0x1F) & ~0x1F;
    if (dataBytes != RwStreamRead(arg0, (void *)origin, dataBytes)) {
        return 0;
    }
    arg1->unk64->unk00.unk00 = 0;
    arg1->unk64->unk00.unk04 = 0;
    arg1->unk64->unk0C = arg1;
    arg1->unk64->unk08 = need - sizeof(RWbaresourUnk03);
    arg1->unk64->unk10 = &arg1->unk64;
    arg1->unk64->unk14 = _rxGCResEntryWaitDone;
    head->unk04 = _RwDlTokenCurrent;
    if (head->unk0C != 0) {
        head->unk0C = (unsigned char *)(origin + (unsigned int)head->unk0C);
    }
    if (head->unk10 != 0) {
        head->unk10 = (unsigned char *)(origin + (unsigned int)head->unk10);
    }
    if (head->unk14 != 0) {
        head->unk14 = (unsigned char *)(origin + (unsigned int)head->unk14);
    }
    k = 0;
    while (head->unk18[k] != 0 && k < 8) {
        head->unk18[k] = (unsigned char *)(origin + (unsigned int)head->unk18[k]);
        k += 1;
    }
    n = arg1->unk60->unk04;
    while (n-- != 0) {
        lists->unk04 = (unsigned char *)(origin + (unsigned int)lists->unk04);
        lists += 1;
    }
    DCFlushRange(arg1->unk64 + 1, arg1->unk64->unk08);
    GXInvalidateVtxCache();
    return arg1;
}

int _rpGeometryNativeSize(RWbageometUnk00 *arg0)
{
    int bytes;
    RWbaresourUnk03 *entry;
    RWnativeUnk00 *head;
    RWnativeUnk01 *lists;
    unsigned int origin;

    bytes = 0;
    if ((arg0->unk08 & stkNativeFlag) != 0) {
        entry = arg0->unk64;
        head = (RWnativeUnk00 *)(entry + 1);
        lists = (RWnativeUnk01 *)(head + 1);
        bytes += 0x18;
        bytes += sizeof(RWnativeUnk00) + arg0->unk60->unk04 * sizeof(RWnativeUnk01);
        origin = ((unsigned int)(lists + arg0->unk60->unk04) + 0x1F) & ~0x1F;
        bytes += entry->unk08 - (origin - (unsigned int)head);
    }
    return bytes;
}

void *_rpWorldSectorNativeWrite(void *arg0, RWbasectorUnk01 *arg1)
{
    static int id = stkNativeKind;
    int bodyLen;
    RWnativeUnk00 *head;
    RWnativeUnk01 *lists;
    unsigned int origin;
    int k;
    unsigned int n;
    int headBytes;
    int dataBytes;

    if ((RpWorldSectorGetWorld(arg1)->unk08 & stkNativeFlag) != 0) {
        head = (RWnativeUnk00 *)(arg1->unk34 + 1);
        lists = (RWnativeUnk01 *)(head + 1);
        origin = (unsigned int)(lists + arg1->unk84->unk04);
        origin = (origin + 0x1F) & ~0x1F;
        RpWorldSectorGetNumVertices(arg1);
        bodyLen = _rpWorldSectorNativeSize(arg1) - 12;
        if (head->unk0C != 0) {
            head->unk0C = (unsigned char *)((unsigned int)head->unk0C - origin);
        }
        if (head->unk10 != 0) {
            head->unk10 = (unsigned char *)((unsigned int)head->unk10 - origin);
        }
        if (head->unk14 != 0) {
            head->unk14 = (unsigned char *)((unsigned int)head->unk14 - origin);
        }
        k = 0;
        while (head->unk18[k] != 0 && k < 8) {
            ((unsigned char **)head)[k + 6] = (unsigned char *)((unsigned int)head->unk18[k] - origin);
            k += 1;
        }
        n = arg1->unk84->unk04;
        while (n-- != 0) {
            lists->unk04 = (unsigned char *)((unsigned int)lists->unk04 - origin);
            lists += 1;
        }
        if (_rwStreamWriteVersionedChunkHeader(arg0, 1, bodyLen, stkStreamNewest, 0xFFFF) == 0) {
            return 0;
        }
        if (RwStreamWriteInt32(arg0, &id, 4) == 0) {
            return 0;
        }
        headBytes = sizeof(RWnativeUnk00) + arg1->unk84->unk04 * sizeof(RWnativeUnk01);
        if (RwStreamWriteInt32(arg0, &headBytes, 4) == 0) {
            return 0;
        }
        dataBytes = arg1->unk34->unk08 - (origin - (unsigned int)(arg1->unk34 + 1));
        if (RwStreamWriteInt32(arg0, &dataBytes, 4) == 0) {
            return 0;
        }
        if (RwStreamWrite(arg0, head, headBytes) == 0) {
            return 0;
        }
        if (RwStreamWrite(arg0, (void *)origin, dataBytes) == 0) {
            return 0;
        }
        if (head->unk0C != 0) {
            head->unk0C = (unsigned char *)(origin + (unsigned int)head->unk0C);
        }
        if (head->unk10 != 0) {
            head->unk10 = (unsigned char *)(origin + (unsigned int)head->unk10);
        }
        if (head->unk14 != 0) {
            head->unk14 = (unsigned char *)(origin + (unsigned int)head->unk14);
        }
        k = 0;
        while (head->unk18[k] != 0 && k < 8) {
            head->unk18[k] = (unsigned char *)(origin + (unsigned int)head->unk18[k]);
            k += 1;
        }
        lists = (RWnativeUnk01 *)(head + 1);
        n = arg1->unk84->unk04;
        while (n-- != 0) {
            lists->unk04 = (unsigned char *)(origin + (unsigned int)lists->unk04);
            lists += 1;
        }
    }
    DCFlushRange(arg1->unk34 + 1, arg1->unk34->unk08);
    GXInvalidateVtxCache();
    return arg0;
}

RWbasectorUnk01 *_rpWorldSectorNativeRead(void *arg0, RWbasectorUnk01 *arg1)
{
    RWbaerrUnk01 outRange;
    unsigned int stamp;
    unsigned int chunkLen;
    int headBytes;
    int dataBytes;
    int kind;
    unsigned int need;
    RWnativeUnk00 *head;
    RWnativeUnk01 *lists;
    unsigned int origin;
    int k;
    unsigned int n;

    RpWorldSectorGetWorld(arg1);
    if (RwStreamFindChunk(arg0, 1, &chunkLen, &stamp) == 0) {
        return 0;
    }
    if (stamp < stkStreamOldest || stamp > stkStreamNewest) {
        outRange.unk00 = 2;
        outRange.unk04 = _rwerror(0x80000004);
        RwErrorSet(&outRange);
        return 0;
    }
    if (RwStreamReadInt32(arg0, &kind, 4) == 0) {
        return 0;
    }
    if (kind != stkNativeKind) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &headBytes, 4) == 0) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &dataBytes, 4) == 0) {
        return 0;
    }
    RpWorldSectorGetNumVertices(arg1);
    need = (((sizeof(RWbaresourUnk03) + headBytes + 0x1F) & ~0x1F) + 0x20) + dataBytes;
    arg1->unk34 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(need);
    head = (RWnativeUnk00 *)(arg1->unk34 + 1);
    if (headBytes != RwStreamRead(arg0, head, headBytes)) {
        return 0;
    }
    lists = (RWnativeUnk01 *)(head + 1);
    origin = ((unsigned int)(lists + arg1->unk84->unk04) + 0x1F) & ~0x1F;
    if (dataBytes != RwStreamRead(arg0, (void *)origin, dataBytes)) {
        return 0;
    }
    arg1->unk34->unk00.unk00 = 0;
    arg1->unk34->unk00.unk04 = 0;
    arg1->unk34->unk0C = arg1;
    arg1->unk34->unk08 = chunkLen;
    arg1->unk34->unk10 = &arg1->unk34;
    arg1->unk34->unk14 = _rxGCResEntryWaitDone;
    head->unk04 = _RwDlTokenCurrent;
    if (head->unk0C != 0) {
        head->unk0C = (unsigned char *)(origin + (unsigned int)head->unk0C);
    }
    if (head->unk10 != 0) {
        head->unk10 = (unsigned char *)(origin + (unsigned int)head->unk10);
    }
    if (head->unk14 != 0) {
        head->unk14 = (unsigned char *)(origin + (unsigned int)head->unk14);
    }
    k = 0;
    while (head->unk18[k] != 0 && k < 8) {
        head->unk18[k] = (unsigned char *)(origin + (unsigned int)head->unk18[k]);
        k += 1;
    }
    n = arg1->unk84->unk04;
    while (n-- != 0) {
        lists->unk04 = (unsigned char *)(origin + (unsigned int)lists->unk04);
        lists += 1;
    }
    DCFlushRange(arg1->unk34 + 1, arg1->unk34->unk08);
    GXInvalidateVtxCache();
    return arg1;
}

int _rpWorldSectorNativeSize(RWbasectorUnk01 *arg0)
{
    int bytes;
    RWbaresourUnk03 *entry;
    RWnativeUnk00 *head;
    RWnativeUnk01 *lists;
    unsigned int origin;

    bytes = 0;
    if ((RpWorldSectorGetWorld(arg0)->unk08 & stkNativeFlag) != 0 && arg0->unk34 != 0) {
        entry = arg0->unk34;
        head = (RWnativeUnk00 *)(entry + 1);
        lists = (RWnativeUnk01 *)(head + 1);
        bytes += 0x18;
        bytes += sizeof(RWnativeUnk00) + arg0->unk84->unk04 * sizeof(RWnativeUnk01);
        origin = ((unsigned int)(lists + arg0->unk84->unk04) + 0x1F) & ~0x1F;
        bytes += entry->unk08 - (origin - (unsigned int)head);
    }
    return bytes;
}
#endif
