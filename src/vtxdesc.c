#include "gameware/vtxdesc.h"

static inline void fn_writeMasked(unsigned int *arg0, unsigned int arg1, unsigned int arg2)
{
    *arg0 = *arg0 & ~arg1;
    *arg0 = *arg0 | (arg1 & arg2);
}

void _rwVertexDescriptorInit(RWvtxdescUnk00 *arg0)
{
    arg0->unk00 = 0;
    arg0->unk04 = 0x40000000;
    arg0->unk08 = 0x80000000;
    arg0->unk0C = 0;
    arg0->unk10 = 0;
    arg0->unk14 = 0;
    arg0->unk18 = 0;
}

void _rwGCNVertexDescSetVAT(RWvtxdescUnk00 *arg0, int arg1)
{
    arg0->unk00 = arg1;
}

void _rwGCNVertexDescSetElementAttr(RWvtxdescUnk00 *arg0, int arg1, int arg2, unsigned int arg3, unsigned char arg4)
{
    switch (arg1) {
    case 9:
        fn_writeMasked(&arg0->unk04, 0x1FF, arg4 << 4 | (arg2 | arg3 << 1));
        break;
    case 10:
        fn_writeMasked(&arg0->unk04, 0x1E00, arg2 << 9 | arg3 << 10);
        arg0->unk04 = arg0->unk04 & 0x7FFFFFFF;
        break;
    case 25:
        fn_writeMasked(&arg0->unk04, 0x1E00, arg2 << 9 | arg3 << 10);
        if (arg2 == 2) {
            arg0->unk04 = arg0->unk04 | 0x80000000;
        } else {
            arg0->unk04 = arg0->unk04 & 0x7FFFFFFF;
        }
        break;
    case 11:
        fn_writeMasked(&arg0->unk04, 0x1E000, arg2 << 13 | arg3 << 14);
        break;
    case 12:
        fn_writeMasked(&arg0->unk04, 0x1E0000, arg2 << 17 | arg3 << 18);
        break;
    case 13:
        fn_writeMasked(&arg0->unk04, 0x3FE00000, arg4 << 25 | (arg2 << 21 | arg3 << 22));
        break;
    case 14:
        fn_writeMasked(&arg0->unk08, 0x1FF, arg4 << 4 | (arg2 | arg3 << 1));
        break;
    case 15:
        fn_writeMasked(&arg0->unk08, 0x3FE00, arg4 << 13 | (arg2 << 9 | arg3 << 10));
        break;
    case 16:
        fn_writeMasked(&arg0->unk08, 0x0FFC0000, arg4 << 22 | (arg2 << 18 | arg3 << 19));
        break;
    case 17:
        fn_writeMasked(&arg0->unk08, 0xF0000000, arg2 << 27 | arg3 << 28);
        fn_writeMasked(&arg0->unk0C, 0x1F, arg4);
        break;
    case 18:
        fn_writeMasked(&arg0->unk0C, 0x3FE0, arg4 << 9 | (arg2 << 5 | arg3 << 6));
        break;
    case 19:
        fn_writeMasked(&arg0->unk0C, 0x7FC000, arg4 << 18 | (arg2 << 14 | arg3 << 15));
        break;
    case 20:
        fn_writeMasked(&arg0->unk0C, 0xFF800000, arg4 << 27 | (arg2 << 23 | arg3 << 24));
        break;
    }
}

