#include "gameware/nodeGameCubeWorldSectorAllInOne.h"
#include "gameware/badevice.h"
#include "gameware/baworld.h"
#include "gameware/baresour.h"
#include "gameware/gclights.h"
#include "gameware/instanceworld.h"
#include "gameware/p2define.h"
#include "gameware/vbuffer.h"
#include "gameware/imports.h"

RWp2coreUnk01 *_rpDlSectorPipelineCreate(unsigned int arg0, int arg1, RWCBAllInOneInstance arg2,
                                         RWCBAllInOneReinstance arg3, RWCBAllInOneLighting arg4,
                                         RWCBAllInOneRender arg5)
{
    RWp2coreUnk01 *pipe;
    RWp2coreUnk01 *held;
    RWp2coreUnk03 *definition;
    RWp2coreUnk02 *node;

    pipe = RxPipelineCreate();
    pipe->unk2C = arg0;
    pipe->unk30 = arg1;
    held = RxPipelineLock(pipe);
    definition = RxNodeDefinitionGetGameCubeWorldSectorAllInOne();
    held = RxLockedPipeAddFragment(held, 0, definition, 0);
    held = RxLockedPipeUnlock(held);
    node = RxPipelineFindNodeByName(pipe, definition->unk00, 0, 0);
    _rxGameCubeAllInOneSetInstanceCallBack(node, arg2);
    _rxGameCubeAllInOneSetReinstanceCallBack(node, arg3);
    _rxGameCubeAllInOneSetLightingCallBack(node, arg4);
    RxGameCubeAllInOneSetRenderCallBack(node, arg5);
    return pipe;
}

void *_rxGCSectorDefaultLightingCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    RWbaframeUnk01 *link;
    RWbasectorUnk01 *sector;
    RWbalightUnk03 *source;
    RWnodeGameCubeWorldSectorAllInOneUnk00 *entry;
    unsigned int flags;
    RWbaframeUnk01 *stop;

    arg1->unk20 = 0;
    arg1->unk0C.unk00 = 0.0f;
    arg1->unk0C.unk04 = 0.0f;
    arg1->unk0C.unk08 = 0.0f;
    arg1->unk0C.unk0C = 1.0f;
    arg1->unk1C = 0;
    arg1->unk24 = 0;
    flags = ((RWbadeviceUnk06 *)RwEngineInstance)->unk04->unk08;
    if ((flags & 0x20) != 0) {
        sector = (RWbasectorUnk01 *)arg0;
        _rwGCLightsGlobalEnable(2, arg1);
        ((RWbadeviceUnk06 *)RwEngineInstance)->unk0A += 1;
        link = sector->unk40.unk00;
        stop = &sector->unk40;
        while (link != stop) {
            entry = (RWnodeGameCubeWorldSectorAllInOneUnk00 *)link;
            source = entry->unk08;
            if (source != 0 && (((RWbatypehfUnk00 *)source)->unk00[2] & 2) != 0) {
                _rwGCLightsLocalEnable(source, arg1);
            }
            link = link->unk00;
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

void *_rxGCSectorDefaultInstanceCallback(void *arg0, RWgcpipeUnk00 *arg1)
{
    RWbasectorUnk01 *sector;
    RWbaworldUnk00 *world;

    sector = (RWbasectorUnk01 *)arg0;
    world = ((RWbadeviceUnk06 *)RwEngineInstance)->unk04;
    if ((world->unk08 & 0x02000000) != 0) {
        if (_RwDlPreInstanceOptimize == 1) {
            arg1->unk00 = _rwDlWorldSectorInstanceOptimized(world, sector, sector, &sector->unk34);
        } else {
            arg1->unk00 = _rwDlWorldSectorInstanceFast(world, sector, sector, &sector->unk34);
        }
    } else {
        arg1->unk00 = _rwDlWorldSectorInstanceFast(world, sector, sector, &sector->unk34);
    }
    return arg0;
}

static unsigned int _rxGCWorldSectorAllInOneNode(RWp2coreUnk02 *arg0, RWp2coreUnk05 *arg1)
{
    RWbasectorUnk01 *sector;
    RWgcpipeUnk01 *hooks;
    RWbaworldUnk00 *world;
    RWbameshUnk01 *meshes;
    RWvbufferUnk01 *stamp;
    unsigned int pieceCount;
    unsigned int meshCount;
    RWgcpipeUnk00 frame;

    sector = arg1->unk00;
    hooks = arg0->unk14;
    frame.unk28 = hooks;
    world = ((RWbadeviceUnk06 *)RwEngineInstance)->unk04;
    if ((world->unk08 & 0x01000000) == 0) {
        meshCount = sector->unk82;
        if (meshCount == 0) {
            return 1;
        }
        meshes = sector->unk78;
        pieceCount = meshes->unk04;
        if (pieceCount == 0) {
            return 1;
        }
        frame.unk00 = sector->unk34;
        frame.unk04 = sector->unk78;
        frame.unk08 = world->unk08;
        if (frame.unk00 != 0) {
            stamp = (RWvbufferUnk01 *)&frame.unk00[1];
            if (stamp->unk02 != meshes->unk06) {
                RwResourcesFreeResEntry(frame.unk00);
                frame.unk00 = 0;
            }
        }
        if (frame.unk00 != 0) {
            (void)(frame.unk00->unk00.unk00 != 0
                       ? (frame.unk00->unk00.unk04->unk00 = frame.unk00->unk00.unk00,
                          frame.unk00->unk00.unk00->unk04 = frame.unk00->unk00.unk04,
                          frame.unk00->unk00.unk00 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00,
                          frame.unk00->unk00.unk04 = ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24,
                          (((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00->unk04 = &frame.unk00->unk00,
                           ((RWbaresourUnk02 *)&RwEngineInstance[resourcesModule.unk00])->unk24->unk00 = &frame.unk00->unk00))
                       : 0,
                   frame.unk00);
        } else if (hooks->unk00 != 0 && hooks->unk00(sector, &frame) != sector) {
            return 0;
        }
    } else {
        frame.unk00 = sector->unk34;
        frame.unk04 = sector->unk78;
        frame.unk08 = world->unk08;
    }
    if (hooks->unk08 != 0 && hooks->unk08(sector, &frame) != sector) {
        return 0;
    }
    if (hooks->unk0C != 0 && hooks->unk0C(sector, &frame) != sector) {
        return 0;
    }
    return 1;
}

static int _rxGCWorldSectorAllInOnePipelineInit(RWp2coreUnk02 *arg0)
{
    RWgcpipeUnk01 *hooks;

    hooks = arg0->unk14;
    hooks->unk00 = _rxGCSectorDefaultInstanceCallback;
    hooks->unk04 = 0;
    hooks->unk08 = _rxGCSectorDefaultLightingCallback;
    hooks->unk0C = _rxGCDefaultRenderCallback;
    return 1;
}

RWp2coreUnk03 *RxNodeDefinitionGetGameCubeWorldSectorAllInOne(void)
{
    static RWp2coreUnk03 nodeGameCubeWorldSectorAllInOneCSL = {
        "GamerCubeWorldSectorAllInOne.csl",
        {_rxGCWorldSectorAllInOneNode, 0, 0, _rxGCWorldSectorAllInOnePipelineInit},
        {0},
        {0},
        0x10,
    };

    return &nodeGameCubeWorldSectorAllInOneCSL;
}
