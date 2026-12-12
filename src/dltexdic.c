#include "gameware/dltexdic.h"
#include "gameware/babinary.h"
#include "gameware/dlraster.h"
#include "gameware/dltextur.h"
#include "gameware/imports.h"

int _rwDlNativeTextureGetSize(int *arg0, void *arg1, int arg2)
{
    int size = 100;
    RWbarasterUnk00 *raster = *(RWbarasterUnk00 **)arg1;

    if (raster == 0) {
        *arg0 = size;
        return 1;
    }
    size += 0x10;
    if ((((unsigned char)raster->unk23 << 8) & 0x6000) != 0) {
        size += 1 << raster->unk14 << 1;
    }
    size += 4;
    size += _rwDlRasterGetSize(raster);
    *arg0 = size;
    return 1;
}

int _rwDlNativeTextureWrite(void *stream, void *texture, int arg2)
{
    int dataSize;
    int size;
    int paletteSize;
    RWdltexdicUnk00 textureHeader;
    RWdltexdicUnk01 rasterHeader;
    RWbarasterUnk00 *raster;
    RWdltexdicUnk02 *rasterExt;
    RWdltexdicUnk03 *textureExt;

    _rwDlNativeTextureGetSize(&size, texture, 0);
    size -= 12;
    if (_rwStreamWriteVersionedChunkHeader(stream, 1, size, stkStreamNewest, 0xFFFF) == 0) {
        return 0;
    }
    textureHeader.unk00 = 6;
    textureHeader.unk04 = (((((RWbatexturUnk00 *)texture)->unk50 & 0xF000) >> 12) << 12 & 0xF000) |
                          (((unsigned char)((RWbatexturUnk00 *)texture)->unk50 & 0xFF) |
                           (((((RWbatexturUnk00 *)texture)->unk50 & 0xF00) >> 8) << 8 & 0xF00));
    textureExt = (RWdltexdicUnk03 *)((char *)texture + _RwGameCubeTextureExtOffset);
    if (textureExt->unk20 & 0x1000000) {
        textureHeader.unk08 = 0;
        textureHeader.unk0C = 1;
        textureHeader.unk10 = 1;
        textureHeader.unk14 = 0.0f;
    } else {
        textureHeader.unk08 = GXGetTexObjMaxAniso((GXTexObj *)textureExt);
        textureHeader.unk0C = GXGetTexObjBiasClamp((GXTexObj *)textureExt);
        textureHeader.unk10 = GXGetTexObjEdgeLOD((GXTexObj *)textureExt);
        textureHeader.unk14 = GXGetTexObjLODBias((GXTexObj *)textureExt);
    }
    memcpy(textureHeader.unk18, ((RWbatexturUnk00 *)texture)->unk10, 0x20);
    memcpy(textureHeader.unk38, ((RWbatexturUnk00 *)texture)->unk30, 0x20);
    if (RwStreamWrite(stream, &textureHeader, 0x58) == 0) {
        return 0;
    }
    size -= 0x58;
    raster = ((RWbatexturUnk00 *)texture)->unk00;
    rasterExt = (RWdltexdicUnk02 *)((char *)raster->unk00 + _RwGameCubeRasterExtOffset);
    rasterHeader.unk00 = ((unsigned char)raster->unk23 << 8) | raster->unk20;
    rasterHeader.unk04 = raster->unk0C;
    rasterHeader.unk06 = raster->unk10;
    rasterHeader.unk08 = raster->unk14;
    rasterHeader.unk09 = RwRasterGetNumLevels(raster);
    rasterHeader.unk0A = rasterExt->unk0C;
    rasterHeader.unk0B = rasterExt->unk10;
    rasterHeader.unk0C = rasterExt->unk14 & 1;
    if (RwStreamWrite(stream, &rasterHeader, 0x10) == 0) {
        return 0;
    }
    size -= 0x10;
    if ((((unsigned char)raster->unk23 << 8) & 0x6000) != 0) {
        paletteSize = (1 << raster->unk14) * 2;
        if (RwStreamWrite(stream, rasterExt->unk20, paletteSize) == 0) {
            return 0;
        }
        size -= paletteSize;
    }
    dataSize = _rwDlRasterGetSize(raster);
    if (RwStreamWrite(stream, &dataSize, 4) == 0) {
        return 0;
    }
    size -= 4;
    if (RwStreamWrite(stream, rasterExt->unk1C, dataSize) == 0) {
        return 0;
    }
    size -= dataSize;
    return 1;
}

