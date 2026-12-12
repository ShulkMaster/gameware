#include "gameware/baerr.h"
#include "gameware/badevice.h"
#include "gameware/batextur.h"
#include "gameware/dlraster.h"
#include "gameware/dlconvrt.h"
#include "gameware/dldevice.h"
#include "gameware/dlrendst.h"
#include "gameware/dltexdic.h"
#include "gameware/dltextur.h"
#include "gameware/dltoken.h"
#include "gameware/imports.h"

typedef struct RWdlrasterUnk01 {
    GXTlutObj unk00;
    int unk0C;
    int unk10;
    int unk14;
    unsigned char *unk18;
    unsigned char *unk1C;
    void *unk20;
    unsigned char *unk24;
    unsigned char *unk28;
    int unk2C;
    unsigned short unk30;
    unsigned char unk32;
    unsigned char unk33;
} RWdlrasterUnk01;

int _RwGameCubeRasterExtOffset;

void _rwDlRasterPluginAttach(void)
{
    _RwGameCubeRasterExtOffset = RwRasterRegisterPlugin(0x34, 0x40C, 0, 0, 0);
}

static unsigned int DlRasterGetMipLevelSize(RWbarasterUnk00 *arg0, unsigned char arg1)
{
    unsigned int size = 0;
    RWbarasterUnk00 *base = arg0->unk00;
    RWdlrasterUnk01 *ext = (RWdlrasterUnk01 *)((char *)base + _RwGameCubeRasterExtOffset);
    unsigned int width;
    unsigned int height;
    RWbaerrUnk01 err;

    if (arg0->unk22 & 6) {
        width = base->unk0C;
        height = base->unk10;
    } else {
        width = base->unk0C >> arg1;
        height = base->unk10 >> arg1;
        width = width == 0 ? 1 : width;
        height = height == 0 ? 1 : height;
    }

    switch (arg0->unk14) {
    case 4:
        width = (width + 7) & ~7;
        height = (height + 7) & ~7;
        size = (width * height) >> 1;
        break;
    case 8:
        width = (width + 7) & ~7;
        height = (height + 3) & ~3;
        size = width * height;
        break;
    case 16:
        width = (width + 3) & ~3;
        height = (height + 3) & ~3;
        size = (width * height) << 1;
        break;
    case 32:
        width = (width + 3) & ~3;
        height = (height + 3) & ~3;
        size = (width * height) << 2;
        break;
    case 24:
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        return 0;
    }
    size = (size + 31) & ~31;
    return size;
}

static int DlRasterGetMipLevelOffset(RWbarasterUnk00 *arg0, unsigned char arg1)
{
    int offset = 0;

    while (arg1-- != 0) {
        offset += DlRasterGetMipLevelSize(arg0, arg1);
    }
    return offset;
}

int _rwDlRasterGetSize(RWbarasterUnk00 *arg0)
{
    int size = 0;
    int numMipLevels;

    _rwDlRasterGetNumMipLevels(&numMipLevels, arg0, 0);
    while (numMipLevels-- != 0) {
        size += DlRasterGetMipLevelSize(arg0, numMipLevels);
    }
    return size;
}

int _rwDlRasterGetStride(RWbarasterUnk00 *arg0, unsigned char arg1)
{
    int stride = 0;
    int width = arg0->unk00->unk0C >> arg1;
    RWbaerrUnk01 err;

    width = width == 0 ? 1 : width;
    switch (arg0->unk14) {
    case 4:
        stride = ((width + 7) & ~7) >> 1;
        break;
    case 8:
        stride = (width + 7) & ~7;
        break;
    case 16:
        stride = ((width + 3) & ~3) << 1;
        break;
    case 32:
        stride = ((width + 3) & ~3) << 2;
        break;
    case 24:
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        return 0;
    }
    return stride;
}

static unsigned char DlRasterFindNumMipLevels(RWbarasterUnk00 *arg0)
{
    if ((((unsigned char)arg0->unk23 << 8) & 0x8000) != 0) {
        if (arg0->unk0C > arg0->unk10) {
            return (unsigned char)_rwDlFindMSB(arg0->unk0C) + 1;
        }
        return (unsigned char)_rwDlFindMSB(arg0->unk10) + 1;
    }
    return 1;
}

