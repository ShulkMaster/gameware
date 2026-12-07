#include "gameware/vbuffer.h"
#include "gameware/geominst.h"

unsigned int _rwGCNVertexBufferHeaderGetSize(RWvtxdescUnk00 *arg0)
{
    unsigned int size;

    size = sizeof(RWvbufferUnk01);
    size = size + (arg0->unk1C - 1) * sizeof(RWvbufferUnk00);
    return size;
}

unsigned int _rwGCNVertexBufferGetSize(RWvtxdescUnk00 *arg0, unsigned int *arg1)
{
    unsigned int element;
    unsigned int input;
    unsigned int normals;
    unsigned int total;

    total = 0;
    for (element = 9; element < 21; element++) {
        switch (element) {
        case 9:
            input = (arg0->unk10 & 0x600) >> 9;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNPosGetSize(arg0) + 0x1F) & ~0x1F);
            }
            break;
        case 10:
            input = (arg0->unk10 & 0x1800) >> 11;
            if (input == 2 || input == 3) {
                normals = (arg0->unk04 >> 9) & 1;
                if (normals == 1) {
                    total = total + ((arg1[10] * rwGCNNrmGetSize(arg0) * 3 + 0x1F) & ~0x1F);
                } else {
                    total = total + ((arg1[10] * rwGCNNrmGetSize(arg0) + 0x1F) & ~0x1F);
                }
            }
            break;
        case 11:
        case 12:
            input = (arg0->unk10 >> (2 * (element - 11) + 13)) & 3;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNClrGetSize(arg0, element - 11) + 0x1F) & ~0x1F);
            }
            break;
        case 13:
            input = arg0->unk14 & 3;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNTexGetSize(arg0, element - 13) + 0x1F) & ~0x1F);
            }
            break;
        case 14:
            input = (arg0->unk14 & 0xC) >> 2;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNTexGetSize(arg0, element - 13) + 0x1F) & ~0x1F);
            }
            break;
        case 15:
            input = (arg0->unk14 & 0x30) >> 4;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNTexGetSize(arg0, element - 13) + 0x1F) & ~0x1F);
            }
            break;
        case 16:
            input = (arg0->unk14 & 0xC0) >> 6;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNTexGetSize(arg0, element - 13) + 0x1F) & ~0x1F);
            }
            break;
        case 17:
            input = (arg0->unk14 & 0x300) >> 8;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNTexGetSize(arg0, element - 13) + 0x1F) & ~0x1F);
            }
            break;
        case 18:
            input = (arg0->unk14 & 0xC00) >> 10;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNTexGetSize(arg0, element - 13) + 0x1F) & ~0x1F);
            }
            break;
        case 19:
            input = (arg0->unk14 & 0x3000) >> 12;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNTexGetSize(arg0, element - 13) + 0x1F) & ~0x1F);
            }
            break;
        case 20:
            input = (arg0->unk14 & 0xC000) >> 14;
            if (input == 2 || input == 3) {
                total = total + ((arg1[element] * rwGCNTexGetSize(arg0, element - 13) + 0x1F) & ~0x1F);
            }
            break;
        }
    }
    return total;
}

void _rwGCNVertexBufferInitialize(RWvtxdescUnk00 *arg0, RWvbufferUnk01 *arg1, unsigned int *arg2, unsigned char *arg3)
{
    unsigned int element;
    unsigned int input;
    unsigned int normals;
    unsigned int size;
    unsigned int count;
    unsigned int offset;
    unsigned char *stream;

    count = 0;
    offset = 0;
    for (element = 9; element < 21; element++) {
        stream = arg3 + offset;
        switch (element) {
        case 9:
            input = (arg0->unk10 & 0x600) >> 9;
            if (input == 2 || input == 3) {
                size = rwGCNPosGetSize(arg0);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 10:
            input = (arg0->unk10 & 0x1800) >> 11;
            if (input == 2 || input == 3) {
                normals = (arg0->unk04 >> 9) & 1;
                if (normals == 1) {
                    size = rwGCNNrmGetSize(arg0) * 3;
                    arg1->unk0C[count].unk00 = stream;
                    arg1->unk0C[count].unk04 = element;
                    arg1->unk0C[count].unk05 = size;
                    arg1->unk0C[count].unk06 = input;
                    offset = offset + ((size * arg2[10] + 0x1F) & ~0x1F);
                } else {
                    size = rwGCNNrmGetSize(arg0);
                    arg1->unk0C[count].unk00 = stream;
                    arg1->unk0C[count].unk04 = element;
                    arg1->unk0C[count].unk05 = size;
                    arg1->unk0C[count].unk06 = input;
                    offset = offset + ((size * arg2[10] + 0x1F) & ~0x1F);
                }
                count++;
            }
            break;
        case 11:
        case 12:
            input = (arg0->unk10 >> (2 * (element - 11) + 13)) & 3;
            if (input == 2 || input == 3) {
                size = rwGCNClrGetSize(arg0, element - 11);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 13:
            input = arg0->unk14 & 3;
            if (input == 2 || input == 3) {
                size = rwGCNTexGetSize(arg0, element - 13);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 14:
            input = (arg0->unk14 & 0xC) >> 2;
            if (input == 2 || input == 3) {
                size = rwGCNTexGetSize(arg0, element - 13);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 15:
            input = (arg0->unk14 & 0x30) >> 4;
            if (input == 2 || input == 3) {
                size = rwGCNTexGetSize(arg0, element - 13);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 16:
            input = (arg0->unk14 & 0xC0) >> 6;
            if (input == 2 || input == 3) {
                size = rwGCNTexGetSize(arg0, element - 13);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 17:
            input = (arg0->unk14 & 0x300) >> 8;
            if (input == 2 || input == 3) {
                size = rwGCNTexGetSize(arg0, element - 13);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 18:
            input = (arg0->unk14 & 0xC00) >> 10;
            if (input == 2 || input == 3) {
                size = rwGCNTexGetSize(arg0, element - 13);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 19:
            input = (arg0->unk14 & 0x3000) >> 12;
            if (input == 2 || input == 3) {
                size = rwGCNTexGetSize(arg0, element - 13);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        case 20:
            input = (arg0->unk14 & 0xC000) >> 14;
            if (input == 2 || input == 3) {
                size = rwGCNTexGetSize(arg0, element - 13);
                arg1->unk0C[count].unk00 = stream;
                arg1->unk0C[count].unk04 = element;
                arg1->unk0C[count].unk05 = size;
                arg1->unk0C[count].unk06 = input;
                offset = offset + ((size * arg2[element] + 0x1F) & ~0x1F);
                count++;
            }
            break;
        }
    }
    arg1->unk08 = count;
}
