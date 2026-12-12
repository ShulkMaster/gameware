#ifndef GAMEWARE_GCMORPH_H
#define GAMEWARE_GCMORPH_H

#include "gameware/bageomet.h"

typedef struct RWgcmorphUnk00 {
    unsigned short unk00;
    unsigned char unk02[10];
    void *unk0C;
    unsigned char unk10[4];
    void *unk14;
} RWgcmorphUnk00;

typedef struct RWgcmorphUnk01 {
    unsigned char unk00[4];
    short unk04;
    short unk06;
    unsigned char unk08[4];
    float unk0C;
    float unk10;
} RWgcmorphUnk01;

void _rxGCInstanceMorphUpdate(RWbageometUnk00 *arg0, RWgcmorphUnk00 *arg1, RWgcmorphUnk01 *arg2);

#endif
