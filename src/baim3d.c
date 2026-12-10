#include "gameware/baim3d.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/p2define.h"
#include "gameware/version.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
int _rwIm3DCreatePlatformTransformPipeline(RWp2coreUnk01 **arg0);
void _rwIm3DDestroyPlatformTransformPipeline(RWp2coreUnk01 **arg0);
int _rwIm3DCreatePlatformRenderPipelines(RWp2coreUnk01 **arg0);
void _rwIm3DDestroyPlatformRenderPipelines(RWp2coreUnk01 **arg0);

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWp2coreUnk03 *RxNodeDefinitionGetImmInstance(void);
RWp2coreUnk03 *RxNodeDefinitionGetTransform(void);
RWp2coreUnk03 *RxNodeDefinitionGetImmStash(void);
RWp2coreUnk03 *RxNodeDefinitionGetImmRenderSetup(void);
RWp2coreUnk03 *RxNodeDefinitionGetImmMangleTriangleIndices(void);
RWp2coreUnk03 *RxNodeDefinitionGetCullTriangle(void);
RWp2coreUnk03 *RxNodeDefinitionGetClipTriangle(void);
RWp2coreUnk03 *RxNodeDefinitionGetSubmitTriangle(void);
RWp2coreUnk03 *RxNodeDefinitionGetImmMangleLineIndices(void);
RWp2coreUnk03 *RxNodeDefinitionGetClipLine(void);
RWp2coreUnk03 *RxNodeDefinitionGetSubmitLine(void);
#endif

RWbaim3dUnk00 _rwIm3DModule;
RWbaim3dUnk04 *_rwIm3DGlobals;

void *RwIm3DTransform(void *arg0, unsigned int arg1, RWbavectorUnk03 *arg2, int arg3)
{
    RWbaerrUnk01 err;
    RWp2coreUnk01 *ran;

    if (arg1 > 0x10000L) {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x32);
        RwErrorSet(&err);
    } else {
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk00 = arg1;
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk04 = arg0;
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk08 = 0x24;
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk0C.unk04 = arg2;
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk0C.unk00 = 0x8 | arg3 | 0x10;
        ran = RxPipelineExecute(((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk00,
                                &((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch, 1);
        if (ran != 0) {
            return arg0;
        }
    }
    return 0;
}

int RwIm3DEnd(void)
{
    int open;

    open = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk04 != 0;
    if (open == 0) {
        return 0;
    }
    memset(&((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch, 0,
           sizeof(((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch));
    return 1;
}

int RwIm3DRenderIndexedPrimitive(int arg0, unsigned short *arg1, int arg2)
{
    RWbaerrUnk01 fault;
    RWbaerrUnk01 err;
    RWbaim3dUnk01 *job;
    int open;

    open = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk04 != 0;
    if (open != 0) {
        job = &((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk0C;
        job->unk20 = 0;
        job->unk24 = arg0;
        job->unk28 = arg1;
        job->unk2C = arg2;
        switch (arg0) {
        case 3:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04;
            job->unk2C = arg2 - arg2 % 3;
            break;
        case 5:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk08;
            break;
        case 4:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk0C;
            break;
        case 1:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk10;
            job->unk2C = arg2 - arg2 % 2;
            break;
        case 2:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk14;
            break;
        default:
            fault.unk00 = 1;
            fault.unk04 = _rwerror(0x25, arg0);
            RwErrorSet(&fault);
            break;
        }
        if (RxPipelineExecute(job->unk20, job, 0) != 0) {
            return 1;
        }
    } else {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x23);
        RwErrorSet(&err);
    }
    return 0;
}

int RwIm3DRenderPrimitive(int arg0)
{
    RWbaerrUnk01 fault;
    RWbaerrUnk01 err;
    RWbaim3dUnk01 *job;
    int open;
    RWp2heapUnk01 *arena;

    open = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk04 != 0;
    arena = RxHeapGetGlobalHeap();
    if (open != 0) {
        job = &((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk0C;
        job->unk20 = 0;
        job->unk24 = arg0;
        job->unk28 = 0;
        job->unk2C = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->batch.unk00;
        switch (arg0) {
        case 3:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04;
            break;
        case 5:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk08;
            break;
        case 4:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk0C;
            break;
        case 1:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk10;
            break;
        case 2:
            job->unk20 = ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk14;
            break;
        default:
            fault.unk00 = 1;
            fault.unk04 = _rwerror(0x25, arg0);
            RwErrorSet(&fault);
            break;
        }
        if (RxPipelineExecute(job->unk20, job, 0) != 0) {
            return 1;
        }
    } else {
        err.unk00 = 1;
        err.unk04 = _rwerror(0x23);
        RwErrorSet(&err);
    }
    return 0;
}

RWp2coreUnk01 *RwIm3DSetTransformPipeline(RWp2coreUnk01 *arg0)
{
    if (arg0 != 0) {
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk00 = arg0;
    } else if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk00 != 0) {
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk00 =
            ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk00;
    } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk00 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk00 =
            ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk00;
#endif
    }
    return ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk00;
}

RWp2coreUnk01 *RwIm3DSetRenderPipeline(RWp2coreUnk01 *arg0, int arg1)
{
    RWbaerrUnk01 fault;
    RWbaerrUnk01 err;

    if (arg0 != 0) {
        switch (arg1) {
        case 3:
            ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04 = arg0;
            return arg0;
        case 5:
            ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk08 = arg0;
            return arg0;
        case 4:
            ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk0C = arg0;
            return arg0;
        case 1:
            ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk10 = arg0;
            return arg0;
        case 2:
            ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk14 = arg0;
            return arg0;
        case 6:
            ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk18 = arg0;
            return arg0;
        default:
            fault.unk00 = 1;
            fault.unk04 = _rwerror(0x25, arg1);
            RwErrorSet(&fault);
            break;
        }
    } else {
        switch (arg1) {
        case 3:
            if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk04 != 0) {
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk04;
            } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk04;
#endif
            }
            return ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04;
        case 5:
            if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk08 != 0) {
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk08 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk08;
            } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk08 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk08 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk08;
#endif
            }
            return ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk08;
        case 4:
            if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk0C != 0) {
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk0C =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk0C;
            } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk0C = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk0C =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk0C;
#endif
            }
            return ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk0C;
        case 1:
            if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk10 != 0) {
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk10 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk10;
            } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk10 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk10 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk10;
#endif
            }
            return ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk10;
        case 2:
            if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk14 != 0) {
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk14 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk14;
            } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk14 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk14 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk14;
#endif
            }
            return ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk14;
        case 6:
            if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk18 != 0) {
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk18 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk18;
            } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk18 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk18 =
                    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk18;
