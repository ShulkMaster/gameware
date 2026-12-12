#include "gameware/multiTexGcnData.h"
#include "gameware/baerr.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/bastream.h"
#include "gameware/multiTexEffect.h"
#include "gameware/imports.h"

static int GameCubeMTEffectStreamGetSize(RWmultiTexGcnDataUnk00 *arg0)
{
    int size = 0;
    RWmultiTexGcnDataUnk01 *effect = &arg0->unk30;

    size += 0x38;
    size += effect->unk0B * 0x34;
    size += effect->unk09 * 0xC;
    size += effect->unk0D * 0x1C;
    size += effect->unk0C * 8;
    size += effect->unk0A * 0x1C;
    return size;
}

static RWmultiTexGcnDataUnk00 *GameCubeMTEffectStreamWrite(RWmultiTexGcnDataUnk00 *arg0, RWbastreamUnk02 *arg1)
{
    RWmultiTexGcnDataUnk01 *cfg;
    unsigned int i;
    RWmultiTexGcnDataUnk02 *rec1;
    RWmultiTexGcnDataUnk03 *rec2;
    RWmultiTexGcnDataUnk04 *rec3;
    RWmultiTexGcnDataUnk05 *rec4;
    RWmultiTexGcnDataUnk06 *rec5;
    RWmultiTexGcnDataUnk07 head;
    RWmultiTexGcnDataUnk08 out1;
    RWmultiTexGcnDataUnk09 out2;
    RWmultiTexGcnDataUnk10 out3;
    RWmultiTexGcnDataUnk11 out4;
    RWmultiTexGcnDataUnk12 out5;

    cfg = &arg0->unk30;
    if (_rwStreamWriteVersionedChunkHeader(arg1, 3, GameCubeMTEffectStreamGetSize(arg0), 0x36003, 0xFFFF) == 0) {
        return 0;
    }
    head.unk02 = (unsigned char)cfg->unk00;
    head.unk01 = (unsigned char)cfg->unk0A;
    head.unk00 = (unsigned char)cfg->unk09;
    head.unk34 = (unsigned char)cfg->unk0B;
    head.unk35 = (unsigned char)cfg->unk0D;
    head.unk36 = (unsigned char)cfg->unk0C;
    head.unk03 = (unsigned char)((((unsigned char)cfg->unk54 & 0xF) << 4) | ((unsigned char)cfg->unk58 & 0xF));
    memcpy(head.unk24, cfg->unk2E, 0x10);
    memcpy(head.unk04, cfg->unk0E, 0x20);
    RwMemLittleEndian16(head.unk04, 0x20);
    if (RwStreamWrite(arg1, &head, 0x38) == 0) {
        return 0;
    }
    for (i = 0; i < cfg->unk09; i++) {
        rec1 = &cfg->unk44[i];
        out1.unk00 = (unsigned char)rec1->unk00;
        out1.unk01 = (unsigned char)rec1->unk04;
        out1.unk02 = (unsigned char)rec1->unk08;
        out1.unk03 = (unsigned char)rec1->unk0C;
        out1.unk04 = (unsigned char)rec1->unk10;
        out1.unk05 = 0;
        out1.unk06 = 0;
        out1.unk07 = 0;
        out1.unk08 = (unsigned short)rec1->unk14;
        out1.unk0A = (unsigned short)rec1->unk16;
        RwMemLittleEndian16(&out1.unk08, 4);
        if (RwStreamWrite(arg1, &out1, 0xC) == 0) {
            return 0;
        }
    }
    for (i = 0; i < cfg->unk0A; i++) {
        rec2 = &cfg->unk50[i];
        out2.unk00[0] = (unsigned char)rec2->unk00;
        out2.unk00[1] = (unsigned char)rec2->unk04;
        out2.unk00[2] = (unsigned char)rec2->unk08;
        out2.unk00[3] = (unsigned char)rec2->unk0C;
        out2.unk00[4] = (unsigned char)rec2->unk10;
        out2.unk00[5] = (unsigned char)rec2->unk14;
        out2.unk00[6] = (unsigned char)rec2->unk18;
        out2.unk00[7] = (unsigned char)rec2->unk1C;
        out2.unk00[8] = (unsigned char)rec2->unk20;
        out2.unk00[9] = (unsigned char)rec2->unk24;
        out2.unk00[10] = (unsigned char)rec2->unk28;
        out2.unk00[11] = (unsigned char)rec2->unk2C;
        out2.unk00[12] = (unsigned char)rec2->unk30;
        out2.unk00[13] = (unsigned char)rec2->unk34;
        out2.unk00[14] = (unsigned char)rec2->unk38;
        out2.unk00[15] = (unsigned char)rec2->unk3C;
        out2.unk00[16] = (unsigned char)rec2->unk40;
        out2.unk00[17] = (unsigned char)rec2->unk44;
        out2.unk00[18] = (unsigned char)rec2->unk48;
        out2.unk00[19] = (unsigned char)rec2->unk4C;
        out2.unk00[20] = (unsigned char)rec2->unk50;
        out2.unk00[21] = (unsigned char)rec2->unk54;
        out2.unk00[22] = (unsigned char)rec2->unk58;
        out2.unk00[23] = (unsigned char)rec2->unk5C;
        out2.unk18 = rec2->unk60;
        RwMemLittleEndian32(&out2.unk18, 4);
        if ((rec2->unk54 & 0x100) != 0) {
            out2.unk00[23] |= (unsigned char)0x80;
        }
        if (RwStreamWrite(arg1, &out2, 0x1C) == 0) {
            return 0;
        }
    }
    for (i = 0; i < cfg->unk0B; i++) {
        rec3 = &cfg->unk40[i];
        out3.unk00 = (unsigned char)rec3->unk00;
        out3.unk01 = (unsigned char)rec3->unk04;
        out3.unk02 = (unsigned char)rec3->unk08;
        out3.unk03 = 0;
        if (RwStreamWrite(arg1, &out3, 4) == 0 || RwStreamWriteReal(arg1, rec3->unk0C, 0x30) == 0) {
            return 0;
        }
    }
    for (i = 0; i < cfg->unk0D; i++) {
        rec4 = &cfg->unk48[i];
        out4.unk00 = (unsigned char)rec4->unk00;
        out4.unk01 = (unsigned char)rec4->unk04;
        out4.unk02 = (unsigned char)rec4->unk08;
        out4.unk03 = rec4->unk24;
        if (RwStreamWrite(arg1, &out4, 4) == 0 || RwStreamWriteReal(arg1, rec4->unk0C, 0x18) == 0) {
            return 0;
        }
    }
    for (i = 0; i < cfg->unk0C; i++) {
        rec5 = &cfg->unk4C[i];
        out5.unk00 = (unsigned char)rec5->unk00;
        out5.unk01 = (unsigned char)rec5->unk04;
        out5.unk02 = (unsigned char)rec5->unk08;
        out5.unk03 = (unsigned char)rec5->unk0C;
        out5.unk04 = (unsigned char)rec5->unk10;
        out5.unk05 = 0;
        out5.unk06 = 0;
        out5.unk07 = 0;
        if (RwStreamWrite(arg1, &out5, 8) == 0) {
            return 0;
        }
    }
    return arg0;
}

