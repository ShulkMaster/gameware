#ifndef GAMEWARE_SKINSTREAM_H
#define GAMEWARE_SKINSTREAM_H

#include "gameware/baclump.h"
#include "gameware/bageomet.h"
#include "gameware/baresour.h"

typedef struct RWskinstreamUnk00 {
    unsigned char unk00[0xC];
    RWbaresourUnk03 **unk0C;
    unsigned char unk10[0x4];
    void *unk14;
} RWskinstreamUnk00;

int _rpSkinGeometryNativeSize(RWbageometUnk00 *arg0);
void *_rpSkinGeometryNativeWrite(void *arg0, RWbageometUnk00 *arg1);
void *_rpSkinGeometryNativeRead(void *arg0, RWbageometUnk00 *arg1);
int _rpSkinAtomicNativeSize(RWbaclumpUnk00 *arg0);

#endif
