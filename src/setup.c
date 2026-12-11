#include "gameware/setup.h"
#include "gameware/imports.h"

static const GXColor OpaqueWhite = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor OpaqueBlack = {0x00, 0x00, 0x00, 0xFF};

static inline void fn_packScaled(GXColor *arg0, float *arg1, float arg2)
{
    float gain;

    gain = arg2 * 255.0f;
    arg0->r = arg1[0] * gain;
    arg0->g = arg1[1] * gain;
    arg0->b = arg1[2] * gain;
    arg0->a = 0;
}

static void MatFunc1(float *arg0, unsigned char *arg1, float arg2)
{
    GXColor tint;

    tint.r = arg0[0] * arg2 * arg1[0];
    tint.g = arg0[1] * arg2 * arg1[1];
    tint.b = arg0[2] * arg2 * arg1[2];
    tint.a = 0;
    GXSetTevColor(1, *(GXColor *)arg1);
    GXSetTevColor(2, tint);
}

static void MatFunc2(float *arg0, unsigned char *arg1, float arg2)
{
    GXColor tint;

    fn_packScaled(&tint, arg0, arg2);
    GXSetTevColor(2, tint);
}

static void MatFunc3(float *arg0, unsigned char *arg1, float arg2)
{
    GXColor tint;

    fn_packScaled(&tint, arg0, arg2);
    GXSetChanAmbColor(0, tint);
}

static void MatFunc4(float *arg0, unsigned char *arg1, float arg2)
{
    GXColor tint;

    fn_packScaled(&tint, arg0, arg2);
    GXSetChanMatColor(4, *(GXColor *)arg1);
    GXSetChanAmbColor(0, tint);
}

static void MatFunc5(float *arg0, unsigned char *arg1, float arg2)
{
    GXSetChanMatColor(4, *(GXColor *)arg1);
}

static void MatFunc6(float *arg0, unsigned char *arg1, float arg2)
{
    GXColor tint;

    fn_packScaled(&tint, arg0, arg2);
    GXSetChanMatColor(0, tint);
}