int _rwDlRasterGetNumMipLevels(int *arg0, RWbarasterUnk00 *arg1, int arg2)
{
    RWdlrasterUnk01 *ext = (RWdlrasterUnk01 *)((unsigned char *)arg1->unk00 + _RwGameCubeRasterExtOffset);

    (void)arg1;
    if (ext->unk32 != 0xFF) {
        *arg0 = ext->unk32 + 1;
    } else {
        *arg0 = DlRasterFindNumMipLevels(arg1);
    }
    return 1;
}

static void DlRasterTile(unsigned char *arg0, unsigned char *arg1, int arg2, int arg3, int arg4, int arg5)
{
    switch (arg4) {
    case 4: {
        int row;
        int col;
        int tilesAcross = ((arg2 + 7) & ~7) >> 3;

        for (row = 0; row < arg3; row++) {
            unsigned char *rowSrc;
            int tileRowBase;
            int rowInTile;

            rowSrc = arg1 + arg5 * row;
            rowInTile = (row & 7) << 3;
            tileRowBase = tilesAcross * (row >> 3);

            for (col = 0; col < arg2; col += 8) {
                unsigned int tilePos = rowInTile + ((tileRowBase + (col >> 3)) << 6);
                unsigned int dstOff = tilePos >> 1;

                memcpy(arg0 + dstOff, rowSrc + (col >> 1), 4);
            }
        }
        break;
    }
    case 8: {
        int row;
        int col;
        int tilesAcross = ((arg2 + 7) & ~7) >> 3;

        for (row = 0; row < arg3; row++) {
            unsigned char *rowSrc;
            int tileRowBase;
            int rowInTile;

            rowSrc = arg1 + arg5 * row;
            rowInTile = (row & 3) << 3;
            tileRowBase = tilesAcross * (row >> 2);

            for (col = 0; col < arg2; col += 8) {
                unsigned int tilePos = rowInTile + ((tileRowBase + (col >> 3)) << 5);
                unsigned int dstOff = tilePos;

                memcpy(arg0 + dstOff, rowSrc + col, 8);
            }
        }
        break;
    }
    case 16: {
        int row;
        int col;
        int tilesAcross = ((arg2 + 3) & ~3) >> 2;

        for (row = 0; row < arg3; row++) {
            unsigned char *rowSrc;
            int tileRowBase;
            int rowInTile;

            rowInTile = (row & 3) << 2;
            tileRowBase = tilesAcross * (row >> 2);
            rowSrc = arg1 + arg5 * row;

            for (col = 0; col < arg2; col += 4) {
                unsigned int tilePos = rowInTile + ((tileRowBase + (col >> 2)) << 4);
                unsigned int dstOff = tilePos << 1;

                memcpy(arg0 + dstOff, rowSrc + (col << 1), 8);
            }
        }
        break;
    }
    case 32: {
        int row;
        int col;
        int tilesAcross = ((arg2 + 3) & ~3) >> 2;

        for (row = 0; row < arg3; row++) {
            unsigned char *rowSrc;
            int tileBase;
            int tileRowBase;
            int rowInTile;

            rowSrc = arg1 + arg5 * row;
            tileBase = 0;
            rowInTile = (row & 3) << 2;
            tileRowBase = tilesAcross * (row >> 2);

            for (col = 0; col < arg2; col++) {
                unsigned int dstOff;

                if ((col & 3) == 0) {
                    tileBase = (tileRowBase + (col >> 2)) << 4;
                }
                dstOff = (tileBase << 2) + ((rowInTile + (col & 3)) << 1);
                *(unsigned short *)(arg0 + dstOff) = ((unsigned short *)rowSrc)[col * 2];
                *(unsigned short *)&arg0[dstOff + 0x20] = ((unsigned short *)rowSrc)[col * 2 + 1];
            }
        }
        break;
    }
    case 24:
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        break;
    }
    }
}

