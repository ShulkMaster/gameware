#include "gameware/alphapass.h"
#include "gameware/baclump.h"
#include "gameware/badevice.h"
#include "gameware/bageomet.h"
#include "gameware/bamateri.h"
#include "gameware/bamesh.h"
#include "gameware/bavector.h"
#include "gameware/dldevice.h"
#include "gameware/dltextur.h"
#include "gameware/dltoken.h"
#include "gameware/effectPipesGcn.h"
#include "gameware/gcpipe.h"
#include "gameware/ibuffer.h"
#include "gameware/nbtGen.h"
#include "gameware/nodeGameCubeAtomicAllInOne.h"
#include "gameware/p2core.h"
#include "gameware/rpmatfx.h"
#include "gameware/rpspecular.h"
#include "gameware/setup.h"
#include "gameware/vbuffer.h"
#include "gameware/vtxfmt.h"
#include "gameware/imports.h"

static RWeffectPipesGcnUnk00 FXStateCache;
static RWp2coreUnk01 *_RpMatFXAtomicPipe;
RWvtxfmtUnk00 *_rpGCMatFXVtxFmtNBT;

static void _rxGCChannelLightingSetup(RWgcpipeUnk00 *gcpipe)
{
    static const GXColor opaqueWhite = {0xFF, 0xFF, 0xFF, 0xFF};
    static const GXColor opaqueBlack = {0x00, 0x00, 0x00, 0xFF};
    int flags = gcpipe->unk08;
    int ambSrc;

    if (gcpipe->unk24 > 0) {
        if ((flags & 8) != 0) {
            ambSrc = 1;
        } else {
            ambSrc = 0;
            if (gcpipe->unk1C == 0) {
                GXSetChanAmbColor(4, opaqueBlack);
            }
        }
        GXSetNumChans(1);
        GXSetChanCtrl(4, 1, ambSrc, 0, gcpipe->unk20, 2, 1);
        if ((flags & 0x40) == 0) {
            GXSetChanMatColor(4, opaqueWhite);
        }
    } else if ((flags & 8) != 0) {
        if ((flags & 0x40) != 0) {
            GXSetNumChans(1);
            GXSetChanCtrl(4, 1, 1, 0, 0, 0, 2);
        } else {
            GXSetNumChans(1);
            GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
        }
    } else {
        if (gcpipe->unk1C == 0 && (flags & 0x40) == 0) {
            GXSetChanMatColor(4, opaqueBlack);
        }
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    }
}

static void _rxGCChannelMaterialSetup(RWgcpipeUnk00 *arg0, RWbamateriUnk00 *arg1)
{
    GXColor tint;
    float gain;
    RWbalightUnk02 *light;

    if (arg0->unk24 > 0) {
        if (arg0->unk1C != 0 && (arg0->unk08 & 8) == 0) {
            gain = 255.0f * arg1->unk0C.unk00;
            light = &arg0->unk0C;
            tint.r = gain * light->unk00;
            tint.g = gain * light->unk04;
            tint.b = gain * light->unk08;
            tint.a = 255;
            GXSetChanAmbColor(4, tint);
        }
        if ((arg0->unk08 & 0x40) != 0) {
            GXSetChanMatColor(4, *(GXColor *)&arg1->unk04);
        }
    } else if ((arg0->unk08 & 8) != 0) {
        if ((arg0->unk08 & 0x40) != 0) {
            GXSetChanMatColor(4, *(GXColor *)&arg1->unk04);
        } else {
            GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            GXSetChanMatColor(4, white);
        }
        if (arg0->unk1C != 0) {
            gain = 255.0f * arg1->unk0C.unk00;
            light = &arg0->unk0C;
            if ((arg0->unk08 & 0x40) != 0) {
                RWbaimageUnk01 *base;
                base = &arg1->unk04;
                tint.r = base->unk00 * (gain * light->unk00);
                tint.g = base->unk01 * (gain * light->unk04);
                tint.b = base->unk02 * (gain * light->unk08);
                tint.a = base->unk03;
            } else {
                gain *= 255.0f;
                tint.r = gain * light->unk00;
                tint.g = gain * light->unk04;
                tint.b = gain * light->unk08;
                tint.a = 255;
            }
            GXSetChanAmbColor(4, tint);
        }
    } else if (arg0->unk1C != 0) {
        gain = arg1->unk0C.unk00;
        light = &arg0->unk0C;
        if ((arg0->unk08 & 0x40) != 0) {
            RWbaimageUnk01 *base;
            base = &arg1->unk04;
            tint.r = base->unk00 * (gain * light->unk00);
            tint.g = base->unk01 * (gain * light->unk04);
            tint.b = base->unk02 * (gain * light->unk08);
            tint.a = base->unk03;
        } else {
            gain *= 255.0f;
            tint.r = gain * light->unk00;
            tint.g = gain * light->unk04;
            tint.b = gain * light->unk08;
            tint.a = 255;
        }
        GXSetChanMatColor(4, tint);
    } else if ((arg0->unk08 & 0x40) != 0) {
        tint.r = tint.g = tint.b = 0;
        tint.a = arg1->unk04.unk03;
        GXSetChanMatColor(4, tint);
    }
}