RWCBMatFunc _rwDlObjectRenderSetup(unsigned int arg0, unsigned int arg1, int arg2, int arg3)
{
    unsigned char stageCount;
    RWCBMatFunc perMaterial;
    GXBool alphaLit;
    int alphaAmbVtx;
    int alphaMatVtx;
    GXBool rgbLit;
    int rgbAmbVtx;
    int rgbMatVtx;

    perMaterial = 0;
    if ((arg0 & 0x84) != 0) {
        if ((arg0 & 8) != 0 && arg2 == 1) {
            if (arg1 != 0) {
                if ((arg0 & 0x40) != 0) {
                    perMaterial = MatFunc1;
                } else {
                    GXSetTevColor(1, OpaqueWhite);
                    perMaterial = MatFunc2;
                }
                rgbMatVtx = 0;
                alphaMatVtx = 0;
                GXSetChanMatColor(4, OpaqueWhite);
                rgbLit = 1;
                rgbAmbVtx = 1;
                if (arg3 == 1) {
                    alphaAmbVtx = 1;
                    alphaLit = 1;
                } else {
                    alphaAmbVtx = 0;
                    GXSetChanAmbColor(2, OpaqueBlack);
                    alphaLit = 0;
                }
            } else {
                if ((arg0 & 0x40) != 0) {
                    perMaterial = MatFunc1;
                } else {
                    GXSetTevColor(1, OpaqueWhite);
                    perMaterial = MatFunc2;
                }
                rgbAmbVtx = 0;
                alphaAmbVtx = 0;
                rgbMatVtx = 1;
                if (arg3 == 1) {
                    alphaMatVtx = 1;
                } else {
                    alphaMatVtx = 0;
                    GXSetChanMatColor(2, OpaqueBlack);
                }
                rgbLit = 0;
                alphaLit = 0;
            }
            stageCount = 2;
            GXSetTevColorIn(0, 0xF, 0xA, 2, 4);
            GXSetTevAlphaIn(0, 7, 5, 1, 2);
        } else {
            if (arg1 != 0) {
                if ((arg0 & 0x40) != 0) {
                    rgbMatVtx = 0;
                    alphaMatVtx = 0;
                    rgbLit = 1;
                    if ((arg0 & 8) != 0) {
                        rgbAmbVtx = 1;
                        if (arg3 == 1) {
                            alphaAmbVtx = 1;
                            alphaLit = 1;
                        } else {
                            alphaAmbVtx = 0;
                            GXSetChanAmbColor(2, OpaqueBlack);
                            alphaLit = 0;
                        }
                        perMaterial = MatFunc5;
                    } else {
                        rgbAmbVtx = 0;
                        alphaAmbVtx = 0;
                        alphaLit = 0;
                        GXSetChanAmbColor(2, OpaqueBlack);
                        perMaterial = MatFunc4;
                    }
                } else {
                    rgbMatVtx = 0;
                    alphaMatVtx = 0;
                    GXSetChanMatColor(4, OpaqueWhite);
                    rgbLit = 1;
                    if ((arg0 & 8) != 0) {
                        rgbAmbVtx = 1;
                        if (arg3 == 1) {
                            alphaAmbVtx = 1;
                            alphaLit = 1;
                        } else {
                            alphaAmbVtx = 0;
                            alphaLit = 0;
                        }
                    } else {
                        rgbAmbVtx = 0;
                        alphaAmbVtx = 0;
                        alphaLit = 0;
                        perMaterial = MatFunc3;
                    }
                }
            } else {
                if ((arg0 & 0x40) != 0) {
                    rgbMatVtx = 0;
                    alphaMatVtx = 0;
                    rgbLit = 1;
                    if ((arg0 & 8) != 0) {
                        rgbAmbVtx = 1;
                        if (arg3 == 1) {
                            alphaAmbVtx = 1;
                            alphaLit = 1;
                        } else {
                            alphaAmbVtx = 0;
                            GXSetChanAmbColor(2, OpaqueBlack);
                            alphaLit = 0;
                        }
                        perMaterial = MatFunc5;
                    } else {
                        rgbAmbVtx = 0;
                        alphaAmbVtx = 0;
                        alphaLit = 0;
                        GXSetChanAmbColor(2, OpaqueBlack);
                        perMaterial = MatFunc4;
                    }
                } else {
                    if ((arg0 & 8) != 0) {
                        rgbMatVtx = 1;
                        if (arg3 == 1) {
                            alphaMatVtx = 1;
                        } else {
                            alphaMatVtx = 0;
                            GXSetChanMatColor(2, OpaqueBlack);
                        }
                    } else {
                        rgbMatVtx = 0;
                        alphaMatVtx = 0;
                        GXSetChanMatColor(2, OpaqueBlack);
                        perMaterial = MatFunc6;
                    }
                    rgbLit = 0;
                    alphaLit = 0;
                    rgbAmbVtx = 0;
                    alphaAmbVtx = 0;
                }
            }
            stageCount = 1;
            GXSetTevColorIn(0, 0xF, 0xA, 8, 0xF);
            GXSetTevAlphaIn(0, 7, 5, 4, 7);
        }
    } else {
        if (arg1 != 0) {
            rgbMatVtx = 0;
            alphaMatVtx = 0;
            GXSetChanMatColor(4, OpaqueWhite);
            rgbLit = 1;
            if ((arg0 & 8) != 0) {
                rgbAmbVtx = 1;
                if (arg3 == 1) {
                    alphaAmbVtx = 1;
                    alphaLit = 1;
                } else {
                    alphaAmbVtx = 0;
                    alphaLit = 0;
                }
            } else {
                rgbAmbVtx = 0;
                alphaAmbVtx = 0;
                alphaLit = 0;
                GXSetChanAmbColor(4, OpaqueBlack);
            }
        } else {
            if ((arg0 & 8) != 0) {
                rgbMatVtx = 1;
                if (arg3 == 1) {
                    alphaMatVtx = 1;
                } else {
                    alphaMatVtx = 0;
                    GXSetChanMatColor(2, OpaqueBlack);
                }
            } else {
                rgbMatVtx = 0;
                alphaMatVtx = 0;
                GXSetChanMatColor(4, OpaqueBlack);
            }
            rgbAmbVtx = 0;
            alphaAmbVtx = 0;
            rgbLit = 0;
            alphaLit = 0;
        }
        stageCount = 1;
        if ((arg0 & 0x40) != 0) {
            perMaterial = MatFunc1;
        } else {
            GXSetTevColor(1, OpaqueWhite);
            perMaterial = MatFunc2;
        }
        GXSetTevColorIn(0, 0xF, 0xA, 2, 4);
        GXSetTevAlphaIn(0, 7, 5, 1, 2);
    }
    GXSetNumTevStages(stageCount);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    if (stageCount > 1) {
        GXSetTevColorIn(1, 0xF, 0, 8, 0xF);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(1, 7, 0, 4, 7);
        GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevOrder(1, 0, 0, 0xFF);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    } else {
        if ((arg0 & 0x84) != 0) {
            GXSetTevOrder(0, 0, 0, 4);
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        } else {
            GXSetNumTexGens(0);
            GXSetTevOrder(0, 0xFF, 0xFF, 4);
        }
    }
    GXSetNumChans(1);
    GXSetChanCtrl(0, rgbLit, rgbAmbVtx, rgbMatVtx, arg1, 2, 1);
    GXSetChanCtrl(2, alphaLit, alphaAmbVtx, alphaMatVtx, 0, 0, 2);
    GXSetChanCtrl(1, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(3, 0, 0, 0, 0, 0, 2);
    return perMaterial;
}
