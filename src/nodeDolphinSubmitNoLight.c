#include "gameware/nodeDolphinSubmitNoLight.h"
#include "gameware/baim3d.h"
#include "gameware/baerr.h"
#include "gameware/dldevice.h"
#include "gameware/dlrendst.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXVert.h"

static int _rwDlPrimConvTbl[] = {0, 0xA8, 0xB0, 0x90, 0x98, 0xA0, 0xB8};

static RWbaim3dUnk02 *_rwDlImmPool;

static unsigned int _rwDlImmInstanceNode(RWp2coreUnk02 *arg0, RWp2coreUnk05 *arg1)
{
    _rwDlImmPool = arg1->unk00;
    return 1;
}

RWp2coreUnk03 *RxNodeDefinitionGetGameCubeImmInstance(void)
{
    static char _ImmInstance_csl[] = "ImmInstance.csl";
    static RWp2coreUnk03 nodeImmInstanceCSL = {_ImmInstance_csl, {_rwDlImmInstanceNode}};

    return &nodeImmInstanceCSL;
}

static void _rw3DRenderPrimitiveInit(RWbaim3dUnk01 *arg0)
{
    _rwDlTransformSetup(arg0->unk04, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
    if ((arg0->unk00 & 1) != 0) {
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        GXSetTevOp(0, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen(0, 1, 4, 0x3C);
        GXSetTevOrder(0, 0, 0, 4);
        _rwDlTextureRasterFlush();
    } else {
        GXSetNumTexGens(0);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
}

static unsigned int DlSubmitNode(RWp2coreUnk02 *arg0, RWp2coreUnk05 *arg1)
{
    RWbaim3dUnk01 *prim;
    RWbaim3dUnk05 *pts;
    unsigned short *order;
    RWbaim3dUnk05 *stripUv;
    RWbaim3dUnk05 *stripPlain;
    RWbaim3dUnk05 *triUv;
    RWbaim3dUnk05 *triPlain;
    RWbaim3dUnk05 *segUv;
    RWbaim3dUnk05 *segPlain;
    unsigned short stripLeft;
    unsigned short triLeft;
    unsigned short segLeft;
    unsigned short stripRun;
    unsigned short triRun;
    unsigned short segRun;
    RWbaerrUnk01 idxFault;
    RWbaerrUnk01 rawFault;

    prim = &_rwDlImmPool->unk0C;
    pts = _rwDlImmPool->unk04;
    if ((void *)0 != prim->unk28) {
        order = prim->unk28;
        _rw3DRenderPrimitiveInit(prim);
        GXBegin(_rwDlPrimConvTbl[prim->unk24], 0, prim->unk2C);
        switch (prim->unk24) {
        case 4:
        case 5:
        case 2:
            stripLeft = prim->unk2C;
            if ((prim->unk00 & 1) != 0) {
                while (stripLeft-- != 0) {
                    stripUv = pts + *order;
                    GXPosition3f32(stripUv->unk00.unk00, stripUv->unk00.unk04, stripUv->unk00.unk08);
                    GXColor4u8(stripUv->unk18[0], stripUv->unk18[1], stripUv->unk18[2], stripUv->unk18[3]);
                    GXTexCoord2f32(stripUv->unk1C, stripUv->unk20);
                    order += 1;
                }
            } else {
                while (stripLeft-- != 0) {
                    stripPlain = pts + *order;
                    GXPosition3f32(stripPlain->unk00.unk00, stripPlain->unk00.unk04, stripPlain->unk00.unk08);
                    GXColor4u8(stripPlain->unk18[0], stripPlain->unk18[1], stripPlain->unk18[2], stripPlain->unk18[3]);
                    order += 1;
                }
            }
            break;
        case 3:
            triLeft = prim->unk2C / 3;
            if ((prim->unk00 & 1) != 0) {
                while (triLeft-- != 0) {
                    triUv = pts + *order;
                    GXPosition3f32(triUv->unk00.unk00, triUv->unk00.unk04, triUv->unk00.unk08);
                    GXColor4u8(triUv->unk18[0], triUv->unk18[1], triUv->unk18[2], triUv->unk18[3]);
                    GXTexCoord2f32(triUv->unk1C, triUv->unk20);
                    order += 1;
                    triUv = pts + *order;
                    GXPosition3f32(triUv->unk00.unk00, triUv->unk00.unk04, triUv->unk00.unk08);
                    GXColor4u8(triUv->unk18[0], triUv->unk18[1], triUv->unk18[2], triUv->unk18[3]);
                    GXTexCoord2f32(triUv->unk1C, triUv->unk20);
                    order += 1;
                    triUv = pts + *order;
                    GXPosition3f32(triUv->unk00.unk00, triUv->unk00.unk04, triUv->unk00.unk08);
                    GXColor4u8(triUv->unk18[0], triUv->unk18[1], triUv->unk18[2], triUv->unk18[3]);
                    GXTexCoord2f32(triUv->unk1C, triUv->unk20);
                    order += 1;
                }
            } else {
                while (triLeft-- != 0) {
                    triPlain = pts + *order;
                    GXPosition3f32(triPlain->unk00.unk00, triPlain->unk00.unk04, triPlain->unk00.unk08);
                    GXColor4u8(triPlain->unk18[0], triPlain->unk18[1], triPlain->unk18[2], triPlain->unk18[3]);
                    order += 1;
                    triPlain = pts + *order;
                    GXPosition3f32(triPlain->unk00.unk00, triPlain->unk00.unk04, triPlain->unk00.unk08);
                    GXColor4u8(triPlain->unk18[0], triPlain->unk18[1], triPlain->unk18[2], triPlain->unk18[3]);
                    order += 1;
                    triPlain = pts + *order;
                    GXPosition3f32(triPlain->unk00.unk00, triPlain->unk00.unk04, triPlain->unk00.unk08);
                    GXColor4u8(triPlain->unk18[0], triPlain->unk18[1], triPlain->unk18[2], triPlain->unk18[3]);
                    order += 1;
                }
            }
            break;
        case 1:
            segLeft = prim->unk2C >> 1;
            if ((prim->unk00 & 1) != 0) {
                while (segLeft-- != 0) {
                    segUv = pts + *order;
                    GXPosition3f32(segUv->unk00.unk00, segUv->unk00.unk04, segUv->unk00.unk08);
                    GXColor4u8(segUv->unk18[0], segUv->unk18[1], segUv->unk18[2], segUv->unk18[3]);
                    GXTexCoord2f32(segUv->unk1C, segUv->unk20);
                    order += 1;
                    segUv = pts + *order;
                    GXPosition3f32(segUv->unk00.unk00, segUv->unk00.unk04, segUv->unk00.unk08);
                    GXColor4u8(segUv->unk18[0], segUv->unk18[1], segUv->unk18[2], segUv->unk18[3]);
                    GXTexCoord2f32(segUv->unk1C, segUv->unk20);
                    order += 1;
                }
            } else {
                while (segLeft-- != 0) {
                    segPlain = pts + *order;
                    GXPosition3f32(segPlain->unk00.unk00, segPlain->unk00.unk04, segPlain->unk00.unk08);
                    GXColor4u8(segPlain->unk18[0], segPlain->unk18[1], segPlain->unk18[2], segPlain->unk18[3]);
                    order += 1;
                    segPlain = pts + *order;
                    GXPosition3f32(segPlain->unk00.unk00, segPlain->unk00.unk04, segPlain->unk00.unk08);
                    GXColor4u8(segPlain->unk18[0], segPlain->unk18[1], segPlain->unk18[2], segPlain->unk18[3]);
                    order += 1;
                }
            }
            break;
        default:
            idxFault.unk00 = 1;
            idxFault.unk04 = _rwerror(0x25);
            RwErrorSet(&idxFault);
            break;
        }
        GXEnd();
    } else {
        _rw3DRenderPrimitiveInit(prim);
        GXBegin(_rwDlPrimConvTbl[prim->unk24], 0, _rwDlImmPool->unk00);
        switch (prim->unk24) {
        case 4:
        case 5:
        case 2:
            stripRun = _rwDlImmPool->unk00;
            if ((prim->unk00 & 1) != 0) {
                while (stripRun-- != 0) {
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    GXTexCoord2f32(pts->unk1C, pts->unk20);
                    pts += 1;
                }
            } else {
                while (stripRun-- != 0) {
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    pts += 1;
                }
            }
            break;
        case 3:
            triRun = _rwDlImmPool->unk00 / 3;
            if ((prim->unk00 & 1) != 0) {
                while (triRun-- != 0) {
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    GXTexCoord2f32(pts->unk1C, pts->unk20);
                    pts += 1;
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    GXTexCoord2f32(pts->unk1C, pts->unk20);
                    pts += 1;
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    GXTexCoord2f32(pts->unk1C, pts->unk20);
                    pts += 1;
                }
            } else {
                while (triRun-- != 0) {
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    pts += 1;
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    pts += 1;
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    pts += 1;
                }
            }
            break;
        case 1:
            segRun = _rwDlImmPool->unk00 >> 1;
            if ((prim->unk00 & 1) != 0) {
                while (segRun-- != 0) {
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    GXTexCoord2f32(pts->unk1C, pts->unk20);
                    pts += 1;
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    GXTexCoord2f32(pts->unk1C, pts->unk20);
                    pts += 1;
                }
            } else {
                while (segRun-- != 0) {
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    pts += 1;
                    GXPosition3f32(pts->unk00.unk00, pts->unk00.unk04, pts->unk00.unk08);
                    GXColor4u8(pts->unk18[0], pts->unk18[1], pts->unk18[2], pts->unk18[3]);
                    pts += 1;
                }
            }
            break;
        default:
            rawFault.unk00 = 1;
            rawFault.unk04 = _rwerror(0x25);
            RwErrorSet(&rawFault);
            break;
        }
        GXEnd();
    }
    return 1;
}

RWp2coreUnk03 *RxNodeDefinitionGetGameCubeSubmitNoLight(void)
{
    static char _SubmitNoLight_csl[] = "SubmitNoLight.csl";
    static RWp2coreUnk03 nodeDlSubmitNoLightCSL = {_SubmitNoLight_csl, {DlSubmitNode}};

    return &nodeDlSubmitNoLightCSL;
}
