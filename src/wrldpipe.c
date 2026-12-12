#include "gameware/wrldpipe.h"
#include "gameware/alphapass.h"
#include "gameware/badevice.h"
#include "gameware/bapipe.h"
#include "gameware/bapipew.h"
#include "gameware/gclights.h"
#include "gameware/gcpipe.h"
#include "gameware/nodeGameCubeAtomicAllInOne.h"
#include "gameware/nodeGameCubeWorldSectorAllInOne.h"
#include "gameware/p2core.h"
#include "gameware/vtxfmt.h"
#include "gameware/imports.h"

int _rxWorldDevicePluginAttach(void)
{
    int alphaPassAttached;

    if (_rpDlVtxFmtPluginAttach() == 0) {
        return 0;
    }
    if (_rpDlLightPluginAttach() == 0) {
        return 0;
    }
    alphaPassAttached = RpMatGCAlphaPassAttach();
    if (alphaPassAttached == 0) {
        return 0;
    }
    return 1;
}

int _rpCreatePlatformMaterialPipelines(void)
{
    return 1;
}

void _rpDestroyPlatformMaterialPipelines(void)
{
}

int _rpCreatePlatformWorldSectorPipelines(void)
{
    RWp2coreUnk01 *pipeline;

    pipeline = _rpDlSectorPipelineCreate(2, 0, _rxGCSectorDefaultInstanceCallback, 0,
                                         _rxGCSectorDefaultLightingCallback, _rxGCDefaultRenderCallback);
    if (pipeline != 0) {
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk58 = pipeline;
        RpWorldSetDefaultSectorPipeline(pipeline);
        return 1;
    }
    return 0;
}

void _rpDestroyPlatformWorldSectorPipelines(void)
{
    RpWorldSetDefaultSectorPipeline(0);
    if (((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk58 != 0) {
        int destroyed;
        _rxPipelineDestroy(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk58);
        destroyed = 1;
        (void)destroyed;
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk58 = 0;
    }
}

int _rpCreatePlatformAtomicPipelines(void)
{
    RWp2coreUnk01 *atomicPipe;

    atomicPipe = _rpDlAtomicPipelineCreate(2, 0, _rxGCAtomicDefaultInstanceCallback,
                                           _rxGCAtomicDefaultReinstanceCallback, _rxGCAtomicDefaultLightingCallback,
                                           _rxGCDefaultRenderCallback);
    if (atomicPipe != 0) {
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk54 = atomicPipe;
        RpAtomicSetDefaultPipeline(atomicPipe);
        return 1;
    }
    return 0;
}

void _rpDestroyPlatformAtomicPipelines(void)
{
    RpAtomicSetDefaultPipeline(0);
    if (((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk54 != 0) {
        int destroyed;
        _rxPipelineDestroy(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk54);
        destroyed = 1;
        (void)destroyed;
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk54 = 0;
    }
}
