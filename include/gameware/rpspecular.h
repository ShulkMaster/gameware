#ifndef GAMEWARE_RPSPECULAR_H
#define GAMEWARE_RPSPECULAR_H

#include "gameware/baframe.h"
#include "gameware/baimage.h"
#include "gameware/balight.h"
#include "gameware/batextur.h"

typedef struct RWrpspecularUnk00 {
    void *unk00;
    int unk04;
} RWrpspecularUnk00;

typedef struct RWrpspecularUnk01 {
    RWbalightUnk03 *unk00;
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

typedef struct RWrpspecularUnk02 {
    char unk00 : 1;
    char unk01 : 1;
    char unk02 : 1;
    char unk03 : 1;
    char unk04 : 1;
} RWrpspecularUnk02;

extern RWbatexturUnk00 *PhongTextures[3];
extern float PhongCoefficients[3];
extern int SpecularGeometryOffset;
extern int SpecularMaterialOffset;

int RpSpecularPluginAttach(void);

#endif
