#include "gameware/rtquat.h"
#include "gameware/version.h"

#ifdef GW_PLATFORM_PS2
float sqrtf(float arg0);
#endif

static RWrtquatUnk00 *QuatFromPositiveDiagMatrix(RWrtquatUnk00 *arg0, RWbavectorUnk03 *arg1, float arg2)
{
    float k = 1.0f + arg2;

#ifdef GW_PLATFORM_GCN
    k = _rwSqrt(k);
#endif
#ifdef GW_PLATFORM_PS2
    k = sqrtf(k);
#endif
    arg0->unk0C = 0.5f * k;
    k = 0.5f / k;
    arg0->unk00 = k * (arg1->unk10.unk08 - arg1->unk20.unk04);
    arg0->unk04 = k * (arg1->unk20.unk00 - arg1->unk00.unk08);
    arg0->unk08 = k * (arg1->unk00.unk04 - arg1->unk10.unk00);
    return arg0;
}

static RWrtquatUnk00 *QuatFromXDiagDomMatrix(RWrtquatUnk00 *arg0, RWbavectorUnk03 *arg1)
{
    float k = 1.0f + (arg1->unk00.unk00 - (arg1->unk10.unk04 + arg1->unk20.unk08));

#ifdef GW_PLATFORM_GCN
    k = _rwSqrt(k);
#endif
#ifdef GW_PLATFORM_PS2
    k = sqrtf(k);
#endif
    arg0->unk00 = 0.5f * k;
    k = 0.5f / k;
    arg0->unk0C = k * (arg1->unk10.unk08 - arg1->unk20.unk04);
    arg0->unk04 = k * (arg1->unk00.unk04 + arg1->unk10.unk00);
    arg0->unk08 = k * (arg1->unk00.unk08 + arg1->unk20.unk00);
    return arg0;
}

static RWrtquatUnk00 *QuatFromYDiagDomMatrix(RWrtquatUnk00 *arg0, RWbavectorUnk03 *arg1)
{
    float k = 1.0f + (arg1->unk10.unk04 - (arg1->unk20.unk08 + arg1->unk00.unk00));

#ifdef GW_PLATFORM_GCN
    k = _rwSqrt(k);
#endif
#ifdef GW_PLATFORM_PS2
    k = sqrtf(k);
#endif
    arg0->unk04 = 0.5f * k;
    k = 0.5f / k;
    arg0->unk0C = k * (arg1->unk20.unk00 - arg1->unk00.unk08);
    arg0->unk08 = k * (arg1->unk10.unk08 + arg1->unk20.unk04);
    arg0->unk00 = k * (arg1->unk10.unk00 + arg1->unk00.unk04);
    return arg0;
}

static RWrtquatUnk00 *QuatFromZDiagDomMatrix(RWrtquatUnk00 *arg0, RWbavectorUnk03 *arg1)
{
    float k = 1.0f + (arg1->unk20.unk08 - (arg1->unk00.unk00 + arg1->unk10.unk04));

#ifdef GW_PLATFORM_GCN
    k = _rwSqrt(k);
#endif
#ifdef GW_PLATFORM_PS2
    k = sqrtf(k);
#endif
    arg0->unk08 = 0.5f * k;
    k = 0.5f / k;
    arg0->unk0C = k * (arg1->unk00.unk04 - arg1->unk10.unk00);
    arg0->unk00 = k * (arg1->unk20.unk00 + arg1->unk00.unk08);
    arg0->unk04 = k * (arg1->unk20.unk04 + arg1->unk10.unk08);
    return arg0;
}

int RtQuatConvertFromMatrix(RWrtquatUnk00 *arg0, RWbavectorUnk03 *arg1)
{
    int valid = arg0 != 0 && arg1 != 0;
    float diag;
    RWCBQuatFromDiagDomMatrix pick;

    if (valid != 0) {
        diag = arg1->unk20.unk08 + (arg1->unk00.unk00 + arg1->unk10.unk04);
        if (diag > 0.0f) {
            QuatFromPositiveDiagMatrix(arg0, arg1, diag);
        } else {
            pick = (arg1->unk00.unk00 > arg1->unk10.unk04)
                       ? ((arg1->unk00.unk00 > arg1->unk20.unk08) ? QuatFromXDiagDomMatrix : QuatFromZDiagDomMatrix)
                       : ((arg1->unk10.unk04 > arg1->unk20.unk08) ? QuatFromYDiagDomMatrix : QuatFromZDiagDomMatrix);
            (*pick)(arg0, arg1);
        }
    }
    return valid;
}
