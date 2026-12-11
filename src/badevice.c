#include "gameware/version.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/bavector.h"
#include "gameware/bacolor.h"
#include "gameware/bamatrix.h"
#include "gameware/baframe.h"
#include "gameware/bastream.h"
#include "gameware/bacamera.h"
#include "gameware/baimage.h"
#include "gameware/baraster.h"
#include "gameware/batextur.h"
#include "gameware/bapipe.h"
#include "gameware/rwgrp.h"
#include "gameware/baim3d.h"
#include "gameware/baresour.h"
#include "gameware/bafsys.h"
#include "gameware/rwstring.h"
#include "gameware/dldevice.h"

void *memcpy(void *arg0, const void *arg1, unsigned int arg2);

enum {
    stkEngineSize = 0x158
};

#ifdef GW_PLATFORM_GCN
static RWbatkregUnk00 engineTKList = {stkEngineSize, stkEngineSize};
static char staticGlobals[stkEngineSize];
char *RwEngineInstance;
#endif

#ifdef GW_PLATFORM_PS2
enum {
    stkEngineCapacity = 0x4000
};

static RWbatkregUnk00 engineTKList = {stkEngineSize, stkEngineSize, stkEngineCapacity};
char RwEngineInstance[stkEngineCapacity];
#endif

static unsigned int engineInstancesOpened;

static int CorePluginAttach(void)
{
    int offsets;

    offsets = 0;
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbaerrUnk01), 0x40F, _rwErrorOpen, _rwErrorClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbavectorUnk01), 0x401, _rwVectorOpen, _rwVectorClose);
    offsets = offsets | RwEngineRegisterPlugin(0, 0x40D, _rwColorOpen, _rwColorClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbamatrixUnk02), 0x402, _rwMatrixOpen, _rwMatrixClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbaframeUnk03), 0x403, _rwFrameOpen, _rwFrameClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbastreamUnk01), 0x404, _rwStreamModuleOpen,
                                               _rwStreamModuleClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbacameraUnk01), 0x405, _rwCameraOpen, _rwCameraClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbaimageUnk04), 0x406, _rwImageOpen, _rwImageClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbarasterUnk02), 0x407, _rwRasterOpen, _rwRasterClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbatexturUnk02), 0x408, _rwTextureOpen, _rwTextureClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWp2coreUnk00), 0x409, _rwRenderPipelineOpen,
                                               _rwRenderPipelineClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbamemoryUnk00 *), 0x412, _rwChunkGroupOpen, _rwChunkGroupClose);
    offsets = offsets | _rwPipeAttach();
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbaim3dUnk04), 0x40A, _rwIm3DOpen, _rwIm3DClose);
    offsets = offsets | RwEngineRegisterPlugin(sizeof(RWbaresourUnk02), 0x40B, _rwResourcesOpen, _rwResourcesClose);
    if (0 <= offsets) {
        return 1;
    }
    return 0;
}

static void *MallocWrapper(RWbamemoryUnk00 *arg0, unsigned int arg1)
{
    return ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0->unk00, arg1);
}

static RWbamemoryUnk00 *FreeWrapper(RWbamemoryUnk00 *arg0, void *arg1)
{
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg1);
    return arg0;
}

