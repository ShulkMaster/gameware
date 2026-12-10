#include "gameware/vtools.h"

void _rwGCNVertexBufferFill(RWvtxdescUnk00 *arg0, RWvbufferUnk01 *arg1, RWvtoolsUnk00 *arg2, int arg3,
                            RWgeominstUnk00 *arg4)
{
    unsigned int element;
    unsigned int entry;
    unsigned int input;
    unsigned int format;
    unsigned int components;
    unsigned int tangents;
    float scale;

    entry = 0;
    for (element = 9; element < 21; element++) {
        switch (element) {
        case 9:
            input = (arg0->unk10 & 0x600) >> 9;
            if (input == 2 || input == 3) {
                components = arg0->unk04 & 1;
                if (components == 1) {
                    format = (arg0->unk04 >> 1) & 7;
                    scale = 1 << ((arg0->unk04 >> 4) & 0x1F);
                    _rwGCNVtxFmtInstPos3D(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05, arg4);
                    entry++;
                } else if (components == 0) {
                }
            }
            break;
        case 10:
            input = (arg0->unk10 & 0x1800) >> 11;
            if (input == 2 || input == 3) {
                tangents = (arg0->unk04 >> 9) & 1;
                format = (arg0->unk04 >> 10) & 7;
                if (tangents == 1) {
                    if (arg3 == 0) {
                        _rwGCNVtxFmtInstNBT(arg1->unk0C[entry].unk00, arg2->unk68[element], format, arg2->unk00[element], arg1->unk0C[entry].unk05);
                    } else {
                        _rwGCNVtxFmtInstNBTCmp(arg1->unk0C[entry].unk00, arg2->unk68[element], format, arg2->unk00[element], arg1->unk0C[entry].unk05);
                    }
                } else {
                    if (arg3 == 0) {
                        _rwGCNVtxFmtInstNrm(arg1->unk0C[entry].unk00, arg2->unk68[element], format, arg2->unk00[element], arg1->unk0C[entry].unk05);
                    } else {
                        _rwGCNVtxFmtInstNrmCmp(arg1->unk0C[entry].unk00, arg2->unk68[element], format, arg2->unk00[element], arg1->unk0C[entry].unk05);
                    }
                }
                entry++;
            }
            break;
        case 11:
        case 12:
            input = (arg0->unk10 >> (2 * (element - 11) + 13)) & 3;
            if (input == 2 || input == 3) {
                format = (arg0->unk04 >> (4 * (element - 11) + 14)) & 7;
                _rwGCNVtxFmtInstClr(arg1->unk0C[entry].unk00, arg2->unk68[element], format, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        case 13:
            input = arg0->unk14 & 3;
            if (input == 2 || input == 3) {
                format = (arg0->unk04 >> 22) & 7;
                scale = 1 << ((arg0->unk04 >> 25) & 0x1F);
                _rwGCNVtxFmtInstTex(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        case 14:
            input = (arg0->unk14 & 0xC) >> 2;
            if (input == 2 || input == 3) {
                format = (arg0->unk08 >> 1) & 7;
                scale = (1 << (arg0->unk08 >> 4)) & 0x1F;
                _rwGCNVtxFmtInstTex(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        case 15:
            input = (arg0->unk14 & 0x30) >> 4;
            if (input == 2 || input == 3) {
                format = (arg0->unk08 >> 10) & 7;
                scale = (1 << (arg0->unk08 >> 13)) & 0x1F;
                _rwGCNVtxFmtInstTex(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        case 16:
            input = (arg0->unk14 & 0xC0) >> 6;
            if (input == 2 || input == 3) {
                format = (arg0->unk08 >> 19) & 7;
                scale = (1 << (arg0->unk08 >> 22)) & 0x1F;
                _rwGCNVtxFmtInstTex(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        case 17:
            input = (arg0->unk14 & 0x300) >> 8;
            if (input == 2 || input == 3) {
                format = (arg0->unk08 >> 28) & 7;
                scale = 1 << (arg0->unk0C & 0x1F);
                _rwGCNVtxFmtInstTex(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        case 18:
            input = (arg0->unk14 & 0xC00) >> 10;
            if (input == 2 || input == 3) {
                format = (arg0->unk0C >> 6) & 7;
                scale = 1 << ((arg0->unk0C >> 9) & 0x1F);
                _rwGCNVtxFmtInstTex(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        case 19:
            input = (arg0->unk14 & 0x3000) >> 12;
            if (input == 2 || input == 3) {
                format = (arg0->unk0C >> 15) & 7;
                scale = 1 << ((arg0->unk0C >> 18) & 0x1F);
                _rwGCNVtxFmtInstTex(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        case 20:
            input = (arg0->unk14 & 0xC000) >> 14;
            if (input == 2 || input == 3) {
                format = (arg0->unk0C >> 24) & 7;
                scale = 1 << ((arg0->unk0C >> 27) & 0x1F);
                _rwGCNVtxFmtInstTex(arg1->unk0C[entry].unk00, arg2->unk68[element], format, scale, arg2->unk00[element], arg1->unk0C[entry].unk05);
                entry++;
            }
            break;
        }
    }
}
