#include "gameware/skingcn.h"
#include "gameware/alphapass.h"
#include "gameware/badevice.h"
#include "gameware/bamatrix.h"
#include "gameware/dldevice.h"
#include "gameware/dlraster.h"
#include "gameware/dlrendst.h"
#include "gameware/dltoken.h"
#include "gameware/ibuffer.h"
#include "gameware/instancegeom.h"
#include "gameware/instanceskin.h"
#include "gameware/nodeGameCubeAtomicAllInOne.h"
#include "gameware/rpspecular.h"
#include "gameware/setup.h"
#include "gameware/skingcnasm.h"
#include "gameware/skinmatrixblend.h"
#include "dolphin/gx.h"
#include "dolphin/os.h"

RWskingcnUnk00 _rpSkinGlobals = {0};

static void _rpSkinMainResEntryCB(RWbaresourUnk03 *arg0)
{
    RWvbufferUnk01 *block;
    RWrpskinUnk01 *ext;
    RWrpskinUnk00 *rig;
    RWbageometUnk00 *model;
    unsigned int flags;

    block = (RWvbufferUnk01 *)&arg0[1];
    if (block->unk00 == _RwDlTokenCurrent) {
        GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
        _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % stkTokenLimit;
    }
    while (_rwDlTokenQueryDone(block->unk00) == 0) {
    }
    if (block->unk0C[0].unk00 != 0) {
        RwResourcesFreeResEntry(((RWbaresourUnk03 **)block->unk0C[0].unk00)[-1]);
    }
    model = arg0->unk0C;
    flags = model->unk08;
    if (((RWbaclumpUnk00 *)arg0->unk0C)->unk00[0] == 1) {
        ext = (RWrpskinUnk01 *)((unsigned char *)arg0->unk0C + _rpSkinGlobals.unk04);
        block->unk0C[0].unk00 = (unsigned char *)ext->unk04;
        if ((flags & 0x10) != 0) {
            block->unk0C[1].unk00 = ext->unk08;
        }
        ext->unk04 = 0;
        ext->unk08 = 0;
    } else {
        rig = *(RWrpskinUnk00 **)((unsigned char *)arg0->unk0C + _rpSkinGlobals.unk08);
        block->unk0C[0].unk00 = (unsigned char *)rig->unk1C;
        if ((flags & 0x10) != 0) {
            block->unk0C[1].unk00 = rig->unk20;
        }
        rig->unk1C = 0;
        rig->unk20 = 0;
    }
}

static void _rpSkinResEntryWaitDone(RWbaresourUnk03 *arg0)
{
    if (((RWvbufferUnk01 *)&arg0[1])->unk00 == _RwDlTokenCurrent) {
        GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
        _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % stkTokenLimit;
    }
    while (_rwDlTokenQueryDone(((RWvbufferUnk01 *)&arg0[1])->unk00) == 0) {
    }
}

