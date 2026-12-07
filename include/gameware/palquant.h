#ifndef GAMEWARE_PALQUANT_H
#define GAMEWARE_PALQUANT_H

#include "gameware/baimage.h"
#include "gameware/bamemory.h"

typedef struct RWpalquantUnk00 {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
} RWpalquantUnk00;

typedef struct RWpalquantUnk01 {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    unsigned char unk18;
} RWpalquantUnk01;

typedef struct RWpalquantUnk02 {
    RWpalquantUnk01 unk00;
    struct RWpalquantUnk02 *unk1C[16];
} RWpalquantUnk02;

typedef struct RWpalquantUnk03 {
    int unk00[4];
    int unk10[4];
} RWpalquantUnk03;

typedef struct RWpalquantUnk04 {
    RWpalquantUnk03 unk0000[256];
    float unk2000[256];
    RWpalquantUnk01 unk2400[256];
    RWpalquantUnk02 *unk4000;
    RWbamemoryUnk00 *unk4004;
} RWpalquantUnk04;

void RwPalQuantAddImage(RWpalquantUnk04 *arg0, RWbaimageUnk00 *arg1, float arg2);
int RwPalQuantResolvePalette(RWbaimageUnk01 *arg0, int arg1, RWpalquantUnk04 *arg2);
void RwPalQuantMatchImage(unsigned char *arg0, int arg1, int arg2, int arg3, RWpalquantUnk04 *arg4,
                          RWbaimageUnk00 *arg5);
int RwPalQuantInit(RWpalquantUnk04 *arg0);
void RwPalQuantTerm(RWpalquantUnk04 *arg0);

#endif