static void DlRasterUntile(unsigned char *arg0, unsigned char *arg1, int arg2, int arg3, int arg4, int arg5)
{
    switch (arg4) {
    case 4: {
        int row;
        int col;
        int tilesAcross = ((arg2 + 7) & ~7) >> 3;

        for (row = 0; row < arg3; row++) {
            unsigned char *rowDst;
            int tileRowBase;
            int rowInTile;

            rowDst = arg0 + arg5 * row;
            rowInTile = (row & 7) << 3;
            tileRowBase = tilesAcross * (row >> 3);

            for (col = 0; col < arg2; col += 8) {
                unsigned int tilePos = rowInTile + ((tileRowBase + (col >> 3)) << 6);
                unsigned int srcOff = tilePos >> 1;

                memcpy(rowDst + (col >> 1), arg1 + srcOff, 4);
            }
        }
        break;
    }
    case 8: {
        int row;
        int col;
        int tilesAcross = ((arg2 + 7) & ~7) >> 3;

        for (row = 0; row < arg3; row++) {
            unsigned char *rowDst;
            int tileRowBase;
            int rowInTile;

            rowDst = arg0 + arg5 * row;
            rowInTile = (row & 3) << 3;
            tileRowBase = tilesAcross * (row >> 2);

            for (col = 0; col < arg2; col += 8) {
                unsigned int tilePos = rowInTile + ((tileRowBase + (col >> 3)) << 5);
                unsigned int srcOff = tilePos;

                memcpy(rowDst + col, arg1 + srcOff, 8);
            }
        }
        break;
    }
    case 16: {
        int row;
        int col;
        int tilesAcross = ((arg2 + 3) & ~3) >> 2;

        for (row = 0; row < arg3; row++) {
            unsigned char *rowDst;
            int tileRowBase;
            int rowInTile;

            rowInTile = (row & 3) << 2;
            tileRowBase = tilesAcross * (row >> 2);
            rowDst = arg0 + arg5 * row;

            for (col = 0; col < arg2; col += 4) {
                unsigned int tilePos = rowInTile + ((tileRowBase + (col >> 2)) << 4);
                unsigned int srcOff = tilePos << 1;

                memcpy(rowDst + (col << 1), arg1 + srcOff, 8);
            }
        }
        break;
    }
    case 32: {
        int row;
        int col;
        int tilesAcross = ((arg2 + 3) & ~3) >> 2;

        for (row = 0; row < arg3; row++) {
            unsigned char *rowDst;
            int tileBase;
            int tileRowBase;
            int rowInTile;

            rowDst = arg0 + arg5 * row;
            tileBase = 0;
            rowInTile = (row & 3) << 2;
            tileRowBase = tilesAcross * (row >> 2);

            for (col = 0; col < arg2; col++) {
                unsigned int srcOff;

                if ((col & 3) == 0) {
                    tileBase = (tileRowBase + (col >> 2)) << 4;
                }
                srcOff = (tileBase << 2) + ((rowInTile + (col & 3)) << 1);
                ((unsigned short *)rowDst)[col * 2] = *(unsigned short *)(arg1 + srcOff);
                ((unsigned short *)rowDst)[col * 2 + 1] = *(unsigned short *)&arg1[srcOff + 0x20];
            }
        }
        break;
    }
    case 24:
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        break;
    }
    }
}

