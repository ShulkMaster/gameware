#include "gameware/batkreg.h"
#include "gameware/badevice.h"
#include "gameware/bamemory.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

static RWbamemoryUnk00 *toolkitRegEntries;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static unsigned int numRegToolkits;
static RWbatkregUnk00 **toolkitNonFLRegList;
static unsigned int _rwPluginRegFreeListBlockSize = 0x40;
static unsigned int _rwPluginRegListPreallocBlocks = 1;
static RWbamemoryUnk00 toolkitRegEntriesSpace;
#endif

int _rwPluginRegistryOpen(void)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    toolkitRegEntries = RwFreeListCreateAndPreallocateSpace(sizeof(RWbatkregUnk01), _rwPluginRegFreeListBlockSize, 4,
                                                            _rwPluginRegListPreallocBlocks, &toolkitRegEntriesSpace,
                                                            0x40000);
    if (toolkitRegEntries == 0) {
        return 0;
    }
    numRegToolkits = 0;
    return 1;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    toolkitRegEntries = RwFreeListCreate(sizeof(RWbatkregUnk01), 20, 0);
    return toolkitRegEntries != 0;
#endif
}

static void rwDestroyEntry(void *arg0, void *arg1)
{
    RWbatkregUnk01 *node = arg0;

    if (node->unk38->unk10 != 0) {
        node->unk38->unk00 = node->unk38->unk04;
        node->unk38->unk10 = 0;
        node->unk38->unk14 = 0;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(arg1, node);
}

int _rwPluginRegistryClose(void)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned int slot;
    RWbatkregUnk01 *after;
    RWbatkregUnk00 *owner;
    RWbatkregUnk01 *node;
#endif

    if (toolkitRegEntries != 0) {
        RwFreeListForAllUsed(toolkitRegEntries, rwDestroyEntry, toolkitRegEntries);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        if (((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10 != _rwFreeListAllocReal) {
            for (slot = 0; slot < numRegToolkits; slot++) {
                node = toolkitNonFLRegList[slot]->unk10;
                owner = 0;
                if (node != 0) {
                    owner = node->unk38;
                }
                for (; node != 0; node = after) {
                    after = node->unk30;
                    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(0, node);
                }
                if (owner != 0) {
                    if (owner->unk10 != 0) {
                        owner->unk00 = owner->unk04;
                        owner->unk10 = 0;
                        owner->unk14 = 0;
                    }
                }
            }
            if (toolkitNonFLRegList != 0) {
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(toolkitNonFLRegList);
                toolkitNonFLRegList = 0;
            }
        }
#endif
        RwFreeListDestroy(toolkitRegEntries);
        toolkitRegEntries = 0;
    }
    return 1;
}

static void *PluginDefaultConstructor(void *arg0, int arg1, int arg2)
{
    return arg0;
}

static void *PluginDefaultDestructor(void *arg0, int arg1, int arg2)
{
    return arg0;
}

static void *PluginDefaultCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    return arg0;
}

int _rwPluginRegistryGetPluginOffset(RWbatkregUnk00 *arg0, unsigned int arg1)
{
    RWbatkregUnk01 *node;

    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk08 == arg1) {
            return node->unk00;
        }
    }
    return -1;
}

int _rwPluginRegistryAddPlugin(RWbatkregUnk00 *arg0, int arg1, unsigned int arg2, RWCBPluginDefaultConstructor arg3,
                               RWCBPluginDefaultDestructor arg4, RWCBPluginDefaultCopy arg5)
{
    int end;
    RWbatkregUnk01 *node;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned int slot;
    RWbatkregUnk00 **grown;
    unsigned int copied;
#endif

    if (toolkitRegEntries == 0) {
        return -1;
    }
    if (_rwGetNumEngineInstances() != 0) {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000017);
        RwErrorSet(&err);
        return -1;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    if (((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10 != _rwFreeListAllocReal) {
        for (slot = 0; slot < numRegToolkits; slot++) {
            if (arg0 == toolkitNonFLRegList[slot]) {
                break;
            }
        }
        if (numRegToolkits == slot) {
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(
                (numRegToolkits + 1) * sizeof(RWbatkregUnk00 *), 0x40000);
            copied = 0;
            if (toolkitNonFLRegList != 0) {
                while (copied < numRegToolkits) {
                    grown[copied] = toolkitNonFLRegList[copied];
                    copied++;
                }
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(toolkitNonFLRegList);
                toolkitNonFLRegList = 0;
            }
            grown[copied] = arg0;
            numRegToolkits++;
            toolkitNonFLRegList = grown;
        }
    }
#endif
    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk08 == arg2) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000017);
            RwErrorSet(&err);
#endif
            return node->unk00;
        }
    }
    end = arg0->unk00 + ((arg1 + 3) & ~3);
    if (arg0->unk08 != 0) {
        if (end > arg0->unk08) {
            return -1;
        }
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    node = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(toolkitRegEntries, 0x40000);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    node = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(toolkitRegEntries);
#endif
    if (node != 0) {
        node->unk00 = arg0->unk00;
        arg0->unk00 = end;
        node->unk04 = arg1;
        node->unk08 = arg2;
        node->unk0C = 0;
        node->unk10 = 0;
        node->unk14 = 0;
        node->unk18 = 0;
        node->unk1C = 0;
        node->unk20 = arg3 != 0 ? arg3 : PluginDefaultConstructor;
        node->unk24 = arg4 != 0 ? arg4 : PluginDefaultDestructor;
        node->unk28 = arg5 != 0 ? arg5 : PluginDefaultCopy;
        node->unk2C = 0;
        node->unk30 = 0;
        node->unk34 = 0;
        node->unk38 = arg0;
        if (arg0->unk10 == 0) {
            arg0->unk10 = node;
            arg0->unk14 = node;
        } else {
            arg0->unk14->unk30 = node;
            node->unk34 = arg0->unk14;
            arg0->unk14 = node;
        }
        return node->unk00;
    }
    return -1;
}

RWbatkregUnk00 *_rwPluginRegistryInitObject(RWbatkregUnk00 *arg0, void *arg1)
{
    RWbatkregUnk01 *node;

    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk20(arg1, node->unk00, node->unk04) != 0) {
            continue;
        }
        for (node = node->unk34; node != 0; node = node->unk34) {
            node->unk24(arg1, node->unk00, node->unk04);
        }
        return 0;
    }
    return arg0;
}

RWbatkregUnk00 *_rwPluginRegistryDeInitObject(RWbatkregUnk00 *arg0, void *arg1)
{
    RWbatkregUnk01 *node;
    RWCBPluginDefaultDestructor fini;
    int at;
    int len;

    node = arg0->unk14;
    while (node != 0) {
        fini = node->unk24;
        at = node->unk00;
        len = node->unk04;
        fini(arg1, at, len);
        node = node->unk34;
    }
    return arg0;
}