static RWmultiTexGcnDataUnk00 *GameCubeMTEffectStreamRead(RWbastreamUnk02 *arg0)
{
    RWmultiTexGcnDataUnk01 *config;
    RWmultiTexGcnDataUnk00 *effect;
    unsigned int size;
    unsigned int i;
    RWmultiTexGcnDataUnk13 header;
    RWmultiTexGcnDataUnk14 recordA;
    RWmultiTexGcnDataUnk15 recordB;
    RWmultiTexGcnDataUnk16 recordC;
    RWmultiTexGcnDataUnk17 recordD;
    RWmultiTexGcnDataUnk18 recordE;
    RWmultiTexGcnDataUnk02 *slotA;
    RWmultiTexGcnDataUnk03 *slotB;
    RWmultiTexGcnDataUnk04 *slotC;
    RWmultiTexGcnDataUnk05 *slotD;
    RWmultiTexGcnDataUnk06 *slotE;

    size = sizeof(header);
    if (size != RwStreamRead(arg0, &header, size)) {
        return 0;
    }
    effect = RpGameCubeMTEffectCreate(header.unk01, header.unk00, header.unk34, header.unk36, header.unk35);
    if (effect == 0) {
        return 0;
    }
    config = RpGameCubeMTEffectGetConfig(effect);
    config->unk00 = header.unk02;
    config->unk54 = header.unk03a;
    config->unk58 = header.unk03b;
    memcpy(config->unk2E, header.unk24, sizeof(header.unk24));
    RwMemNative32(header.unk04, sizeof(header.unk04));
    memcpy(config->unk0E, header.unk04, sizeof(header.unk04));
    for (i = 0; i < config->unk09; i++) {
        slotA = &config->unk44[i];
        size = sizeof(recordA);
        if (size != RwStreamRead(arg0, &recordA, size)) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(effect);
            return 0;
        }
        slotA->unk00 = recordA.unk00;
        slotA->unk04 = recordA.unk01;
        slotA->unk08 = recordA.unk02;
        slotA->unk0C = recordA.unk03;
        slotA->unk10 = recordA.unk04;
        RwMemNative32(&recordA.unk08, 4);
        slotA->unk14 = recordA.unk08;
        slotA->unk16 = recordA.unk0A;
    }
    for (i = 0; i < config->unk0A; i++) {
        slotB = &config->unk50[i];
        size = sizeof(recordB);
        if (size != RwStreamRead(arg0, &recordB, size)) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(effect);
            return 0;
        }
        slotB->unk00 = recordB.unk00;
        slotB->unk04 = recordB.unk01;
        slotB->unk08 = recordB.unk02;
        slotB->unk0C = recordB.unk03;
        slotB->unk10 = recordB.unk04;
        slotB->unk14 = recordB.unk05;
        slotB->unk18 = recordB.unk06;
        slotB->unk1C = recordB.unk07;
        slotB->unk20 = recordB.unk08;
        slotB->unk24 = recordB.unk09;
        slotB->unk28 = recordB.unk0A;
        slotB->unk2C = recordB.unk0B;
        slotB->unk30 = recordB.unk0C;
        slotB->unk34 = recordB.unk0D;
        slotB->unk38 = recordB.unk0E;
        slotB->unk3C = recordB.unk0F;
        slotB->unk40 = recordB.unk10;
        slotB->unk44 = recordB.unk11;
        slotB->unk48 = recordB.unk12;
        slotB->unk4C = recordB.unk13;
        slotB->unk50 = recordB.unk14;
        slotB->unk54 = recordB.unk15;
        slotB->unk58 = recordB.unk16;
        slotB->unk5C = (unsigned char)recordB.unk17;
        RwMemNative32(&recordB.unk18, 4);
        slotB->unk60 = recordB.unk18;
        if (slotB->unk5C & 0x80) {
            slotB->unk54 |= 0x100;
            slotB->unk5C &= ~0x80;
        }
    }
    for (i = 0; i < config->unk0B; i++) {
        slotC = &config->unk40[i];
        if (RwStreamRead(arg0, &recordC, 4) != 4 || RwStreamReadReal(arg0, slotC->unk0C, 0x30) == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(effect);
            return 0;
        }
        slotC->unk00 = recordC.unk00;
        slotC->unk04 = recordC.unk01;
        slotC->unk08 = recordC.unk02;
    }
    for (i = 0; i < config->unk0D; i++) {
        slotD = &config->unk48[i];
        if (RwStreamRead(arg0, &recordD, 4) != 4 || RwStreamReadReal(arg0, slotD->unk0C, 0x18) == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(effect);
            return 0;
        }
        slotD->unk00 = recordD.unk00;
        slotD->unk04 = recordD.unk01;
        slotD->unk08 = recordD.unk02;
        slotD->unk24 = recordD.unk03;
    }
    for (i = 0; i < config->unk0C; i++) {
        slotE = &config->unk4C[i];
        if (RwStreamRead(arg0, &recordE, 8) != 8) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(effect);
            return 0;
        }
        slotE->unk00 = recordE.unk00;
        slotE->unk04 = recordE.unk01;
        slotE->unk08 = recordE.unk02;
        slotE->unk0C = recordE.unk03;
        slotE->unk10 = recordE.unk04;
    }
    return effect;
}

