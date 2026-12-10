#ifndef GAMEWARE_BAMATERI_H
#define GAMEWARE_BAMATERI_H

#include "gameware/batextur.h"

typedef struct RWbamateriUnk00 {
    RWbatexturUnk00 *unk00;
    unsigned char unk04[4];
    void *unk08;
    unsigned char unk0C[0xC];
    short unk18;
} RWbamateriUnk00;

int RpMaterialDestroy(RWbamateriUnk00 *arg0);
RWbamateriUnk00 *RpMaterialStreamRead(void *arg0);

#endif