static int EngineOpen(RWbadeviceUnk07 *arg0, void *arg1)
{
#ifdef GW_PLATFORM_GCN
    char *spare;
    RWbaerrUnk01 fault;

    RwEngineInstance =
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(engineTKList.unk00, 0x40000);
    if (RwEngineInstance != 0) {
        spare = RwEngineInstance;
        memcpy(RwEngineInstance, staticGlobals, stkEngineSize);
        _rwDeviceSystemRequest(arg0, 4, &((RWbadeviceUnk05 *)RwEngineInstance)->unk10,
                               &RwEngineInstance[stkEngineMemory], 0);
        if (_rwDeviceSystemRequest(arg0, 0, 0, arg1, 0) != 0) {
            _rwDeviceSystemRequest(arg0, 0xB, &RwEngineInstance[stkDeviceTable], 0, 0x1D);
            engineInstancesOpened = engineInstancesOpened + 1;
            return 1;
        }
        RwEngineInstance = staticGlobals;
        memcpy(RwEngineInstance, spare, stkEngineSize);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(spare);
        spare = 0;
        return 0;
    }
    RwEngineInstance = staticGlobals;
    fault.unk00 = 1;
    fault.unk04 = _rwerror(0x80000013, engineTKList.unk00);
    RwErrorSet(&fault);
    return 0;
#endif
#ifdef GW_PLATFORM_PS2
    _rwDeviceSystemRequest(arg0, 4, &((RWbadeviceUnk05 *)RwEngineInstance)->unk10,
                           &RwEngineInstance[stkEngineMemory], 0);
    if (_rwDeviceSystemRequest(arg0, 0, 0, arg1, 0) != 0) {
        _rwDeviceSystemRequest(arg0, 0xB, &RwEngineInstance[stkDeviceTable], 0, 0x1D);
        engineInstancesOpened = engineInstancesOpened + 1;
        return 1;
    }
    return 0;
#endif
}

int _rwDeviceSystemRequest(RWbadeviceUnk07 *arg0, int arg1, void *arg2, void *arg3, int arg4)
{
    int handled;
    char *label;
    RWbaerrUnk01 fault;

    handled = arg0->unk04(arg1, arg2, arg3, arg4);
    if (handled == 0) {
        switch (arg1) {
        case 0x11:
        case 0x12:
            handled = 1;
            break;
        case 0xD:
            *(int *)arg2 = 1;
            handled = 1;
            break;
        case 0xE:
            handled = arg4 == 0;
            if (handled != 0) {
                label = arg2;
                ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk08(label, "Only rendering sub system");
            }
            break;
        case 0xF:
            *(int *)arg2 = 0;
            handled = 1;
            break;
        case 0x10:
            handled = arg4 == 0;
            break;
        }
    }
    if (handled == 0) {
        fault.unk00 = 1;
        fault.unk04 = _rwerror(0x18, arg1);
        RwErrorSet(&fault);
    }
    return handled;
}

unsigned int _rwGetNumEngineInstances(void)
{
    return engineInstancesOpened;
}

int RwEngineGetVersion(void)
{
    return GW_RW_VERSION;
}

int RwEngineRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3)
{
    int placed = _rwPluginRegistryAddPlugin(&engineTKList, arg0, arg1, arg2, arg3, 0);

    return placed;
}

int RwEngineGetPluginOffset(unsigned int arg0)
{
    int found = _rwPluginRegistryGetPluginOffset(&engineTKList, arg0);

    return found;
}

void *RwEngineGetVideoModeInfo(void *arg0, int arg1)
{
    if (_rwDeviceSystemRequest(&((RWbadeviceUnk05 *)RwEngineInstance)->unk10, 6, arg0, 0, arg1) == 0) {
        arg0 = 0;
    }
    return arg0;
}

int RwEngineGetCurrentVideoMode(void)
{
    int mode;

    if (_rwDeviceSystemRequest(&((RWbadeviceUnk05 *)RwEngineInstance)->unk10, 0xA, &mode, 0, 0) != 0) {
        return mode;
    }
    return -1;
}

int RwEngineStart(void)
{
    RWbadeviceUnk07 *driver;

    driver = &((RWbadeviceUnk05 *)RwEngineInstance)->unk10;
    if (_rwDeviceSystemRequest(driver, 2, 0, 0, 0) != 0) {
        if (_rwPluginRegistryInitObject(&engineTKList, RwEngineInstance) != 0) {
            RwImageSetGamma(((RWbadeviceUnk05 *)RwEngineInstance)->unk10.unk00);
            _rwDeviceSystemRequest(driver, 0x11, 0, 0, 0);
            ((RWbadeviceUnk05 *)RwEngineInstance)->unk150.unk00 = 3;
            return 1;
        }
        _rwDeviceSystemRequest(driver, 3, 0, 0, 0);
    }
    return 0;
}

