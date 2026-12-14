#include "gameware/gcmorph.h"
#include "gameware/vtxfmt.h"
#include "gameware/imports.h"
#include "runtime/asm_sequences.inc"

static void _rwDlV3dInterp(void *arg0, float *arg1, float *arg2, float *arg3, int arg4, int arg5, int arg6, int arg7);

static void _rwDlV3dInterpPosGQRSetup(RWvtxfmtUnk00 *arg0, int *arg1)
{
    static unsigned char vtxFmtTypeConvTable[5] = {4, 6, 5, 7, 0};
    static unsigned char vtxFmtSizeConvTable[5] = {1, 1, 2, 2, 4};
    register unsigned int quant = 0;

    if (arg0 != 0) {
        quant = (arg0->unk0C << 8) | vtxFmtTypeConvTable[arg0->unk00];
        *arg1 = vtxFmtSizeConvTable[arg0->unk00];
    } else {
        *arg1 = 4;
    }
    asm {
        mtspr GQR6, quant
    }
}

static void _rwDlV3dInterpNormGQRSetup(RWvtxfmtUnk00 *arg0, int *arg1, int *arg2)
{
    register unsigned int quant = 0;

    if (arg0 != 0) {
        unsigned char typeConv[5] = {4, 6, 5, 7, 0};
        unsigned char sizeConv[5] = {1, 1, 2, 2, 4};
        unsigned char scaleConv[5] = {0, 6, 0, 14, 0};

        quant = (scaleConv[arg0->unk01] << 8) | typeConv[arg0->unk01];
        *arg1 = sizeConv[arg0->unk01];
        *arg2 = arg0->unk0D != 0 ? *arg1 * 6 : 0;
    } else {
        *arg1 = 4;
        *arg2 = 0;
    }
    asm {
        mtspr GQR6, quant
    }
}

void _rxGCInstanceMorphUpdate(RWbageometUnk00 *arg0, RWvbufferUnk01 *arg1, RWbaclumpUnk06 *arg2)
{
    int startIndex;
    int endIndex;
    void *positions;
    void *normals;
    RWbageometUnk01 *start;
    RWbageometUnk01 *end;
    int elemBytes;
    int tailBytes;
    float amount;
    float *startPos;
    float *endPos;

    startIndex = arg2->unk04;
    endIndex = arg2->unk06;
    positions = arg1->unk0C[0].unk00;
    start = &arg0->unk5C[startIndex];
    end = &arg0->unk5C[endIndex];
    startPos = start->unk14;
    endPos = end->unk14;
    amount = arg2->unk0C * arg2->unk10;
    _rwDlV3dInterpPosGQRSetup(((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00, &elemBytes);
    _rwDlV3dInterp(positions, start->unk14, end->unk14, &amount, arg0->unk14, 4, elemBytes, 0);
    DCFlushRange(arg1->unk0C[0].unk00, arg0->unk14 * (elemBytes * 3));
    if ((arg0->unk08 & 0x10) != 0) {
        normals = arg1->unk0C[1].unk00;
        _rwDlV3dInterpNormGQRSetup(((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00, &elemBytes, &tailBytes);
        _rwDlV3dInterp(normals, start->unk18, end->unk18, &amount, arg0->unk14, 4, elemBytes, tailBytes);
        DCFlushRange(arg1->unk0C[1].unk00, arg0->unk14 * (tailBytes + elemBytes * 3));
    }
    GXInvalidateVtxCache();
}

static asm void _rwDlV3dInterp(void *arg0, float *arg1, float *arg2, float *arg3, int arg4, int arg5, int arg6, int arg7)
{
    SEQ__rwDlV3dInterp();
}
