#include "gameware/skinstream.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/bastream.h"
#include "gameware/bsplit.h"
#include "gameware/gcpipe.h"
#include "gameware/rpskin.h"
#include "gameware/skingcn.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

#ifdef GW_PLATFORM_GCN
enum {
    stkSkinPlatform = 6
};
#endif

#ifdef GW_PLATFORM_PS2
enum {
    stkSkinPlatform = 4
};
#endif

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
int _rpSkinGeometryNativeSize(RWbageometUnk00 *arg0)
{
    int total;
    RWrpskinUnk00 *skin;
#ifdef GW_PLATFORM_GCN
    RWskinstreamUnk00 *header;
#endif

    total = 0;
    skin = *(RWrpskinUnk00 **)((unsigned char *)arg0 + _rpSkinGlobals.unk08);
    total = 0x10;
    total += 4;
#ifdef GW_PLATFORM_GCN
    total += skin->unk04;
    if (skin->unk10 > 1) {
        total += arg0->unk14 * (skin->unk10 * 2);
    }
    total += skin->unk00 * 64;
    if (skin->unk1C != 0) {
        header = (RWskinstreamUnk00 *)(arg0->unk58 + 1);
        header->unk0C[-1]->unk10 = 0;
        header->unk0C = skin->unk1C;
        if ((arg0->unk08 & 0x10) != 0) {
            header->unk14 = skin->unk20;
        }
        arg0->unk58->unk14 = _rxGCResEntryWaitDone;
        skin->unk1C = 0;
        skin->unk20 = 0;
    }
#endif
#ifdef GW_PLATFORM_PS2
    total += skin->unk00 * 64;
    total += skin->unk04;
    total += 16;
#endif
    total += _rpSkinSplitDataStreamGetSize(skin);
    return total;
}

void *_rpSkinGeometryNativeWrite(void *arg0, RWbageometUnk00 *arg1)
{
    int platform;

    platform = stkSkinPlatform;
    return arg0;
}

void *_rpSkinGeometryNativeRead(void *arg0, RWbageometUnk00 *arg1)
{
    unsigned int stamp;
    unsigned int bodyLen;
    unsigned int counts;
    int platform;
#ifdef GW_PLATFORM_GCN
    int count;
#endif
#ifdef GW_PLATFORM_PS2
    unsigned int matrixSize;
    unsigned int indexSize;
#endif
    RWrpskinUnk00 *skin;

    if (RwStreamFindChunk(arg0, 1, &bodyLen, &stamp) == 0) {
        return 0;
    }
    if (stamp < stkStreamOldest || stamp > stkStreamNewest) {
        RWbaerrUnk01 err;

        err.unk00 = 0x116;
        err.unk04 = _rwerror(0x80000004);
        RwErrorSet(&err);
        return 0;
    }
#ifdef GW_PLATFORM_GCN
    if (stamp < 0x34002) {
        RWbaerrUnk01 err;

        err.unk00 = 0x116;
        err.unk04 = _rwerror(0x80000004);
        RwErrorSet(&err);
        return 0;
    }
#endif
    if (RwStreamReadInt32(arg0, &platform, 4) == 0) {
        return 0;
    }
    if (platform != stkSkinPlatform) {
        return 0;
    }
    skin = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(_rpSkinGlobals.unk18, 0x30116);
    memset(skin, 0, sizeof(RWrpskinUnk00));
    if (RwStreamReadInt32(arg0, (int *)&counts, 4) == 0) {
        return 0;
    }
    skin->unk00 = counts & 0xFF;
    skin->unk04 = (counts >> 8) & 0xFF;
    skin->unk10 = (counts >> 16) & 0xFF;
#ifdef GW_PLATFORM_GCN
    count = arg1->unk14;
    bodyLen -= 8;
    if (skin->unk10 > 1) {
        skin->unk24 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bodyLen + 5, 0x30116);
        skin->unk28 = skin->unk24 + skin->unk10 * count;
        skin->unk28 = (unsigned char *)(((unsigned int)skin->unk28 + 3) & ~3);
        skin->unk0C = skin->unk28 + skin->unk10 * count;
        skin->unk0C = (unsigned char *)(((unsigned int)skin->unk0C + 3) & ~3);
        skin->unk08 = skin->unk0C + skin->unk00 * 64;
        bodyLen = skin->unk04;
        if (RwStreamRead(arg0, skin->unk08, bodyLen) != bodyLen) {
            return 0;
        }
        bodyLen = skin->unk10 * count;
        if (RwStreamRead(arg0, skin->unk28, bodyLen) != bodyLen) {
            return 0;
        }
        bodyLen = skin->unk10 * count;
        if (RwStreamRead(arg0, skin->unk24, bodyLen) != bodyLen) {
            return 0;
        }
        bodyLen = skin->unk00 * 64;
        if (RwStreamRead(arg0, skin->unk0C, bodyLen) != bodyLen) {
            return 0;
        }
    } else {
        skin->unk24 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bodyLen + 3, 0x30116);
        skin->unk0C = skin->unk24;
        skin->unk0C = (unsigned char *)(((unsigned int)skin->unk0C + 3) & ~3);
        skin->unk08 = skin->unk0C + skin->unk00 * 64;
        bodyLen = skin->unk04;
        if (RwStreamRead(arg0, skin->unk08, bodyLen) != bodyLen) {
            return 0;
        }
        bodyLen = skin->unk00 * 64;
        if (RwStreamRead(arg0, skin->unk0C, bodyLen) != bodyLen) {
            return 0;
        }
    }
