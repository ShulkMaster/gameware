#include "gameware/dl2drend.h"
#include "gameware/bacamera.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/batextur.h"
#include "gameware/dldevice.h"
#include "gameware/dlrendst.h"
#include "gameware/imports.h"

static int _rwDlPrimConvTbl[] = {0, 0xA8, 0xB0, 0x90, 0x98, 0xA0, 0xB8};

static float _rwDlProjectionMatrix[7];

void _rw2DRenderPrimitiveInit(void)
{
    static float projVector[7] = {1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f};
    static Mtx posMatrix = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f, 0.0f}};
    RWbacameraUnk04 *active;
    RWbarasterUnk00 *frameBuffer;

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
    if (_RwDlTexture->unk00 != 0) {
        GXSetVtxDesc(13, 1);
        GXSetVtxAttrFmt(0, 13, 1, 4, 0);
        GXSetTevOp(0, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen(0, 1, 4, 60);
        GXSetTevOrder(0, 0, 0, 4);
        _rwDlTextureRasterFlush();
    } else {
        GXSetNumTexGens(0);
        GXSetTevOrder(0, 255, 255, 4);
        GXSetTevOp(0, 4);
    }
    if (_RwDlRenderMode->unk18 != 0) {
        GXSetViewportJitter(0.0f, 0.0f, _RwDlRenderMode->unk04, _RwDlRenderMode->unk08, 0.0f, 1.0f,
                            VIGetNextField() ^ 1);
    } else {
        GXSetViewport(0.0f, 0.0f, _RwDlRenderMode->unk04, _RwDlRenderMode->unk08, 0.0f, 1.0f);
    }
    active = ((RWbadeviceUnk06 *)RwEngineInstance)->unk00;
    frameBuffer = active->unk60;
    projVector[1] = 2.0f / _RwDlRenderMode->unk04;
    projVector[3] = -2.0f / _RwDlRenderMode->unk08;
    GXGetProjectionv(_rwDlProjectionMatrix);
    GXSetProjectionv(projVector);
    posMatrix[0][3] = frameBuffer->unk1C + 0.5f;
    posMatrix[1][3] = frameBuffer->unk1E + 0.5f;
    GXLoadPosMtxImm(posMatrix, 0);
    GXSetCurrentMtx(0);
}

