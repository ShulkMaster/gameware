#include "gameware/babintex.h"
#include "gameware/babinary.h"
#include "gameware/baerr.h"
#include "gameware/bastream.h"
#include "gameware/batkbin.h"
#include "gameware/rwstring.h"
#include "gameware/version.h"
#include "gameware/imports.h"

int RwTextureStreamGetSize(RWbatexturUnk00 *arg0)
{
    int total = 16;

    total += 12 + _rwStringStreamGetSize(arg0->unk10);
    total += 12 + _rwStringStreamGetSize(arg0->unk30);
    total += 12 + _rwPluginRegistryGetSize(&textureTKList, arg0);
    return total;
}

RWbatexturUnk00 *RwTextureStreamWrite(RWbatexturUnk00 *arg0, void *arg1)
{
    unsigned int packed;
    unsigned char keepLevels;
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    int sampleMode;
    int wrapU;
    int wrapV;
#endif

    if (_rwStreamWriteVersionedChunkHeader(arg1, 6, RwTextureStreamGetSize(arg0), stkStreamNewest, 0xFFFF) == 0) {
        return 0;
    }
    if (_rwStreamWriteVersionedChunkHeader(arg1, 1, 4, stkStreamNewest, 0xFFFF) == 0) {
        return 0;
    }
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    sampleMode = arg0->unk54;
    wrapU = arg0->unk58;
    wrapV = arg0->unk5C;
#endif
    if (arg0->unk00 != 0 && (arg0->unk00->unk23 & 0x10) == 0) {
        keepLevels = 1;
    } else {
        keepLevels = 0;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    packed = (unsigned short)arg0->unk50 | (keepLevels << 16);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    packed = (unsigned char)sampleMode | ((wrapU & 0xF) << 8) | ((wrapV & 0xF) << 12) | (keepLevels << 16);
#endif
    RwMemLittleEndian32(&packed, 4);
    if (RwStreamWrite(arg1, &packed, 4) == 0) {
        return 0;
    }
    if (_rwStringStreamWrite(arg0->unk10, arg1) == 0) {
        return 0;
    }
    if (_rwStringStreamWrite(arg0->unk30, arg1) == 0) {
        return 0;
    }
    if (!_rwPluginRegistryWriteDataChunks(&textureTKList, arg1, arg0)) {
        return 0;
    }
    return arg0;
}

RWbatexturUnk00 *RwTextureStreamRead(void *arg0)
{
    unsigned int bodyLen;
    unsigned int stamp;
    unsigned int packed;
    RWbaerrUnk01 err;
    char baseName[0x80];
    char maskName[0x80];
    int sampleMode;
    int wrapU;
    int wrapV;
    int levelFlags;
    int prevMip;
    int prevAuto;
    RWbatexturUnk00 *made;

    if (RwStreamFindChunk(arg0, 1, &bodyLen, &stamp) == 0) {
        return 0;
    }
    if (stamp >= stkStreamOldest) {
        if (stamp <= stkStreamNewest) {
            memset(&packed, 0, 4);
            if (bodyLen != RwStreamRead(arg0, &packed, bodyLen)) {
                return 0;
            }
#ifdef GW_PLATFORM_GCN
            RwMemNative32(&packed, 4);
#endif
            sampleMode = packed & 0xFF;
            wrapU = (packed >> 8) & 0xF;
            wrapV = (packed >> 12) & 0xF;
            if (wrapV == 0) {
                wrapV = wrapU;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                packed = packed | ((wrapV & 0xF) << 12);
#endif
            }
            levelFlags = (packed >> 16) & 0xFF;
            prevMip = RwTextureGetMipmapping();
            prevAuto = RwTextureGetAutoMipmapping();
            if (sampleMode == 3 || sampleMode == 4 || sampleMode == 5 || sampleMode == 6) {
                RwTextureSetMipmapping(1);
                if ((levelFlags & 1) != 0) {
                    RwTextureSetAutoMipmapping(0);
                } else {
                    RwTextureSetAutoMipmapping(1);
                }
            } else {
                RwTextureSetMipmapping(0);
                RwTextureSetAutoMipmapping(0);
            }
            if (_rwStringStreamFindAndRead(baseName, arg0) == 0) {
                RwTextureSetMipmapping(prevMip);
                RwTextureSetAutoMipmapping(prevAuto);
                return 0;
            }
            if (_rwStringStreamFindAndRead(maskName, arg0) == 0) {
                RwTextureSetMipmapping(prevMip);
                RwTextureSetAutoMipmapping(prevAuto);
                return 0;
            }
            if ((made = RwTextureRead(baseName, maskName)) == 0) {
                _rwPluginRegistrySkipDataChunks(&textureTKList, arg0);
                RwTextureSetMipmapping(prevMip);
                RwTextureSetAutoMipmapping(prevAuto);
                return 0;
            }
#ifdef GW_PLATFORM_PS2
            if (made->unk54 == 1) {
                made->unk50 = (unsigned short)packed;
            }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            if (made->unk50 == 1) {
                made->unk54 = sampleMode;
                made->unk58 = wrapU;
                made->unk5C = wrapV;
            }
#endif
            RwTextureSetMipmapping(prevMip);
            RwTextureSetAutoMipmapping(prevAuto);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
            if (made->unk54 == 1) {
                made->unk50 = (unsigned short)packed;
                if (_rwPluginRegistryReadDataChunks(&textureTKList, arg0, made) == 0) {
                    return 0;
                }
            } else if (_rwPluginRegistrySkipDataChunks(&textureTKList, arg0) == 0) {
                return 0;
            }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3 || defined(GW_PLATFORM_PS2)
            if (_rwPluginRegistryReadDataChunks(&textureTKList, arg0, made) == 0) {
                return 0;
            }
#endif
            return made;
        }
    }
    err.unk00 = 1;
    err.unk04 = _rwerror(0x80000004);
    RwErrorSet(&err);
    return 0;
}
