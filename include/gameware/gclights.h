#ifndef GAMEWARE_GCLIGHTS_H
#define GAMEWARE_GCLIGHTS_H

#include "gameware/version.h"
#include "gameware/balight.h"
#include "gameware/gcpipe.h"

typedef struct RWgclightsUnk00 {
    unsigned int unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
} RWgclightsUnk00;

void _rwGCLightsGlobalEnable(int arg0, RWgcpipeUnk00 *arg1);
void _rwGCLightsLocalEnable(RWbalightUnk03 *arg0, RWgcpipeUnk00 *arg1);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
int _rpDlLightPluginAttach(void);
#endif

#endif
