#include "gameware/dltextur.h"
#include "gameware/dlraster.h"
#include "gameware/dlrendst.h"
#include "gameware/dltoken.h"
#include "gameware/imports.h"

typedef struct RWdltexturUnk00 {
    GXTexObj unk00;
    unsigned int unk20;
} RWdltexturUnk00;

typedef struct RWdltexturUnk01 {
    GXTlutObj unk00;
    int unk0C;
    unsigned char unk10[0xC];
    void *unk1C;
    unsigned char unk20[0xC];
    GXTexRegion *unk2C;
    unsigned short unk30;
    unsigned char unk32;
} RWdltexturUnk01;

static int _RwDlFilterModeConvTable[7][2] = {
    {0, 0}, {0, 0}, {1, 1}, {2, 0}, {3, 1}, {4, 0}, {5, 1},
};
static int _RwDlAddressConvTable[5] = {0, 1, 2, 0, 0};
static RWbatexturUnk00 *_RwDlTextureCache[8] = {0};

int _RwGameCubeTextureExtOffset;

static void *_rwDlTextureConst(void *arg0, int arg1, int arg2)
{
    RWdltexturUnk00 *ext = (RWdltexturUnk00 *)((unsigned char *)arg0 + _RwGameCubeTextureExtOffset);

    ext->unk20 = 0x1000000;
    return arg0;
}

static void *_rwDlTextureDest(void *arg0, int arg1, int arg2)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        if (arg0 == _RwDlTextureCache[slot]) {
            _RwDlTextureCache[slot] = 0;
        }
    }
    return arg0;
}

void _rwDlTextureCacheInit(void)
{
    unsigned int slot = 8;

    while (slot-- != 0) {
        _RwDlTextureCache[slot] = 0;
    }
}

void _rwDlTexturePluginAttach(void)
{
    _RwGameCubeTextureExtOffset = RwTextureRegisterPlugin(0x24, 0x40C, _rwDlTextureConst, _rwDlTextureDest, 0);
}

static void _rwGameCubeTextureSetLOD(RWbatexturUnk00 *arg0, float arg1, int arg2, int arg3, int arg4,
                                     unsigned int arg5)
{
    RWbarasterUnk00 *raster;
    RWdltexturUnk00 *ext;
    RWdltexturUnk01 *rasterExt;
    int format;
    int minFilter;
    int magFilter;
    unsigned int palette;

    ext = (RWdltexturUnk00 *)((unsigned char *)arg0 + _RwGameCubeTextureExtOffset);
    raster = arg0->unk00;
    rasterExt = (RWdltexturUnk01 *)((unsigned char *)raster->unk00 + _RwGameCubeRasterExtOffset);
    format = (unsigned char)raster->unk23 << 8;
    if ((format & 0x6000) != 0) {
        GXBool mipmap;

        if ((ext->unk20 & 0x2000000) != 0) {
            palette = GXGetTexObjTlut(&ext->unk00);
        } else {
            palette = arg5;
        }
        if ((format & 0x8000) != 0) {
            mipmap = 1;
        } else {
            mipmap = 0;
        }
        GXInitTexObjCI(&ext->unk00, rasterExt->unk1C, raster->unk0C, raster->unk10, rasterExt->unk0C,
                       _RwDlAddressConvTable[(arg0->unk50 & 0xF00) >> 8],
                       _RwDlAddressConvTable[(arg0->unk50 & 0xF000) >> 12], mipmap, palette);
        if ((int)(arg0->unk50 & 0xFF) == 6 || (int)(arg0->unk50 & 0xFF) == 5) {
            minFilter = _RwDlFilterModeConvTable[4][0];
            magFilter = _RwDlFilterModeConvTable[4][1];
        } else {
            minFilter = _RwDlFilterModeConvTable[arg0->unk50 & 0xFF][0];
            magFilter = _RwDlFilterModeConvTable[arg0->unk50 & 0xFF][1];
        }
    } else {
        GXBool mipmap;

        if ((format & 0x8000) != 0) {
            mipmap = 1;
        } else {
            mipmap = 0;
        }
        GXInitTexObj(&ext->unk00, rasterExt->unk1C, raster->unk0C, raster->unk10, rasterExt->unk0C,
                     _RwDlAddressConvTable[(arg0->unk50 & 0xF00) >> 8],
                     _RwDlAddressConvTable[(arg0->unk50 & 0xF000) >> 12], mipmap);
        minFilter = _RwDlFilterModeConvTable[arg0->unk50 & 0xFF][0];
        magFilter = _RwDlFilterModeConvTable[arg0->unk50 & 0xFF][1];
    }
    GXInitTexObjLOD(&ext->unk00, minFilter, magFilter, 0.0f, rasterExt->unk32, arg1, arg2, arg3, arg4);
    ext->unk20 = ((ext->unk20 & 0xFFFF0000) | (arg0->unk50 & 0xFFFF)) & ~0x1000000;
}

