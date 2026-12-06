#include "gameware/baraster.h"
#include "gameware/badevice.h"
#include "gameware/bamemory.h"
#include "gameware/baresour.h"
#include "gameware/batkreg.h"
#include "gameware/version.h"

void *memset(void *arg0, int arg1, unsigned int arg2);

static RWbatkregUnk00 rasterTKList = {sizeof(RWbarasterUnk00), sizeof(RWbarasterUnk00)};
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static unsigned int _rwRasterFreeListBlockSize = 0x80;
static unsigned int _rwRasterFreeListPreallocBlocks = 1;
static RWbamemoryUnk00 _rwRasterFreeList;
#endif
static RWbarasterUnk01 rasterModule;

RWbarasterUnk00 *RwRasterUnlock(RWbarasterUnk00 *arg0)
{
    ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk40(0, arg0, 0);
    return arg0;
}

RWbarasterUnk00 *RwRasterUnlockPalette(RWbarasterUnk00 *arg0)
{
    RWCBDeviceTableEntry slot = ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk60;

    slot(0, arg0, 0);
    arg0->unk22 = arg0->unk22 & ~(0x10 | 0x8);
    return arg0;
}

int RwRasterDestroy(RWbarasterUnk00 *arg0)
{
    _rwPluginRegistryDeInitObject(&rasterTKList, arg0);
    ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk14(0, arg0, 0);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
        ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60, arg0);
    return 1;
}

int RwRasterRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int offset = _rwPluginRegistryAddPlugin(&rasterTKList, arg0, arg1, arg2, arg3, arg4);

    return offset;
}

unsigned short *RwRasterLockPalette(RWbarasterUnk00 *arg0, int arg1)
{
    unsigned short *colors;

    if (((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk5C(&colors, arg0, arg1) != 0) {
        return colors;
    } else {
        return 0;
    }
}

int RwRasterGetNumLevels(RWbarasterUnk00 *arg0)
{
    RWCBDeviceTableEntry slot;
    int count;

    if ((((unsigned char)arg0->unk23 << 8) & 0x8000) == 0) {
        return 1;
    }
    slot = ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk70;
    if (slot(&count, arg0, 0) != 0) {
        return count;
    } else {
        return -1;
    }
}

RWbarasterUnk00 *RwRasterShowRaster(RWbarasterUnk00 *arg0, void *arg1, int arg2)
{
    RWCBDeviceTableEntry slot = ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk50;

    _rwResourcesPurge();
    if (slot(arg0, arg1, arg2) != 0) {
        return arg0;
    } else {
        return 0;
    }
}

RWbarasterUnk00 *RwRasterSubRaster(RWbarasterUnk00 *arg0, RWbarasterUnk00 *arg1, RWbarasterUnk03 *arg2)
{
    if ((arg0->unk21 & 0x80) == 0) {
        return 0;
    }
    arg0->unk0C = arg2->unk08;
    arg0->unk10 = arg2->unk0C;
    arg0->unk1C = arg1->unk1C + (short)arg2->unk00;
    arg0->unk1E = arg1->unk1E + (short)arg2->unk04;
    if (((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk30(arg0, arg1, 0) != 0) {
        arg0->unk00 = arg1->unk00;
        return arg0;
    } else {
        return 0;
    }
}

RWbarasterUnk00 *RwRasterCreate(int arg0, int arg1, int arg2, int arg3)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbarasterUnk00 *made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60, 0x30407);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbarasterUnk00 *made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60);
#endif
    RWCBDeviceTableEntry slot;

    if (made != 0) {
        slot = ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk10;
        made->unk22 = 0;
        made->unk21 = 0;
        made->unk0C = arg0;
        made->unk10 = arg1;
        made->unk1C = 0;
        made->unk1E = 0;
        made->unk14 = arg2;
        made->unk00 = made;
        made->unk04 = 0;
        made->unk08 = 0;
        if (slot(0, made, arg3) == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
                ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60, made);
            return 0;
        } else {
            _rwPluginRegistryInitObject(&rasterTKList, made);
            return made;
        }
    } else {
        return 0;
    }
}

unsigned char *RwRasterLock(RWbarasterUnk00 *arg0, unsigned char arg1, int arg2)
{
    unsigned char *bits;

    if (((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk3C(&bits, arg0, arg2 + arg1 * 0x100) != 0) {
        return bits;
    } else {
        return 0;
    }
}

void *_rwRasterClose(void *arg0, int arg1, int arg2)
{
    if (((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60 != 0) {
        RwFreeListDestroy(((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60);
        ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60 = 0;
    }
    rasterModule.unk04 -= 1;
    return arg0;
}

void *_rwRasterOpen(void *arg0, int arg1, int arg2)
{
    rasterModule.unk00 = arg1;
    memset(&((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C, 0, sizeof(RWbarasterUnk00));
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C.unk0C = 0;
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C.unk10 = 0;
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C.unk14 = 0;
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C.unk21 = 0x80;
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C.unk04 = 0;
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C.unk08 = 0;
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C.unk20 = 0;
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk28 = 0;
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk00 =
        &((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk2C;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60 = RwFreeListCreateAndPreallocateSpace(
        rasterTKList.unk00, _rwRasterFreeListBlockSize, 4, _rwRasterFreeListPreallocBlocks, &_rwRasterFreeList,
        0x40407);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60 = RwFreeListCreate(rasterTKList.unk00, 0x14, 0);
#endif
    if (((RWbarasterUnk02 *)&RwEngineInstance[rasterModule.unk00])->unk60 == 0) {
        return 0;
    } else {
        rasterModule.unk04 += 1;
        return arg0;
    }
}