int _rwDlRasterLock(void *arg0, void *arg1, int arg2)
{
    void **bits = arg0;
    RWbarasterUnk00 *raster = arg1;
    RWbarasterUnk00 *parent = raster->unk00;
    unsigned char level = (arg2 & 0xFF00) >> 8;
    RWdlrasterUnk01 *ext = (RWdlrasterUnk01 *)((char *)parent + _RwGameCubeRasterExtOffset);
    unsigned char *levelData;
    int stride;
    int bufferRows;
    int width;
    int height;
    RWbaerrUnk01 lockErr;
    RWbaerrUnk01 depthErr;
    RWbaerrUnk01 typeErr;

    switch (raster->unk20 & 7) {
    case 0:
    case 4:
    case 5:
        levelData = ext->unk1C + DlRasterGetMipLevelOffset(raster, level);
        stride = _rwDlRasterGetStride(raster, level);
        if ((arg2 & 8) == 0) {
            bufferRows = parent->unk10 >> level;
            bufferRows = bufferRows == 0 ? 1 : bufferRows;
            ext->unk28 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(stride * bufferRows, 0x30411);
            if (ext->unk28 == 0) {
                return 0;
            }
        }
        if (parent == raster) {
            width = raster->unk0C >> level;
            height = raster->unk10 >> level;
            width = width == 0 ? 1 : width;
            height = height == 0 ? 1 : height;
            raster->unk28 = raster->unk0C;
            raster->unk2C = raster->unk10;
            raster->unk0C = width;
            raster->unk10 = height;
            if ((arg2 & 8) == 0) {
                raster->unk04 = ext->unk28;
            } else {
                raster->unk04 = levelData;
            }
        } else if ((arg2 & 8) == 0) {
            switch (raster->unk14) {
            case 4:
                raster->unk04 = ext->unk28 + stride * raster->unk1E + (raster->unk1C >> 1);
                break;
            case 8:
                raster->unk04 = ext->unk28 + stride * raster->unk1E + raster->unk1C;
                break;
            case 16:
                raster->unk04 = ext->unk28 + stride * raster->unk1E + (raster->unk1C << 1);
                break;
            case 32:
                raster->unk04 = ext->unk28 + stride * raster->unk1E + (raster->unk1C << 2);
                break;
            case 24:
            default:
                lockErr.unk00 = 1;
                lockErr.unk04 = _rwerror(0x8000000C);
                RwErrorSet(&lockErr);
                return 0;
            }
        } else {
            depthErr.unk00 = 1;
            depthErr.unk04 = _rwerror(0x8000000E);
            RwErrorSet(&depthErr);
            return 0;
        }
        ext->unk24 = levelData;
        raster->unk18 = stride;
        ext->unk33 = level;
        if (arg2 & 2) {
            if ((raster->unk20 & 7) == 5) {
                DCFlushRange(ext->unk24, DlRasterGetMipLevelSize(raster, level));
            }
            raster->unk22 |= 2;
            parent->unk22 |= 2;
            if ((arg2 & 8) == 0) {
                DlRasterUntile(ext->unk28, ext->unk24, parent->unk0C, parent->unk10, raster->unk14, raster->unk18);
            }
        }
        if (arg2 & 1) {
            raster->unk22 |= 4;
            parent->unk22 |= 4;
            if (ext->unk30 == _RwDlTokenCurrent) {
                GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
                _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % stkTokenLimit;
            }
            while (_rwDlTokenQueryDone(ext->unk30) == 0) {
            }
        }
        if (arg2 & 8) {
            raster->unk22 |= 0x20;
            parent->unk22 |= 0x20;
        }
        break;
    case 3:
    default:
        typeErr.unk00 = 1;
        typeErr.unk04 = _rwerror(0x8000000E);
        RwErrorSet(&typeErr);
        return 0;
    }
    *bits = raster->unk04;
    return 1;
}

int _rwDlRasterUnlock(void *arg0, void *arg1, int arg2)
{
    RWbarasterUnk00 *raster = arg1;
    RWbarasterUnk00 *base = raster->unk00;
    RWdlrasterUnk01 *ext = (RWdlrasterUnk01 *)((char *)base + _RwGameCubeRasterExtOffset);

    switch (raster->unk20 & 7) {
    case 0:
    case 4:
    case 5:
        if (raster->unk22 & 4) {
            if ((raster->unk22 & 0x20) == 0) {
                DlRasterTile(ext->unk24, ext->unk28, base->unk0C, base->unk10, raster->unk14, raster->unk18);
            }
            DCFlushRange(ext->unk24, DlRasterGetMipLevelSize(raster, ext->unk33));
            GXInvalidateTexAll();
        }
        if (base == raster) {
            raster->unk0C = raster->unk28;
            raster->unk10 = raster->unk2C;
        }
        if ((raster->unk22 & 0x20) == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(ext->unk28);
            ext->unk28 = 0;
        }
        raster->unk18 = 0;
        raster->unk04 = 0;
        if ((raster->unk22 & 4) && (raster->unk23 & 0x10) && ext->unk33 == 0) {
            ext->unk33 = 0xFF;
            raster->unk22 &= ~0x26;
            base->unk22 &= ~0x26;
            RwTextureRasterGenerateMipmaps(raster, 0);
        } else {
            ext->unk33 = 0xFF;
            raster->unk22 &= ~0x26;
            base->unk22 &= ~0x26;
        }
        break;
    case 3:
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000011);
        RwErrorSet(&err);
        return 0;
    }
    }
    return 1;
}