void _rwDlTextureSet(RWbatexturUnk00 *arg0, int arg1)
{
    RWbarasterUnk00 *raster;
    RWdltexturUnk01 *rasterExt;
    RWdltexturUnk00 *ext;

    if (arg0 == 0) {
        arg0 = _RwDlTexture;
        _rwDlTextureSetRaster(arg0, _RwDlRasterWhite, 0);
    }
    raster = arg0->unk00;
    rasterExt = (RWdltexturUnk01 *)((unsigned char *)raster->unk00 + _RwGameCubeRasterExtOffset);
    ext = (RWdltexturUnk00 *)((unsigned char *)arg0 + _RwGameCubeTextureExtOffset);
    rasterExt->unk30 = (unsigned short)_RwDlTokenCurrent;
    if ((((unsigned char)raster->unk23 << 8) & 0x6000) != 0) {
        if ((ext->unk20 & 0x1000000) != 0) {
            _rwGameCubeTextureSetLOD(arg0, 0.0f, 1, 1, 0, arg1);
        } else if ((arg0->unk50 & 0xFFFF) != (ext->unk20 & 0xFFFF)) {
            _rwGameCubeTextureSetLOD(arg0, GXGetTexObjLODBias(&ext->unk00), GXGetTexObjBiasClamp(&ext->unk00),
                                     GXGetTexObjEdgeLOD(&ext->unk00), GXGetTexObjMaxAniso(&ext->unk00), arg1);
        } else if ((ext->unk20 & 0x2000000) == 0 && arg1 != GXGetTexObjTlut(&ext->unk00)) {
            _rwGameCubeTextureSetLOD(arg0, GXGetTexObjLODBias(&ext->unk00), GXGetTexObjBiasClamp(&ext->unk00),
                                     GXGetTexObjEdgeLOD(&ext->unk00), GXGetTexObjMaxAniso(&ext->unk00), arg1);
        }
        if ((ext->unk20 & 0x2000000) == 0) {
            GXLoadTlut(&rasterExt->unk00, arg1);
        }
    } else if ((ext->unk20 & 0x1000000) != 0) {
        _rwGameCubeTextureSetLOD(arg0, 0.0f, 1, 1, 0, 0);
    } else if ((arg0->unk50 & 0xFFFF) != (ext->unk20 & 0xFFFF)) {
        _rwGameCubeTextureSetLOD(arg0, GXGetTexObjLODBias(&ext->unk00), GXGetTexObjBiasClamp(&ext->unk00),
                                 GXGetTexObjEdgeLOD(&ext->unk00), GXGetTexObjMaxAniso(&ext->unk00), 0);
    }
    if ((ext->unk20 & 0x2000000) == 0) {
        GXLoadTexObj(&ext->unk00, arg1);
    } else {
        GXLoadTexObjPreLoaded(&ext->unk00, rasterExt->unk2C, arg1);
    }
    _RwDlTextureCache[arg1] = arg0;
}

void RwGameCubeTextureSetLOD(RWbatexturUnk00 *arg0, float arg1, int arg2, int arg3, int arg4)
{
    _rwGameCubeTextureSetLOD(arg0, arg1, arg2, arg3, arg4, 0);
}