void _rpDlMatFXStateCacheInit(void)
{
    FXStateCache.unk08 = 0;
    FXStateCache.unk00 = 0;
    FXStateCache.unk04 = 0;
}

static void MeshRenderStandard(RWbameshUnk05 *mesh, RWibufferUnk00 *dl, RWgcpipeUnk00 *pipe)
{
    RWbamateriUnk00 *mat;
    RWbatexturUnk00 *alpha;
    RWbatexturUnk00 *tex;
    RWrpspecularUnk01 *spec;
    RWCBMatFunc tint;
    RWvbufferUnk01 *block;
    int hasSpecMap;

    mat = mesh->unk08;
    alpha = RpMaterialGetAlphaPassTexture(mat);
    spec = (RWrpspecularUnk01 *)((unsigned char *)mat + SpecularMaterialOffset);
    tex = mat->unk00;
    if (FXStateCache.unk00 == 0) {
        _rxGCChannelLightingSetup(pipe);
        FXStateCache.unk00 = 1;
    }
    if (FXStateCache.unk04 != mat) {
        _rxGCChannelMaterialSetup(pipe, mat);
        FXStateCache.unk04 = mat;
    }
    FXStateCache.unk08 = 0;
    block = (RWvbufferUnk01 *)&pipe->unk00[1];
    tint = DPObjectRenderSetup(pipe->unk08, pipe->unk20, pipe->unk1C, block->unk04 & 1);
    if (tint != 0) {
        tint(&pipe->unk0C.unk00, &mesh->unk08->unk04.unk00, mesh->unk08->unk0C.unk00);
    }
    if ((pipe->unk08 & 8) != 0 && pipe->unk1C != 0 && (pipe->unk08 & 0x84) != 0) {
        hasSpecMap = 1;
    } else {
        hasSpecMap = 0;
    }
    SetFirstTextureAlphaPassWithAlphaComp(tex, alpha, pipe);
    if (spec->unk20) {
        ProcessSpecularity(mat, tex, alpha, hasSpecMap);
        GXCallDisplayList(dl->unk00, dl->unk04);
        CleanupSpecularity(mat, tex, alpha);
    } else {
        GXCallDisplayList(dl->unk00, dl->unk04);
    }
    if (alpha != 0) {
        _rxGCTevAlphaMultiPassCleanup(pipe);
    }
}

