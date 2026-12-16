#ifndef GAMEWARE_P2RENDERSTATE_H
#define GAMEWARE_P2RENDERSTATE_H

#include "gameware/version.h"
#include "gameware/baimage.h"

typedef struct RWp2renderstateUnk00 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    RWbaimageUnk01 unk20;
    int unk24;
    RWbaimageUnk01 unk28;
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    int unk2C;
#endif
} RWp2renderstateUnk00;

RWp2renderstateUnk00 *RxRenderStateVectorSetDefaultRenderStateVector(RWp2renderstateUnk00 *arg0);

#endif