int RwEngineClose(void)
{
    int closed;
    RWbadeviceUnk07 *driver;

    closed = 0;
    driver = 0;
    driver = &((RWbadeviceUnk05 *)RwEngineInstance)->unk10;
    closed = _rwDeviceSystemRequest(driver, 1, 0, 0, 0);
    if (closed != 0) {
#ifdef GW_PLATFORM_GCN
        char *spare;

        spare = 0;
        spare = RwEngineInstance;
        RwEngineInstance = staticGlobals;
        memcpy(RwEngineInstance, spare, stkEngineSize);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(spare);
        spare = 0;
#endif
        engineInstancesOpened = engineInstancesOpened - 1;
        ((RWbadeviceUnk05 *)RwEngineInstance)->unk150.unk00 = 1;
    }
    return closed;
}

int RwEngineOpen(void *arg0)
{
    int ready;
    RWbadeviceUnk07 *driver;
    RWbaerrUnk01 nullFault;
    RWbaerrUnk01 phaseFault;

#ifdef GW_PLATFORM_GCN
    if (RwEngineInstance == 0) {
        RwEngineInstance = staticGlobals;
    }
#endif
    ready = ((RWbadeviceUnk05 *)RwEngineInstance)->unk150.unk00 == 1;
    if (ready != 0) {
        ready = 0 != arg0;
        if (ready != 0) {
            driver = _rwDeviceGetHandle();
            ready = 0 != driver;
            if (ready != 0) {
                ready = EngineOpen(driver, arg0);
                if (ready != 0) {
                    ((RWbadeviceUnk05 *)RwEngineInstance)->unk150.unk00 = 2;
                }
            }
        } else {
            nullFault.unk00 = 1;
            nullFault.unk04 = _rwerror(0x80000016);
            RwErrorSet(&nullFault);
        }
    } else {
        phaseFault.unk00 = 1;
        phaseFault.unk04 = _rwerror(0x80000001);
        RwErrorSet(&phaseFault);
    }
    return ready;
}

int RwEngineTerm(void)
{
    int idle;

    idle = engineInstancesOpened == 0;
    if (idle != 0) {
        _rwPluginRegistryClose();
        _rwFileSystemClose();
        _rwMemoryClose();
        ((RWbadeviceUnk05 *)RwEngineInstance)->unk150.unk00 = 0;
    }
    return idle;
}

int RwEngineInit(RWbamemoryUnk02 *arg0, unsigned int arg1, unsigned int arg2)
{
    int ok;

    ok = 0;
#ifdef GW_PLATFORM_GCN
    RwEngineInstance = staticGlobals;
#endif
    if ((arg1 & 1) != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10 = MallocWrapper;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14 = FreeWrapper;
        _rwFreeListEnable(0);
    } else {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10 = _rwFreeListAllocReal;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14 = _rwFreeListFreeReal;
        _rwFreeListEnable(1);
    }
    ((RWbadeviceUnk05 *)RwEngineInstance)->unk150.unk04 = arg2;
    if (((RWbadeviceUnk05 *)RwEngineInstance)->unk150.unk00 == 0) {
        ok = _rwStringOpen();
        if (ok != 0) {
            ok = _rwMemoryOpen(arg0);
            if (ok != 0) {
                ok = _rwFileSystemOpen();
                if (ok != 0) {
                    ok = _rwPluginRegistryOpen();
                    if (ok != 0) {
                        ok = CorePluginAttach();
                        if (ok != 0) {
                            ok = _rwDeviceRegisterPlugin();
                            if (ok != 0) {
                                ((RWbadeviceUnk05 *)RwEngineInstance)->unk150.unk00 = 1;
                                return ok;
                            }
                        }
                        _rwPluginRegistryClose();
                    }
                    _rwFileSystemClose();
                }
                _rwMemoryClose();
            }
            _rwStringClose();
        }
    }
    return ok;
}
