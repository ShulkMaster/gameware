#include "gameware/dlsprite.h"
#include "gameware/baerr.h"
#include "gameware/baimage.h"
#include "gameware/baraster.h"
#include "gameware/dldevice.h"
#include "gameware/dlraster.h"
#include "gameware/dlrendst.h"
#include "gameware/imports.h"

static RWbarasterUnk00 *_RwDlRasterTarget;

static void _rwDlRasterRenderQuadInit(RWbarasterUnk03 *arg0)
{
    static float projVector[7] = {1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f};
    static Mtx posMatrix = {{1.0f, 0.0f, 0.0f, 0.5f}, {0.0f, 1.0f, 0.0f, 0.5f}, {0.0f, 0.0f, -1.0f, 0.0f}};

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 0, 3, 0);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(0, 1, 4, 60);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevOp(0, 3);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
    if (_RwDlRenderMode->unk18 != 0) {
        GXSetViewportJitter(0.0f, 0.0f, _RwDlRenderMode->unk04, _RwDlRenderMode->unk08, 0.0f, 1.0f,
                            VIGetNextField() ^ 1);
    } else {
        GXSetViewport(0.0f, 0.0f, _RwDlRenderMode->unk04, _RwDlRenderMode->unk08, 0.0f, 1.0f);
    }
    if (_RwDlFSAA == 0) {
        GXSetScissor(_RwDlRasterTarget->unk1C + arg0->unk00, _RwDlRasterTarget->unk1E + arg0->unk04, arg0->unk08,
                     arg0->unk0C);
    } else if (_RwDlFSAATop != 0) {
        if ((_RwDlRasterTarget->unk1E << 1) + arg0->unk04 + arg0->unk0C <= _RwDlHalfHeight + 2) {
            GXSetScissor(_RwDlRasterTarget->unk1C + arg0->unk00, (_RwDlRasterTarget->unk1E << 1) + arg0->unk04,
                         arg0->unk08, arg0->unk0C);
        } else if ((_RwDlRasterTarget->unk1E << 1) + arg0->unk04 > _RwDlHalfHeight + 2) {
            GXSetScissor(0, 0, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
        } else {
            GXSetScissor(_RwDlRasterTarget->unk1C + arg0->unk00, (_RwDlRasterTarget->unk1E << 1) + arg0->unk04,
                         arg0->unk08,
                         _RwDlHalfHeight + 2 - ((_RwDlRasterTarget->unk1E << 1) + arg0->unk04));
        }
        GXSetScissorBoxOffset(0, 0);
    } else {
        if ((_RwDlRasterTarget->unk1E << 1) + arg0->unk04 >= _RwDlHalfHeight - 2) {
            GXSetScissor(_RwDlRasterTarget->unk1C + arg0->unk00, (_RwDlRasterTarget->unk1E << 1) + arg0->unk04,
                         arg0->unk08, arg0->unk0C);
        } else if ((_RwDlRasterTarget->unk1E << 1) + arg0->unk04 + arg0->unk0C < _RwDlHalfHeight - 2) {
            GXSetScissor(0, _RwDlHalfHeight - 2, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
        } else {
            GXSetScissor(_RwDlRasterTarget->unk1C + arg0->unk00, _RwDlHalfHeight - 2, arg0->unk08,
                         (_RwDlRasterTarget->unk1E << 1) + arg0->unk04 + arg0->unk0C - (_RwDlHalfHeight - 2));
        }
        GXSetScissorBoxOffset(0, _RwDlHalfHeight - 2);
    }
    projVector[1] = 2.0f / _RwDlRenderMode->unk04;
    projVector[3] = -2.0f / _RwDlRenderMode->unk08;
    GXSetProjectionv(projVector);
    GXLoadPosMtxImm(posMatrix, 0);
    GXSetCurrentMtx(0);
}

static void _rwDlRasterRenderQuad(RWbarasterUnk00 *arg0, RWbarasterUnk03 *arg1, int arg2, int arg3)
{
    RWbarasterUnk00 *texture = arg0->unk00;
    void *savedFog;
    void *savedTexFilter;
    void *savedTexAddrU;
    void *savedTexAddrV;
    void *savedTexRaster;

    _rwDlGetRenderState(14, &savedFog);
    _rwDlGetRenderState(9, &savedTexFilter);
    _rwDlGetRenderState(3, &savedTexAddrU);
    _rwDlGetRenderState(4, &savedTexAddrV);
    _rwDlGetRenderState(1, &savedTexRaster);
    GXSetCullMode(0);
    if (arg3 != 0) {
        _rwDlSetRenderStateSrcDestBlend(5, 6);
    } else {
        _rwDlSetRenderStateSrcDestBlend(2, 1);
    }
    _rwDlSetRenderState(14, 0);
    _rwDlSetRenderState(9, (void *)(arg2 ? 2 : 1));
    _rwDlSetRenderState(2, (void *)3);
    _rwDlSetRenderState(1, texture);
    _rwDlTextureRasterFlush();
    _rwDlRasterRenderQuadInit(arg1);
    GXBegin(0x80, 0, 4);
    if (arg2 != 0) {
        float invWidth = 1.0f / texture->unk0C;
        float invHeight = 1.0f / texture->unk10;

        GXPosition2s16(_RwDlRasterTarget->unk1C + arg1->unk00, _RwDlRasterTarget->unk1E + arg1->unk04);
        GXTexCoord2f32(arg0->unk1C * invWidth, arg0->unk1E * invHeight);
        GXPosition2s16(_RwDlRasterTarget->unk1C + arg1->unk00,
                       _RwDlRasterTarget->unk1E + arg1->unk04 + arg1->unk0C);
        GXTexCoord2f32(arg0->unk1C * invWidth, invHeight * (arg0->unk1E + arg0->unk10));
        GXPosition2s16(_RwDlRasterTarget->unk1C + arg1->unk00 + arg1->unk08,
                       _RwDlRasterTarget->unk1E + arg1->unk04 + arg1->unk0C);
        GXTexCoord2f32(invWidth * (arg0->unk1C + arg0->unk0C), invHeight * (arg0->unk1E + arg0->unk10));
        GXPosition2s16(_RwDlRasterTarget->unk1C + arg1->unk00 + arg1->unk08,
                       _RwDlRasterTarget->unk1E + arg1->unk04);
        GXTexCoord2f32(invWidth * (arg0->unk1C + arg0->unk0C), arg0->unk1E * invHeight);
    } else {
        float invWidth = 1.0f / texture->unk0C;
        float invHeight = 1.0f / texture->unk10;

        GXPosition2s16(_RwDlRasterTarget->unk1C + arg1->unk00, _RwDlRasterTarget->unk1E + arg1->unk04);
        GXTexCoord2f32(arg0->unk1C * invWidth, arg0->unk1E * invHeight);
        GXPosition2s16(_RwDlRasterTarget->unk1C + arg1->unk00,
                       _RwDlRasterTarget->unk1E + arg1->unk04 + arg0->unk10);
        GXTexCoord2f32(arg0->unk1C * invWidth, invHeight * (arg0->unk1E + arg0->unk10));
        GXPosition2s16(_RwDlRasterTarget->unk1C + arg1->unk00 + arg0->unk0C,
                       _RwDlRasterTarget->unk1E + arg1->unk04 + arg0->unk10);
        GXTexCoord2f32(invWidth * (arg0->unk1C + arg0->unk0C), invHeight * (arg0->unk1E + arg0->unk10));
        GXPosition2s16(_RwDlRasterTarget->unk1C + arg1->unk00 + arg0->unk0C,
                       _RwDlRasterTarget->unk1E + arg1->unk04);
        GXTexCoord2f32(invWidth * (arg0->unk1C + arg0->unk0C), arg0->unk1E * invHeight);
    }
    GXEnd();
    GXSetCullMode(_RwDlStateCache.unk0C - 1);
    _rwDlSetRenderStateSrcDestBlend(_RwDlStateCache.unk34, _RwDlStateCache.unk38);
    _rwDlSetRenderState(14, savedFog);
    _rwDlSetRenderState(9, savedTexFilter);
    _rwDlSetRenderState(3, savedTexAddrU);
    _rwDlSetRenderState(4, savedTexAddrV);
    _rwDlSetRenderState(1, savedTexRaster);
}

static int _rwDlRasterRenderGeneric(RWbarasterUnk00 *arg0, RWbarasterUnk03 *arg1, int arg2, int arg3)
{
    RWbarasterUnk03 area;

    area.unk00 = arg1->unk00;
    area.unk04 = arg1->unk04;
    if (arg2) {
        area.unk08 = arg1->unk08;
        area.unk0C = arg1->unk0C;
    } else {
        area.unk08 = arg0->unk0C;
        area.unk0C = arg0->unk10;
    }

    switch (_RwDlRasterTarget->unk20) {
    case 0:
    case 4:
    case 5: {
        RWbaerrUnk01 err;

        switch (arg0->unk20) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
            err.unk00 = 1;
            err.unk04 = _rwerror(2, "SRC, DST Raster render combination not supported");
            RwErrorSet(&err);
            return 0;
        }
        break;
    }
    case 2: {
        RWbaerrUnk01 err;

        switch (arg0->unk20) {
        case 0:
        case 4:
        case 5:
            _rwDlRasterRenderQuad(arg0, &area, arg2, arg3);
            break;
        case 1:
        case 2:
            err.unk00 = 1;
            err.unk04 = _rwerror(2, "SRC, DST Raster render combination not supported");
            RwErrorSet(&err);
            return 0;
        }
        break;
    }
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(2, "SRC, DST Raster render combination not supported");
        RwErrorSet(&err);
        return 0;
    }
    }
    return 1;
}