static void MeshRenderUVAnim(RWbameshUnk05 *instance, RWibufferUnk00 *dl, RWgcpipeUnk00 *pipe)
{
    RWbamateriUnk00 *material = instance->unk08;
    RWbatexturUnk00 *baseTexture = material->unk00;
    RWrpmatfxUnk01 *matfx;
    RWrpspecularUnk01 *specular = (RWrpspecularUnk01 *)((unsigned char *)material + SpecularMaterialOffset);
    RWCBMatFunc setup;
    RWvbufferUnk01 *header;
    RWbatexturUnk00 *alphaTexture;
    RWbavectorUnk03 *uv;
    int hasAlpha;
    float texMtx[3][4];

    matfx = *(RWrpmatfxUnk01 **)((unsigned char *)instance->unk08 + MatFXMaterialDataOffset);
    if (FXStateCache.unk00 == 0) {
        _rxGCChannelLightingSetup(pipe);
        FXStateCache.unk00 = 1;
    }
    if (FXStateCache.unk04 != instance->unk08) {
        _rxGCChannelMaterialSetup(pipe, instance->unk08);
        FXStateCache.unk04 = instance->unk08;
    }
    FXStateCache.unk08 = 0;
    header = (RWvbufferUnk01 *)&pipe->unk00[1];
    setup = DPObjectRenderSetup(pipe->unk08, pipe->unk20, pipe->unk1C, header->unk04 & 1);
    if (setup != 0) {
        setup(&pipe->unk0C.unk00, &instance->unk08->unk04.unk00, instance->unk08->unk0C.unk00);
    }
    if ((pipe->unk08 & 8) != 0 && pipe->unk1C != 0 && (pipe->unk08 & 0x84) != 0) {
        hasAlpha = 1;
    } else {
        hasAlpha = 0;
    }
    alphaTexture = RpMaterialGetAlphaPassTexture(material);
    SetFirstTextureAlphaPassWithAlphaComp(baseTexture, alphaTexture, pipe);
    uv = matfx->unk00[0].unk00.uv.unk00;
    if (uv != 0) {
        texMtx[0][0] = uv->unk00.unk00;
        texMtx[0][1] = uv->unk10.unk00;
        texMtx[0][2] = 0.0f;
        texMtx[0][3] = uv->unk30.unk00;
        texMtx[1][0] = uv->unk00.unk04;
        texMtx[1][1] = uv->unk10.unk04;
        texMtx[1][2] = 0.0f;
        texMtx[1][3] = uv->unk30.unk04;
        GXLoadTexMtxImm(texMtx, 30, 1);
        GXSetTexCoordGen(0, 1, 4, 30);
    }
    if (specular->unk20) {
        ProcessSpecularity(material, baseTexture, alphaTexture, hasAlpha);
        GXCallDisplayList(dl->unk00, dl->unk04);
        CleanupSpecularity(material, baseTexture, alphaTexture);
    } else {
        GXCallDisplayList(dl->unk00, dl->unk04);
    }
    if (alphaTexture != 0) {
        _rxGCTevAlphaMultiPassCleanup(pipe);
    }
}

static void MKMeshRenderDual(RWbameshUnk05 *arg0, RWibufferUnk00 *arg1, RWgcpipeUnk00 *arg2);
static void MKMeshRenderUVAnimDual(RWbameshUnk05 *mesh, RWibufferUnk00 *cmds, RWgcpipeUnk00 *pipe);

void _rpDlMatFXMeshRender(RWbameshUnk05 *mesh, RWibufferUnk00 *dl, void *atomic, RWbavectorUnk03 *world,
                          RWgcpipeUnk00 *pipe)
{
    RWrpmatfxUnk01 *effect = *(RWrpmatfxUnk01 **)((unsigned char *)mesh->unk08 + MatFXMaterialDataOffset);

    if (effect != 0) {
        switch (effect->unk30) {
        case 4:
            MKMeshRenderDual(mesh, dl, pipe);
            break;
        case 5:
            MeshRenderUVAnim(mesh, dl, pipe);
            break;
        case 6:
            MKMeshRenderUVAnimDual(mesh, dl, pipe);
            break;
        default:
            MeshRenderStandard(mesh, dl, pipe);
            break;
        }
    } else {
        MeshRenderStandard(mesh, dl, pipe);
    }
}