int _rpSkinVertexBuffersUpdate(RWrpskinUnk00 *arg0, RWbaclumpUnk00 *arg1, RWvbufferUnk01 *arg2, RWgcpipeUnk00 *arg3)
{
    RWbageometUnk00 *model;
    RWrpskinUnk01 *ext;
    RWvtxfmtUnk00 *layout;
    int total;
    RWbaresourUnk03 *entry;
    RWbaresourUnk03 *held;
    unsigned short stamp;

    model = arg1->unk18;
    (void)(arg3->unk00->unk00.unk00 != 0
               ? (arg3->unk00->unk00.unk04->unk00 = arg3->unk00->unk00.unk00,
                  arg3->unk00->unk00.unk00->unk04 = arg3->unk00->unk00.unk04,
                  arg3->unk00->unk00.unk00 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00,
                  arg3->unk00->unk00.unk04 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24,
                  (((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00->unk04 = &arg3->unk00->unk00,
                   ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00 = &arg3->unk00->unk00))
               : 0,
           arg3->unk00);
    arg3->unk00->unk14 = _rpSkinMainResEntryCB;
    if (((RWbaclumpUnk00 *)arg3->unk00->unk0C)->unk00[0] == 1) {
        ext = (RWrpskinUnk01 *)((unsigned char *)arg3->unk00->unk0C + _rpSkinGlobals.unk04);
        if ((RWbaresourUnk03 **)0 == ext->unk04) {
            ext->unk04 = (RWbaresourUnk03 **)arg2->unk0C[0].unk00;
            arg2->unk0C[0].unk00 = 0;
            if ((model->unk08 & 0x10) != 0) {
                ext->unk08 = arg2->unk0C[1].unk00;
                arg2->unk0C[1].unk00 = 0;
            }
        }
    } else if ((RWbaresourUnk03 **)0 == arg0->unk1C) {
        arg0->unk1C = (RWbaresourUnk03 **)arg2->unk0C[0].unk00;
        arg2->unk0C[0].unk00 = 0;
        if ((model->unk08 & 0x10) != 0) {
            arg0->unk20 = arg2->unk0C[1].unk00;
            arg2->unk0C[1].unk00 = 0;
        }
    }
    if (arg2->unk0C[0].unk00 != 0) {
        stamp = ((RWvbufferUnk01 *)&((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1][1])->unk00;
        if (_rwDlTokenQueryDone(stamp) == 0) {
            ((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk10 = 0;
            arg2->unk0C[0].unk00 = 0;
            if ((model->unk08 & 0x10) != 0) {
                arg2->unk0C[1].unk00 = 0;
            }
        }
    }
    if (arg2->unk0C[0].unk00 == 0) {
        total = 6;
        layout = ((RWvtxfmtUnk01 *)((unsigned char *)model + _rpDlGeomVtxFmtOffset))->unk00;
        if (layout != 0) {
            int widths[5] = {3, 3, 6, 6, 12};

            total += (model->unk14 * widths[layout->unk00] + 0x1F) & ~0x1F;
            if ((model->unk08 & 0x10) != 0) {
                total += (model->unk14 * (widths[layout->unk01] * (layout->unk0D != 0 ? 3 : 1)) + 0x1F) & ~0x1F;
            }
        } else {
            total += (model->unk14 * 0xC + 0x1F) & ~0x1F;
            if ((model->unk08 & 0x10) != 0) {
                total += (model->unk14 * 0xC + 0x1F) & ~0x1F;
            }
        }
        entry = RwResourcesAllocateResEntry(arg1, (RWbaresourUnk03 **)&arg2->unk0C[0].unk00, total,
                                            _rpSkinResEntryWaitDone);
        held = model->unk18 == 1 ? model->unk58 : arg1->unk14;
        if (entry == 0 || held == 0) {
            if (entry != 0) {
                RwResourcesFreeResEntry(entry);
            }
            return 0;
        }
        arg2->unk0C[0].unk00 = (unsigned char *)(((unsigned int)arg2->unk0C[0].unk00 + 0x3D) & ~0x1F);
        if ((model->unk08 & 0x10) != 0) {
            arg2->unk0C[1].unk00 =
                arg2->unk0C[0].unk00 + ((model->unk14 * arg2->unk0C[0].unk05 + 0x1F) & ~0x1F);
        }
        ((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1] = entry;
    } else {
        (void)(((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00.unk00 != 0
                   ? (((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00.unk04->unk00 = ((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00.unk00,
                      ((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00.unk00->unk04 = ((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00.unk04,
                      ((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00.unk00 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00,
                      ((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00.unk04 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24,
                      (((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00->unk04 = &((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00,
                       ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00 = &((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]->unk00))
                   : 0,
               ((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1]);
    }
    ((RWvbufferUnk01 *)&((RWbaresourUnk03 **)arg2->unk0C[0].unk00)[-1][1])->unk00 = (unsigned short)_RwDlTokenCurrent;
    return 1;
}

void _rpSkinMatrixBlendUpdate(RWbavectorUnk03 *arg0, RWrpskinUnk00 *arg1, RWbavectorUnk03 *arg2, RWrphanimUnk01 *arg3)
{
    RWbavectorUnk03 inverse;
    RWbavectorUnk03 *view;
    unsigned int at;
    RWbavectorUnk03 joint;
    RWbavectorUnk03 *world;
    unsigned int pair;
    RWbavectorUnk03 camera;
    RWbavectorUnk03 flipped;
    RWbavectorUnk03 *eye;

    if (arg3 != 0) {
        if ((arg3->unk00 & 2) != 0) {
            if (arg1->unk10 > 1 || arg1->unk2C == 3) {
                inverse.unk0C = 0;
                RwMatrixInvert(&inverse, arg2);
                view = &inverse;
            } else {
                view = &_RwDlInvCamLTM;
            }
            for (at = 0; at < arg1->unk04; at++) {
                joint.unk0C = 0;
                world = RwFrameGetLTM(arg3->unk10[arg1->unk08[at]].unk0C);
                RwMatrixMultiply(&joint, &((RWbavectorUnk03 *)arg1->unk0C)[arg1->unk08[at]], world);
                RwMatrixMultiply(&arg0[arg1->unk08[at]], &joint, view);
            }
        } else if ((arg3->unk00 & 0x4000) != 0) {
            if (arg1->unk10 > 1 || arg1->unk2C == 3) {
                for (pair = 0; pair < arg1->unk04; pair++) {
                    RwMatrixMultiply(&arg0[arg1->unk08[pair]], &((RWbavectorUnk03 *)arg1->unk0C)[arg1->unk08[pair]],
                                     &arg3->unk08[arg1->unk08[pair]]);
                }
            } else {
                camera.unk0C = 0;
                RwMatrixMultiply(&camera, arg2, &_RwDlInvCamLTM);
                _rpSkinMatrixBlendUpdateASM(arg0, (RWbavectorUnk03 *)arg1->unk0C, arg3->unk08, &camera, arg1->unk08, arg1->unk04);
            }
        } else {
            if (arg1->unk10 > 1 || arg1->unk2C == 3) {
                flipped.unk0C = 0;
                RwMatrixInvert(&flipped, arg2);
                eye = &flipped;
            } else {
                eye = &_RwDlInvCamLTM;
            }
            _rpSkinMatrixBlendUpdateASM(arg0, (RWbavectorUnk03 *)arg1->unk0C, arg3->unk08, eye, arg1->unk08, arg1->unk04);
        }
    }
}

void _rpSkinBlendBodyP(RWrpskinUnk00 *arg0, RWbavectorUnk03 *arg1, void *arg2, void *arg3, RWvtxfmtUnk00 *arg4, int arg5)
{
    unsigned int *keep;
    register unsigned int saved;
    register unsigned int fixedQuant;
    register unsigned int posQuant;
    unsigned int home;
    RWskingcnUnk02 job;
    int at;
    unsigned int bytes;
    unsigned int bone;

    keep = &home;
    fixedQuant = 0x07040000;
    posQuant = 0;
    job.unk00 = arg3;
    job.unk08 = arg2;
    job.unk1C = arg5;
    if (arg4 != 0) {
        unsigned char kinds[5] = {4, 6, 5, 7, 0};
        unsigned char sizes[5] = {1, 1, 2, 2, 4};

        posQuant = (arg4->unk0C << 8) | kinds[arg4->unk00];
        posQuant = (posQuant << 16) | posQuant;
        job.unk10 = sizes[arg4->unk00];
    } else {
        job.unk10 = 4;
    }
    asm {
        mfspr saved, GQR5
    }
    *keep = saved;
    asm {
        mtspr GQR5, fixedQuant
        mtspr GQR6, posQuant
    }
    switch (arg0->unk10) {
    case 1:
        for (at = 0; at < arg5; at++) {
            bone = (unsigned char)arg0->unk14[at];
            RwV3dTransformPoint((RWbavectorUnk02 *)arg3 + at, (RWbavectorUnk02 *)arg0->unk1C + at, &arg1[bone]);
        }
        break;
    case 2:
        _rwDlSkinUpdate2WeightsP(arg1, arg0, &job);
        break;
    case 3:
        _rwDlSkinUpdate3WeightsP(arg1, arg0, &job);
        break;
    case 4:
        _rwDlSkinUpdate4WeightsP(arg1, arg0, &job);
        break;
    }
    saved = *keep;
    asm {
        mtspr GQR5, saved
    }
    bytes = (arg5 * (job.unk10 * 3) + 0x1F) & ~0x1F;
    DCFlushRange(arg3, bytes);
    GXInvalidateVtxCache();
}

void _rpSkinBlendBodyPN(RWrpskinUnk00 *arg0, RWbavectorUnk03 *arg1, void *arg2, void *arg3, void *arg4, void *arg5,
                        RWvtxfmtUnk00 *arg6, int arg7)
{
    unsigned int *keep;
    register unsigned int saved;
    register unsigned int fixedQuant;
    register unsigned int posQuant;
    register unsigned int nrmQuant;
    unsigned int home;
    RWskingcnUnk02 job;
    int at;
    unsigned int bytes;
    unsigned int bone;

    keep = &home;
    fixedQuant = 0x07040000;
    posQuant = 0;
    nrmQuant = 0;
    job.unk00 = arg4;
    job.unk04 = arg5;
    job.unk08 = arg2;
    job.unk0C = arg3;
    job.unk1C = arg7;
    if (arg6 != 0) {
        unsigned char kinds[5] = {4, 6, 5, 7, 0};
        unsigned char sizes[5] = {1, 1, 2, 2, 4};
        unsigned char shifts[5] = {0, 6, 0, 0xE, 0};

        posQuant = (arg6->unk0C << 8) | kinds[arg6->unk00];
        posQuant = (posQuant << 16) | posQuant;
        job.unk10 = sizes[arg6->unk00];
        nrmQuant = (shifts[arg6->unk01] << 8) | kinds[arg6->unk01];
        nrmQuant = (nrmQuant << 16) | nrmQuant;
        job.unk14 = sizes[arg6->unk01];
        job.unk18 = arg6->unk0D != 0 ? job.unk14 * 6 : 0;
    } else {
        job.unk10 = 4;
        job.unk14 = 4;
        job.unk18 = 0;
    }
    asm {
        mfspr saved, GQR5
    }
    *keep = saved;
    asm {
        mtspr GQR5, fixedQuant
        mtspr GQR6, posQuant
        mtspr GQR7, nrmQuant
    }
    switch (arg0->unk10) {
    case 1:
        for (at = 0; at < arg7; at++) {
            bone = (unsigned char)arg0->unk14[at];
            RwV3dTransformPoint((RWbavectorUnk02 *)arg4 + at, (RWbavectorUnk02 *)arg2 + at, &arg1[bone]);
            RwV3dTransformVector((RWbavectorUnk02 *)arg5 + at, (RWbavectorUnk02 *)arg3 + at, &arg1[bone]);
        }
        break;
    case 2:
        _rwDlSkinUpdate2WeightsPN(arg1, arg0, &job);
        break;
    case 3:
        _rwDlSkinUpdate3WeightsPN(arg1, arg0, &job);
        break;
    case 4:
        _rwDlSkinUpdate4WeightsPN(arg1, arg0, &job);
        break;
    }
    saved = *keep;
    asm {
        mtspr GQR5, saved
    }
    bytes = (arg7 * (job.unk10 * 3) + 0x1F) & ~0x1F;
    bytes += arg7 * (job.unk18 + job.unk14 * 3);
    DCFlushRange(arg4, bytes);
    GXInvalidateVtxCache();
}

void *_rpSkinInstanceCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    RWbaclumpUnk00 *inst;
    RWbageometUnk00 *model;
    RWrpskinUnk00 *rig;
    void *owner;
    RWbaresourUnk03 **slot;

    inst = arg0;
    model = inst->unk18;
    rig = RpSkinGeometryGetSkin(model);
    if (model->unk18 != 1) {
        owner = inst;
        slot = &inst->unk14;
    } else {
        owner = model;
        slot = &model->unk58;
    }
    if (rig->unk10 > 1 || rig->unk2C == 3) {
        if ((model->unk08 & 0x02000000) != 0) {
            if (_RwDlPreInstanceOptimize == 1) {
                arg1->unk00 = _rwDlGeometrySkinInstanceOptimized(model, owner, slot);
            } else {
                arg1->unk00 = _rwDlGeometryInstanceFast(model, owner, slot);
            }
        } else {
            arg1->unk00 = _rwDlGeometryInstanceFast(model, owner, slot);
        }
    } else if ((model->unk08 & 0x02000000) != 0) {
        if (_RwDlPreInstanceOptimize == 1) {
            arg1->unk00 = _rwDlGeometrySkinInstanceOptimized(model, owner, slot);
        } else {
            arg1->unk00 = _rwDlGeometrySkinInstanceFast(model, owner, slot);
        }
    } else {
        arg1->unk00 = _rwDlGeometrySkinInstanceFast(model, owner, slot);
    }
    model->unk0C = 0;
    return arg0;
}

void *_rpSkinAtomicReinstanceCallBack(void *arg0, RWgcpipeUnk00 *arg1)
{
    RWbaclumpUnk00 *inst;
    RWbageometUnk00 *model;
    RWrpskinUnk00 *rig;
    RWvbufferUnk01 *block;
    RWbaresourUnk03 ***posSlot;
    RWrpskinUnk01 *ext;
    void **nrmSlot;
    unsigned char *keptPos;
    void *keptNrm;

    model = (inst = arg0)->unk18;
    rig = *(RWrpskinUnk00 **)((unsigned char *)model + _rpSkinGlobals.unk08);
    if (rig->unk10 > 1 || rig->unk2C == 3) {
        block = (RWvbufferUnk01 *)&arg1->unk00[1];
        if (((RWbaclumpUnk00 *)arg1->unk00->unk0C)->unk00[0] == 1) {
            ext = (RWrpskinUnk01 *)((unsigned char *)arg1->unk00->unk0C + _rpSkinGlobals.unk04);
            posSlot = &ext->unk04;
            nrmSlot = &ext->unk08;
        } else {
            posSlot = &rig->unk1C;
            nrmSlot = &rig->unk20;
        }
        if ((RWbaresourUnk03 **)0 == *posSlot) {
            if ((model->unk08 & 0x01000000) == 0) {
                _rxGCAtomicDefaultReinstanceCallback(arg0, arg1);
            }
            *posSlot = (RWbaresourUnk03 **)block->unk0C[0].unk00;
            block->unk0C[0].unk00 = 0;
            if ((model->unk08 & 0x10) != 0) {
                *nrmSlot = block->unk0C[1].unk00;
                block->unk0C[1].unk00 = 0;
            }
        } else if ((model->unk08 & 0x01000000) == 0) {
            keptPos = block->unk0C[0].unk00;
            block->unk0C[0].unk00 = (unsigned char *)*posSlot;
            if ((model->unk08 & 0x10) != 0) {
                keptNrm = block->unk0C[1].unk00;
                block->unk0C[1].unk00 = *nrmSlot;
                _rxGCAtomicDefaultReinstanceCallback(arg0, arg1);
                block->unk0C[1].unk00 = keptNrm;
            } else {
                _rxGCAtomicDefaultReinstanceCallback(arg0, arg1);
            }
            block->unk0C[0].unk00 = keptPos;
        }
        if (_rpSkinVertexBuffersUpdate(rig, inst, block, arg1) == 0) {
            return 0;
        }
        _rpSkinMatrixBlendUpdate(_rpSkinGlobals.unk0C, rig, RwFrameGetLTM(inst->unk04),
                                 *(RWrphanimUnk01 **)((unsigned char *)inst + _rpSkinGlobals.unk04));
        if ((model->unk08 & 0x10) != 0) {
            _rpSkinBlendBodyPN(rig, _rpSkinGlobals.unk0C, *posSlot, *nrmSlot, block->unk0C[0].unk00,
                               block->unk0C[1].unk00,
                               ((RWvtxfmtUnk01 *)((unsigned char *)model + _rpDlGeomVtxFmtOffset))->unk00,
                               model->unk14);
        } else {
            _rpSkinBlendBodyP(rig, _rpSkinGlobals.unk0C, *posSlot, block->unk0C[0].unk00,
                              ((RWvtxfmtUnk01 *)((unsigned char *)model + _rpDlGeomVtxFmtOffset))->unk00,
                              model->unk14);
        }
    } else {
        _rpSkinMatrixBlendUpdate(_rpSkinGlobals.unk0C, rig, RwFrameGetLTM(inst->unk04),
                                 *(RWrphanimUnk01 **)((unsigned char *)inst + _rpSkinGlobals.unk04));
    }
    return arg0;
}

void _rpSkinLoadMatrix(RWbavectorUnk03 *arg0, unsigned int arg1, int arg2)
{
    float rows[3][4];

    rows[0][0] = -arg0->unk00.unk00;
    rows[0][1] = -arg0->unk10.unk00;
    rows[0][2] = -arg0->unk20.unk00;
    rows[0][3] = -arg0->unk30.unk00;
    rows[1][0] = arg0->unk00.unk04;
    rows[1][1] = arg0->unk10.unk04;
    rows[1][2] = arg0->unk20.unk04;
    rows[1][3] = arg0->unk30.unk04;
    rows[2][0] = -arg0->unk00.unk08;
    rows[2][1] = -arg0->unk10.unk08;
    rows[2][2] = -arg0->unk20.unk08;
    rows[2][3] = -arg0->unk30.unk08;
    GXLoadPosMtxImm(rows, arg1);
    if (arg2 != 0) {
        GXLoadNrmMtxImm(rows, arg1);
    }
}

void _rpSkinLoadMatrixPalette(RWrpskinUnk00 *arg0, int arg1, int arg2)
{
    unsigned int slot;
    unsigned char first;
    unsigned char groups;
    unsigned char group;
    unsigned char start;
    unsigned char len;
    unsigned int step;

    slot = 0;
    first = arg0->split.unk10[arg1 * 2] * 2;
    groups = arg0->split.unk10[arg1 * 2 + 1];
    for (group = 0; group < groups; group++) {
        start = arg0->split.unk14[first + group * 2];
        len = arg0->split.unk14[first + group * 2 + 1];
        for (step = 0; step < len; step++) {
            _rpSkinLoadMatrix(&_rpSkinGlobals.unk0C[start + step], slot, arg2);
            slot += 3;
        }
    }
}

void *_rpSkinRenderCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    unsigned int left;
    RWvbufferUnk01 *block;
    RWibufferUnk00 *cmds;
    RWrpskinUnk00 *rig;
    RWbameshUnk05 *piece;
    RWCBMatFunc tint;
    unsigned int at;
    int deferred;
    RWbamateriUnk00 *mat;
    RWbatexturUnk00 *tex;
    int queued;
    RWbamateriUnk00 *mat2;
    RWbatexturUnk00 *tex2;
    RWbavectorUnk03 *world;
    RWvtxfmtUnk00 *layout;
    RWbatexturUnk00 *mask;
    RWrpspecularUnk01 *spec;
    RWdlrasterUnk00 *native;
    RWrpspecularUnk01 *spec2;
    RWdlrasterUnk00 *native2;
    RWbameshUnk05 *pieces[64];
    RWibufferUnk00 *lists[64];
    int counts[64];

    block = (RWvbufferUnk01 *)&arg1->unk00[1];
    cmds = (RWibufferUnk00 *)(block->unk0C + 1) + (block->unk08 - 1);
    block->unk00 = (unsigned short)_RwDlTokenCurrent;
    world = RwFrameGetLTM(((RWbaclumpUnk00 *)arg0)->unk04);
    _rwDlVtxFmtSetup(((RWvtxfmtUnk01 *)((unsigned char *)((RWbaclumpUnk00 *)arg0)->unk18 + _rpDlGeomVtxFmtOffset))->unk00,
                     arg1);
    rig = RpSkinGeometryGetSkin(((RWbaclumpUnk00 *)arg0)->unk18);
    if (rig->unk10 > 1 || rig->unk2C == 3) {
        _rwDlTransformSetup(world, (arg1->unk08 & 0x10) != 0 ? 1 : 0);
    } else {
        GXSetVtxDesc(GX_VA_PNMTXIDX, GX_DIRECT);
    }
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)((RWbaclumpUnk00 *)arg0)->unk18 + _rpDlGeomVtxFmtOffset))->unk00;
    if ((RWvtxfmtUnk00 *)0 == layout) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    tint = _rwDlObjectRenderSetup(arg1->unk08, arg1->unk20, arg1->unk1C, block->unk04 & 1);
    left = arg1->unk04->unk04;
    piece = (RWbameshUnk05 *)&arg1->unk04[1];
    if (rig->unk10 == 1 && rig->split.unk04 == 0) {
        for (at = 0; at < rig->unk04; at++) {
            _rpSkinLoadMatrix(&_rpSkinGlobals.unk0C[rig->unk08[at]], at * 3, (arg1->unk08 & 0x10) != 0 ? 1 : 0);
        }
    }
    if ((arg1->unk08 & 0x84) != 0) {
        deferred = 0;
        while (left-- != 0) {
            mat = piece->unk08;
            spec = (RWrpspecularUnk01 *)((unsigned char *)mat + SpecularMaterialOffset);
            if (((RWskingcnUnk01 *)&spec->unk2C)->unk00 == 0) {
                if (((RWskingcnUnk01 *)&spec->unk2C)->unk04 != 0) {
                    pieces[deferred] = piece;
                    counts[deferred] = arg1->unk04->unk04 - (left + 1);
                    lists[deferred++] = cmds;
                    piece++;
                    cmds++;
                    continue;
                }
                tex = mat->unk00;
                mask = RpMaterialGetAlphaPassTexture(mat);
                if (tex != 0 && tex->unk00 != 0) {
                    native = (RWdlrasterUnk00 *)((unsigned char *)tex->unk00->unk00 + _RwGameCubeRasterExtOffset);
                    _rwDlRenderStateSetZCompLoc((native->unk14 & 1) != 0 ? 0 : 1);
                } else {
                    _rwDlRenderStateSetZCompLoc(1);
                }
                if (tint != 0) {
                    tint(&arg1->unk0C.unk00, &piece->unk08->unk04.unk00, piece->unk08->unk0C.unk00);
                }
                SetSingleTextureAlphaPassWithAlphaComp(tex, mask, arg1);
                if (rig->unk10 == 1 && rig->split.unk04 != 0) {
                    _rpSkinLoadMatrixPalette(rig, arg1->unk04->unk04 - (left + 1), (arg1->unk08 & 0x10) != 0 ? 1 : 0);
                }
                GXCallDisplayList(cmds->unk00, cmds->unk04);
                _rxGCTevAlphaPassCleanup(arg1);
            }
            cmds++;
            piece++;
        }
        for (queued = 0; queued < deferred; queued++) {
            mat2 = pieces[queued]->unk08;
            spec2 = (RWrpspecularUnk01 *)((unsigned char *)mat2 + SpecularMaterialOffset);
            piece = pieces[queued];
            cmds = lists[queued];
            if (((RWskingcnUnk01 *)&spec2->unk2C)->unk00 == 0) {
                tex2 = mat2->unk00;
                mask = RpMaterialGetAlphaPassTexture(mat2);
                if (tex2 != 0 && tex2->unk00 != 0) {
                    native2 = (RWdlrasterUnk00 *)((unsigned char *)tex2->unk00->unk00 + _RwGameCubeRasterExtOffset);
                    _rwDlRenderStateSetZCompLoc((native2->unk14 & 1) != 0 ? 0 : 1);
                } else {
                    _rwDlRenderStateSetZCompLoc(1);
                }
                if (tint != 0) {
                    tint(&arg1->unk0C.unk00, &piece->unk08->unk04.unk00, piece->unk08->unk0C.unk00);
                }
                SetSingleTextureAlphaPassWithAlphaComp(tex2, mask, arg1);
                if (rig->unk10 == 1 && rig->split.unk04 != 0) {
                    _rpSkinLoadMatrixPalette(rig, counts[queued], (arg1->unk08 & 0x10) != 0 ? 1 : 0);
                }
                GXCallDisplayList(cmds->unk00, cmds->unk04);
                _rxGCTevAlphaPassCleanup(arg1);
            }
        }
    } else {
        _rwDlRenderStateSetZCompLoc(1);
        while (left-- != 0) {
            if (tint != 0) {
                tint(&arg1->unk0C.unk00, &piece->unk08->unk04.unk00, piece->unk08->unk0C.unk00);
            }
            if (rig->unk10 == 1 && rig->split.unk04 != 0) {
                _rpSkinLoadMatrixPalette(rig, arg1->unk04->unk04 - (left + 1), (arg1->unk08 & 0x10) != 0 ? 1 : 0);
            }
            GXCallDisplayList(cmds->unk00, cmds->unk04);
            cmds++;
            piece++;
        }
    }
    return arg0;
}

static RWrpskinUnk00 *_rpSkinCreate(RWrpskinUnk00 *arg0, unsigned int arg1)
{
    unsigned int point;
    unsigned int lead;
    unsigned int gap;
    float swap;
    unsigned int low;
    unsigned int high;
    unsigned int bytes;
    unsigned char *out;
    unsigned int vertex;
    unsigned char sum;
    unsigned int lane;
    unsigned char *packed;
    unsigned int pick;

    arg0->unk1C = 0;
    arg0->unk20 = 0;
    arg0->unk24 = 0;
    arg0->unk28 = 0;
    for (point = 0; point < arg1; point++) {
        for (lead = 0; lead < 3; lead++) {
            for (gap = 1; gap < 4 - lead; gap++) {
                if ((((float *)&arg0->unk18[point]) + lead)[gap] > ((float *)&arg0->unk18[point])[lead]) {
                    swap = ((float *)&arg0->unk18[point])[lead];
                    ((float *)&arg0->unk18[point])[lead] = (((float *)&arg0->unk18[point]) + lead)[gap];
                    (((float *)&arg0->unk18[point]) + lead)[gap] = swap;
                    low = (arg0->unk14[point] >> (lead * 8)) & 0xFF;
                    high = (arg0->unk14[point] >> ((lead + gap) * 8)) & 0xFF;
                    arg0->unk14[point] &= ~(0xFF << (lead * 8));
                    arg0->unk14[point] |= high << (lead * 8);
                    arg0->unk14[point] &= ~(0xFF << ((lead + gap) * 8));
                    arg0->unk14[point] |= low << ((lead + gap) * 8);
                }
            }
        }
    }
    if (arg0->unk10 > 1) {
        bytes = arg1 * (arg0->unk10 * 2) + 3;
        arg0->unk24 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x30116);
        out = arg0->unk24;
        for (vertex = 0; vertex < arg1; vertex++) {
            sum = 0;
            for (lane = 0; lane < arg0->unk10; lane++) {
                *out = (unsigned char)(int)(128.0f * ((float *)&arg0->unk18[vertex])[lane]);
                sum += *out;
                out++;
            }
            if (sum < 0x80) {
                for (lane = 0; lane < arg0->unk10; lane++) {
                    *(out - (arg0->unk10 - lane)) += 1;
                    sum += 1;
                    if (sum == 0x80) {
                        break;
                    }
                }
            }
        }
        arg0->unk28 = arg0->unk24 + arg0->unk10 * arg1;
        arg0->unk28 = (unsigned char *)(((unsigned int)arg0->unk28 + 3) & ~3);
        packed = arg0->unk28;
        for (vertex = 0; vertex < arg1; vertex++) {
            for (pick = 0; pick < arg0->unk10; pick++) {
                *packed = arg0->unk14[vertex] >> (pick * 8);
                packed++;
            }
        }
    }
    return arg0;
}

RWbageometUnk00 *_rpSkinInitialize(RWbageometUnk00 *arg0)
{
    RWrpskinUnk00 *rig;

    rig = *(RWrpskinUnk00 **)((unsigned char *)arg0 + _rpSkinGlobals.unk08);
    if (rig != 0) {
        if ((arg0->unk08 & 0x01000000) != 0) {
            if ((arg0->unk08 & 0x10) != 0) {
                arg0->unk0C |= 6;
            } else {
                arg0->unk0C |= 2;
            }
            rig->unk1C = 0;
            rig->unk20 = 0;
        } else if (_rpSkinCreate(rig, arg0->unk14) == 0) {
            return 0;
        }
    }
    return arg0;
}

RWbageometUnk00 *_rpSkinDeinitialize(RWbageometUnk00 *arg0)
{
    RWrpskinUnk00 *rig;

    rig = *(RWrpskinUnk00 **)((unsigned char *)arg0 + _rpSkinGlobals.unk08);
    if (rig->unk24 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(rig->unk24);
        rig->unk24 = 0;
        rig->unk28 = 0;
    }
    rig->unk1C = 0;
    rig->unk20 = 0;
    return arg0;
}
