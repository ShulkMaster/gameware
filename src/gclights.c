#include "gameware/gclights.h"
#include "gameware/version.h"
#include "gameware/badevice.h"
#include "gameware/baworld.h"
#include "gameware/baframe.h"
#include "gameware/dldevice.h"
#include "gameware/imports.h"

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
GXLightObj _RwGCLightObjs[8];
int _RwDlLightExtOffset;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static GXLightObj _RwGCLightObjs[8];
static unsigned int _RwGCLightConvID[8] = {1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80};
#endif

static void _rpGCHWLightingApplyDirectionalLight(RWbalightUnk03 *arg0, int arg1)
{
    RWbavectorUnk02 facing;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWgclightsUnk00 *falloff;
#endif
    RWbalightUnk02 *rgb;
    GXColor shade;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RwV3dTransformVector(&facing, &RwFrameGetLTM(((RWbatypehfUnk00 *)arg0)->unk04)->unk20, &_RwDlInvCamLTM);
    falloff = (RWgclightsUnk00 *)((unsigned char *)arg0 + _RwDlLightExtOffset);
    if (falloff->unk00 == 0) {
        GXInitLightAttn(&_RwGCLightObjs[arg1], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    } else {
        GXInitLightAttn(&_RwGCLightObjs[arg1], falloff->unk04, falloff->unk08, falloff->unk0C, falloff->unk10, falloff->unk14, falloff->unk18);
    }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RwV3dTransformVectors(&facing, &RwFrameGetLTM(((RWbatypehfUnk00 *)arg0)->unk04)->unk20, 1, &_RwDlInvCamLTM);
#endif
    GXInitLightPos(&_RwGCLightObjs[arg1], -1048576.0f * -facing.unk00, -1048576.0f * facing.unk04, -1048576.0f * -facing.unk08);
    rgb = &arg0->unk18;
    shade.r = 255.0f * rgb->unk00;
    shade.g = 255.0f * rgb->unk04;
    shade.b = 255.0f * rgb->unk08;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    shade.a = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    shade.a = 0xFF;
#endif
    GXInitLightColor(&_RwGCLightObjs[arg1], shade);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    GXLoadLightObjImm(&_RwGCLightObjs[arg1], 1 << arg1);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    GXLoadLightObjImm(&_RwGCLightObjs[arg1], _RwGCLightConvID[arg1]);
#endif
}

void _rwGCLightsGlobalEnable(int arg0, RWgcpipeUnk00 *arg1)
{
    RWbaworldUnk00 *scene;
    RWbaframeUnk01 *link;
    RWbaframeUnk01 *stop;
    RWbalightUnk03 *source;
    RWbalightUnk02 *rgb;

    scene = ((RWbadeviceUnk05 *)RwEngineInstance)->unk04;
    link = scene->unk3C.unk00;
    stop = &scene->unk3C;
    while (link != stop) {
        source = (RWbalightUnk03 *)((unsigned char *)link - GW_OFFSETOF(RWbalightUnk03, unk34));
        if (source != 0) {
            if ((((RWbatypehfUnk00 *)source)->unk00[2] & (unsigned char)arg0) != 0) {
                if ((int)((RWbatypehfUnk00 *)source)->unk00[1] == 1) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                    _rpGCHWLightingApplyDirectionalLight(source, arg1->unk24);
                    arg1->unk20 = arg1->unk20 | (1 << arg1->unk24);
                    arg1->unk24 += 1;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                    _rpGCHWLightingApplyDirectionalLight(source, arg1->unk28);
                    arg1->unk20 = arg1->unk20 | _RwGCLightConvID[arg1->unk28];
                    arg1->unk28 += 1;
#endif
                } else {
                    rgb = &source->unk18;
                    arg1->unk0C.unk00 = arg1->unk0C.unk00 + rgb->unk00;
                    arg1->unk0C.unk04 = arg1->unk0C.unk04 + rgb->unk04;
                    arg1->unk0C.unk08 = arg1->unk0C.unk08 + rgb->unk08;
                    arg1->unk1C = 1;
                }
            }
        }
        link = link->unk00;
    }
}

