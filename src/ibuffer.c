#include "gameware/ibuffer.h"
#include "gameware/geominst.h"

void *memset(void *arg0, int arg1, unsigned int arg2);

unsigned int _rwGCNDisplayListGetStride(RWvtxdescUnk00 *arg0)
{
    int element;
    unsigned int input;
    unsigned int normals;
    unsigned int total;

    total = 0;
    element = 0;
    while (element < 21) {
        switch (element) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (((1U << element) & arg0->unk10) != 0) {
                total = total + 1;
            }
            break;
        case 9:
            input = (arg0->unk10 & 0x600) >> 9;
            if (input == 1) {
                total = total + rwGCNPosGetSize(arg0);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 10:
            normals = (arg0->unk04 >> 9) & 1;
            input = (arg0->unk10 & 0x1800) >> 11;
            if (normals == 1) {
                normals = arg0->unk04 >> 31;
                if (normals == 0) {
                    normals = 1;
                } else {
                    normals = 3;
                }
                if (input == 1) {
                    total = total + rwGCNNrmGetSize(arg0) * normals;
                } else if (input == 2) {
                    total = total + normals;
                } else if (input == 3) {
                    total = total + 2 * normals;
                }
            } else if (input == 1) {
                total = total + rwGCNNrmGetSize(arg0);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 11:
        case 12:
            input = (arg0->unk10 >> (13 + 2 * (element - 11))) & 3;
            if (input == 1) {
                total = total + rwGCNClrGetSize(arg0, (signed char)(element - 11));
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 13:
            input = arg0->unk14 & 3;
            if (input == 1) {
                total = total + rwGCNTexGetSize(arg0, 0);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 14:
            input = (arg0->unk14 & 0xC) >> 2;
            if (input == 1) {
                total = total + rwGCNTexGetSize(arg0, 1);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 15:
            input = (arg0->unk14 & 0x30) >> 4;
            if (input == 1) {
                total = total + rwGCNTexGetSize(arg0, 2);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 16:
            input = (arg0->unk14 & 0xC0) >> 6;
            if (input == 1) {
                total = total + rwGCNTexGetSize(arg0, 3);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 17:
            input = (arg0->unk14 & 0x300) >> 8;
            if (input == 1) {
                total = total + rwGCNTexGetSize(arg0, 4);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 18:
            input = (arg0->unk14 & 0xC00) >> 10;
            if (input == 1) {
                total = total + rwGCNTexGetSize(arg0, 5);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 19:
            input = (arg0->unk14 & 0x3000) >> 12;
            if (input == 1) {
                total = total + rwGCNTexGetSize(arg0, 6);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        case 20:
            input = (arg0->unk14 & 0xC000) >> 14;
            if (input == 1) {
                total = total + rwGCNTexGetSize(arg0, 7);
            } else if (input == 2) {
                total = total + 1;
            } else if (input == 3) {
                total = total + 2;
            }
            break;
        }
        element++;
    }
    return total;
}

unsigned int _rwGCNDisplayListGetSize(RWvtxdescUnk00 *arg0, unsigned int arg1, unsigned int arg2)
{
    unsigned int bytes;
    unsigned int perVertex;

    if (arg1 == 1) {
    }
    perVertex = _rwGCNDisplayListGetStride(arg0);
    bytes = arg2 * perVertex + 3 * arg1;
    bytes = (bytes + 0x1F) & ~0x1F;
    return bytes;
}

void _rwGCNDisplayListInitialize(RWibufferUnk00 *arg0, unsigned int arg1, unsigned int arg2, unsigned char *arg3)
{
    arg0->unk00 = arg3;
    arg0->unk04 = arg2;
    memset(arg3, 0, arg2);
}