#endif
            }
            return ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk18;
        default:
            err.unk00 = 1;
            err.unk04 = _rwerror(0x25, arg1);
            RwErrorSet(&err);
            break;
        }
    }
    return 0;
}

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static inline void fn_dropRenderPipes(void)
{
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04 = 0;
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk08 = 0;
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk0C = 0;
    if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk04 != 0) {
        _rxPipelineDestroy(((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk04);
    }
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk04 = 0;
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk08 = 0;
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk0C = 0;
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk10 = 0;
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk14 = 0;
    if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk10 != 0) {
        _rxPipelineDestroy(((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk10);
    }
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk10 = 0;
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk14 = 0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static inline RWp2coreUnk01 *fn_buildTrianglePipe(void)
{
    RWp2coreUnk01 *built;
    RWp2coreUnk01 *held;
    RWp2coreUnk02 *setup;
    RWp2coreUnk02 *feed;

    built = RxPipelineCreate();
    if (built != 0) {
        built->unk2C = 1;
        held = RxPipelineLock(built);
        if (held != 0) {
            held = RxLockedPipeAddFragment(held, 0, RxNodeDefinitionGetImmRenderSetup(),
                                           RxNodeDefinitionGetImmMangleTriangleIndices(),
                                           RxNodeDefinitionGetCullTriangle(), RxNodeDefinitionGetClipTriangle(),
                                           RxNodeDefinitionGetSubmitTriangle(), 0);
            setup = RxPipelineFindNodeByName(held, "ImmRenderSetup.csl", 0, 0);
            feed = RxPipelineNodeFindInput(RxPipelineFindNodeByName(held, "ImmMangleTriangleIndices.csl", 0, 0));
            built = RxLockedPipeUnlock(RxLockedPipeAddPath(
                held, RxPipelineNodeFindOutputByName(setup, "ImmRenderSetupOutUnindexed"), feed));
            if (built != 0) {
                return built;
            }
        }
        _rxPipelineDestroy(built);
    }
    return 0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static inline RWp2coreUnk01 *fn_buildLinePipe(void)
{
    RWp2coreUnk01 *built;
    RWp2coreUnk01 *held;
    RWp2coreUnk02 *setup;

    built = RxPipelineCreate();
    if (built != 0) {
        built->unk2C = 1;
        held = RxPipelineLock(built);
        if (held != 0) {
            held = RxLockedPipeAddFragment(held, 0, RxNodeDefinitionGetImmRenderSetup(),
                                           RxNodeDefinitionGetImmMangleLineIndices(), RxNodeDefinitionGetClipLine(),
                                           RxNodeDefinitionGetSubmitLine(), 0);
            setup = RxPipelineFindNodeByName(held, "ImmRenderSetup.csl", 0, 0);
            built = RxLockedPipeUnlock(RxLockedPipeAddPath(
                held, RxPipelineNodeFindOutputByName(setup, "ImmRenderSetupOutUnindexed"),
                RxPipelineNodeFindInput(RxPipelineFindNodeByName(held, "ImmMangleLineIndices.csl", 0, 0))));
            if (built != 0) {
                return built;
            }
        }
        _rxPipelineDestroy(built);
    }
    return 0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static int Im3DCreateGenericRenderPipelines(void)
{
    RWp2coreUnk01 **slots;
    RWp2coreUnk01 *tris;
    RWp2coreUnk01 *lines;

    slots = &((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk04;
    slots[0] = 0;
    slots[1] = 0;
    slots[2] = 0;
    slots[3] = 0;
    slots[4] = 0;
    slots[5] = 0;
    tris = fn_buildTrianglePipe();
    lines = fn_buildLinePipe();
    if (tris != 0) {
        if (lines != 0) {
            slots[0] = tris;
            slots[1] = tris;
            slots[2] = tris;
            slots[3] = lines;
            slots[4] = lines;
            slots = &((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk04;
            slots[0] = tris;
            slots[1] = tris;
            slots[2] = tris;
            slots[3] = lines;
            slots[4] = lines;
            slots[5] = 0;
            return 1;
        }
    }
    fn_dropRenderPipes();
    return 0;
}
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static inline int fn_buildTransformPipe(void)
{
    RWp2coreUnk01 *built;
    RWp2coreUnk01 *held;

    built = RxPipelineCreate();
    if (built != 0) {
        built->unk2C = 1;
        held = RxPipelineLock(built);
        if (held != 0) {
            built = RxLockedPipeUnlock(RxLockedPipeAddFragment(held, 0, RxNodeDefinitionGetImmInstance(),
                                                               RxNodeDefinitionGetTransform(),
                                                               RxNodeDefinitionGetImmStash(), 0));
            if (built != 0) {
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk00 = built;
                ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk00 = built;
                return 1;
            }
        }
        _rxPipelineDestroy(built);
    }
    return 0;
}
#endif

void *_rwIm3DClose(void *arg0, int arg1, int arg2)
{
    _rwIm3DDestroyPlatformRenderPipelines(&((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk04);
    _rwIm3DDestroyPlatformTransformPipeline(&((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk00);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    fn_dropRenderPipes();
    ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->live.unk00 = 0;
    if (((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk00 != 0) {
        _rxPipelineDestroy(((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk00);
        ((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->stock.unk00 = 0;
    }
#endif
    _rwIm3DModule.unk04 -= 1;
    return arg0;
}

void *_rwIm3DOpen(void *arg0, int arg1, int arg2)
{
    int good;

    good = 1;
    _rwIm3DModule.unk00 = arg1;
    _rwIm3DGlobals = (RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00];
    _rwIm3DModule.unk04 += 1;
    memset((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00], 0, sizeof(*_rwIm3DGlobals));
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    good = fn_buildTransformPipe();
    if (good != 0) {
        good = Im3DCreateGenericRenderPipelines();
    }
#endif
    if (good != 0) {
        good = _rwIm3DCreatePlatformTransformPipeline(
            &((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk00);
    }
    if (good != 0) {
        good = _rwIm3DCreatePlatformRenderPipelines(
            &((RWbaim3dUnk04 *)&RwEngineInstance[_rwIm3DModule.unk00])->preset.unk04);
    }
    if (good != 0) {
        return arg0;
    }
    _rwIm3DClose(arg0, arg1, arg2);
    return 0;
}