void *_rpGCMatFXAtomicInstanceCallBack(void *atomic, RWgcpipeUnk00 *meshData)
{
    RWbageometUnk00 *geometry;
    RWvtxfmtUnk00 *layout;
    int optimize;

    if (_rpGameCubeMTPipeDataQueryNBTs(meshData) != 0) {
        geometry = ((RWbaclumpUnk00 *)atomic)->unk18;
        layout = ((RWvtxfmtUnk01 *)((unsigned char *)geometry + _rpDlGeomVtxFmtOffset))->unk00;
        if (layout == 0) {
            RpGameCubeGeometrySetVtxFmt(geometry, _rpGCMatFXVtxFmtNBT);
            layout = _rpGCMatFXVtxFmtNBT;
        }
        optimize = RxGameCubePreInstanceGetOptimize();
        if (optimize == 1) {
            RxGameCubePreInstanceSetOptimize(0);
        }
        atomic = _rxGCAtomicDefaultInstanceCallback(atomic, meshData);
        if (optimize == 1) {
            RxGameCubePreInstanceSetOptimize(1);
        }
        if (atomic != 0) {
            _rpGameCubeMTPipeDataCalcNBTs(meshData, layout, geometry->unk14);
        }
        return atomic;
    }
    return _rxGCAtomicDefaultInstanceCallback(atomic, meshData);
}

void *_rpGCMatFXAtomicReinstanceCallBack(void *atomic, RWgcpipeUnk00 *resEntry)
{
    RWbaclumpUnk00 *inst;
    RWbageometUnk00 *geometry;
    RWvtxfmtUnk00 *vtxFmt;
    int needNBT;
    unsigned int lockFlags;
    unsigned int morphing;

    inst = atomic;
    geometry = inst->unk18;
    vtxFmt = ((RWvtxfmtUnk01 *)((unsigned char *)geometry + _rpDlGeomVtxFmtOffset))->unk00;
    needNBT = 0;
    if (vtxFmt != 0 && vtxFmt->unk0D != 0 && (geometry->unk08 & 0x10) != 0) {
        lockFlags = geometry->unk0C & 0x17;
        morphing = geometry->unk18 != 1 && (inst->unk4C & 1) != 0;
        needNBT = lockFlags != 0 || morphing != 0;
    }
    if (_rxGCAtomicDefaultReinstanceCallback(atomic, resEntry) == 0) {
        return 0;
    }
    if (needNBT != 0) {
        _rpGameCubeMTPipeDataCalcNBTs(resEntry, vtxFmt, geometry->unk14);
    }
    return atomic;
}

void *_rpGCMatFXRenderCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    int left;
    RWvbufferUnk01 *block;
    RWibufferUnk00 *cmds;
    RWbameshUnk05 *piece;
    RWrpspecularUnk01 *spec;
    RWbavectorUnk03 *world;
    RWvtxfmtUnk00 *layout;
    int saved;
    int changed;

    block = (RWvbufferUnk01 *)&arg1->unk00[1];
    cmds = (RWibufferUnk00 *)(block->unk0C + 1) + (block->unk08 - 1);
    block->unk00 = (unsigned short)_RwDlTokenCurrent;
    world = RwFrameGetLTM(((RWbaclumpUnk00 *)arg0)->unk04);
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)((RWbaclumpUnk00 *)arg0)->unk18 + _rpDlGeomVtxFmtOffset))->unk00;
    _rwDlVtxFmtSetup(layout, arg1);
    if ((arg1->unk08 & 0x10) != 0) {
        _rwDlTransformSetup(world, 1);
    } else {
        _rwDlTransformSetup(world, 0);
    }
    _rpDlMatFXStateCacheInit();
    SetupAtomicSpecularity(arg0);
    piece = (RWbameshUnk05 *)&arg1->unk04[1];
    left = arg1->unk04->unk04;
    while (left-- != 0) {
        spec = (RWrpspecularUnk01 *)((unsigned char *)piece->unk08 + SpecularMaterialOffset);
        if (((RWrpspecularUnk02 *)&spec->unk2C)->unk00 == 0) {
            changed = 0;
            if (((RWrpspecularUnk02 *)&spec->unk2C)->unk02 != 0) {
                changed = 1;
                ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk14(0x14, &saved);
                ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk10(0x14, (void *)1);
            }
            _rpDlMatFXMeshRender(piece, cmds, arg0, world, arg1);
            if (changed != 0) {
                ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk10(0x14, (void *)saved);
            }
        }
        cmds++;
        piece++;
    }
    return arg0;
}

