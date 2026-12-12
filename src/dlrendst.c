#include "gameware/dlrendst.h"
#include "gameware/bacamera.h"
#include "gameware/badevice.h"
#include "gameware/baraster.h"
#include "gameware/batextur.h"
#include "gameware/dlraster.h"
#include "gameware/dltextur.h"
#include "gameware/imports.h"

typedef struct RWdlrendstUnk00 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    unsigned int unk18;
    GXColor unk1C;
    int unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    unsigned char unk4C;
    unsigned char unk4D;
    unsigned char unk4E;
    unsigned char unk4F;
} RWdlrendstUnk00;

RWdlrendstUnk00 _RwDlStateCache;
RWbatexturUnk00 *_RwDlTexture;
RWbarasterUnk00 *_RwDlRasterWhite;

static int _RwDlFogConvTable[4] = {0, 2, 4, 5};

static int _RwDlBlendConvTable[12] = {0, 0, 1, 2, 3, 4, 5, 6, 7, 2, 3, 0};

void _rwDlRenderStateOpen(void)
{
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    RWbatexturUnk00 **filterSlot;
    RWbatexturUnk00 **addressSlot;
    unsigned char *pixels;

    _RwDlStateCache.unk10 = 0;
    _RwDlStateCache.unk14 = 1;
    _RwDlStateCache.unk18 = 0;
    _RwDlStateCache.unk1C.r = 0;
    _RwDlStateCache.unk1C.g = 0;
    _RwDlStateCache.unk1C.b = 0;
    _RwDlStateCache.unk1C.a = 0;
    _RwDlStateCache.unk24 = 5.0f;
    _RwDlStateCache.unk28 = 10.0f;
    _RwDlStateCache.unk2C = 0.05f;
    _RwDlStateCache.unk30 = 10.0f;
    _RwDlStateCache.unk20 = 0;
    _RwDlStateCache.unk00 = 1;
    _RwDlStateCache.unk04 = 1;
    _RwDlStateCache.unk3C = 1;
    _RwDlStateCache.unk34 = 5;
    _RwDlStateCache.unk38 = 6;
    _RwDlStateCache.unk0C = 2;
    _RwDlStateCache.unk08 = 3;
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    _RwDlStateCache.unk40 = 4;
    _RwDlStateCache.unk4C = 0;
    _RwDlStateCache.unk48 = 0;
    _RwDlStateCache.unk44 = 7;
    _RwDlStateCache.unk4D = 0;
    _RwDlStateCache.unk4E = 0;
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetCullMode(1);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(3, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(0, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(1, 0, 0, 0, 0, 0, 2);
    GXSetChanMatColor(2, white);
    GXSetChanMatColor(3, white);
    GXSetChanMatColor(0, white);
    GXSetChanMatColor(1, white);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetCopyClear(white, 0xFFFFFF);
    GXSetCurrentMtx(0);
    _rwDlTextureCacheInit();
    _RwDlTexture = RwTextureCreate(0);
    _RwDlTexture->unk50 = (_RwDlTexture->unk50 & ~0xFF) | 2;
    filterSlot = &_RwDlTexture;
    (void)filterSlot;
    _RwDlTexture->unk50 = (_RwDlTexture->unk50 & 0xFFFF00FF) | 0x1100;
    addressSlot = &_RwDlTexture;
    (void)addressSlot;
    _RwDlRasterWhite = RwRasterCreate(4, 4, 16, 0x204);
    pixels = RwRasterLock(_RwDlRasterWhite, 0, 9);
    memset(pixels, 0xFF, 0x20);
    RwRasterUnlock(_RwDlRasterWhite);
}

void _rwDlRenderStateClose(void)
{
    RwRasterDestroy(_RwDlRasterWhite);
    _RwDlRasterWhite = 0;
    RwTextureSetRaster(_RwDlTexture, 0);
    RwTextureDestroy(_RwDlTexture);
    _RwDlTexture = 0;
}

int _rwDlGetRenderState(int arg0, void *arg1)
{
    switch (arg0) {
    case 14:
        *(int *)arg1 = _RwDlStateCache.unk10;
        return 1;
    case 16:
        *(int *)arg1 = _RwDlStateCache.unk14;
        return 1;
    case 15:
        *(int *)arg1 = _RwDlStateCache.unk18;
        return 1;
    case 17:
        return 0;
    case 2:
        if ((int)((_RwDlTexture->unk50 & 0xF00) >> 8) == (int)((_RwDlTexture->unk50 & 0xF000) >> 12)) {
            *(int *)arg1 = (_RwDlTexture->unk50 & 0xF00) >> 8;
            return 1;
        }
        return 0;
    case 3:
        *(int *)arg1 = (_RwDlTexture->unk50 & 0xF00) >> 8;
        return 1;
    case 4:
        *(int *)arg1 = (_RwDlTexture->unk50 & 0xF000) >> 12;
        return 1;
    case 9:
        *(int *)arg1 = _RwDlTexture->unk50 & 0xFF;
        return 1;
    case 1:
        *(RWbarasterUnk00 **)arg1 = _RwDlTexture->unk00;
        return 1;
    case 8:
        *(int *)arg1 = _RwDlStateCache.unk00;
        return 1;
    case 6:
        *(int *)arg1 = _RwDlStateCache.unk04;
        return 1;
    case 10:
        *(int *)arg1 = _RwDlStateCache.unk34;
        return 1;
    case 11:
        *(int *)arg1 = _RwDlStateCache.unk38;
        return 1;
    case 7:
        *(int *)arg1 = 2;
        return 1;
    case 13:
        return 0;
    case 5:
        *(int *)arg1 = 1;
        return 1;
    case 20:
        *(int *)arg1 = _RwDlStateCache.unk0C;
        return 1;
    case 29:
        if (_RwDlStateCache.unk48 == 0 && _RwDlStateCache.unk44 == 7) {
            *(int *)arg1 = _RwDlStateCache.unk40 + 1;
        } else {
            *(int *)arg1 = 0;
        }
        return 1;
    case 30:
        *(int *)arg1 = _RwDlStateCache.unk4C;
        return 1;
    default:
        return 0;
    }
}

int _rwDlRenderStateFogEnable(int arg0)
{
    if (arg0 != 0) {
        if (_RwDlStateCache.unk10 == 0) {
            RWbacameraUnk04 *camera = ((RWbadeviceUnk06 *)RwEngineInstance)->unk00;
            if (camera != 0) {
                if (_RwDlStateCache.unk20 == 0) {
                    _RwDlStateCache.unk28 = camera->unk84;
                }
                _RwDlStateCache.unk24 = camera->unk88;
                _RwDlStateCache.unk2C = camera->unk80;
                _RwDlStateCache.unk30 = camera->unk84;
            }
            GXSetFog(_RwDlFogConvTable[_RwDlStateCache.unk14], _RwDlStateCache.unk24, _RwDlStateCache.unk28,
                     _RwDlStateCache.unk2C, _RwDlStateCache.unk30, _RwDlStateCache.unk1C);
            _RwDlStateCache.unk10 = 1;
        }
    } else {
        if (_RwDlStateCache.unk10 != 0) {
            GXSetFog(0, 5.0f, 10.0f, 0.05f, 10.0f, _RwDlStateCache.unk1C);
            _RwDlStateCache.unk10 = 0;
        }
    }
    return 1;
}

static int _rwDlRenderStateFogColor(unsigned int arg0)
{
    if (arg0 != _RwDlStateCache.unk18) {
        RWbacameraUnk04 *camera = ((RWbadeviceUnk06 *)RwEngineInstance)->unk00;

        _RwDlStateCache.unk1C.a = (arg0 >> 24) & 0xFF;
        _RwDlStateCache.unk1C.r = (arg0 >> 16) & 0xFF;
        _RwDlStateCache.unk1C.g = (arg0 >> 8) & 0xFF;
        _RwDlStateCache.unk1C.b = arg0 & 0xFF;
        GXSetFog(_RwDlFogConvTable[_RwDlStateCache.unk14], camera->unk88, camera->unk84, camera->unk80, camera->unk84,
                 _RwDlStateCache.unk1C);
        _RwDlStateCache.unk18 = arg0;
    }
    return 1;
}

static int _rwDlRenderStateFogType(int arg0)
{
    if (arg0 != _RwDlStateCache.unk14) {
        RWbacameraUnk04 *camera;

        if (arg0 != 1) {
            return 0;
        }
        camera = ((RWbadeviceUnk06 *)RwEngineInstance)->unk00;
        GXSetFog(_RwDlFogConvTable[arg0], camera->unk88, camera->unk84, camera->unk80, camera->unk84,
                 _RwDlStateCache.unk1C);
        _RwDlStateCache.unk14 = arg0;
    }
    return 1;
}

static int _rwDlRenderStateFogDensity(float arg0)
{
    return 0;
}

static int _rwDlRenderStateTextureAddress(int arg0)
{
    RWbatexturUnk00 **addressSlot;

    if (arg0 == 4) {
        return 0;
    }
    _RwDlTexture->unk50 = (_RwDlTexture->unk50 & 0xFFFF00FF) | (((arg0 << 8) & 0xF00) | ((arg0 << 12) & 0xF000));
    addressSlot = &_RwDlTexture;
    (void)addressSlot;
    return 1;
}

static int _rwDlRenderStateTextureAddressU(int arg0)
{
    RWbatexturUnk00 **addressSlot;

    if (arg0 == 4) {
        return 0;
    }
    _RwDlTexture->unk50 = (_RwDlTexture->unk50 & ~0xF00) | ((arg0 << 8) & 0xF00);
    addressSlot = &_RwDlTexture;
    (void)addressSlot;
    return 1;
}

static int _rwDlRenderStateTextureAddressV(int arg0)
{
    RWbatexturUnk00 **addressSlot;

    if (arg0 == 4) {
        return 0;
    }
    _RwDlTexture->unk50 = (_RwDlTexture->unk50 & ~0xF000) | ((arg0 << 12) & 0xF000);
    addressSlot = &_RwDlTexture;
    (void)addressSlot;
    return 1;
}

static int _rwDlRenderStateTextureFilter(unsigned int arg0)
{
    RWbatexturUnk00 **filterSlot;

    _RwDlTexture->unk50 = (_RwDlTexture->unk50 & ~0xFF) | (arg0 & 0xFF);
    filterSlot = &_RwDlTexture;
    (void)filterSlot;
    return 1;
}

static int _rwDlRenderStateTextureRaster(RWbarasterUnk00 *arg0)
{
    if (arg0 != _RwDlTexture->unk00) {
        _rwDlTextureSetRaster(_RwDlTexture, arg0, 0);
    }
    return 1;
}

void _rwDlRenderStateSetZCompLoc(int arg0)
{
    if (_RwDlStateCache.unk3C != arg0) {
        if (arg0 == 1) {
            GXSetAlphaCompare(7, 0, 0, 7, 0);
        } else {
            GXSetAlphaCompare(_RwDlStateCache.unk40, _RwDlStateCache.unk4C, _RwDlStateCache.unk48,
                              _RwDlStateCache.unk44, _RwDlStateCache.unk4D);
        }
        GXSetZCompLoc(arg0);
        _RwDlStateCache.unk3C = arg0;
    }
}

void _rwDlTextureRasterFlush(void)
{
    RWdlrasterUnk00 *rasterExt;
    int zCompLoc;

    if (_RwDlTexture->unk00 != 0) {
        _rwDlTextureSet(_RwDlTexture, 0);
        rasterExt = (RWdlrasterUnk00 *)((unsigned char *)_RwDlTexture->unk00 + _RwGameCubeRasterExtOffset);
        if ((rasterExt->unk14 & 1) != 0) {
            zCompLoc = 0;
        } else {
            zCompLoc = 1;
        }
        _rwDlRenderStateSetZCompLoc(zCompLoc);
    }
}

static int _rwDlRenderStateZWriteEnable(int arg0)
{
    if (arg0 != 0) {
        if (_RwDlStateCache.unk00 == 0) {
            GXSetZMode(1, _RwDlStateCache.unk08, 1);
            _RwDlStateCache.unk00 = 1;
        }
    } else {
        if (_RwDlStateCache.unk00 != 0) {
            GXSetZMode(1, _RwDlStateCache.unk08, 0);
            _RwDlStateCache.unk00 = 0;
        }
    }
    return 1;
}

static int _rwDlRenderStateZTestEnable(int arg0)
{
    if (arg0) {
        if (_RwDlStateCache.unk04 == 0) {
            GXSetZMode(1, 3, _RwDlStateCache.unk00);
            _RwDlStateCache.unk08 = 3;
            _RwDlStateCache.unk04 = 1;
        }
    } else if (_RwDlStateCache.unk04 != 0) {
        GXSetZMode(1, 7, _RwDlStateCache.unk00);
        _RwDlStateCache.unk08 = 7;
        _RwDlStateCache.unk04 = 0;
    }
    return 1;
}

void _rwDlSetRenderStateSrcDestBlend(int arg0, int arg1)
{
    int source;
    int destination;

    source = _RwDlBlendConvTable[arg0];
    destination = _RwDlBlendConvTable[arg1];

    GXSetBlendMode(1, source, destination, 0);
}

static int _rwDlRenderStateSrcBlend(int arg0)
{
    if (arg0 != _RwDlStateCache.unk34) {
        int source;
        int destination;

        switch (arg0) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            source = _RwDlBlendConvTable[arg0];
            destination = _RwDlBlendConvTable[_RwDlStateCache.unk38];
            GXSetBlendMode(1, source, destination, 0);
            _RwDlStateCache.unk34 = arg0;
            break;
        case 11:
        default:
            return 0;
        }
    }
    return 1;
}

static int _rwDlRenderStateDstBlend(int arg0)
{
    if (arg0 != _RwDlStateCache.unk38) {
        int source;
        int destination;

        switch (arg0) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            source = _RwDlBlendConvTable[_RwDlStateCache.unk34];
            destination = _RwDlBlendConvTable[arg0];
            GXSetBlendMode(1, source, destination, 0);
            _RwDlStateCache.unk38 = arg0;
            break;
        case 9:
        case 10:
        case 11:
        default:
            return 0;
        }
    }
    return 1;
}

