#include "gameware/bapipew.h"
#include "gameware/bapipe.h"
#include "gameware/badevice.h"
#include "gameware/p2define.h"
#include "gameware/version.h"

int _rpCreatePlatformMaterialPipelines(void);
void _rpDestroyPlatformMaterialPipelines(void);
int _rpCreatePlatformAtomicPipelines(void);
void _rpDestroyPlatformAtomicPipelines(void);
int _rpCreatePlatformWorldSectorPipelines(void);
void _rpDestroyPlatformWorldSectorPipelines(void);

#ifdef GW_PLATFORM_PS2
int fn_buildIm3DPipes(void);
void fn_dropIm3DPipes(void);
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWp2coreUnk03 *RxNodeDefinitionGetTransform(void);
RWp2coreUnk03 *RxNodeDefinitionGetCullTriangle(void);
RWp2coreUnk03 *RxNodeDefinitionGetLight(void);
RWp2coreUnk03 *RxNodeDefinitionGetPostLight(void);
RWp2coreUnk03 *RxNodeDefinitionGetClipTriangle(void);
RWp2coreUnk03 *RxNodeDefinitionGetSubmitTriangle(void);
RWp2coreUnk03 *RxNodeDefinitionGetMaterialScatter(void);
RWp2coreUnk03 *RxNodeDefinitionGetAtomicEnumerateLights(void);
RWp2coreUnk03 *RxNodeDefinitionGetAtomicInstance(void);
RWp2coreUnk03 *RxNodeDefinitionGetWorldSectorEnumerateLights(void);
RWp2coreUnk03 *RxNodeDefinitionGetWorldSectorInstance(void);
#endif

RWp2coreUnk01 *RpWorldSetDefaultSectorPipeline(RWp2coreUnk01 *arg0)
{
    if (arg0 == 0) {
        if (((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk58 != 0) {
            arg0 = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk58;
        } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            arg0 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            arg0 = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk4C;
#endif
        }
    }
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk40 = arg0;
    return arg0;
}

RWp2coreUnk01 *RpAtomicSetDefaultPipeline(RWp2coreUnk01 *arg0)
{
    if (arg0 == 0) {
        if (((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk54 != 0) {
            arg0 = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk54;
        } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            arg0 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            arg0 = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk48;
#endif
        }
    }
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk3C = arg0;
    return arg0;
}

void _rpWorldPipelineClose(void)
{
#ifdef GW_PLATFORM_PS2
    fn_dropIm3DPipes();
#endif
    _rpDestroyPlatformWorldSectorPipelines();
    _rpDestroyPlatformAtomicPipelines();
    _rpDestroyPlatformMaterialPipelines();
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk40 = 0;
    if (((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk4C != 0) {
        _rxPipelineDestroy(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk4C);
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk4C = 0;
    }
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk3C = 0;
    if (((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk48 != 0) {
        _rxPipelineDestroy(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk48);
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk48 = 0;
    }
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk44 = 0;
    if (((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk50 != 0) {
        _rxPipelineDestroy(((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk50);
        ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk50 = 0;
    }
#endif
}

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static inline int fn_buildMaterialPipe(void)
{
    RWp2coreUnk01 *built;
    RWp2coreUnk01 *held;

    built = RxPipelineCreate();
    if (built != 0) {
        built->unk2C = 2;
        held = RxPipelineLock(built);
        if (held != 0) {
            built = RxLockedPipeUnlock(RxLockedPipeAddFragment(
                    held, 0, RxNodeDefinitionGetTransform(), RxNodeDefinitionGetCullTriangle(),
                    RxNodeDefinitionGetLight(), RxNodeDefinitionGetPostLight(), RxNodeDefinitionGetClipTriangle(),
                    RxNodeDefinitionGetSubmitTriangle(), 0));
            if (built != 0) {
                ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk50 = built;
                ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk44 = built;
                return 1;
            }
        }
        _rxPipelineDestroy(built);
    }
    return 0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static inline int fn_buildAtomicPipe(void)
{
    RWp2coreUnk01 *built;
    RWp2coreUnk01 *held;

    built = RxPipelineCreate();
    if (built != 0) {
        built->unk2C = 2;
        held = RxPipelineLock(built);
        if (held != 0) {
            built = RxLockedPipeUnlock(RxLockedPipeAddFragment(
                    held, 0, RxNodeDefinitionGetAtomicInstance(), RxNodeDefinitionGetAtomicEnumerateLights(),
                    RxNodeDefinitionGetMaterialScatter(), 0));
            if (built != 0) {
                ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk48 = built;
                ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk3C = built;
                return 1;
            }
        }
        _rxPipelineDestroy(built);
    }
    return 0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static inline int fn_buildSectorPipe(void)
{
    RWp2coreUnk01 *built;
    RWp2coreUnk01 *held;

    built = RxPipelineCreate();
    if (built != 0) {
        built->unk2C = 2;
        held = RxPipelineLock(built);
        if (held != 0) {
            built = RxLockedPipeUnlock(RxLockedPipeAddFragment(
                    held, 0, RxNodeDefinitionGetWorldSectorInstance(),
                    RxNodeDefinitionGetWorldSectorEnumerateLights(), RxNodeDefinitionGetMaterialScatter(), 0));
            if (built != 0) {
                ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk4C = built;
                ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk40 = built;
                return 1;
            }
        }
        _rxPipelineDestroy(built);
    }
    return 0;
}
#endif

int _rpWorldPipelineOpen(void)
{
    int ok;

    ok = 1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk3C = 0;
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk40 = 0;
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk44 = 0;
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk48 = 0;
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk4C = 0;
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk50 = 0;
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk54 = 0;
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk58 = 0;
    ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk5C = 0;
    ok = _rpCreatePlatformMaterialPipelines();
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ok = fn_buildMaterialPipe();
    if (ok != 0) {
        ok = fn_buildAtomicPipe();
    }
    if (ok != 0) {
        ok = fn_buildSectorPipe();
    }
    if (ok != 0) {
        ok = _rpCreatePlatformMaterialPipelines();
    }
#endif
    if (ok != 0) {
        ok = _rpCreatePlatformAtomicPipelines();
    }
#ifdef GW_PLATFORM_GCN
    if (ok != 0) {
        ok = _rpCreatePlatformWorldSectorPipelines();
    }
#endif
#ifdef GW_PLATFORM_PS2
    if (ok != 0) {
        ok = fn_buildIm3DPipes();
    }
#endif
    if (ok != 0) {
        return 1;
    }
    _rpWorldPipelineClose();
    return 0;
}

int _rpWorldPipeAttach(void)
{
    return 1;
}