int _rpMatFXPipelinesCreate(void)
{
    _rpGCMatFXVtxFmtNBT = RpGameCubeVtxFmtCreate();
    RpGameCubeVtxFmtSetNormal(_rpGCMatFXVtxFmtNBT, 4, 1);
    _RpMatFXAtomicPipe = _rpDlAtomicPipelineCreate(0x120, 1, _rpGCMatFXAtomicInstanceCallBack,
                                                   _rpGCMatFXAtomicReinstanceCallBack,
                                                   _rxGCAtomicDefaultLightingCallback, _rpGCMatFXRenderCallback);
    return 1;
}

int _rpMatFXPipelinesDestroy(void)
{
    if (_rpGCMatFXVtxFmtNBT != 0) {
        RpGameCubeVtxFmtDestroy(_rpGCMatFXVtxFmtNBT);
        _rpGCMatFXVtxFmtNBT = 0;
    }
    if (_RpMatFXAtomicPipe != 0) {
        (void)(_rxPipelineDestroy(_RpMatFXAtomicPipe), 1);
        _RpMatFXAtomicPipe = 0;
    }
    return 1;
}

RWbaclumpUnk00 *_rpMatFXPipelineAtomicSetup(RWbaclumpUnk00 *atomic)
{
    (void)(atomic->unk6C = _RpMatFXAtomicPipe, atomic);
    return atomic;
}

RWbasectorUnk01 *_rpMatFXPipelineWorldSectorSetup(RWbasectorUnk01 *worldSector)
{
    return worldSector;
}

int _rpMatFXSetupDualRenderState(RWrpmatfxUnk05 *arg0, int arg1)
{
    return 1;
}

RWbatexturUnk00 *_rpMatFXSetupBumpMapTexture(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1)
{
    RWbatexturUnk00 *texture = _rpMatFXTextureMaskCreate(arg0, arg1);
    return texture;
}