void _rwGCLightsLocalEnable(RWbalightUnk03 *arg0, RWgcpipeUnk00 *arg1)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    GXColor shade;
    RWbavectorUnk02 facing;
    RWbavectorUnk02 place;
    RWbalightUnk02 *rgb;
    RWbavectorUnk03 *mtx;
    RWgclightsUnk00 *falloff;

    if (arg1->unk24 >= 8) {
        return;
    }
    rgb = &arg0->unk18;
    shade.r = 255.0f * rgb->unk00;
    shade.g = 255.0f * rgb->unk04;
    shade.b = 255.0f * rgb->unk08;
    shade.a = 0;
    GXInitLightColor(&_RwGCLightObjs[arg1->unk24], shade);
    mtx = RwFrameGetLTM(((RWbatypehfUnk00 *)arg0)->unk04);
    RwV3dTransformPoint(&place, &mtx->unk30, &_RwDlInvCamLTM);
    GXInitLightPos(&_RwGCLightObjs[arg1->unk24], -place.unk00, place.unk04, -place.unk08);
    falloff = (RWgclightsUnk00 *)((unsigned char *)arg0 + _RwDlLightExtOffset);
    switch (((RWbatypehfUnk00 *)arg0)->unk00[1]) {
    case 1:
    case 2:
        break;
    case 0x80:
        if (falloff->unk00 == 0) {
            GXInitLightAttnA(&_RwGCLightObjs[arg1->unk24], 1.0f, 0.0f, 0.0f);
            GXInitLightDistAttn(&_RwGCLightObjs[arg1->unk24], 0.5f * arg0->unk14, 0.5f, 2);
        } else {
            GXInitLightAttn(&_RwGCLightObjs[arg1->unk24], falloff->unk04, falloff->unk08, falloff->unk0C, falloff->unk10, falloff->unk14, falloff->unk18);
        }
        break;
    case 0x81:
        RwV3dTransformVector(&facing, &mtx->unk20, &_RwDlInvCamLTM);
        GXInitLightDir(&_RwGCLightObjs[arg1->unk24], -facing.unk00, facing.unk04, -facing.unk08);
        if (falloff->unk00 == 0) {
            GXInitLightSpot(&_RwGCLightObjs[arg1->unk24], 57.29578f * RpLightGetConeAngle(arg0), 1);
            GXInitLightDistAttn(&_RwGCLightObjs[arg1->unk24], 0.5f * arg0->unk14, 0.5f, 2);
        } else {
            GXInitLightAttn(&_RwGCLightObjs[arg1->unk24], falloff->unk04, falloff->unk08, falloff->unk0C, falloff->unk10, falloff->unk14, falloff->unk18);
        }
        break;
    case 0x82:
        RwV3dTransformVector(&facing, &mtx->unk20, &_RwDlInvCamLTM);
        GXInitLightDir(&_RwGCLightObjs[arg1->unk24], -facing.unk00, facing.unk04, -facing.unk08);
        if (falloff->unk00 == 0) {
            GXInitLightSpot(&_RwGCLightObjs[arg1->unk24], 57.29578f * RpLightGetConeAngle(arg0), 2);
            GXInitLightDistAttn(&_RwGCLightObjs[arg1->unk24], 0.5f * arg0->unk14, 0.5f, 2);
        } else {
            GXInitLightAttn(&_RwGCLightObjs[arg1->unk24], falloff->unk04, falloff->unk08, falloff->unk0C, falloff->unk10, falloff->unk14, falloff->unk18);
        }
        break;
    }
    GXLoadLightObjImm(&_RwGCLightObjs[arg1->unk24], 1 << arg1->unk24);
    arg1->unk20 = arg1->unk20 | (1 << arg1->unk24);
    arg1->unk24 += 1;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    GXColor shade;
    RWbavectorUnk02 facing;
    RWbavectorUnk02 place;
    RWbalightUnk02 *rgb;
    RWbavectorUnk03 *mtx;

    rgb = &arg0->unk18;
    shade.r = 255.0f * rgb->unk00;
    shade.g = 255.0f * rgb->unk04;
    shade.b = 255.0f * rgb->unk08;
    shade.a = 0xFF;
    GXInitLightColor(&_RwGCLightObjs[arg1->unk28], shade);
    mtx = RwFrameGetLTM(((RWbatypehfUnk00 *)arg0)->unk04);
    RwV3dTransformPoints(&place, &mtx->unk30, 1, &_RwDlInvCamLTM);
    GXInitLightPos(&_RwGCLightObjs[arg1->unk28], -place.unk00, place.unk04, -place.unk08);
    GXInitLightDistAttn(&_RwGCLightObjs[arg1->unk28], 0.5f * arg0->unk14, 0.5f, 2);
    switch (((RWbatypehfUnk00 *)arg0)->unk00[1]) {
    case 1:
    case 2:
        break;
    case 0x80:
        GXInitLightAttnA(&_RwGCLightObjs[arg1->unk28], 1.0f, 0.0f, 0.0f);
        break;
    case 0x81:
        RwV3dTransformVectors(&facing, &mtx->unk20, 1, &_RwDlInvCamLTM);
        GXInitLightDir(&_RwGCLightObjs[arg1->unk28], -facing.unk00, facing.unk04, -facing.unk08);
        GXInitLightSpot(&_RwGCLightObjs[arg1->unk28], 57.29578f * RpLightGetConeAngle(arg0), 1);
        break;
    case 0x82:
        RwV3dTransformVectors(&facing, &mtx->unk20, 1, &_RwDlInvCamLTM);
        GXInitLightDir(&_RwGCLightObjs[arg1->unk28], -facing.unk00, facing.unk04, -facing.unk08);
        GXInitLightSpot(&_RwGCLightObjs[arg1->unk28], 57.29578f * RpLightGetConeAngle(arg0), 2);
        break;
    }
    GXLoadLightObjImm(&_RwGCLightObjs[arg1->unk28], _RwGCLightConvID[arg1->unk28]);
    arg1->unk24 = arg1->unk24 | _RwGCLightConvID[arg1->unk28];
    arg1->unk28 += 1;
#endif
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static void *rwDlLightExtCnst(void *arg0, int arg1, int arg2)
{
    RWgclightsUnk00 *falloff;

    falloff = (RWgclightsUnk00 *)((unsigned char *)arg0 + _RwDlLightExtOffset);
    falloff->unk00 = 0;
    return arg0;
}

static void *rwDlLightExtDest(void *arg0, int arg1, int arg2)
{
    return arg0;
}

static void *rwDlLightExtCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    return arg0;
}

int _rpDlLightPluginAttach(void)
{
    _RwDlLightExtOffset = RpLightRegisterPlugin(0x1C, 0x505, rwDlLightExtCnst, rwDlLightExtDest, rwDlLightExtCopy);
    if (_RwDlLightExtOffset < 0) {
        return 0;
    }
    return 1;
}
#endif