int _rwDlRasterLockPalette(void *arg0, void *arg1, int arg2)
{
    void **palette = arg0;
    RWbarasterUnk00 *raster = arg1;
    RWbaerrUnk01 err;
    RWdlrasterUnk01 *ext;
    int format;

    switch (raster->unk20 & 7) {
    case 0:
    case 4:
        if (raster == raster->unk00 && raster->unk08 == 0) {
            ext = (RWdlrasterUnk01 *)((unsigned char *)raster + _RwGameCubeRasterExtOffset);
            format = (unsigned char)raster->unk23 << 8;
            if (arg2 & 2) {
                raster->unk22 |= 8;
            }
            if (arg2 & 1) {
                raster->unk22 |= 0x10;
            }
            raster->unk08 = ext->unk20;
            *palette = raster->unk08;
        }
        return 1;
    case 3:
    case 5:
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000E);
        RwErrorSet(&err);
        return 0;
    }
}

int _rwDlRasterUnlockPalette(void *arg0, void *arg1, int arg2)
{
    RWbarasterUnk00 *raster = arg1;
    RWbaerrUnk01 err;
    RWdlrasterUnk01 *ext;

    switch (raster->unk20 & 7) {
    case 0:
    case 4:
        if (raster == raster->unk00) {
            ext = (RWdlrasterUnk01 *)((unsigned char *)raster + _RwGameCubeRasterExtOffset);
            if (raster->unk22 & 0x10) {
                DCFlushRange(ext->unk20, (1 << raster->unk14) * 2);
            }
            raster->unk22 &= ~0x18;
            raster->unk08 = 0;
        }
        return 1;
    case 3:
    case 5:
    default:
        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000011);
        RwErrorSet(&err);
        return 0;
    }
}

