#include "gameware/nbtGen.h"
#include "gameware/bamesh.h"
#include "gameware/ibuffer.h"
#include "gameware/multiTex.h"
#include "gameware/multiTexGcnData.h"
#include "gameware/vbuffer.h"
#include "gameware/imports.h"

enum {
    stkPsCmpu0Cr2F1F0 = 0x11010000
};

static void CalcNBTSetup(RWvtxfmtUnk00 *arg0, unsigned char *arg1, unsigned char *arg2, unsigned char *arg3,
                         unsigned int *arg4)
{
    register unsigned int saved;
    register unsigned int posQuant;
    register unsigned int nrmQuant;
    register unsigned int texQuant;
    unsigned int *keep = arg4;

    if (arg0 != 0) {
        unsigned char kinds[5] = {4, 6, 5, 7, 0};
        unsigned char sizes[5] = {1, 1, 2, 2, 4};
        unsigned char shifts[5] = {0, 6, 0, 0xE, 0};

        posQuant = (arg0->unk0C << 8) | kinds[arg0->unk00];
        posQuant = (posQuant << 16) | posQuant;
        *arg1 = sizes[arg0->unk00];
        nrmQuant = (shifts[arg0->unk01] << 8) | kinds[arg0->unk01];
        nrmQuant = (nrmQuant << 16) | nrmQuant;
        *arg2 = sizes[arg0->unk01];
        texQuant = (arg0->unk0E[0] << 8) | kinds[arg0->unk02[0]];
        texQuant = (texQuant << 16) | texQuant;
        *arg3 = sizes[arg0->unk02[0]];
    } else {
        posQuant = 0;
        nrmQuant = 0;
        texQuant = 0;
        *arg1 = 4;
        *arg2 = 4;
    }
    asm {
        mfspr saved, GQR5
    }
    *keep = saved;
    asm {
        mtspr GQR5, posQuant
        mtspr GQR6, nrmQuant
        mtspr GQR7, texQuant
    }
}

static void CalcNBTRestore(unsigned int arg0)
{
    register unsigned int saved;

    saved = *(unsigned int *)&arg0;
    asm {
        mtspr GQR5, saved
    }
}

static void TriStripNBTDataSetup8(RWnbtGenUnk00 *arg0, unsigned char *arg1, int arg2, unsigned char *arg3,
                                  unsigned char *arg4, unsigned char *arg5, int arg6)
{
    unsigned char first;
    unsigned char second;
    unsigned char third;
    unsigned char next;

    first = arg1[arg2 * arg6];
    if (arg6 < 2) {
        if (arg6 == 0) {
            second = arg1[arg2];
            third = arg1[arg2 * 2];
        } else {
            second = arg1[arg2 * 2];
            third = arg1[0];
        }
    } else {
        second = arg1[arg2 * (arg6 - 2)];
        third = arg1[arg2 * (arg6 - 1)];
        if (second == third) {
            next = arg1[arg2 * (arg6 + 1)];
            if (first == next) {
                arg6++;
                second = arg1[arg2 * (arg6 + 1)];
                if (first == second) {
                    arg6++;
                    second = arg1[arg2 * (arg6 + 1)];
                }
                third = arg1[arg2 * (arg6 + 2)];
            } else {
                second = third;
                third = next;
            }
        }
        if (arg6 & 1) {
            next = third;
            third = second;
            second = next;
        }
    }
    arg0->unk00 = arg3 + first * (arg0->unk1C * 3);
    arg0->unk04 = arg3 + second * (arg0->unk1C * 3);
    arg0->unk08 = arg3 + third * (arg0->unk1C * 3);
    arg0->unk0C = arg4 + first * (arg0->unk1D * 9);
    arg0->unk10 = arg5 + first * (arg0->unk1E * 2);
    arg0->unk14 = arg5 + second * (arg0->unk1E * 2);
    arg0->unk18 = arg5 + third * (arg0->unk1E * 2);
}