static int _rwDlRenderStateCullMode(int arg0)
{
    if (arg0 != _RwDlStateCache.unk0C) {
        GXSetCullMode(arg0 - 1);
        _RwDlStateCache.unk0C = arg0;
    }
    return 1;
}

static int rwDlRenderStateAlphaTestFunction(int arg0)
{
    if (_RwDlStateCache.unk4E != 0) {
        if (_RwDlStateCache.unk3C != 1) {
            GXSetAlphaCompare(arg0 - 1, _RwDlStateCache.unk4C, 0, 7, 0);
        }
        _RwDlStateCache.unk40 = arg0 - 1;
        _RwDlStateCache.unk48 = 0;
        _RwDlStateCache.unk44 = 7;
        _RwDlStateCache.unk4D = 0;
    } else if (arg0 - 1 != _RwDlStateCache.unk40) {
        if (_RwDlStateCache.unk3C != 1) {
            GXSetAlphaCompare(arg0 - 1, _RwDlStateCache.unk4C, _RwDlStateCache.unk48, _RwDlStateCache.unk44,
                              _RwDlStateCache.unk4D);
        }
        _RwDlStateCache.unk40 = arg0 - 1;
    }
    return 1;
}

static int rwDlRenderStateAlphaTestFunctionRef(int arg0)
{
    if (arg0 != _RwDlStateCache.unk4C) {
        if (_RwDlStateCache.unk3C != 1) {
            GXSetAlphaCompare(_RwDlStateCache.unk40, arg0, _RwDlStateCache.unk48,
                              _RwDlStateCache.unk44, _RwDlStateCache.unk4D);
        }
        _RwDlStateCache.unk4C = arg0;
    }
    return 1;
}