static int DlGetRasterFormat(RWbarasterUnk00 *arg0, int arg1)
{
    RWdlrasterUnk01 *ext = (RWdlrasterUnk01 *)((char *)arg0->unk00 + _RwGameCubeRasterExtOffset);
    unsigned int format = arg1 & 0xFF00;

    arg0->unk20 = arg1 & 7;
    arg0->unk21 = arg1 & ~7;
    switch (arg0->unk20) {
    case 5:
        if (format & 0x6000) {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(2, "rwRASTERTYPECAMERATEXTURE can not be palletized");
            RwErrorSet(&err);
            return 0;
        }
    case 0:
    case 4:
        if (!(format & 0xF00)) {
            switch (arg0->unk14) {
            case 0:
                if (arg0->unk20 == 5) {
                    format |= 0x200;
                    ext->unk0C = 4;
                    ext->unk14 = 0;
                    arg0->unk14 = 16;
                } else {
                    format |= 0x100;
                    ext->unk0C = 5;
                    ext->unk14 = 1;
                    if (format & 0x4000) {
                        arg0->unk14 = 4;
                    } else if (format & 0x2000) {
                        arg0->unk14 = 8;
                    } else {
                        arg0->unk14 = 16;
                    }
                }
                break;
            case 4:
                if (format & 0x4000) {
                    format |= 0x100;
                    ext->unk0C = 8;
                    ext->unk10 = 2;
                    ext->unk14 = 1;
                } else {
                    ext->unk0C = 0;
                    ext->unk14 = 0;
                }
                break;
            case 8:
                if (format & 0x2000) {
                    format |= 0x100;
                    ext->unk0C = 9;
                    ext->unk10 = 2;
                    ext->unk14 = 1;
                } else {
                    ext->unk0C = 1;
                    ext->unk14 = 0;
                }
                break;
            case 16:
                format |= 0x100;
                ext->unk0C = 5;
                ext->unk14 = 1;
                break;
            case 32:
                format |= 0x500;
                ext->unk0C = 6;
                ext->unk14 = 1;
                break;
            default: {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(0x8000000C);
                RwErrorSet(&err);
                return 0;
            }
            }
        } else {
            switch (format & 0xF00) {
            case 0xA00:
                if (format & 0x4000) {
                    ext->unk0C = 8;
                    ext->unk10 = 2;
                    arg0->unk14 = 4;
                } else if (format & 0x2000) {
                    ext->unk0C = 9;
                    ext->unk10 = 2;
                    arg0->unk14 = 8;
                } else {
                    ext->unk0C = 5;
                    arg0->unk14 = 16;
                }
                ext->unk14 = 0;
                break;
            case 0x200:
                if (format & 0x4000) {
                    ext->unk0C = 8;
                    ext->unk10 = 1;
                    arg0->unk14 = 4;
                } else if (format & 0x2000) {
                    ext->unk0C = 9;
                    ext->unk10 = 1;
                    arg0->unk14 = 8;
                } else {
                    ext->unk0C = 4;
                    arg0->unk14 = 16;
                }
                ext->unk14 = 0;
                break;
            case 0x300:
            case 0x100:
                if (format & 0x4000) {
                    ext->unk0C = 8;
                    ext->unk10 = 2;
                    arg0->unk14 = 4;
                } else if (format & 0x2000) {
                    ext->unk0C = 9;
                    ext->unk10 = 2;
                    arg0->unk14 = 8;
                } else {
                    ext->unk0C = 5;
                    arg0->unk14 = 16;
                }
                ext->unk14 = 1;
                break;
            case 0x600:
                if (format & 0x6000) {
                    RWbaerrUnk01 err;

                    err.unk00 = 1;
                    err.unk04 = _rwerror(2, "rwRASTERFORMAT888 invalid format");
                    RwErrorSet(&err);
                    return 0;
                }
                ext->unk0C = 6;
                ext->unk14 = 0;
                arg0->unk14 = 32;
                break;
            case 0x500:
                if (format & 0x6000) {
                    RWbaerrUnk01 err;

                    err.unk00 = 1;
                    err.unk04 = _rwerror(2, "rwRASTERFORMAT8888 invalid format");
                    RwErrorSet(&err);
                    return 0;
                }
                ext->unk0C = 6;
                ext->unk14 = 1;
                arg0->unk14 = 32;
                break;
            case 0x400: {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(2, "rwRASTERFORMATLUM8 invalid format");
                RwErrorSet(&err);
                return 0;
            }
            case 0x700: {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(2, "rwRASTERFORMAT16 invalid format");
                RwErrorSet(&err);
                return 0;
            }
            case 0x800: {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(2, "rwRASTERFORMAT24 invalid format");
                RwErrorSet(&err);
                return 0;
            }
            case 0x900: {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(2, "rwRASTERFORMAT32 invalid format");
                RwErrorSet(&err);
                return 0;
            }
            default: {
                RWbaerrUnk01 err;

                err.unk00 = 1;
                err.unk04 = _rwerror(0x8000000D);
                RwErrorSet(&err);
                return 0;
            }
            }
        }
        break;
    case 1:
    case 2:
        if (!(format & 0xF00)) {
            if (_RwDlRenderMode->unk19 != 0) {
                format |= 0x200;
                ext->unk0C = 4;
                ext->unk14 = 0;
                arg0->unk14 = 16;
            } else {
                format |= 0x600;
                ext->unk0C = 6;
                ext->unk14 = 0;
                arg0->unk14 = 32;
            }
        } else if (format != 0x700 || !_RwDlRenderMode->unk19
                   || (format == 0x800 && !_RwDlRenderMode->unk19)) {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(0x8000000D);
            RwErrorSet(&err);
            return 0;
        }
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000D);
        RwErrorSet(&err);
        return 0;
    }
    }
    arg0->unk23 = format >> 8;
    return 1;
}

int _rwDlTextureRasterCreate(RWbarasterUnk00 *arg0, unsigned char arg1)
{
    RWdlrasterUnk01 *ext = (RWdlrasterUnk01 *)((unsigned char *)arg0 + _RwGameCubeRasterExtOffset);
    int pixelBytes;

    ext->unk32 = arg1 - 1;
    pixelBytes = _rwDlRasterGetSize(arg0);
    if ((((unsigned char)arg0->unk23 << 8) & 0x6000) != 0) {
        int paletteBytes = (1 << arg0->unk14) * 2;
        RWbaerrUnk01 err;

        ext->unk18 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(pixelBytes + paletteBytes + 0x1F, 0x30411);
        if (ext->unk18 == 0) {
            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000013, pixelBytes + paletteBytes + 0x1F);
            RwErrorSet(&err);
            return 0;
        }
        ext->unk1C = (unsigned char *)(((unsigned int)ext->unk18 + 0x1F) & ~0x1F);
        ext->unk20 = ext->unk1C + pixelBytes;
        GXInitTlutObj(&ext->unk00, ext->unk20, ext->unk10, 1 << arg0->unk14);
    } else {
        RWbaerrUnk01 err;

        ext->unk18 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(pixelBytes + 0x1F, 0x30411);
        if (ext->unk18 == 0) {
            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000013, pixelBytes + 0x1F);
            RwErrorSet(&err);
            return 0;
        }
        ext->unk1C = (unsigned char *)(((unsigned int)ext->unk18 + 0x1F) & ~0x1F);
        if (arg0->unk20 == 5) {
            DCInvalidateRange(ext->unk1C, pixelBytes);
        }
    }
    return 1;
}