#endif
#ifdef GW_PLATFORM_PS2
    indexSize = skin->unk04;
    matrixSize = skin->unk00 * 64;
    bodyLen = matrixSize + indexSize;
    skin->unk44 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bodyLen + 15, 0x30116);
    skin->unk0C = (unsigned char *)(((unsigned int)skin->unk44 + 15) & ~15);
    skin->unk08 = skin->unk0C + skin->unk00 * 64;
    if (RwStreamRead(arg0, skin->unk08, indexSize) != indexSize) {
        return 0;
    }
    if (RwStreamRead(arg0, skin->unk0C, matrixSize) != matrixSize) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, skin->unk1C, 16) != arg0) {
        return 0;
    }
#endif
    if (_rpSkinSplitDataStreamRead(arg0, skin) == 0) {
        return 0;
    }
    RpSkinGeometrySetSkin(arg1, skin);
    return arg0;
}

#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
int _rpSkinGeometryNativeSize(RWbageometUnk00 *arg0)
{
    int total;
    RWrpskinUnk00 *skin;

    total = 0x20;
    if ((arg0->unk08 & 0x10) != 0) {
        total += 0xC;
    }
    total *= arg0->unk14;
    skin = *(RWrpskinUnk00 **)((unsigned char *)arg0 + _rpSkinGlobals.unk08);
    total += 0x14;
    total += skin->unk00 * 64;
    return total;
}

void *_rpSkinGeometryNativeWrite(void *arg0, RWbageometUnk00 *arg1)
{
    int platform;
    RWbageometUnk01 *morph;
    int verts;
    RWrpskinUnk00 *skin;
    int bodyLen;

    platform = stkSkinPlatform;
    bodyLen = _rpSkinGeometryNativeSize(arg1) - 12;
    if (_rwStreamWriteVersionedChunkHeader(arg0, 1, bodyLen, stkStreamNewest, 0xFFFF) == 0) {
        return 0;
    }
    if (RwStreamWriteInt32(arg0, &platform, 4) == 0) {
        return 0;
    }
    skin = *(RWrpskinUnk00 **)((unsigned char *)arg1 + _rpSkinGlobals.unk08);
    verts = arg1->unk14;
    morph = arg1->unk68;
    if (RwStreamWriteInt32(arg0, (int *)&skin->unk00, 4) == 0) {
        return 0;
    }
    if (RwStreamWrite(arg0, skin->unk0C, verts * 4) == 0) {
        return 0;
    }
    if (RwStreamWrite(arg0, skin->unk10, verts * 16) == 0) {
        return 0;
    }
    if (RwStreamWrite(arg0, morph->unk14, verts * 12) == 0) {
        return 0;
    }
    if ((arg1->unk08 & 0x10) != 0) {
        if (RwStreamWrite(arg0, morph->unk18, verts * 12) == 0) {
            return 0;
        }
    }
    if (RwStreamWrite(arg0, skin->unk04, skin->unk00 * 64) != 0) {
        return arg0;
    }
    return 0;
}

void *_rpSkinGeometryNativeRead(void *arg0, RWbageometUnk00 *arg1)
{
    unsigned int stamp;
    unsigned int bodyLen;
    int platform;
    int verts;
    RWrpskinUnk00 *skin;

    if (RwStreamFindChunk(arg0, 1, &bodyLen, &stamp) == 0) {
        return 0;
    }
    if (stamp < stkStreamOldest || stamp > stkStreamNewest) {
        RWbaerrUnk01 err;

        err.unk00 = 0x116;
        err.unk04 = _rwerror(0x80000004);
        RwErrorSet(&err);
        return 0;
    }
    if (RwStreamReadInt32(arg0, &platform, 4) == 0) {
        return 0;
    }
    if (platform != stkSkinPlatform) {
        return 0;
    }
    skin = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(_rpSkinGlobals.unk14);
    memset(skin, 0, sizeof(RWrpskinUnk00));
    verts = arg1->unk14;
    bodyLen -= 8;
    skin->unk1C = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bodyLen);
    skin->unk0C = skin->unk1C;
    skin->unk10 = (RWrpskinUnk02 *)(skin->unk0C + verts);
    skin->unk14 = (RWbavectorUnk02 *)(skin->unk10 + verts);
    if ((arg1->unk08 & 0x10) != 0) {
        skin->unk18 = skin->unk14 + verts;
        skin->unk04 = (RWbavectorUnk03 *)(skin->unk18 + verts);
    } else {
        skin->unk18 = 0;
        skin->unk04 = (RWbavectorUnk03 *)(skin->unk14 + verts);
    }
    if (RwStreamReadInt32(arg0, (int *)&skin->unk00, 4) == 0) {
        return 0;
    }
    if (RwStreamRead(arg0, skin->unk1C, bodyLen) != bodyLen) {
        return 0;
    }
    RpSkinGeometrySetSkin(arg1, skin);
    return arg0;
}
#endif

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
int _rpSkinAtomicNativeSize(RWbaclumpUnk00 *arg0)
{
    RWrpskinUnk01 *ext;
    RWskinstreamUnk00 *header;

    ext = (RWrpskinUnk01 *)((unsigned char *)arg0 + _rpSkinGlobals.unk04);
    if (ext->unk04 != 0) {
        header = (RWskinstreamUnk00 *)(arg0->unk14 + 1);
        header->unk0C[-1]->unk10 = 0;
        header->unk0C = ext->unk04;
        if ((arg0->unk18->unk08 & 0x10) != 0) {
            header->unk14 = ext->unk08;
        }
        arg0->unk14->unk14 = _rxGCResEntryWaitDone;
        ext->unk04 = 0;
        ext->unk08 = 0;
    }
    return 0;
}
#endif