void _rwGCNVertexDescSetElementDesc(RWvtxdescUnk00 *arg0, int arg1, int arg2)
{
    int normalCode;
    int basisCode;
    int colorsInUse;
    unsigned int texInUse;
    unsigned int pair;

    switch (arg1) {
    case 0:
        fn_writeMasked(&arg0->unk10, 0x1, arg2);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        fn_writeMasked(&arg0->unk10, 2 << (arg1 - 1), arg2 << arg1);
        break;
    case 9:
        fn_writeMasked(&arg0->unk10, 0x600, arg2 << 9);
        break;
    case 10:
        normalCode = 0;
        fn_writeMasked(&arg0->unk10, 0x1800, arg2 << 11);
        if (arg2 != 0) {
            normalCode = 1;
        }
        fn_writeMasked(&arg0->unk18, 0xC, normalCode << 2);
        break;
    case 25:
        basisCode = 0;
        fn_writeMasked(&arg0->unk10, 0x1800, arg2 << 11);
        if (arg2 != 0) {
            basisCode = 2;
        }
        fn_writeMasked(&arg0->unk18, 0xC, basisCode << 2);
        break;
    case 11:
    case 12:
        colorsInUse = 0;
        fn_writeMasked(&arg0->unk10, 0x6000 << (arg1 - 11), arg2 << (arg1 + 2));
        if ((arg0->unk10 & 0x6000) != 0) {
            colorsInUse += 1;
        }
        if ((arg0->unk10 & 0x18000) != 0) {
            colorsInUse += 1;
        }
        fn_writeMasked(&arg0->unk18, 0x3, colorsInUse);
        break;
    case 13:
        fn_writeMasked(&arg0->unk14, 0x3, arg2);
        pair = 8;
        texInUse = 0;
        while (pair-- != 0) {
            if ((arg0->unk14 & (3 << (pair << 1))) != 0) {
                texInUse += 1;
            }
        }
        fn_writeMasked(&arg0->unk18, 0xF0, texInUse << 4);
        break;
    case 14:
        fn_writeMasked(&arg0->unk14, 0xC, arg2 << 2);
        pair = 8;
        texInUse = 0;
        while (pair-- != 0) {
            if ((arg0->unk14 & (3 << (pair << 1))) != 0) {
                texInUse += 1;
            }
        }
        fn_writeMasked(&arg0->unk18, 0xF0, texInUse << 4);
        break;
    case 15:
        fn_writeMasked(&arg0->unk14, 0x30, arg2 << 4);
        pair = 8;
        texInUse = 0;
        while (pair-- != 0) {
            if ((arg0->unk14 & (3 << (pair << 1))) != 0) {
                texInUse += 1;
            }
        }
        fn_writeMasked(&arg0->unk18, 0xF0, texInUse << 4);
        break;
    case 16:
        fn_writeMasked(&arg0->unk14, 0xC0, arg2 << 6);
        pair = 8;
        texInUse = 0;
        while (pair-- != 0) {
            if ((arg0->unk14 & (3 << (pair << 1))) != 0) {
                texInUse += 1;
            }
        }
        fn_writeMasked(&arg0->unk18, 0xF0, texInUse << 4);
        break;
    case 17:
        fn_writeMasked(&arg0->unk14, 0x300, arg2 << 8);
        pair = 8;
        texInUse = 0;
        while (pair-- != 0) {
            if ((arg0->unk14 & (3 << (pair << 1))) != 0) {
                texInUse += 1;
            }
        }
        fn_writeMasked(&arg0->unk18, 0xF0, texInUse << 4);
        break;
    case 18:
        fn_writeMasked(&arg0->unk14, 0xC00, arg2 << 10);
        pair = 8;
        texInUse = 0;
        while (pair-- != 0) {
            if ((arg0->unk14 & (3 << (pair << 1))) != 0) {
                texInUse += 1;
            }
        }
        fn_writeMasked(&arg0->unk18, 0xF0, texInUse << 4);
        break;
    case 19:
        fn_writeMasked(&arg0->unk14, 0x3000, arg2 << 12);
        pair = 8;
        texInUse = 0;
        while (pair-- != 0) {
            if ((arg0->unk14 & (3 << (pair << 1))) != 0) {
                texInUse += 1;
            }
        }
        fn_writeMasked(&arg0->unk18, 0xF0, texInUse << 4);
        break;
    case 20:
        fn_writeMasked(&arg0->unk14, 0xC000, arg2 << 14);
        pair = 8;
        texInUse = 0;
        while (pair-- != 0) {
            if ((arg0->unk14 & (3 << (pair << 1))) != 0) {
                texInUse += 1;
            }
        }
        fn_writeMasked(&arg0->unk18, 0xF0, texInUse << 4);
        break;
    }
}

void _rwGCNVertexDescSetNumIndexedAttr(RWvtxdescUnk00 *arg0, unsigned char arg1)
{
    arg0->unk1C = arg1;
}