static void TriStripNBTDataSetup16(RWnbtGenUnk00 *arg0, unsigned char *arg1, int arg2, unsigned char *arg3,
                                   unsigned char *arg4, unsigned char *arg5, int arg6)
{
    unsigned short first;
    unsigned short second;
    unsigned short third;
    unsigned short next;

    first = *(unsigned short *)(arg1 + arg2 * arg6);
    if (arg6 < 2) {
        if (arg6 == 0) {
            second = *(unsigned short *)(arg1 + arg2);
            third = *(unsigned short *)(arg1 + arg2 * 2);
        } else {
            second = *(unsigned short *)(arg1 + arg2 * 2);
            third = *(unsigned short *)arg1;
        }
    } else {
        second = *(unsigned short *)(arg1 + arg2 * (arg6 - 2));
        third = *(unsigned short *)(arg1 + arg2 * (arg6 - 1));
        if (second == third) {
            next = *(unsigned short *)(arg1 + arg2 * (arg6 + 1));
            if (first == next) {
                arg6++;
                second = *(unsigned short *)(arg1 + arg2 * (arg6 + 1));
                if (first == second) {
                    arg6++;
                    second = *(unsigned short *)(arg1 + arg2 * (arg6 + 1));
                }
                third = *(unsigned short *)(arg1 + arg2 * (arg6 + 2));
            } else {
                second = third;
                third = next;
            }
        }
        if (arg6 & 1) {
            next = third;
            third = second;
            second = next;
        }
    }
    arg0->unk00 = arg3 + first * (arg0->unk1C * 3);
    arg0->unk04 = arg3 + second * (arg0->unk1C * 3);
    arg0->unk08 = arg3 + third * (arg0->unk1C * 3);
    arg0->unk0C = arg4 + first * (arg0->unk1D * 9);
    arg0->unk10 = arg5 + first * (arg0->unk1E * 2);
    arg0->unk14 = arg5 + second * (arg0->unk1E * 2);
    arg0->unk18 = arg5 + third * (arg0->unk1E * 2);
}

static void TriListNBTDataSetup8(RWnbtGenUnk00 *arg0, unsigned char *arg1, int arg2, unsigned char *arg3,
                                 unsigned char *arg4, unsigned char *arg5, int arg6)
{
    unsigned char first;
    unsigned char second;
    unsigned char third;

    first = arg1[arg2 * arg6];
    switch (arg6 % 3) {
    case 0:
        second = arg1[arg2 * (arg6 + 1)];
        third = arg1[arg2 * (arg6 + 2)];
        break;
    case 1:
        second = arg1[arg2 * (arg6 + 1)];
        third = arg1[arg2 * (arg6 - 1)];
        break;
    case 2:
        second = arg1[arg2 * (arg6 - 2)];
        third = arg1[arg2 * (arg6 - 1)];
        break;
    default:
        return;
    }
    arg0->unk00 = arg3 + first * (arg0->unk1C * 3);
    arg0->unk04 = arg3 + second * (arg0->unk1C * 3);
    arg0->unk08 = arg3 + third * (arg0->unk1C * 3);
    arg0->unk0C = arg4 + first * (arg0->unk1D * 9);
    arg0->unk10 = arg5 + first * (arg0->unk1E * 2);
    arg0->unk14 = arg5 + second * (arg0->unk1E * 2);
    arg0->unk18 = arg5 + third * (arg0->unk1E * 2);
}

static void TriListNBTDataSetup16(RWnbtGenUnk00 *arg0, unsigned char *arg1, int arg2, unsigned char *arg3,
                                  unsigned char *arg4, unsigned char *arg5, int arg6)
{
    unsigned short first;
    unsigned short second;
    unsigned short third;

    first = *(unsigned short *)(arg1 + arg2 * arg6);
    switch (arg6 % 3) {
    case 0:
        second = *(unsigned short *)(arg1 + arg2 * (arg6 + 1));
        third = *(unsigned short *)(arg1 + arg2 * (arg6 + 2));
        break;
    case 1:
        second = *(unsigned short *)(arg1 + arg2 * (arg6 + 1));
        third = *(unsigned short *)(arg1 + arg2 * (arg6 - 1));
        break;
    case 2:
        second = *(unsigned short *)(arg1 + arg2 * (arg6 - 2));
        third = *(unsigned short *)(arg1 + arg2 * (arg6 - 1));
        break;
    default:
        return;
    }
    arg0->unk00 = arg3 + first * (arg0->unk1C * 3);
    arg0->unk04 = arg3 + second * (arg0->unk1C * 3);
    arg0->unk08 = arg3 + third * (arg0->unk1C * 3);
    arg0->unk0C = arg4 + first * (arg0->unk1D * 9);
    arg0->unk10 = arg5 + first * (arg0->unk1E * 2);
    arg0->unk14 = arg5 + second * (arg0->unk1E * 2);
    arg0->unk18 = arg5 + third * (arg0->unk1E * 2);
}

