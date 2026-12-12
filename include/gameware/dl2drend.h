#ifndef GAMEWARE_DL2DREND_H
#define GAMEWARE_DL2DREND_H

typedef struct RWdl2drendUnk00 {
    float unk00;
    float unk04;
    float unk08;
    unsigned char unk0C[4];
    float unk10;
    float unk14;
} RWdl2drendUnk00;

void _rw2DRenderPrimitiveInit(void);
int _rwDlIm2DRenderTriangle(RWdl2drendUnk00 *arg0, int arg1, int arg2, int arg3, int arg4);
int _rwDlIm2DRenderLine(RWdl2drendUnk00 *arg0, int arg1, int arg2, int arg3);
int _rwDlIm2DRenderPrimitive(int arg0, RWdl2drendUnk00 *arg1, int arg2);
int _rwDlIm2DRenderIndexedPrimitive(int arg0, RWdl2drendUnk00 *arg1, int arg2, unsigned short *arg3, int arg4);

#endif
