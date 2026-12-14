#include "gameware/gcpipe.h"
#include "gameware/alphapass.h"
#include "gameware/baclump.h"
#include "gameware/badevice.h"
#include "gameware/dldevice.h"
#include "gameware/dlrendst.h"
#include "gameware/dltoken.h"
#include "gameware/ibuffer.h"
#include "gameware/rpspecular.h"
#include "gameware/setup.h"
#include "gameware/vbuffer.h"
#include "gameware/vtxfmt.h"
#include "gameware/imports.h"

int _RwDlPreInstanceOptimize = 1;

void _rxGCResEntryWaitDone(RWbaresourUnk03 *arg0)
{
    RWvbufferUnk01 *block;

    block = (RWvbufferUnk01 *)&arg0[1];
    if (block->unk00 == _RwDlTokenCurrent) {
        GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
        _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % stkTokenLimit;
    }
    while (_rwDlTokenQueryDone(block->unk00) == 0) {
    }
}

void *_rxGCDefaultRenderCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    RWvbufferUnk01 *block;
    RWvbufferUnk00 *first;
    RWibufferUnk00 *cmds;
    RWvtxfmtUnk00 *layout;
    RWbameshUnk05 *piece;
    unsigned int left;
    RWCBMatFunc tint;
    RWbaclumpUnk00 *atomic;
    RWbavectorUnk03 *world;

    block = (RWvbufferUnk01 *)&arg1->unk00[1];
    first = block->unk0C;
    cmds = (RWibufferUnk00 *)first + block->unk08;
    block->unk00 = (unsigned short)_RwDlTokenCurrent;
    atomic = arg0;
    world = RwFrameGetLTM(((RWbatypehfUnk00 *)atomic)->unk04);
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)atomic->unk18 + _rpDlGeomVtxFmtOffset))->unk00;
    _rwDlVtxFmtSetup(layout, arg1);
    if ((arg1->unk08 & 0x10) != 0) {
        _rwDlTransformSetup(world, 1);
    } else {
        _rwDlTransformSetup(world, 0);
    }
    tint = _rwDlObjectRenderSetup(arg1->unk08, arg1->unk20, arg1->unk1C, block->unk04 & 1);
    left = arg1->unk04->unk04;
    piece = (RWbameshUnk05 *)&arg1->unk04[1];
    SetupAtomicSpecularity(arg0);
    if ((arg1->unk08 & 0x84) != 0) {
        while (left-- != 0) {
            RWbamateriUnk00 *mat = piece->unk08;
            RWrpspecularUnk01 *spec = (RWrpspecularUnk01 *)((unsigned char *)mat + SpecularMaterialOffset);
            int changed = 0;
            int saved;
            RWbatexturUnk00 *tex;
            RWbatexturUnk00 *mask;

            if (((RWrpspecularUnk02 *)&spec->unk2C)->unk00 == 0) {
                if (((RWrpspecularUnk02 *)&spec->unk2C)->unk02 != 0) {
                    changed = 1;
                    ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk14(0x14, &saved);
                    ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk10(0x14, (void *)1);
                }
                tex = mat->unk00;
                mask = RpMaterialGetAlphaPassTexture(mat);
                if ((RWCBMatFunc)0 != tint) {
                    tint(&arg1->unk0C.unk00, &piece->unk08->unk04.unk00, piece->unk08->unk0C.unk00);
                }
                SetSingleTextureAlphaPassWithAlphaComp(tex, mask, arg1);
                if (spec->unk20) {
                    int specMode = (arg1->unk08 & 8) && arg1->unk1C && (arg1->unk08 & 0x84);

                    ProcessSpecularity(mat, tex, mask, specMode);
                    GXCallDisplayList(cmds->unk00, cmds->unk04);
                    CleanupSpecularity(mat, tex, mask);
                } else {
                    GXCallDisplayList(cmds->unk00, cmds->unk04);
                }
                _rxGCTevAlphaPassCleanup(arg1);
                if (changed != 0) {
                    ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk10(0x14, (void *)saved);
                }
            }
            cmds++;
            piece++;
        }
    } else {
        _rwDlRenderStateSetZCompLoc(1);
        while (left-- != 0) {
            RWbamateriUnk00 *mat = piece->unk08;
            RWrpspecularUnk01 *spec = (RWrpspecularUnk01 *)((unsigned char *)mat + SpecularMaterialOffset);

            if (((RWrpspecularUnk02 *)&spec->unk2C)->unk00 == 0) {
                int changed = 0;
                int saved;

                if (((RWrpspecularUnk02 *)&spec->unk2C)->unk02 != 0) {
                    changed = 1;
                    ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk14(0x14, &saved);
                    ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk10(0x14, (void *)1);
                }
                if (tint != 0) {
                    tint(&arg1->unk0C.unk00, &piece->unk08->unk04.unk00, piece->unk08->unk0C.unk00);
                }
                if (spec->unk20) {
                    ProcessSpecularity(mat, 0, 0, 0);
                    GXCallDisplayList(cmds->unk00, cmds->unk04);
                    CleanupSpecularity(mat, 0, 0);
                } else {
                    GXCallDisplayList(cmds->unk00, cmds->unk04);
                }
                if (changed != 0) {
                    ((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk10(0x14, (void *)saved);
                }
            }
            cmds++;
            piece++;
        }
    }
    return arg0;
}

void _rxGameCubeAllInOneSetInstanceCallBack(RWp2coreUnk02 *arg0, RWCBAllInOneInstance arg1)
{
    RWgcpipeUnk01 *callbacks = arg0->unk14;

    callbacks->unk00 = arg1;
}

void _rxGameCubeAllInOneSetReinstanceCallBack(RWp2coreUnk02 *arg0, RWCBAllInOneReinstance arg1)
{
    RWgcpipeUnk01 *callbacks = arg0->unk14;

    callbacks->unk04 = arg1;
}

void _rxGameCubeAllInOneSetLightingCallBack(RWp2coreUnk02 *arg0, RWCBAllInOneLighting arg1)
{
    RWgcpipeUnk01 *callbacks = arg0->unk14;

    callbacks->unk08 = arg1;
}

void RxGameCubeAllInOneSetRenderCallBack(RWp2coreUnk02 *node, RWCBAllInOneRender render)
{
    RWgcpipeUnk01 *callbacks;

    callbacks = node->unk14;
    callbacks->unk0C = render;
}

void RxGameCubePreInstanceSetOptimize(int preInstanceOptimize)
{
    _RwDlPreInstanceOptimize = preInstanceOptimize;
}

int RxGameCubePreInstanceGetOptimize(void)
{
    return _RwDlPreInstanceOptimize;
}
