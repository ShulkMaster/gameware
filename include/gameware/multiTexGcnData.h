#ifndef GAMEWARE_MULTITEXGCNDATA_H
#define GAMEWARE_MULTITEXGCNDATA_H

typedef struct RWmultiTexGcnDataUnk02 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    unsigned short unk14;
    unsigned short unk16;
} RWmultiTexGcnDataUnk02;

typedef struct RWmultiTexGcnDataUnk03 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    unsigned char unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    unsigned char unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    unsigned int unk5C;
    int unk60;
} RWmultiTexGcnDataUnk03;

typedef struct RWmultiTexGcnDataUnk04 {
    int unk00;
    int unk04;
    int unk08;
    float unk0C[12];
} RWmultiTexGcnDataUnk04;

typedef struct RWmultiTexGcnDataUnk05 {
    int unk00;
    int unk04;
    int unk08;
    float unk0C[6];
    int unk24;
} RWmultiTexGcnDataUnk05;

typedef struct RWmultiTexGcnDataUnk06 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
} RWmultiTexGcnDataUnk06;

typedef struct RWmultiTexGcnDataUnk01 {
    int unk00;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0A;
    unsigned char unk0B;
    unsigned char unk0C;
    unsigned char unk0D;
    unsigned char unk0E[0x20];
    unsigned char unk2E[0x10];
    unsigned char unk3E[2];
    RWmultiTexGcnDataUnk04 *unk40;
    RWmultiTexGcnDataUnk02 *unk44;
    RWmultiTexGcnDataUnk05 *unk48;
    RWmultiTexGcnDataUnk06 *unk4C;
    RWmultiTexGcnDataUnk03 *unk50;
    unsigned int unk54;
    unsigned int unk58;
} RWmultiTexGcnDataUnk01;

typedef struct RWmultiTexGcnDataUnk00 {
    int unk00;
    unsigned char unk04[0x2C];
    RWmultiTexGcnDataUnk01 unk30;
} RWmultiTexGcnDataUnk00;

typedef struct RWmultiTexGcnDataUnk07 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04[0x20];
    unsigned char unk24[0x10];
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
} RWmultiTexGcnDataUnk07;

typedef struct RWmultiTexGcnDataUnk08 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned short unk08;
    unsigned short unk0A;
} RWmultiTexGcnDataUnk08;

typedef struct RWmultiTexGcnDataUnk09 {
    unsigned char unk00[0x18];
    unsigned int unk18;
} RWmultiTexGcnDataUnk09;

typedef struct RWmultiTexGcnDataUnk10 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
} RWmultiTexGcnDataUnk10;

typedef struct RWmultiTexGcnDataUnk11 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    signed char unk03;
} RWmultiTexGcnDataUnk11;

typedef struct RWmultiTexGcnDataUnk12 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
} RWmultiTexGcnDataUnk12;

typedef struct RWmultiTexGcnDataUnk13 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03a : 4;
    unsigned char unk03b : 4;
    unsigned char unk04[32];
    unsigned char unk24[16];
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
} RWmultiTexGcnDataUnk13;

typedef struct RWmultiTexGcnDataUnk14 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05[3];
    unsigned short unk08;
    unsigned short unk0A;
} RWmultiTexGcnDataUnk14;

typedef struct RWmultiTexGcnDataUnk15 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0A;
    char unk0B;
    unsigned char unk0C;
    unsigned char unk0D;
    unsigned char unk0E;
    unsigned char unk0F;
    char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned int unk18;
} RWmultiTexGcnDataUnk15;

typedef struct RWmultiTexGcnDataUnk16 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
} RWmultiTexGcnDataUnk16;

typedef struct RWmultiTexGcnDataUnk17 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    signed char unk03;
} RWmultiTexGcnDataUnk17;

typedef struct RWmultiTexGcnDataUnk18 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05[3];
} RWmultiTexGcnDataUnk18;

RWmultiTexGcnDataUnk00 *RpGameCubeMTEffectCreate(unsigned int arg0, unsigned int arg1, unsigned int arg2,
                                                 unsigned int arg3, unsigned int arg4);
RWmultiTexGcnDataUnk01 *RpGameCubeMTEffectGetConfig(RWmultiTexGcnDataUnk00 *arg0);
int _rpGameCubeMTDataPluginAttach(void);

#endif
