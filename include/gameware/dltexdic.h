#ifndef GAMEWARE_DLTEXDIC_H
#define GAMEWARE_DLTEXDIC_H

#include "gameware/bastream.h"
#include "gameware/batextur.h"

typedef struct RWdltexdicUnk00 {
    int unk00;
    unsigned int unk04;
    int unk08;
    int unk0C;
    int unk10;
    float unk14;
    char unk18[0x20];
    char unk38[0x20];
} RWdltexdicUnk00;

typedef struct RWdltexdicUnk01 {
    unsigned int unk00;
    unsigned short unk04;
    unsigned short unk06;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0A;
    unsigned char unk0B;
    int unk0C;
} RWdltexdicUnk01;

typedef struct RWdltexdicUnk02 {
    unsigned char unk00[0x0C];
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned char unk18[4];
    void *unk1C;
    void *unk20;
} RWdltexdicUnk02;

typedef struct RWdltexdicUnk03 {
    unsigned char unk00[0x20];
    unsigned int unk20;
} RWdltexdicUnk03;

int _rwDlNativeTextureGetSize(int *arg0, void *arg1, int arg2);
int _rwDlNativeTextureWrite(void *arg0, void *arg1, int arg2);
int _rwDlNativeTextureRead(void *arg0, void *arg1, int arg2);

#endif