static void CalcMeshNBTs(RWvbufferUnk01 *arg0, RWibufferUnk00 *arg1, RWvtxfmtUnk00 *arg2)
{
    unsigned char *positions;
    unsigned char *nbts;
    unsigned char *texcoords;
    unsigned int stride;
    RWnbtGenUnk00 data;
    unsigned int saved;
    unsigned char *cursor;
    unsigned int consumed;
    unsigned int i;
    unsigned char type;
    unsigned short count;

    positions = arg0->unk0C[0].unk00;
    nbts = arg0->unk0C[1].unk00;
    i = 2;
    while (arg0->unk0C[i].unk04 != 0xD) {
        i++;
    }
    texcoords = arg0->unk0C[i].unk00;
    stride = 0;
    for (i = 0; i < arg0->unk08; i++) {
        if (arg0->unk0C[i].unk06 == 3) {
            stride += 2;
        } else {
            stride += 1;
        }
    }
    CalcNBTSetup(arg2, &data.unk1C, &data.unk1D, &data.unk1E, &saved);
    cursor = arg1->unk00;
    consumed = 0;
    if (*cursor == 0x98) {
        if (arg2 != 0) {
            if (arg2->unk01 == 1) {
                while (consumed < arg1->unk04) {
                    type = *cursor;
                    cursor++;
                    consumed++;
                    count = *(unsigned short *)cursor;
                    cursor += 2;
                    consumed += 2;
                    if (arg0->unk0C[0].unk06 == 3) {
                        for (i = 0; i < count; i++) {
                            unsigned short index;
                            unsigned char mark;

                            index = *(unsigned short *)(cursor + stride * i);
                            mark = *(nbts + index * 9 + 3);
                            if (mark == 0xFF) {
                                TriStripNBTDataSetup16(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    } else {
                        for (i = 0; i < count; i++) {
                            unsigned char index;
                            unsigned char mark;

                            index = cursor[stride * i];
                            mark = *(nbts + index * 9 + 3);
                            if (mark == 0xFF) {
                                TriStripNBTDataSetup8(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    }
                    cursor += stride * count;
                    consumed += stride * count;
                    type = *cursor;
                    if (type == 0) {
                        break;
                    }
                }
            } else if (arg2->unk01 == 3) {
                while (consumed < arg1->unk04) {
                    type = *cursor;
                    cursor++;
                    consumed++;
                    count = *(unsigned short *)cursor;
                    cursor += 2;
                    consumed += 2;
                    if (arg0->unk0C[0].unk06 == 3) {
                        for (i = 0; i < count; i++) {
                            unsigned short mark;
                            unsigned short index;

                            index = *(unsigned short *)(cursor + stride * i);
                            mark = *(unsigned short *)(nbts + index * 18 + 6);
                            if (mark == 0xFFFF) {
                                TriStripNBTDataSetup16(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    } else {
                        for (i = 0; i < count; i++) {
                            unsigned char index;
                            unsigned short mark;

                            index = cursor[stride * i];
                            mark = *(unsigned short *)(nbts + index * 18 + 6);
                            if (mark == 3.4028235e38f) {
                                TriStripNBTDataSetup8(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    }
                    cursor += stride * count;
                    consumed += stride * count;
                    type = *cursor;
                    if (type == 0) {
                        break;
                    }
                }
            } else {
                while (consumed < arg1->unk04) {
                    type = *cursor;
                    cursor++;
                    consumed++;
                    count = *(unsigned short *)cursor;
                    cursor += 2;
                    consumed += 2;
                    if (arg0->unk0C[0].unk06 == 3) {
                        for (i = 0; i < count; i++) {
                            unsigned short index;
                            float mark;

                            index = *(unsigned short *)(cursor + stride * i);
                            mark = *(float *)(nbts + index * 36 + 12);
                            if (mark == 3.4028235e38f) {
                                TriStripNBTDataSetup16(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    } else {
                        for (i = 0; i < count; i++) {
                            unsigned char index;
                            float mark;

                            index = cursor[stride * i];
                            mark = *(float *)(nbts + index * 36 + 12);
                            if (mark == 3.4028235e38f) {
                                TriStripNBTDataSetup8(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    }
                    cursor += stride * count;
                    consumed += stride * count;
                    type = *cursor;
                    if (type == 0) {
                        break;
                    }
                }
            }
        } else {
            while (consumed < arg1->unk04) {
                type = *cursor;
                cursor++;
                consumed++;
                count = *(unsigned short *)cursor;
                cursor += 2;
                consumed += 2;
                if (arg0->unk0C[0].unk06 == 3) {
                    for (i = 0; i < count; i++) {
                        unsigned short index;
                        float mark;

                        index = *(unsigned short *)(cursor + stride * i);
                        mark = *(float *)(nbts + index * 36 + 12);
                        if (mark == 3.4028235e38f) {
                            TriStripNBTDataSetup16(&data, cursor, stride, positions, nbts, texcoords, i);
                            CalcNBT(&data);
                        }
                    }
                } else {
                    for (i = 0; i < count; i++) {
                        unsigned char index;
                        float mark;

                        index = cursor[stride * i];
                        mark = *(float *)(nbts + index * 36 + 12);
                        if (mark == 3.4028235e38f) {
                            TriStripNBTDataSetup8(&data, cursor, stride, positions, nbts, texcoords, i);
                            CalcNBT(&data);
                        }
                    }
                }
                cursor += stride * count;
                consumed += stride * count;
                type = *cursor;
                if (type == 0) {
                    break;
                }
            }
        }
    } else {
        if (arg2 != 0) {
            if (arg2->unk01 == 1) {
                while (consumed < arg1->unk04) {
                    type = *cursor;
                    cursor++;
                    consumed++;
                    count = *(unsigned short *)cursor;
                    cursor += 2;
                    consumed += 2;
                    if (arg0->unk0C[0].unk06 == 3) {
                        for (i = 0; i < count; i++) {
                            unsigned short index;
                            unsigned char mark;

                            index = *(unsigned short *)(cursor + stride * i);
                            mark = *(nbts + index * 9 + 3);
                            if (mark == 0xFF) {
                                TriListNBTDataSetup16(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    } else {
                        for (i = 0; i < count; i++) {
                            unsigned char index;
                            unsigned char mark;

                            index = cursor[stride * i];
                            mark = *(nbts + index * 9 + 3);
                            if (mark == 0xFF) {
                                TriListNBTDataSetup8(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    }
                    cursor += stride * count;
                    consumed += stride * count;
                    type = *cursor;
                    if (type == 0) {
                        break;
                    }
                }
            } else if (arg2->unk01 == 3) {
                while (consumed < arg1->unk04) {
                    type = *cursor;
                    cursor++;
                    consumed++;
                    count = *(unsigned short *)cursor;
                    cursor += 2;
                    consumed += 2;
                    if (arg0->unk0C[0].unk06 == 3) {
                        for (i = 0; i < count; i++) {
                            unsigned short mark;
                            unsigned short index;

                            index = *(unsigned short *)(cursor + stride * i);
                            mark = *(unsigned short *)(nbts + index * 18 + 6);
                            if (mark == 0xFFFF) {
                                TriListNBTDataSetup16(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    } else {
                        for (i = 0; i < count; i++) {
                            unsigned char index;
                            unsigned short mark;

                            index = cursor[stride * i];
                            mark = *(unsigned short *)(nbts + index * 18 + 6);
                            if (mark == 3.4028235e38f) {
                                TriListNBTDataSetup8(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    }
                    cursor += stride * count;
                    consumed += stride * count;
                    type = *cursor;
                    if (type == 0) {
                        break;
                    }
                }
            } else {
                while (consumed < arg1->unk04) {
                    type = *cursor;
                    cursor++;
                    consumed++;
                    count = *(unsigned short *)cursor;
                    cursor += 2;
                    consumed += 2;
                    if (arg0->unk0C[0].unk06 == 3) {
                        for (i = 0; i < count; i++) {
                            unsigned short index;
                            float mark;

                            index = *(unsigned short *)(cursor + stride * i);
                            mark = *(float *)(nbts + index * 36 + 12);
                            if (mark == 3.4028235e38f) {
                                TriListNBTDataSetup16(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    } else {
                        for (i = 0; i < count; i++) {
                            unsigned char index;
                            float mark;

                            index = cursor[stride * i];
                            mark = *(float *)(nbts + index * 36 + 12);
                            if (mark == 3.4028235e38f) {
                                TriListNBTDataSetup8(&data, cursor, stride, positions, nbts, texcoords, i);
                                CalcNBT(&data);
                            }
                        }
                    }
                    cursor += stride * count;
                    consumed += stride * count;
                    type = *cursor;
                    if (type == 0) {
                        break;
                    }
                }
            }
        } else {
            while (consumed < arg1->unk04) {
                type = *cursor;
                cursor++;
                consumed++;
                count = *(unsigned short *)cursor;
                cursor += 2;
                consumed += 2;
                if (arg0->unk0C[0].unk06 == 3) {
                    for (i = 0; i < count; i++) {
                        unsigned short index;
                        float mark;

                        index = *(unsigned short *)(cursor + stride * i);
                        mark = *(float *)(nbts + index * 36 + 12);
                        if (mark == 3.4028235e38f) {
                            TriListNBTDataSetup16(&data, cursor, stride, positions, nbts, texcoords, i);
                            CalcNBT(&data);
                        }
                    }
                } else {
                    for (i = 0; i < count; i++) {
                        unsigned char index;
                        float mark;

                        index = cursor[stride * i];
                        mark = *(float *)(nbts + index * 36 + 12);
                        if (mark == 3.4028235e38f) {
                            TriListNBTDataSetup8(&data, cursor, stride, positions, nbts, texcoords, i);
                            CalcNBT(&data);
                        }
                    }
                }
                cursor += stride * count;
                consumed += stride * count;
                type = *cursor;
                if (type == 0) {
                    break;
                }
            }
        }
    }
    CalcNBTRestore(saved);
}

void _rpGameCubeMTPipeDataCalcNBTs(RWgcpipeUnk00 *arg0, RWvtxfmtUnk00 *arg1, int arg2)
{
    RWvbufferUnk01 *buffer = (RWvbufferUnk01 *)(arg0->unk00 + 1);
    RWibufferUnk00 *list = (RWibufferUnk00 *)&buffer->unk0C[1] + (buffer->unk08 - 1);
    RWbameshUnk01 *header = arg0->unk04;
    RWbameshUnk05 *mesh;
    int i;

    if (arg1 != 0) {
        if (arg1->unk01 == 1) {
            unsigned char *mark = buffer->unk0C[1].unk00;

            mark += 3;
            for (i = 0; i < arg2; i++) {
                *mark = 0xFF;
                mark += 9;
            }
        } else if (arg1->unk01 == 3) {
            unsigned char *mark = buffer->unk0C[1].unk00;

            mark += 6;
            for (i = 0; i < arg2; i++) {
                *(unsigned short *)mark = 0xFFFF;
                mark += 0x12;
            }
        } else {
            unsigned char *mark = buffer->unk0C[1].unk00;

            mark += 0xC;
            for (i = 0; i < arg2; i++) {
                *(float *)mark = 3.4028235e38f;
                mark += 0x24;
            }
        }
    } else {
        unsigned char *mark = buffer->unk0C[1].unk00;

        mark += 0xC;
        for (i = 0; i < arg2; i++) {
            *(float *)mark = 3.4028235e38f;
            mark += 0x24;
        }
    }
    mesh = (RWbameshUnk05 *)(header + 1);
    for (i = 0; i < header->unk04; i++) {
        RWmultiTexUnk02 *layers = RpMaterialGetMultiTexture(mesh->unk08, 6);

        if (layers != 0 && layers->unk30 != 0 && layers->unk30->unk00 == 6) {
            RWmultiTexGcnDataUnk01 *config = RpGameCubeMTEffectGetConfig((RWmultiTexGcnDataUnk00 *)layers->unk30);
            int k;

            for (k = 0; k < config->unk09; k++) {
                RWmultiTexGcnDataUnk02 *stage = &config->unk44[k];

                if (stage->unk08 == 2 || stage->unk08 == 3 || (stage->unk04 >= 2 && stage->unk04 <= 9)) {
                    CalcMeshNBTs(buffer, list, arg1);
                    break;
                }
            }
        }
        list++;
        mesh++;
    }
    DCFlushRange(buffer->unk0C[1].unk00, arg2 * buffer->unk0C[1].unk05);
    GXInvalidateVtxCache();
}

int _rpGameCubeMTPipeDataQueryNBTs(RWgcpipeUnk00 *arg0)
{
    RWbameshUnk01 *header = arg0->unk04;
    RWbameshUnk05 *mesh = (RWbameshUnk05 *)(header + 1);
    int i;

    for (i = 0; i < header->unk04; i++, mesh++) {
        RWmultiTexUnk02 *layers = RpMaterialGetMultiTexture(mesh->unk08, 6);

        if (layers != 0 && layers->unk30 != 0 && layers->unk30->unk00 == 6) {
            RWmultiTexGcnDataUnk01 *config = RpGameCubeMTEffectGetConfig((RWmultiTexGcnDataUnk00 *)layers->unk30);
            int k;

            for (k = 0; k < config->unk09; k++) {
                RWmultiTexGcnDataUnk02 *stage = &config->unk44[k];

                if (stage->unk08 == 2 || stage->unk08 == 3 || (stage->unk04 >= 2 && stage->unk04 <= 9)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void CalcNBT(register RWnbtGenUnk00 *arg0)
{
    asm {
        lbz r4, 0x1C(arg0)
        rotlwi r4, r4, 1
        lwz r5, 0x0(arg0)
        psq_l f0, 0x0(r5), 0, 5
        add r5, r5, r4
        psq_l f1, 0x0(r5), 1, 5
        lwz r5, 0x4(arg0)
        psq_l f2, 0x0(r5), 0, 5
        add r5, r5, r4
        psq_l f3, 0x0(r5), 1, 5
        lwz r5, 0x8(arg0)
        psq_l f4, 0x0(r5), 0, 5
        add r5, r5, r4
        psq_l f5, 0x0(r5), 1, 5
        lwz r5, 0x10(arg0)
        psq_l f6, 0x0(r5), 0, 7
        lwz r5, 0x14(arg0)
        psq_l f7, 0x0(r5), 0, 7
        lwz r5, 0x18(arg0)
        psq_l f8, 0x0(r5), 0, 7
        ps_sub f9, f2, f0
        ps_sub f10, f3, f1
        ps_sub f11, f4, f0
        ps_sub f12, f5, f1
        ps_sub f0, f7, f6
        ps_sub f1, f8, f6
        ps_muls1 f2, f9, f1
        ps_muls1 f3, f10, f1
        ps_muls1 f4, f11, f0
        ps_muls1 f5, f12, f0
        ps_sub f6, f4, f2
        ps_sub f7, f5, f3
        ps_merge10 f1, f1, f1
        ps_mul f0, f0, f1
        ps_merge10 f1, f0, f0
        opword stkPsCmpu0Cr2F1F0
        lbz r4, 0x1D(arg0)
        rotlwi r5, r4, 1
        lwz r6, 0xC(arg0)
        psq_l f8, 0x0(r6), 0, 6
        add r6, r6, r5
        psq_l f9, 0x0(r6), 1, 6
        add r6, r6, r4
        ps_mul f10, f8, f6
        ps_mul f11, f9, f7
        ps_sum1 f12, f10, f10, f10
        ps_sum0 f12, f11, f11, f12
        ps_merge00 f12, f12, f12
        ps_neg f12, f12
        ps_madd f0, f8, f12, f6
        ps_madd f1, f9, f12, f7
        ps_mul f2, f0, f0
        ps_mul f3, f1, f1
        ps_sum1 f12, f2, f2, f2
        ps_sum0 f12, f3, f3, f12
        ps_sub f4, f4, f4
        ps_cmpu0 cr1, f12, f4
        ble cr1, normalized
        ps_rsqrte f12, f12
        ps_muls0 f0, f0, f12
        ps_muls0 f1, f1, f12
    normalized:
        ps_muls0 f2, f0, f9
        ps_muls0 f3, f8, f1
        ps_merge10 f8, f8, f8
        ps_mul f4, f0, f8
        ps_merge10 f5, f2, f3
        ps_merge10 f6, f3, f2
        ps_merge10 f7, f4, f4
        ps_sub f2, f5, f6
        ps_sub f3, f4, f7
        bge cr2, oriented
        ps_neg f0, f0
        ps_neg f1, f1
    oriented:
        psq_st f0, 0x0(r6), 0, 6
        add r6, r6, r5
        psq_st f1, 0x0(r6), 1, 6
        add r6, r6, r4
        psq_st f2, 0x0(r6), 0, 6
        add r6, r6, r5
        psq_st f3, 0x0(r6), 1, 6
    }
}
