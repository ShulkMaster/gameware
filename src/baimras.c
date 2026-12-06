#include "gameware/baimras.h"
#include "gameware/badevice.h"

RWbaimageUnk00 *RwImageSetFromRaster(RWbaimageUnk00 *arg0, RWbarasterUnk00 *arg1)
{
    if (((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk18(arg0, arg1, 0) != 0) {
        if ((arg1->unk22 & 0x1) != 0) {
            arg0->unk00 = arg0->unk00 | 0x2;
        }
        return arg0;
    } else {
        return 0;
    }
}

RWbarasterUnk00 *RwRasterSetFromImage(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    if (((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk1C(arg0, arg1, 0) != 0) {
        if ((arg1->unk00 & 0x2) != 0) {
            arg0->unk22 = arg0->unk22 | 0x1;
        }
        return arg0;
    } else {
        return 0;
    }
}

RWbaimageUnk00 *RwImageFindRasterFormat(RWbaimageUnk00 *arg0, int arg1, int *arg2, int *arg3, int *arg4, int *arg5)
{
    RWbarasterUnk00 probe;

    if (((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk24(&probe, arg0, arg1) == 0) {
        return 0;
    }
    *arg5 = ((unsigned char)probe.unk23 << 8) | probe.unk20;
    *arg2 = probe.unk0C;
    *arg3 = probe.unk10;
    *arg4 = probe.unk14;
    return arg0;
}