int _rwDlNativeTextureRead(void *stream, void *textureOut, int arg2)
{
    unsigned int length;
    unsigned int version;
    RWdltexdicUnk01 rasterInfo;
    RWdltexdicUnk00 textureInfo;
    RWbarasterUnk00 *raster;
    RWdltexdicUnk02 *ext;
    unsigned int dataSize;
    RWbatexturUnk00 *texture;
    unsigned int lockedFlag;
    unsigned int paletteSize;

    if (!RwStreamFindChunk(stream, 1, &length, &version)) {
        return 0;
    }
    if (version < stkStreamOldest || version > stkStreamNewest) {
        return 0;
    }
    if (RwStreamRead(stream, &textureInfo, 0x58) != 0x58) {
        return 0;
    }
    if (textureInfo.unk00 != 6) {
        return 0;
    }
    if (RwStreamRead(stream, &rasterInfo, 0x10) != 0x10) {
        return 0;
    }
    raster = RwRasterCreate(rasterInfo.unk04, rasterInfo.unk06, rasterInfo.unk08, rasterInfo.unk00 | 0x80);
    if (raster == 0) {
        return 0;
    }
    ext = (RWdltexdicUnk02 *)((char *)raster + _RwGameCubeRasterExtOffset);
    ext->unk0C = rasterInfo.unk0A;
    ext->unk10 = rasterInfo.unk0B;
    ext->unk14 = rasterInfo.unk0C != 0 ? 1 : 0;
    if (!_rwDlTextureRasterCreate(raster, rasterInfo.unk09)) {
        RwRasterDestroy(raster);
        return 0;
    }
    raster->unk21 &= ~0x80;
    if (((unsigned char)raster->unk23 << 8 & 0x6000) != 0) {
        paletteSize = (1 << raster->unk14) * 2;
        if (paletteSize != RwStreamRead(stream, ext->unk20, paletteSize)) {
            return 0;
        }
        DCFlushRange(ext->unk20, (1 << raster->unk14) * 2);
    }
    lockedFlag = raster->unk23 & 0x10;
    raster->unk23 &= ~lockedFlag;
    if (RwStreamRead(stream, &dataSize, 4) != 4) {
        return 0;
    }
    if (dataSize != RwStreamRead(stream, ext->unk1C, dataSize)) {
        return 0;
    }
    DCFlushRange(ext->unk1C, dataSize);
    GXInvalidateTexAll();
    raster->unk23 = (unsigned char)(raster->unk23 | lockedFlag);
    texture = RwTextureCreate(raster);
    if (texture == 0) {
        RwRasterDestroy(raster);
        return 0;
    }
    (void)(texture->unk50 = (texture->unk50 & ~0xFF) | (unsigned char)((unsigned char)textureInfo.unk04 & 0xFF), texture);
    (void)(texture->unk50 = (texture->unk50 & ~0xF00) | ((textureInfo.unk04 >> 8 & 0xF) << 8 & 0xF00), texture);
    (void)(texture->unk50 = (texture->unk50 & ~0xF000) | ((textureInfo.unk04 >> 12 & 0xF) << 12 & 0xF000), texture);
    RwTextureSetName(texture, textureInfo.unk18);
    RwTextureSetMaskName(texture, textureInfo.unk38);
    RwGameCubeTextureSetLOD(texture, textureInfo.unk14, textureInfo.unk0C, textureInfo.unk10, textureInfo.unk08);
    *(RWbatexturUnk00 **)textureOut = texture;
    return 1;
}