int _rwDlSetRenderState(int arg0, void *arg1)
{
    int result = 0;

    switch (arg0) {
    case 14:
        result = _rwDlRenderStateFogEnable((int)arg1);
        break;
    case 15:
        result = _rwDlRenderStateFogColor((unsigned int)arg1);
        break;
    case 16:
        result = _rwDlRenderStateFogType((int)arg1);
        break;
    case 17:
        result = _rwDlRenderStateFogDensity(*(float *)arg1);
        break;
    case 2:
        result = _rwDlRenderStateTextureAddress((int)arg1);
        break;
    case 3:
        result = _rwDlRenderStateTextureAddressU((int)arg1);
        break;
    case 4:
        result = _rwDlRenderStateTextureAddressV((int)arg1);
        break;
    case 9:
        result = _rwDlRenderStateTextureFilter((unsigned int)arg1);
        break;
    case 1:
        result = _rwDlRenderStateTextureRaster(arg1);
        break;
    case 8:
        result = _rwDlRenderStateZWriteEnable((int)arg1);
        break;
    case 6:
        result = _rwDlRenderStateZTestEnable((int)arg1);
        break;
    case 10:
        result = _rwDlRenderStateSrcBlend((int)arg1);
        break;
    case 11:
        result = _rwDlRenderStateDstBlend((int)arg1);
        break;
    case 7:
        result = ((int)arg1 == 2) ? 1 : 0;
        break;
    case 13:
        result = 0;
        break;
    case 5:
        result = (int)arg1;
        break;
    case 20:
        result = _rwDlRenderStateCullMode((int)arg1);
        break;
    case 29:
        result = rwDlRenderStateAlphaTestFunction((int)arg1);
        break;
    case 30:
        result = rwDlRenderStateAlphaTestFunctionRef((int)arg1);
        break;
    }
    return result;
}