int _rwDlRasterRender(void *arg0, void *arg1, int arg2)
{
    return _rwDlRasterRenderGeneric(arg0, arg1, 0, 1);
}

int _rwDlRasterRenderFast(void *arg0, void *arg1, int arg2)
{
    return _rwDlRasterRenderGeneric(arg0, arg1, 0, 0);
}

int _rwDlRasterRenderScaled(void *arg0, void *arg1, int arg2)
{
    return _rwDlRasterRenderGeneric(arg0, arg1, 1, 1);
}

static void _rwDlRasterCamera_ZClearRectInit(RWbarasterUnk00 *arg0)
{
    static float projVector[7] = {1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f};
    static Mtx posMatrix = {{1.0f, 0.0f, 0.0f, 0.5f}, {0.0f, 1.0f, 0.0f, 0.5f}, {0.0f, 0.0f, -1.0f, 0.0f}};

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 255, 255, 4);
    GXSetTevOp(0, 4);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
    if (arg0->unk20 == 5) {
        RWdlrasterUnk00 *ext = (RWdlrasterUnk00 *)((unsigned char *)arg0->unk00 + _RwGameCubeRasterExtOffset);
        if (ext->unk14 & 1) {
            if (_RwDlPixelFormat != 1) {
                GXSetPixelFmt(1, 0);
                _RwDlCurPixelFormat = 1;
            }
        } else if (_RwDlPixelFormat != 0) {
            GXSetPixelFmt(0, 0);
            _RwDlCurPixelFormat = 0;
        }
        GXSetViewport(0.0f, 0.0f, 640.0f, 528.0f, 0.0f, 1.0f);
        GXSetScissor(0, 0, 640, 528);
        projVector[1] = 0.0031298904f;
        projVector[3] = -0.0037950664f;
    } else {
        if (_RwDlCurPixelFormat != _RwDlPixelFormat) {
            GXSetPixelFmt(_RwDlPixelFormat, 0);
            _RwDlCurPixelFormat = _RwDlPixelFormat;
        }
        if (_RwDlRenderMode->unk18 != 0) {
            GXSetViewportJitter(0.0f, 0.0f, _RwDlRenderMode->unk04, _RwDlRenderMode->unk08, 0.0f, 1.0f,
                                VIGetNextField() ^ 1);
        } else {
            GXSetViewport(0.0f, 0.0f, _RwDlRenderMode->unk04, _RwDlRenderMode->unk08, 0.0f, 1.0f);
        }
        if (_RwDlFSAA == 0) {
            GXSetScissor(0, 0, _RwDlRenderMode->unk04, _RwDlRenderMode->unk08);
        } else if (_RwDlFSAATop != 0) {
            GXSetScissor(0, 0, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
            GXSetScissorBoxOffset(0, 0);
        } else {
            GXSetScissor(0, _RwDlHalfHeight - 2, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
            GXSetScissorBoxOffset(0, _RwDlHalfHeight - 2);
        }
        projVector[1] = 2.0f / _RwDlRenderMode->unk04;
        projVector[3] = -2.0f / _RwDlRenderMode->unk08;
    }
    GXSetProjectionv(projVector);
    GXLoadPosMtxImm(posMatrix, 0);
    GXSetCurrentMtx(0);
}

void _rwDlRasterCamera_ZClearRect(RWbarasterUnk00 *arg0, RWbarasterUnk03 *arg1, RWbaimageUnk01 *arg2, int arg3)
{
    GXColor clearColor;
    int fogWasEnabled = 0;

    if ((arg3 & 1) != 0) {
        clearColor.r = arg2->unk00;
        clearColor.g = arg2->unk01;
        clearColor.b = arg2->unk02;
        clearColor.a = arg2->unk03;
        if ((arg3 & 2) != 0) {
            GXSetZMode(1, 7, 1);
        } else {
            GXSetZMode(1, 7, 0);
        }
    } else if ((arg3 & 2) != 0) {
        clearColor.r = 0;
        clearColor.g = 0;
        clearColor.b = 0;
        clearColor.a = 0xFF;
        GXSetZMode(1, 7, 1);
        GXSetColorUpdate(0);
    } else {
        return;
    }
    GXSetChanMatColor(4, clearColor);
    GXSetBlendMode(1, 1, 0, 0);
    GXSetCullMode(0);
    _rwDlRenderStateSetZCompLoc(1);
    if (_RwDlStateCache.unk10 != 0) {
        _rwDlRenderStateFogEnable(0);
        fogWasEnabled = 1;
    }
    _rwDlRasterCamera_ZClearRectInit(arg0);
    GXBegin(0x80, 0, 4);
    GXPosition3f32(arg1->unk00, arg1->unk04, 0.99999994f);
    GXPosition3f32(arg1->unk00, arg1->unk04 + arg1->unk0C, 0.99999994f);
    GXPosition3f32(arg1->unk00 + arg1->unk08, arg1->unk04 + arg1->unk0C, 0.99999994f);
    GXPosition3f32(arg1->unk00 + arg1->unk08, arg1->unk04, 0.99999994f);
    GXEnd();
    if (fogWasEnabled) {
        _rwDlRenderStateFogEnable(1);
    }
    _rwDlSetRenderStateSrcDestBlend(_RwDlStateCache.unk34, _RwDlStateCache.unk38);
    GXSetZMode(1, _RwDlStateCache.unk08, _RwDlStateCache.unk00);
    GXSetCullMode(_RwDlStateCache.unk0C - 1);
    GXSetColorUpdate(1);
}

static int _rwDlRasterClearGeneric(RWbarasterUnk00 *arg0, RWbarasterUnk03 *arg1, int arg2)
{
    switch (_RwDlRasterTarget->unk20) {
    case 2: {
        RWbaimageUnk01 color;
        RwRGBASetFromPixel(&color, arg2, (unsigned char)_RwDlRasterTarget->unk23 << 8);
        arg1->unk00 += _RwDlRasterTarget->unk1C;
        arg1->unk04 += _RwDlRasterTarget->unk1E;
        _rwDlRasterCamera_ZClearRect(arg0, arg1, &color, 1);
        break;
    }
    case 1:
        arg1->unk00 += _RwDlRasterTarget->unk1C;
        arg1->unk04 += _RwDlRasterTarget->unk1E;
        _rwDlRasterCamera_ZClearRect(arg0, arg1, 0, 2);
        break;
    case 0:
    case 4:
    case 5: {
        int locked = 0;
        if (_RwDlRasterTarget->unk00 == _RwDlRasterTarget && _RwDlRasterTarget->unk1C == 0
            && _RwDlRasterTarget->unk1E == 0 && _RwDlRasterTarget->unk0C == arg1->unk08
            && _RwDlRasterTarget->unk10 == arg1->unk0C) {
            if ((_RwDlRasterTarget->unk22 & 4) == 0) {
                locked = 1;
                RwRasterLock(_RwDlRasterTarget, 0, 9);
            }
            if (arg2 == 0 || arg2 == -1) {
                memset(_RwDlRasterTarget->unk04, arg2, _RwDlRasterTarget->unk18 * _RwDlRasterTarget->unk10);
                if (locked) {
                    RwRasterUnlock(_RwDlRasterTarget);
                }
                return 1;
            }
        } else if ((_RwDlRasterTarget->unk22 & 4) == 0) {
            locked = 1;
            RwRasterLock(_RwDlRasterTarget, 0, 3);
        }
        switch (_RwDlRasterTarget->unk14) {
        case 4: {
            unsigned char fill = (unsigned char)((arg2 << 4) & 0xF0) | (arg2 & 0xF);
            int y;
            for (y = 0; y < arg1->unk0C; y++) {
                unsigned char *row = _RwDlRasterTarget->unk04 + _RwDlRasterTarget->unk18 * (arg1->unk04 + y)
                                     + (arg1->unk00 >> 1);
                memset(row, fill, arg1->unk08 >> 1);
            }
            break;
        }
        case 8: {
            int y;
            for (y = 0; y < arg1->unk0C; y++) {
                unsigned char *row =
                    _RwDlRasterTarget->unk04 + _RwDlRasterTarget->unk18 * (arg1->unk04 + y) + arg1->unk00;
                memset(row, (unsigned char)arg2, arg1->unk08);
            }
            break;
        }
        case 16: {
            unsigned short value = arg2;
            int y;
            for (y = 0; y < arg1->unk0C; y++) {
                unsigned short *row = (unsigned short *)(_RwDlRasterTarget->unk04
                                                         + _RwDlRasterTarget->unk18 * (arg1->unk04 + y)
                                                         + arg1->unk00 * 2);
                int x;
                for (x = 0; x < arg1->unk08; x++) {
                    *row = value;
                    row++;
                }
            }
            break;
        }
        case 32: {
            int y;
            for (y = 0; y < arg1->unk0C; y++) {
                int *row = (int *)(_RwDlRasterTarget->unk04 + _RwDlRasterTarget->unk18 * (arg1->unk04 + y)
                                   + arg1->unk00 * 4);
                int x;
                for (x = 0; x < arg1->unk08; x++) {
                    *row = arg2;
                    row++;
                }
            }
            break;
        }
        case 12:
        default: {
            RWbaerrUnk01 err;
            err.unk00 = 1;
            err.unk04 = _rwerror(0x8000000C);
            RwErrorSet(&err);
            break;
        }
        }
        if (locked) {
            RwRasterUnlock(_RwDlRasterTarget);
        }
        break;
    }
    default: {
        RWbaerrUnk01 err;
        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000D);
        RwErrorSet(&err);
        return 0;
    }
    }
    return 1;
}

int _rwDlRasterClearRect(void *arg0, void *arg1, int arg2)
{
    return _rwDlRasterClearGeneric(_RwDlRasterTarget, arg1, arg2);
}

int _rwDlRasterClear(void *arg0, void *arg1, int arg2)
{
    RWbarasterUnk03 bounds;

    bounds.unk00 = 0;
    bounds.unk04 = 0;
    bounds.unk08 = _RwDlRasterTarget->unk0C;
    bounds.unk0C = _RwDlRasterTarget->unk10;
    return _rwDlRasterClearGeneric(_RwDlRasterTarget, &bounds, arg2);
}

int _rwDlSetRasterContext(void *arg0, void *arg1, int arg2)
{
    RWbarasterUnk00 *target = arg1;
    _RwDlRasterTarget = target;
    return 1;
}
