#ifndef GAMEWARE_P2ALTMDL_H
#define GAMEWARE_P2ALTMDL_H

#include "gameware/p2core.h"

typedef union RWp2altmdlUnk00 {
    unsigned int word;
    unsigned short bits;
} RWp2altmdlUnk00;

typedef struct RWp2altmdlUnk01 {
    RWp2altmdlUnk00 unk00;
    void *unk04;
    unsigned char unk08[4];
    int unk0C;
    int unk10;
    void *unk14;
    unsigned char unk18[4];
} RWp2altmdlUnk01;

typedef struct RWp2altmdlUnk02 {
    unsigned short unk00;
    unsigned short unk02;
    RWp2coreUnk01 *unk04;
    unsigned char unk08[0xC];
    RWp2altmdlUnk01 unk14[1];
} RWp2altmdlUnk02;

typedef struct RWp2altmdlUnk03 {
    RWp2coreUnk01 *unk00;
    unsigned char unk04[4];
    int unk08;
    unsigned char unk0C[4];
    RWp2coreUnk05 unk10;
} RWp2altmdlUnk03;

extern RWp2altmdlUnk03 _rxExecCtxGlobal;

void _rxPacketDestroy(RWp2altmdlUnk02 *arg0);

#endif
