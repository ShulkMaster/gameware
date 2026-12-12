#include "gameware/nodeGameCubeAtomicAllInOne.h"
#include "gameware/baclump.h"
#include "gameware/badevice.h"
#include "gameware/baresour.h"
#include "gameware/bageomet.h"
#include "gameware/dltoken.h"
#include "gameware/gclights.h"
#include "gameware/geominst.h"
#include "gameware/instancegeom.h"
#include "gameware/nodeGameCubeWorldSectorAllInOne.h"
#include "gameware/p2define.h"
#include "gameware/vbuffer.h"
#include "gameware/vtxfmt.h"
#include "gameware/gcmorph.h"
#include "gameware/imports.h"

RWp2coreUnk01 *_rpDlAtomicPipelineCreate(int arg0, int arg1, RWCBAllInOneInstance arg2,
                                         RWCBAllInOneReinstance arg3, RWCBAllInOneLighting arg4,
                                         RWCBAllInOneRender arg5)
{
    RWp2coreUnk01 *created;
    RWp2coreUnk01 *held;
    RWp2coreUnk03 *definition;
    RWp2coreUnk02 *node;

    created = RxPipelineCreate();
    created->unk2C = arg0;
    created->unk30 = arg1;
    held = RxPipelineLock(created);
    definition = RxNodeDefinitionGetGameCubeAtomicAllInOne();
    held = RxLockedPipeAddFragment(held, 0, definition, 0);
    held = RxLockedPipeUnlock(held);
    node = RxPipelineFindNodeByName(created, definition->unk00, 0, 0);
    _rxGameCubeAllInOneSetInstanceCallBack(node, arg2);
    _rxGameCubeAllInOneSetReinstanceCallBack(node, arg3);
    _rxGameCubeAllInOneSetLightingCallBack(node, arg4);
    RxGameCubeAllInOneSetRenderCallBack(node, arg5);
    return created;
}

void *_rxGCAtomicDefaultLightingCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    RWbalightUnk03 *source;
    RWbacameraUnk05 *bounds;
    RWbaclumpUnk00 *subject;
    RWbavectorUnk02 *origin;
    RWbaframeUnk01 *tieLink;
    RWbaframeUnk01 *link;
    RWnodeGameCubeAtomicAllInOneUnk00 *tie;
    RWnodeGameCubeWorldSectorAllInOneUnk00 *entry;
    int modelFlags;
    RWbaframeUnk01 *tieStop;
    RWbaframeUnk01 *stop;
    RWbavectorUnk03 *ltm;
    RWbavectorUnk02 delta;
    float distSq;
    float reach;

    subject = arg0;
    modelFlags = subject->unk18->unk08;
    arg1->unk20 = 0;
    arg1->unk0C.unk00 = 0.0f;
    arg1->unk0C.unk04 = 0.0f;
    arg1->unk0C.unk08 = 0.0f;
    arg1->unk0C.unk0C = 1.0f;
    arg1->unk1C = 0;
    arg1->unk24 = 0;
    if ((modelFlags & 0x20) != 0) {
        if ((void *)0 != ((RWbadeviceUnk06 *)RwEngineInstance)->unk04) {
            _rwGCLightsGlobalEnable(1, arg1);
            ((RWbadeviceUnk06 *)RwEngineInstance)->unk0A += 1;
            for (tieLink = subject->unk64.unk00, tieStop = &subject->unk64; tieLink != tieStop;
                 tieLink = tieLink->unk00) {
                tie = (RWnodeGameCubeAtomicAllInOneUnk00 *)((char *)tieLink - 0xC);
                for (link = tie->unk14->unk40.unk00, stop = &tie->unk14->unk40; link != stop; link = link->unk00) {
                    entry = (RWnodeGameCubeWorldSectorAllInOneUnk00 *)link;
                    source = entry->unk08;
                    if (source == 0) {
                        continue;
                    }
                    if (source->unk3C == ((RWbadeviceUnk06 *)RwEngineInstance)->unk0A) {
                        continue;
                    }
                    if ((source->unk00.unk00[2] & 1) == 0) {
                        continue;
                    }
                    source->unk3C = ((RWbadeviceUnk06 *)RwEngineInstance)->unk0A;
                    ltm = RwFrameGetLTM(source->unk00.unk04);
                    origin = &ltm->unk30;
                    bounds = RpAtomicGetWorldBoundingSphere(subject);
                    delta.unk00 = bounds->unk00.unk00 - origin->unk00;
                    delta.unk04 = bounds->unk00.unk04 - origin->unk04;
                    delta.unk08 = bounds->unk00.unk08 - origin->unk08;
                    distSq = delta.unk00 * delta.unk00 + delta.unk04 * delta.unk04 + delta.unk08 * delta.unk08;
                    reach = bounds->unk0C + source->unk14;
                    if (distSq < reach * reach) {
                        _rwGCLightsLocalEnable(entry->unk08, arg1);
                    }
                }
            }
        }
    }
    if (arg1->unk1C != 0) {
        if (arg1->unk0C.unk00 > 1.0f) {
            arg1->unk0C.unk00 = 1.0f;
        }
        if (arg1->unk0C.unk04 > 1.0f) {
            arg1->unk0C.unk04 = 1.0f;
        }
        if (arg1->unk0C.unk08 > 1.0f) {
            arg1->unk0C.unk08 = 1.0f;
        }
    }
    return arg0;
}