static int SetupAlphaTextureForDualPass(RWbatexturUnk00 *texture, int *tevStage, int *texMap, int useSecondCoord)
{
    int stage;

    GXSetTevColorOp(*tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(*tevStage, 0, 0, 0, 1, 0);
    *tevStage = *tevStage + 1;
    stage = *tevStage;
    GXSetTevSwapMode(*tevStage, 0, 3);
    _rwDlTextureSet(texture, *texMap);
    if (useSecondCoord) {
        GXSetTevOrder(*tevStage, 1, *texMap, 4);
    } else {
        GXSetTevOrder(*tevStage, 0, *texMap, 4);
    }
    GXSetTevColorIn(*tevStage, 15, 15, 15, 0);
    GXSetTevAlphaIn(*tevStage, 7, 0, 4, 7);
    *texMap = *texMap + 1;
    return stage;
}

static void BlendSetup_Zero_SrcAlpha(int *tevStage)
{
    GXSetTevOrder(*tevStage, 0xFF, 0xFF, 0xFF);
    GXSetTevColorIn(*tevStage, 0xF, 0x5, 0x2, 0xF);
    GXSetTevColorOp(*tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(*tevStage, 7, 7, 7, 1);
    GXSetTevAlphaOp(*tevStage, 0, 0, 0, 1, 0);
    *tevStage += 1;
}

static void BlendSetup_SrcAlpha_InvSrcAlpha(int *tevStage)
{
    GXSetTevOrder(*tevStage, 0xFF, 0xFF, 0xFF);
    GXSetTevColorIn(*tevStage, 2, 4, 5, 0xF);
    GXSetTevColorOp(*tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(*tevStage, 7, 7, 7, 1);
    GXSetTevAlphaOp(*tevStage, 0, 0, 0, 1, 0);
    *tevStage = *tevStage + 1;
}

static void BlendSetup_SrcAlpha_One(int *tevStage)
{
    GXSetTevOrder(*tevStage, 0xff, 0xff, 0xff);
    GXSetTevColorIn(*tevStage, 0xf, 0x4, 0x5, 0x2);
    GXSetTevColorOp(*tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(*tevStage, 0x7, 0x7, 0x7, 0x1);
    GXSetTevAlphaOp(*tevStage, 0, 0, 0, 1, 0);
    *tevStage = *tevStage + 1;
}

static void BlendSetup_One_One(int *tevStage)
{
    static int ca = 15;
    static int cb = 2;
    static int cc = 12;
    static int cd = 4;
    static int aa = 7;
    static int ab = 7;
    static int ac = 7;
    static int ad = 1;

    GXSetTevOrder(*tevStage, 255, 255, 255);
    GXSetTevColorIn(*tevStage, ca, cb, cc, cd);
    GXSetTevColorOp(*tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(*tevStage, aa, ab, ac, ad);
    GXSetTevAlphaOp(*tevStage, 0, 0, 0, 1, 0);
    *tevStage += 1;
}

static void MKChooseBlendMode(int srcBlend, int dstBlend, int *stage)
{
    if (srcBlend == 1 && dstBlend == 5) {
        BlendSetup_Zero_SrcAlpha(stage);
    } else if (srcBlend == 5 && dstBlend == 6) {
        BlendSetup_SrcAlpha_InvSrcAlpha(stage);
    } else if (srcBlend == 5 && dstBlend == 2) {
        BlendSetup_SrcAlpha_One(stage);
    } else if (srcBlend == 2 && dstBlend == 2) {
        BlendSetup_One_One(stage);
    }
}

static void ApplySpecularityToDualPass(RWbamateriUnk00 *mat, int *texCoord, int *stage)
{
    RWrpspecularUnk01 *spec = (RWrpspecularUnk01 *)((unsigned char *)mat + SpecularMaterialOffset);
    RWbaimageUnk01 *base = &spec->unk24;
    RWbatexturUnk00 *tex;
    GXColor opaque = {0, 0, 0, 255};
    RWbalightUnk02 *lightColor;
    GXColor color;
    int coord;
    float scale;
    static int specTexNum = 4;

    coord = *texCoord;
    (*texCoord)++;
    lightColor = &((RWbalightUnk03 *)spec->unk00)->unk18;
    scale = 2.0f * mat->unk0C.unk04;
    scale = (1.0f <= scale) ? 1.0f : scale;
    color.r = base->unk00 * (scale * lightColor->unk00);
    color.g = base->unk01 * (scale * lightColor->unk04);
    color.b = base->unk02 * (scale * lightColor->unk08);
    color.a = 255;
    GXSetTexCoordGen(coord, 1, 1, 0x39);
    tex = spec->unk08;
    (void)(tex->unk50 = (tex->unk50 & 0xFFFF00FF) | 0x1100, tex);
    _rwDlTextureSet(tex, specTexNum);
    GXSetTevOrder(*stage, coord, specTexNum, 255);
    GXSetTevKColor(0, color);
    GXSetTevKColorSel(*stage, 12);
    GXSetTevColorIn(*stage, 15, 8, 14, 0);
    GXSetTevAlphaIn(*stage, 7, 7, 7, 0);
    GXSetTevColorOp(*stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(*stage, 0, 0, 0, 1, 0);
    (*stage)++;
}

static void MKMeshRenderDual(RWbameshUnk05 *arg0, RWibufferUnk00 *arg1, RWgcpipeUnk00 *arg2)
{
    RWbamateriUnk00 *material = arg0->unk08;
    RWrpspecularUnk01 *specular = (RWrpspecularUnk01 *)((unsigned char *)material + SpecularMaterialOffset);
    RWrpmatfxUnk01 *matfx = *(RWrpmatfxUnk01 **)((unsigned char *)material + MatFXMaterialDataOffset);
    RWbatexturUnk00 *baseTexture = material->unk00;
    RWbatexturUnk00 *alphaTexture = RpMaterialGetAlphaPassTexture(material);
    RWbatexturUnk00 *matfxTexture = matfx->unk00[0].unk00.dual.unk00;
    RWbatexturUnk00 *dualAlphaTexture = RpMaterialGetDualAlphaPassTexture(material);
    int stage = 0;
    int texmap = 0;
    unsigned int alphaSwapStage = 0;
    unsigned int dualSwapStage = 0;
    int texgens = 0;
    RWCBMatFunc setup;
    RWvbufferUnk01 *renderState;

    if (baseTexture != 0) {
        texmap = 1;
        texgens = 1;
    }
    _rwDlTextureSet(baseTexture, 0);
    GXSetTevSwapModeTable(3, 0, 3, 2, 1);
    if (FXStateCache.unk00 == 0) {
        _rxGCChannelLightingSetup(arg2);
        FXStateCache.unk00 = 1;
    }
    if (FXStateCache.unk04 != material) {
        _rxGCChannelMaterialSetup(arg2, material);
        FXStateCache.unk04 = material;
    }
    FXStateCache.unk08 = 0;
    renderState = (RWvbufferUnk01 *)&arg2->unk00[1];
    setup = DPObjectRenderSetup(arg2->unk08, arg2->unk20, arg2->unk1C, renderState->unk04 & 1);
    if (setup != 0) {
        setup(&arg2->unk0C.unk00, &arg0->unk08->unk04.unk00, arg0->unk08->unk0C.unk00);
    }
    if ((arg2->unk08 & 8) != 0 && arg2->unk1C != 0 && (arg2->unk08 & 0x84) != 0) {
        stage++;
    }
    if (alphaTexture != 0) {
        alphaSwapStage = SetupAlphaTextureForDualPass(alphaTexture, &stage, &texmap, 0);
    }
    GXSetTevColorOp(stage, 0, 0, 0, 1, 1);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 1);
    stage++;
    _rwDlTextureSet(matfxTexture, texmap);
    if ((arg2->unk08 & 0x80) != 0) {
        GXSetTexCoordGen(1, 1, 5, 0x3C);
        GXSetTevOrder(stage, 1, texmap, 4);
        texgens++;
    } else {
        GXSetTevOrder(stage, 0, texmap, 4);
    }
    GXSetTevColorIn(stage, 15, 10, 8, 15);
    GXSetTevAlphaIn(stage, 7, 7, 7, 4);
    texmap++;
    if (dualAlphaTexture != 0) {
        dualSwapStage = SetupAlphaTextureForDualPass(dualAlphaTexture, &stage, &texmap, arg2->unk08 & 0x80);
    }
    GXSetTevColorOp(stage, 0, 0, 0, 1, 2);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 2);
    stage++;
    MKChooseBlendMode(matfx->unk00[0].unk00.dual.unk04, matfx->unk00[0].unk00.dual.unk08, &stage);
    if (specular->unk20) {
        ApplySpecularityToDualPass(material, &texgens, &stage);
    }
    GXSetNumTevStages(stage);
    GXSetNumTexGens(texgens);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXCallDisplayList(arg1->unk00, arg1->unk04);
    if (alphaSwapStage != 0) {
        GXSetTevSwapMode(alphaSwapStage, 0, 0);
    }
    if (dualSwapStage != 0) {
        GXSetTevSwapMode(dualSwapStage, 0, 0);
    }
    FXStateCache.unk00 = 0;
    FXStateCache.unk04 = 0;
    FXStateCache.unk08 = 0;
}

static void MKMeshRenderUVAnimDual(RWbameshUnk05 *mesh, RWibufferUnk00 *cmds, RWgcpipeUnk00 *pipe)
{
    RWbamateriUnk00 *material = mesh->unk08;
    RWrpspecularUnk01 *spec = (RWrpspecularUnk01 *)((unsigned char *)material + SpecularMaterialOffset);
    RWrpmatfxUnk05 *dual =
        &(*(RWrpmatfxUnk01 **)((unsigned char *)material + MatFXMaterialDataOffset))->unk00[1].unk00.dual;
    RWrpmatfxUnk01 *matfx = *(RWrpmatfxUnk01 **)((unsigned char *)material + MatFXMaterialDataOffset);
    RWbatexturUnk00 *baseTex = material->unk00;
    RWbatexturUnk00 *alphaTex = RpMaterialGetAlphaPassTexture(material);
    RWbatexturUnk00 *fxTex = dual->unk00;
    RWbatexturUnk00 *dualAlphaTex = RpMaterialGetDualAlphaPassTexture(material);
    int stage = 0;
    int texMap = 0;
    unsigned int alphaSwap = 0;
    unsigned int dualSwap = 0;
    int texGens = 0;
    int texCoordSrc;
    RWCBMatFunc tint;
    RWvbufferUnk01 *block;
    RWbavectorUnk03 *matrix;
    float texMtx[3][4];

    if (baseTex) {
        texMap = 1;
        texGens = 1;
    }
    _rwDlTextureSet(baseTex, 0);
    GXSetTevSwapModeTable(3, 0, 3, 2, 1);
    if (FXStateCache.unk00 == 0) {
        _rxGCChannelLightingSetup(pipe);
        FXStateCache.unk00 = 1;
    }
    if (FXStateCache.unk04 != material) {
        _rxGCChannelMaterialSetup(pipe, material);
        FXStateCache.unk04 = material;
    }
    FXStateCache.unk08 = 0;
    block = (RWvbufferUnk01 *)&pipe->unk00[1];
    tint = DPObjectRenderSetup(pipe->unk08, pipe->unk20, pipe->unk1C, block->unk04 & 1);
    if (tint) {
        tint(&pipe->unk0C.unk00, &mesh->unk08->unk04.unk00, mesh->unk08->unk0C.unk00);
    }
    if ((pipe->unk08 & 8) && pipe->unk1C && (pipe->unk08 & 0x84)) {
        stage++;
    }
    matrix = matfx->unk00[0].unk00.uv.unk00;
    if (matrix) {
        texMtx[0][0] = matrix->unk00.unk00;
        texMtx[0][1] = matrix->unk10.unk00;
        texMtx[0][2] = 0.0f;
        texMtx[0][3] = matrix->unk30.unk00;
        texMtx[1][0] = matrix->unk00.unk04;
        texMtx[1][1] = matrix->unk10.unk04;
        texMtx[1][2] = 0.0f;
        texMtx[1][3] = matrix->unk30.unk04;
        GXLoadTexMtxImm(texMtx, 0x1E, 1);
        GXSetTexCoordGen(0, 1, 4, 0x1E);
    }
    if (alphaTex) {
        alphaSwap = SetupAlphaTextureForDualPass(alphaTex, &stage, &texMap, 0);
    }
    GXSetTevColorOp(stage, 0, 0, 0, 1, 1);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 1);
    stage++;
    _rwDlTextureSet(fxTex, texMap);
    GXSetTevOrder(stage, 1, texMap, 4);
    texGens++;
    if (pipe->unk08 & 0x80) {
        texCoordSrc = 5;
    } else {
        texCoordSrc = 4;
    }
    matrix = matfx->unk00[0].unk00.uv.unk04;
    if (matrix) {
        texMtx[0][0] = matrix->unk00.unk00;
        texMtx[0][1] = matrix->unk10.unk00;
        texMtx[0][2] = 0.0f;
        texMtx[0][3] = matrix->unk30.unk00;
        texMtx[1][0] = matrix->unk00.unk04;
        texMtx[1][1] = matrix->unk10.unk04;
        texMtx[1][2] = 0.0f;
        texMtx[1][3] = matrix->unk30.unk04;
        GXLoadTexMtxImm(texMtx, 0x21, 1);
        GXSetTexCoordGen(1, 1, texCoordSrc, 0x21);
    } else {
        GXSetTexCoordGen(1, 1, texCoordSrc, 0x3C);
    }
    GXSetTevColorIn(stage, 15, 10, 8, 15);
    GXSetTevAlphaIn(stage, 7, 7, 7, 4);
    texMap++;
    if (dualAlphaTex) {
        dualSwap = SetupAlphaTextureForDualPass(dualAlphaTex, &stage, &texMap, 1);
    }
    GXSetTevColorOp(stage, 0, 0, 0, 1, 2);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 2);
    stage++;
    MKChooseBlendMode(dual->unk04, dual->unk08, &stage);
    if (spec->unk20) {
        ApplySpecularityToDualPass(material, &texGens, &stage);
    }
    GXSetNumTevStages((unsigned char)stage);
    GXSetNumTexGens((unsigned char)texGens);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXCallDisplayList(cmds->unk00, cmds->unk04);
    if (alphaSwap) {
        GXSetTevSwapMode(alphaSwap, 0, 0);
    }
    if (dualSwap) {
        GXSetTevSwapMode(dualSwap, 0, 0);
    }
    FXStateCache.unk00 = 0;
    FXStateCache.unk04 = 0;
    FXStateCache.unk08 = 0;
}