static void _rw2DRenderPrimativeTerm(void)
{
    RWbacameraUnk04 *active = ((RWbadeviceUnk06 *)RwEngineInstance)->unk00;
    RWbarasterUnk00 *frame = active->unk60;

    if (frame != frame->unk00) {
        if (!_RwDlFSAA) {
            if (_RwDlRenderMode->unk18) {
                GXSetViewportJitter(frame->unk1C, frame->unk1E, frame->unk0C, frame->unk10, 0.0f, 1.0f,
                                    VIGetNextField() ^ 1);
            } else {
                GXSetViewport(frame->unk1C, frame->unk1E, frame->unk0C, frame->unk10, 0.0f, 1.0f);
            }
            GXSetScissor(frame->unk1C, frame->unk1E, frame->unk0C, frame->unk10);
        } else {
            if (_RwDlRenderMode->unk18) {
                GXSetViewportJitter(frame->unk1C, frame->unk1E, frame->unk0C, frame->unk10, 0.0f, 1.0f,
                                    VIGetNextField() ^ 1);
            } else {
                GXSetViewport(frame->unk1C, frame->unk1E * 2, frame->unk0C, frame->unk10 * 2, 0.0f, 1.0f);
            }
            if (_RwDlFSAATop) {
                if ((frame->unk1E + frame->unk10) * 2 <= _RwDlHalfHeight + 2) {
                    GXSetScissor(frame->unk1C, frame->unk1E * 2, _RwDlRenderMode->unk04, frame->unk10 * 2);
                } else if (frame->unk1E * 2 > _RwDlHalfHeight + 2) {
                    GXSetScissor(0, 0, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
                } else {
                    GXSetScissor(frame->unk1C, frame->unk1E * 2, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
                }
                GXSetScissorBoxOffset(0, 0);
            } else {
                if (frame->unk1E * 2 >= _RwDlHalfHeight - 2) {
                    GXSetScissor(frame->unk1C, frame->unk1E * 2, _RwDlRenderMode->unk04, frame->unk10 * 2);
                } else if ((frame->unk1E + frame->unk10) * 2 < _RwDlHalfHeight + 2) {
                    GXSetScissor(0, _RwDlHalfHeight - 2, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
                } else {
                    GXSetScissor(frame->unk1C, _RwDlHalfHeight - 2, _RwDlRenderMode->unk04, frame->unk10 * 2);
                }
                GXSetScissorBoxOffset(0, _RwDlHalfHeight - 2);
            }
        }
    }
    GXSetProjectionv(_rwDlProjectionMatrix);
}

int _rwDlIm2DRenderTriangle(RWdl2drendUnk00 *arg0, int arg1, int arg2, int arg3, int arg4)
{
    RWdl2drendUnk00 *v0 = arg0 + arg2;
    RWdl2drendUnk00 *v1 = arg0 + arg3;
    RWdl2drendUnk00 *v2 = arg0 + arg4;

    _rw2DRenderPrimitiveInit();
    GXBegin(0x90, 0, 3);
    if (_RwDlTexture->unk00 != 0) {
        GXPosition3f32(v0->unk00, v0->unk04, v0->unk08);
        GXColor4u8(v0->unk0C[0], v0->unk0C[1], v0->unk0C[2], v0->unk0C[3]);
        GXTexCoord2f32(v0->unk10, v0->unk14);
        GXPosition3f32(v1->unk00, v1->unk04, v1->unk08);
        GXColor4u8(v1->unk0C[0], v1->unk0C[1], v1->unk0C[2], v1->unk0C[3]);
        GXTexCoord2f32(v1->unk10, v1->unk14);
        GXPosition3f32(v2->unk00, v2->unk04, v2->unk08);
        GXColor4u8(v2->unk0C[0], v2->unk0C[1], v2->unk0C[2], v2->unk0C[3]);
        GXTexCoord2f32(v2->unk10, v2->unk14);
    } else {
        GXPosition3f32(v0->unk00, v0->unk04, v0->unk08);
        GXColor4u8(v0->unk0C[0], v0->unk0C[1], v0->unk0C[2], v0->unk0C[3]);
        GXPosition3f32(v1->unk00, v1->unk04, v1->unk08);
        GXColor4u8(v1->unk0C[0], v1->unk0C[1], v1->unk0C[2], v1->unk0C[3]);
        GXPosition3f32(v2->unk00, v2->unk04, v2->unk08);
        GXColor4u8(v2->unk0C[0], v2->unk0C[1], v2->unk0C[2], v2->unk0C[3]);
    }
    GXEnd();
    _rw2DRenderPrimativeTerm();
    return 1;
}

int _rwDlIm2DRenderLine(RWdl2drendUnk00 *arg0, int arg1, int arg2, int arg3)
{
    RWdl2drendUnk00 *first;
    RWdl2drendUnk00 *second;

    first = &arg0[arg2];
    second = &arg0[arg3];
    _rw2DRenderPrimitiveInit();
    GXBegin(0xA8, 0, 2);
    if (_RwDlTexture->unk00) {
        GXPosition3f32(first->unk00, first->unk04, first->unk08);
        GXColor4u8(first->unk0C[0], first->unk0C[1], first->unk0C[2], first->unk0C[3]);
        GXTexCoord2f32(first->unk10, first->unk14);
        GXPosition3f32(second->unk00, second->unk04, second->unk08);
        GXColor4u8(second->unk0C[0], second->unk0C[1], second->unk0C[2], second->unk0C[3]);
        GXTexCoord2f32(second->unk10, second->unk14);
    } else {
        GXPosition3f32(first->unk00, first->unk04, first->unk08);
        GXColor4u8(first->unk0C[0], first->unk0C[1], first->unk0C[2], first->unk0C[3]);
        GXPosition3f32(second->unk00, second->unk04, second->unk08);
        GXColor4u8(second->unk0C[0], second->unk0C[1], second->unk0C[2], second->unk0C[3]);
    }
    GXEnd();
    _rw2DRenderPrimativeTerm();
    return 1;
}

int _rwDlIm2DRenderPrimitive(int arg0, RWdl2drendUnk00 *arg1, int arg2)
{
    RWbaerrUnk01 fault;
    int pairs;
    int triples;

    _rw2DRenderPrimitiveInit();
    GXBegin(_rwDlPrimConvTbl[arg0], 0, arg2);
    switch (arg0) {
    case 2:
    case 4:
    case 5:
        if (_RwDlTexture->unk00 != 0) {
            while (arg2-- != 0) {
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                GXTexCoord2f32(arg1->unk10, arg1->unk14);
                arg1++;
            }
        } else {
            while (arg2-- != 0) {
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                arg1++;
            }
        }
        break;
    case 1:
        pairs = arg2 >> 1;
        if (_RwDlTexture->unk00 != 0) {
            while (pairs-- != 0) {
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                GXTexCoord2f32(arg1->unk10, arg1->unk14);
                arg1++;
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                GXTexCoord2f32(arg1->unk10, arg1->unk14);
                arg1++;
            }
        } else {
            while (pairs-- != 0) {
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                arg1++;
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                arg1++;
            }
        }
        break;
    case 3:
        triples = arg2 / 3;
        if (_RwDlTexture->unk00 != 0) {
            while (triples-- != 0) {
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                GXTexCoord2f32(arg1->unk10, arg1->unk14);
                arg1++;
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                GXTexCoord2f32(arg1->unk10, arg1->unk14);
                arg1++;
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                GXTexCoord2f32(arg1->unk10, arg1->unk14);
                arg1++;
            }
        } else {
            while (triples-- != 0) {
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                arg1++;
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                arg1++;
                GXPosition3f32(arg1->unk00, arg1->unk04, arg1->unk08);
                GXColor4u8(arg1->unk0C[0], arg1->unk0C[1], arg1->unk0C[2], arg1->unk0C[3]);
                arg1++;
            }
        }
        break;
    default:
        fault.unk00 = 1;
        fault.unk04 = _rwerror(0x25);
        RwErrorSet(&fault);
        break;
    }
    GXEnd();
    _rw2DRenderPrimativeTerm();
    return 1;
}

int _rwDlIm2DRenderIndexedPrimitive(int arg0, RWdl2drendUnk00 *arg1, int arg2, unsigned short *arg3, int arg4)
{
    RWbaerrUnk01 fault;
    int pairs;
    int triples;

    _rw2DRenderPrimitiveInit();
    GXBegin(_rwDlPrimConvTbl[arg0], 0, arg4);
    switch (arg0) {
    case 2:
    case 4:
    case 5:
        if (_RwDlTexture->unk00 != 0) {
            while (arg4-- != 0) {
                RWdl2drendUnk00 *texDefault;
                texDefault = &arg1[*arg3];
                GXPosition3f32(texDefault->unk00, texDefault->unk04, texDefault->unk08);
                GXColor4u8(texDefault->unk0C[0], texDefault->unk0C[1], texDefault->unk0C[2], texDefault->unk0C[3]);
                GXTexCoord2f32(texDefault->unk10, texDefault->unk14);
                arg3++;
            }
        } else {
            while (arg4-- != 0) {
                RWdl2drendUnk00 *untexDefault;
                untexDefault = &arg1[*arg3];
                GXPosition3f32(untexDefault->unk00, untexDefault->unk04, untexDefault->unk08);
                GXColor4u8(untexDefault->unk0C[0], untexDefault->unk0C[1], untexDefault->unk0C[2], untexDefault->unk0C[3]);
                arg3++;
            }
        }
        break;
    case 1:
        pairs = arg4 >> 1;
        if (_RwDlTexture->unk00 != 0) {
            while (pairs-- != 0) {
                RWdl2drendUnk00 *texLine;
                texLine = &arg1[*arg3];
                GXPosition3f32(texLine->unk00, texLine->unk04, texLine->unk08);
                GXColor4u8(texLine->unk0C[0], texLine->unk0C[1], texLine->unk0C[2], texLine->unk0C[3]);
                GXTexCoord2f32(texLine->unk10, texLine->unk14);
                arg3++;
                texLine = &arg1[*arg3];
                GXPosition3f32(texLine->unk00, texLine->unk04, texLine->unk08);
                GXColor4u8(texLine->unk0C[0], texLine->unk0C[1], texLine->unk0C[2], texLine->unk0C[3]);
                GXTexCoord2f32(texLine->unk10, texLine->unk14);
                arg3++;
            }
        } else {
            while (pairs-- != 0) {
                RWdl2drendUnk00 *untexLine;
                untexLine = &arg1[*arg3];
                GXPosition3f32(untexLine->unk00, untexLine->unk04, untexLine->unk08);
                GXColor4u8(untexLine->unk0C[0], untexLine->unk0C[1], untexLine->unk0C[2], untexLine->unk0C[3]);
                arg3++;
                untexLine = &arg1[*arg3];
                GXPosition3f32(untexLine->unk00, untexLine->unk04, untexLine->unk08);
                GXColor4u8(untexLine->unk0C[0], untexLine->unk0C[1], untexLine->unk0C[2], untexLine->unk0C[3]);
                arg3++;
            }
        }
        break;
    case 3:
        triples = arg4 / 3;
        if (_RwDlTexture->unk00 != 0) {
            while (triples-- != 0) {
                RWdl2drendUnk00 *texTri;
                texTri = &arg1[*arg3];
                GXPosition3f32(texTri->unk00, texTri->unk04, texTri->unk08);
                GXColor4u8(texTri->unk0C[0], texTri->unk0C[1], texTri->unk0C[2], texTri->unk0C[3]);
                GXTexCoord2f32(texTri->unk10, texTri->unk14);
                arg3++;
                texTri = &arg1[*arg3];
                GXPosition3f32(texTri->unk00, texTri->unk04, texTri->unk08);
                GXColor4u8(texTri->unk0C[0], texTri->unk0C[1], texTri->unk0C[2], texTri->unk0C[3]);
                GXTexCoord2f32(texTri->unk10, texTri->unk14);
                arg3++;
                texTri = &arg1[*arg3];
                GXPosition3f32(texTri->unk00, texTri->unk04, texTri->unk08);
                GXColor4u8(texTri->unk0C[0], texTri->unk0C[1], texTri->unk0C[2], texTri->unk0C[3]);
                GXTexCoord2f32(texTri->unk10, texTri->unk14);
                arg3++;
            }
        } else {
            while (triples-- != 0) {
                RWdl2drendUnk00 *untexTri;
                untexTri = &arg1[*arg3];
                GXPosition3f32(untexTri->unk00, untexTri->unk04, untexTri->unk08);
                GXColor4u8(untexTri->unk0C[0], untexTri->unk0C[1], untexTri->unk0C[2], untexTri->unk0C[3]);
                arg3++;
                untexTri = &arg1[*arg3];
                GXPosition3f32(untexTri->unk00, untexTri->unk04, untexTri->unk08);
                GXColor4u8(untexTri->unk0C[0], untexTri->unk0C[1], untexTri->unk0C[2], untexTri->unk0C[3]);
                arg3++;
                untexTri = &arg1[*arg3];
                GXPosition3f32(untexTri->unk00, untexTri->unk04, untexTri->unk08);
                GXColor4u8(untexTri->unk0C[0], untexTri->unk0C[1], untexTri->unk0C[2], untexTri->unk0C[3]);
                arg3++;
            }
        }
        break;
    default:
        fault.unk00 = 1;
        fault.unk04 = _rwerror(0x25);
        RwErrorSet(&fault);
        break;
    }
    GXEnd();
    _rw2DRenderPrimativeTerm();
    return 1;
}