int _rpGameCubeMTDataPluginAttach(void)
{
    int registered;

    registered = _rpMTEffectRegisterPlatform(6, GameCubeMTEffectStreamRead, GameCubeMTEffectStreamWrite, GameCubeMTEffectStreamGetSize, 0);
    return registered;
}

RWmultiTexGcnDataUnk00 *RpGameCubeMTEffectCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4)
{
    RWmultiTexGcnDataUnk00 *effect;
    RWmultiTexGcnDataUnk01 *config;
    char *cursor;
    unsigned int size = sizeof(RWmultiTexGcnDataUnk00);

    size = ((size + 3) & ~3) + arg1 * sizeof(RWmultiTexGcnDataUnk02);
    size = ((size + 3) & ~3) + arg0 * sizeof(RWmultiTexGcnDataUnk03);
    size = ((size + 3) & ~3) + arg3 * sizeof(RWmultiTexGcnDataUnk06);
    size = ((size + 3) & ~3) + arg2 * sizeof(RWmultiTexGcnDataUnk04);
    size = ((size + 3) & ~3) + arg4 * sizeof(RWmultiTexGcnDataUnk05);
    size = (size + 3) & ~3;

    effect = (RWmultiTexGcnDataUnk00 *)((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(size, 0x30129);
    if (effect == 0) {
        RWbaerrUnk01 err;

        err.unk00 = 0x120;
        err.unk04 = _rwerror(0x80000013, size);
        RwErrorSet(&err);
        return 0;
    }
    memset(effect, 0, size);
    _rpMTEffectInit(effect, 6);
    config = &effect->unk30;
    config->unk05 = arg0;
    config->unk04 = arg1;
    config->unk07 = arg3;
    config->unk06 = arg2;
    config->unk08 = arg4;
    config->unk0A = config->unk05;
    config->unk09 = config->unk04;
    config->unk0C = config->unk07;
    config->unk0B = config->unk06;
    config->unk0D = config->unk08;
    cursor = (char *)(config + 1);
    if (arg2 != 0) {
        config->unk40 = (RWmultiTexGcnDataUnk04 *)cursor;
        cursor += arg2 * sizeof(RWmultiTexGcnDataUnk04);
    }
    if (arg1 != 0) {
        config->unk44 = (RWmultiTexGcnDataUnk02 *)cursor;
        cursor += arg1 * sizeof(RWmultiTexGcnDataUnk02);
    }
    if (arg4 != 0) {
        config->unk48 = (RWmultiTexGcnDataUnk05 *)cursor;
        cursor += arg4 * sizeof(RWmultiTexGcnDataUnk05);
    }
    if (arg3 != 0) {
        config->unk4C = (RWmultiTexGcnDataUnk06 *)cursor;
        cursor += arg3 * sizeof(RWmultiTexGcnDataUnk06);
    }
    if (arg0 != 0) {
        config->unk50 = (RWmultiTexGcnDataUnk03 *)cursor;
    }
    return effect;
}

RWmultiTexGcnDataUnk01 *RpGameCubeMTEffectGetConfig(RWmultiTexGcnDataUnk00 *arg0)
{
    RWmultiTexGcnDataUnk01 *config = &arg0->unk30;
    return config;
}