static void _rxGCDefaultReinstance(RWbageometUnk00 *arg0, RWvbufferUnk01 *arg1, RWgcpipeUnk01 *arg2)
{
    int slot;
    RWvtxfmtUnk00 *layout;
    int set;
    unsigned int bytes;
    unsigned int traits;
    unsigned short dirty;
    unsigned int point;
    unsigned int verts;

    slot = 0;
    dirty = arg0->unk0C;
    traits = arg0->unk08 | 2;
    verts = arg0->unk14;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00;
    if ((void *)0 == layout) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    if ((traits & 2) != 0) {
        if ((dirty & 2) != 0) {
            bytes = _rwGCNVtxFmtInstPos3D(arg1->unk0C[slot].unk00, (RWgeominstUnk00 *)arg0->unk5C->unk14, layout->unk00,
                                          (float)(1 << layout->unk0C), arg0->unk14, arg1->unk0C[slot].unk05, 0);
            DCFlushRange(arg1->unk0C[slot].unk00, bytes);
        }
        slot += 1;
    }
    if ((traits & 0x10) != 0) {
        if ((dirty & 4) != 0) {
            bytes = _rwGCNVtxFmtInstNrm(arg1->unk0C[slot].unk00, (RWgeominstUnk00 *)arg0->unk5C->unk18, layout->unk01,
                                        arg0->unk14, arg1->unk0C[slot].unk05);
            DCFlushRange(arg1->unk0C[slot].unk00, bytes);
        }
        slot += 1;
    }
    if ((traits & 8) != 0) {
        if ((dirty & 8) != 0) {
            if ((void *)0 == ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00) {
                arg1->unk04 &= ~1;
                point = 0;
                while (point < verts) {
                    if (((RWgeominstUnk02 *)arg0->unk30)[point].unk03 < 0xFF) {
                        arg1->unk04 |= 1;
                        break;
                    }
                    point += 1;
                }
            } else {
                if (layout->unk0A > 2) {
                    arg1->unk04 |= 1;
                } else {
                    arg1->unk04 &= ~1;
                }
            }
            bytes = _rwGCNVtxFmtInstClr(arg1->unk0C[slot].unk00, (RWgeominstUnk02 *)arg0->unk30, layout->unk0A,
                                        arg0->unk14, arg1->unk0C[slot].unk05);
            DCFlushRange(arg1->unk0C[slot].unk00, bytes);
        }
        slot += 1;
    }
    if ((traits & 0x84) != 0) {
        set = 0;
        while (set < arg0->unk1C) {
            if (((0x10 << set) & dirty) != 0) {
                bytes = _rwGCNVtxFmtInstTex(arg1->unk0C[slot].unk00, (RWgeominstUnk01 *)arg0->unk34[set],
                                            layout->unk02[set], (float)(1 << layout->unk0E[set]), arg0->unk14,
                                            arg1->unk0C[slot].unk05);
                DCFlushRange(arg1->unk0C[slot].unk00, bytes);
            }
            slot += 1;
            set += 1;
        }
    }
    GXInvalidateVtxCache();
}

static inline void fn_waitBlockDone(RWvbufferUnk01 *arg0)
{
    if (arg0->unk00 == _RwDlTokenCurrent) {
        GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
        _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % stkTokenLimit;
    }
    while (_rwDlTokenQueryDone(arg0->unk00) == 0) {
    }
}

void *_rxGCAtomicDefaultReinstanceCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    RWbaclumpUnk00 *subject;
    RWbageometUnk00 *model;
    RWvbufferUnk01 *block;

    subject = arg0;
    model = subject->unk18;
    block = (RWvbufferUnk01 *)&arg1->unk00[1];
    if (model->unk0C != 0) {
        fn_waitBlockDone(block);
        _rxGCDefaultReinstance(model, block, arg1->unk28);
        model->unk0C = 0;
    }
    if (model->unk18 != 1 && (subject->unk4C & 1) != 0) {
        fn_waitBlockDone(block);
        _rxGCInstanceMorphUpdate(model, (RWgcmorphUnk00 *)block, (RWgcmorphUnk01 *)&subject->unk4C);
        subject->unk4C &= ~1;
    }
    return arg0;
}

void *_rxGCAtomicDefaultInstanceCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    void *holder;
    RWbaclumpUnk00 *inst;
    RWbageometUnk00 *model;
    RWbaresourUnk03 **slot;

    inst = arg0;
    model = inst->unk18;
    if (model->unk18 != 1) {
        holder = inst;
        slot = &inst->unk14;
    } else {
        holder = model;
        slot = &model->unk58;
    }
    if ((model->unk08 & 0x02000000) != 0) {
        if (_RwDlPreInstanceOptimize == 1) {
            arg1->unk00 = _rwDlGeometryInstanceOptimized(model, holder, slot);
        } else {
            arg1->unk00 = _rwDlGeometryInstanceFast(model, holder, slot);
        }
    } else {
        arg1->unk00 = _rwDlGeometryInstanceFast(model, holder, slot);
    }
    model->unk0C = 0;
    return arg0;
}

static unsigned int _rxGCAtomicAllInOneNode(RWp2coreUnk02 *arg0, RWp2coreUnk05 *arg1)
{
    RWbaclumpUnk00 *subject;
    RWbageometUnk00 *model;
    RWgcpipeUnk01 *hooks;
    RWbameshUnk01 *meshes;
    RWvbufferUnk01 *stamp;
    unsigned int meshCount;
    unsigned int vertexCount;
    RWgcpipeUnk00 frame;

    subject = arg1->unk00;
    model = subject->unk18;
    hooks = arg0->unk14;
    frame.unk28 = hooks;
    if ((model->unk08 & 0x01000000) == 0) {
        vertexCount = model->unk14;
        if (vertexCount == 0) {
            return 1;
        }
        meshes = model->unk54;
        meshCount = meshes->unk04;
        if (meshCount == 0) {
            return 1;
        }
        if (model->unk18 != 1) {
            frame.unk00 = subject->unk14;
        } else {
            frame.unk00 = model->unk58;
        }
        frame.unk04 = model->unk54;
        frame.unk08 = model->unk08;
        if ((void *)0 != frame.unk00) {
            stamp = (RWvbufferUnk01 *)&frame.unk00[1];
            if (stamp->unk02 != meshes->unk06) {
                RwResourcesFreeResEntry(frame.unk00);
                frame.unk00 = 0;
            }
        }
        if ((void *)0 != frame.unk00) {
            if (hooks->unk04 != 0) {
                if (hooks->unk04(subject, &frame) != subject) {
                    return 0;
                }
            }
            (void)(frame.unk00->unk00.unk00 != 0
                       ? (frame.unk00->unk00.unk04->unk00 = frame.unk00->unk00.unk00,
                          frame.unk00->unk00.unk00->unk04 = frame.unk00->unk00.unk04,
                          frame.unk00->unk00.unk00 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00,
                          frame.unk00->unk00.unk04 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24,
                          (((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00->unk04 = &frame.unk00->unk00,
                           ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00 = &frame.unk00->unk00))
                       : 0,
                   frame.unk00);
        } else {
            if (hooks->unk00 != 0) {
                if (hooks->unk00(subject, &frame) != subject) {
                    return 0;
                }
            }
            if (hooks->unk04 != 0) {
                if (hooks->unk04(subject, &frame) != subject) {
                    return 0;
                }
            }
        }
    } else {
        frame.unk00 = model->unk58;
        frame.unk04 = model->unk54;
        frame.unk08 = model->unk08;
        if (hooks->unk04 != 0) {
            if (hooks->unk04(subject, &frame) != subject) {
                return 0;
            }
        }
    }
    if (hooks->unk08 != 0) {
        if (hooks->unk08(subject, &frame) != subject) {
            return 0;
        }
    }
    if (hooks->unk0C != 0) {
        if (hooks->unk0C(subject, &frame) != subject) {
            return 0;
        }
    }
    return 1;
}

static int _rxGCAtomicAllInOnePipelineInit(RWp2coreUnk02 *arg0)
{
    RWgcpipeUnk01 *hooks;

    hooks = arg0->unk14;
    hooks->unk00 = _rxGCAtomicDefaultInstanceCallback;
    hooks->unk04 = _rxGCAtomicDefaultReinstanceCallback;
    hooks->unk08 = _rxGCAtomicDefaultLightingCallback;
    hooks->unk0C = _rxGCDefaultRenderCallback;
    return 1;
}

RWp2coreUnk03 *RxNodeDefinitionGetGameCubeAtomicAllInOne(void)
{
    static RWp2coreUnk03 nodeGameCubeAtomicAllInOneCSL = {
        "GameCubeAtomicAllInOne.csl",
        {_rxGCAtomicAllInOneNode, 0, 0, _rxGCAtomicAllInOnePipelineInit},
        {0},
        {0},
        0x10,
    };

    return &nodeGameCubeAtomicAllInOneCSL;
}