int _rwDlRasterCreate(void *arg0, void *arg1, int arg2)
{
    RWbarasterUnk00 *raster = arg1;
    RWdlrasterUnk01 *ext = (RWdlrasterUnk01 *)((char *)raster + _RwGameCubeRasterExtOffset);
    RWbaerrUnk01 surfaceErr;
    RWbaerrUnk01 badFormatErr;

    raster->unk18 = 0;
    ext->unk0C = 0xFF;
    ext->unk10 = 0xFF;
    ext->unk14 = 0;
    ext->unk18 = 0;
    ext->unk1C = 0;
    ext->unk20 = 0;
    ext->unk24 = 0;
    ext->unk28 = 0;
    ext->unk2C = 0;
    ext->unk30 = (unsigned short)_RwDlTokenLastSeen;
    ext->unk32 = 0xFF;
    ext->unk33 = 0xFF;
    if (DlGetRasterFormat(raster, arg2) == 0) {
        return 0;
    }
    if (raster->unk0C != 0 && raster->unk10 != 0) {
        switch (raster->unk20) {
        case 0:
        case 4:
        case 5:
            if ((raster->unk21 & 0x80) == 0) {
                if (_rwDlTextureRasterCreate(raster, DlRasterFindNumMipLevels(raster)) == 0) {
                    surfaceErr.unk00 = 1;
                    surfaceErr.unk04 = _rwerror(2, "Failed to create surface for texture");
                    RwErrorSet(&surfaceErr);
                    return 0;
                }
            }
            break;
        case 1:
        case 2:
            raster->unk21 = 0x80;
            break;
        case 3:
        default:
            badFormatErr.unk00 = 1;
            badFormatErr.unk04 = _rwerror(0x8000000D);
            RwErrorSet(&badFormatErr);
            return 0;
        }
    } else {
        raster->unk21 = 0x80;
        return 1;
    }
    return 1;
}

int _rwDlRasterDestroy(void *arg0, void *arg1, int arg2)
{
    RWdlrasterUnk01 *ext;
    RWbaerrUnk01 err;
    RWbarasterUnk00 *raster = arg1;

    if (raster->unk00 == raster) {
        if ((raster->unk21 & 0x80) == 0) {
            switch (raster->unk20) {
            case 0:
            case 4:
            case 5:
                ext = (RWdlrasterUnk01 *)((char *)raster + _RwGameCubeRasterExtOffset);
                if (ext->unk30 == _RwDlTokenCurrent) {
                    GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
                    _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % stkTokenLimit;
                }
                while (_rwDlTokenQueryDone(ext->unk30) == 0) {
                }
                if (_RwDlTexture != 0 && raster == _RwDlTexture->unk00) {
                    _rwDlTextureSetRaster(_RwDlTexture, 0, 0);
                }
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(ext->unk18);
                break;
            case 1:
            case 2:
                break;
            case 3:
            default:
                err.unk00 = 1;
                err.unk04 = _rwerror(0x8000000D);
                RwErrorSet(&err);
                return 0;
            }
        }
    }
    return 1;
}

int _rwDlTextureSetRaster(void *arg0, void *arg1, int arg2)
{
    RWdltexdicUnk03 *ext;

    ((RWbatexturUnk00 *)arg0)->unk00 = arg1;
    ext = (RWdltexdicUnk03 *)((unsigned char *)arg0 + _RwGameCubeTextureExtOffset);
    ext->unk20 = 0x1000000;
    return 1;
}

int _rwDlRasterSubRaster(void *arg0, void *arg1, int arg2)
{
    RWbarasterUnk00 *target = arg0;
    RWbarasterUnk00 *source = arg1;
    target->unk18 = source->unk18;
    target->unk14 = source->unk14;
    target->unk20 = source->unk20;
    target->unk23 = source->unk23;
    target->unk04 = 0;
    return 1;
}
