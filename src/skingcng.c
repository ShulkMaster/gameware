#include "gameware/skingcng.h"
#include "gameware/nodeGameCubeAtomicAllInOne.h"
#include "gameware/p2core.h"
#include "gameware/rpskin.h"
#include "gameware/skingcn.h"
#include "gameware/version.h"

int _rpSkinPipelinesCreate(unsigned int arg0)
{
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWp2coreUnk01 **slots;

    slots = _rpSkinGlobals.unk24;
    if ((arg0 & 1) != 0) {
        slots[0] = _rpSkinPipelineCreate(1, _rpSkinAtomicReinstanceCallBack, 0);
    }
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
    RWp2coreUnk01 **slots;

    slots = _rpSkinGlobals.unk24;
    if ((arg0 & 1) != 0) {
        slots[1] = _rpDlAtomicPipelineCreate(0x116, 1, _rpSkinInstanceCallback, _rpSkinAtomicReinstanceCallBack,
                                             _rxGCAtomicDefaultLightingCallback, _rpSkinRenderCallback);
    }
#endif
    return 1;
}

int _rpSkinPipelinesDestroy(void)
{
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWp2coreUnk01 **slots;

    slots = _rpSkinGlobals.unk24;
    if (slots[0] != 0) {
        _rxPipelineDestroy(slots[0]);
        slots[0] = 0;
    }
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
    RWp2coreUnk01 **slots;

    slots = _rpSkinGlobals.unk24;
    if (slots[1] != 0) {
        (void)(_rxPipelineDestroy(slots[1]), 1);
        slots[1] = 0;
    }
#endif
    return 1;
}

RWbaclumpUnk00 *_rpSkinPipelinesAttach(RWbaclumpUnk00 *arg0, int arg1)
{
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    arg0 = (arg0->unk6C = _rpSkinGlobals.unk24[0], arg0);
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
    RWrpskinUnk00 *rig;
    RWp2coreUnk01 *chosen;

    chosen = _rpSkinGlobals.unk24[1];
    arg0 = (arg0->unk6C = chosen, arg0);
    rig = RpSkinGeometryGetSkin(arg0->unk18);
    rig->unk2C = 1;
#endif
    return arg0;
}
