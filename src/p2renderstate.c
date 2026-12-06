#include "gameware/p2renderstate.h"
#include "gameware/p2core.h"
#include "gameware/badevice.h"
#include "gameware/bapipe.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

static inline void fn_presetVector(RWp2renderstateUnk00 *arg0)
{
    RWp2renderstateUnk01 solid = {{0xFF, 0xFF, 0xFF, 0xFF}};

    arg0->unk00 = 7;
    arg0->unk04 = 2;
    arg0->unk08 = 5;
    arg0->unk0C = 6;
    arg0->unk10 = 0;
    arg0->unk14 = 1;
    arg0->unk18 = 1;
    arg0->unk1C = 2;
    arg0->unk20 = solid;
    arg0->unk24 = 0;
    arg0->unk28 = solid;
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    arg0->unk2C = 0;
#endif
}

RWp2renderstateUnk00 *RxRenderStateVectorSetDefaultRenderStateVector(RWp2renderstateUnk00 *arg0)
{
    RWbaerrUnk01 mismatch;
    RWbaerrUnk01 missing;

    if (arg0 != 0) {
        if (((RWbadeviceUnk01 *)&RwEngineInstance[stkEnginePhase])->unk00 == 3) {
            *arg0 = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk04;
        } else if (arg0 != &((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk04) {
            mismatch.unk00 = 1;
            mismatch.unk04 = _rwerror(0x80000018);
            RwErrorSet(&mismatch);
            return 0;
        } else {
            fn_presetVector(arg0);
        }
        return arg0;
    } else {
        missing.unk00 = 1;
        missing.unk04 = _rwerror(0x80000016);
        RwErrorSet(&missing);
        return 0;
    }
}
