#include "gameware/im3dpipe.h"
#include "gameware/p2define.h"
#include "gameware/baim3d.h"
#include "gameware/nodeDolphinSubmitNoLight.h"

int _rwIm3DCreatePlatformTransformPipeline(RWp2coreUnk01 **arg0)
{
    RWp2coreUnk01 *made;
    RWp2coreUnk01 *held;

    made = RxPipelineCreate();
    if (made != 0) {
        made->unk2C = 1;
        held = RxPipelineLock(made);
        if (held != 0) {
            held = RxLockedPipeAddFragment(held, 0, RxNodeDefinitionGetGameCubeImmInstance(), 0);
            made = RxLockedPipeUnlock(held);
            if (made != 0) {
                *arg0 = made;
                RwIm3DSetTransformPipeline(made);
                return 1;
            }
        }
        (void)(_rxPipelineDestroy(made), 1);
    }
    return 0;
}

void _rwIm3DDestroyPlatformTransformPipeline(RWp2coreUnk01 **arg0)
{
    RwIm3DSetTransformPipeline(0);
    if (*arg0 != 0) {
        (void)(_rxPipelineDestroy(*arg0), 1);
        *arg0 = 0;
    }
}

void _rwIm3DDestroyPlatformRenderPipelines(RWp2coreUnk01 **arg0)
{
    RwIm3DSetRenderPipeline(0, 3);
    RwIm3DSetRenderPipeline(0, 5);
    RwIm3DSetRenderPipeline(0, 4);
    RwIm3DSetRenderPipeline(0, 1);
    RwIm3DSetRenderPipeline(0, 2);
    if (arg0[0] != 0) {
        (void)(_rxPipelineDestroy(arg0[0]), 1);
    }
    arg0[0] = 0;
    arg0[1] = 0;
    arg0[2] = 0;
    arg0[3] = 0;
    arg0[4] = 0;
}

int _rwIm3DCreatePlatformRenderPipelines(RWp2coreUnk01 **arg0)
{
    RWp2coreUnk01 *made;
    RWp2coreUnk01 *held;

    made = RxPipelineCreate();
    if (made != 0) {
        made->unk2C = 1;
        held = RxPipelineLock(made);
        if (held != 0) {
            held = RxLockedPipeAddFragment(held, 0, RxNodeDefinitionGetGameCubeSubmitNoLight(), 0);
            made = RxLockedPipeUnlock(held);
            if (made != 0) {
                arg0[0] = made;
                arg0[1] = made;
                arg0[2] = made;
                arg0[3] = made;
                arg0[4] = made;
                RwIm3DSetRenderPipeline(made, 3);
                RwIm3DSetRenderPipeline(made, 5);
                RwIm3DSetRenderPipeline(made, 4);
                RwIm3DSetRenderPipeline(made, 1);
                RwIm3DSetRenderPipeline(made, 2);
                return 1;
            }
        }
        (void)(_rxPipelineDestroy(made), 1);
    }
    return 0;
}
