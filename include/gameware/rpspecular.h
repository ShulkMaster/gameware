#ifndef GAMEWARE_RPSPECULAR_H
#define GAMEWARE_RPSPECULAR_H

#include "gameware/baframe.h"
#include "gameware/baimage.h"
#include "gameware/batextur.h"

typedef struct RWrpspecularUnk00 {
    void *unk00;
    int unk04;
} RWrpspecularUnk00;

typedef struct RWrpspecularUnk01 {
    void *unk00;
    RWbaframeUnk00 *unk04;
    RWbatexturUnk00 *unk08;
    void *unk0C;
    unsigned char unk10[0xC];
    int unk1C;
    float unk20;
    RWbaimageUnk01 unk24;
    float unk28;
    unsigned int unk2C;
} RWrpspecularUnk01;

extern RWbatexturUnk00 *PhongTextures[3];
extern float PhongCoefficients[3];
extern int SpecularGeometryOffset;
extern int SpecularMaterialOffset;

int RpSpecularPluginAttach(void);

#endif
