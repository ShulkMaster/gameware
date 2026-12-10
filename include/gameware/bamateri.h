#ifndef GAMEWARE_BAMATERI_H
#define GAMEWARE_BAMATERI_H

typedef struct RWbamateriUnk00 {
    unsigned char unk00[0x18];
    short unk18;
} RWbamateriUnk00;

int RpMaterialDestroy(RWbamateriUnk00 *arg0);
RWbamateriUnk00 *RpMaterialStreamRead(void *arg0);

#endif
