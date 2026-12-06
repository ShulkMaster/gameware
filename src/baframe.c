#include "gameware/baframe.h"
#include "gameware/badevice.h"
#include "gameware/bamatrix.h"
#include "gameware/basync.h"
#include "gameware/version.h"

static RWbaframeUnk02 frameModule;
RWbatkregUnk00 frameTKList = {0xA4, 0xA4};
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static unsigned int _rwFrameFreeListBlockSize = 0x32;
static unsigned int _rwFrameFreeListPreallocBlocks = 1;
#endif

#ifdef GW_PLATFORM_GCN
enum {
    stkFreeListAlign = 4
};
#endif

#ifdef GW_PLATFORM_PS2
enum {
    stkFreeListAlign = 16
};
#endif

void *_rwFrameOpen(void *arg0, int arg1, int arg2)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    static RWbamemoryUnk00 frameFreeList;
#endif
    RWbaframeUnk01 *tail;

    frameModule.unk00 = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00 =
        RwFreeListCreateAndPreallocateSpace(frameTKList.unk00, _rwFrameFreeListBlockSize, stkFreeListAlign,
                                            _rwFrameFreeListPreallocBlocks, &frameFreeList, 0x4000E);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00 =
        RwFreeListCreate(frameTKList.unk00, 0x32, stkFreeListAlign);
#endif
    if (((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00 == 0) {
        return 0;
    }
    ((RWbadeviceUnk04 *)RwEngineInstance)->unkBC.unk00 = &((RWbadeviceUnk04 *)RwEngineInstance)->unkBC;
    tail = &((RWbadeviceUnk04 *)RwEngineInstance)->unkBC;
    ((RWbadeviceUnk04 *)RwEngineInstance)->unkBC.unk04 = tail;
    frameModule.unk04 += 1;
    return arg0;
}

void *_rwFrameClose(void *arg0, int arg1, int arg2)
{
    if (((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00 != 0) {
        RwFreeListDestroy(((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00);
        ((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00 = 0;
    }
    frameModule.unk04 -= 1;
    return arg0;
}

static void rwSetHierarchyRoot(RWbaframeUnk00 *arg0, RWbaframeUnk00 *arg1)
{
    arg0->unkA0 = arg1;
    for (arg0 = arg0->unk98; arg0 != 0; arg0 = arg0->unk9C) {
        rwSetHierarchyRoot(arg0, arg1);
    }
}

int RwFrameDirty(RWbaframeUnk00 *arg0)
{
    int pending;

    arg0 = arg0->unkA0;
    pending = arg0->unk03 & 3;
    return pending;
}

void _rwFrameInit(RWbaframeUnk00 *arg0)
{
    RWbaframeUnk01 *tail;

    arg0->unk00[0] = 0;
    arg0->unk00[1] = 0;
    arg0->unk00[2] = 0;
    arg0->unk03 = 0;
    arg0->unk04 = 0;
    arg0->unk90.unk00 = &arg0->unk90;
    tail = &arg0->unk90;
    arg0->unk90.unk04 = tail;
    arg0->unk10.unk0C = 3;
    arg0->unk10.unk00.unk00 = arg0->unk10.unk10.unk04 = arg0->unk10.unk20.unk08 = 1.0f;
    arg0->unk10.unk00.unk04 = arg0->unk10.unk00.unk08 = arg0->unk10.unk10.unk00 = 0.0f;
    arg0->unk10.unk10.unk08 = arg0->unk10.unk20.unk00 = arg0->unk10.unk20.unk04 = 0.0f;
    arg0->unk10.unk30.unk00 = arg0->unk10.unk30.unk04 = arg0->unk10.unk30.unk08 = 0.0f;
    arg0->unk10.unk0C = arg0->unk10.unk0C | 0x20003;
    arg0->unk50.unk0C = 3;
    arg0->unk50.unk00.unk00 = arg0->unk50.unk10.unk04 = arg0->unk50.unk20.unk08 = 1.0f;
    arg0->unk50.unk00.unk04 = arg0->unk50.unk00.unk08 = arg0->unk50.unk10.unk00 = 0.0f;
    arg0->unk50.unk10.unk08 = arg0->unk50.unk20.unk00 = arg0->unk50.unk20.unk04 = 0.0f;
    arg0->unk50.unk30.unk00 = arg0->unk50.unk30.unk04 = arg0->unk50.unk30.unk08 = 0.0f;
    arg0->unk50.unk0C = arg0->unk50.unk0C | 0x20003;
    arg0->unk98 = 0;
    arg0->unk9C = 0;
    arg0->unkA0 = arg0;
    _rwPluginRegistryInitObject(&frameTKList, arg0);
}

RWbaframeUnk00 *RwFrameCreate(void)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWbaframeUnk00 *made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00, 0x3000E);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbaframeUnk00 *made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00);
#endif

    if (made == 0) {
        return 0;
    }
    _rwFrameInit(made);
    return made;
}

void _rwFrameDeInit(RWbaframeUnk00 *arg0)
{
    RWbaframeUnk00 *kid;
    RWbaframeUnk00 *above;
    RWbaframeUnk01 *before;

    _rwPluginRegistryDeInitObject(&frameTKList, arg0);
    above = arg0->unk04;
    if (above != 0) {
        RwFrameRemoveChild(arg0);
    }
    if ((arg0->unk03 & 3) != 0) {
        arg0->unk08.unk04->unk00 = arg0->unk08.unk00;
        before = arg0->unk08.unk04;
        arg0->unk08.unk00->unk04 = before;
    }
    for (kid = arg0->unk98; kid != 0; kid = kid->unk9C) {
        kid->unk04 = 0;
    }
}

int RwFrameDestroy(RWbaframeUnk00 *arg0)
{
    _rwFrameDeInit(arg0);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
        ((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00, arg0);
    return 1;
}

static void FrameDestroyRecurseDeInitLeaf(RWbaframeUnk00 *arg0)
{
    RWbaframeUnk01 *before;

    _rwPluginRegistryDeInitObject(&frameTKList, arg0);
    if ((arg0->unk03 & 3) != 0) {
        arg0->unk08.unk04->unk00 = arg0->unk08.unk00;
        before = arg0->unk08.unk04;
        arg0->unk08.unk00->unk04 = before;
    }
}

static void rwFrameDestroyRecurseDestroyLeaf(RWbaframeUnk00 *arg0)
{
    FrameDestroyRecurseDeInitLeaf(arg0);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
        ((RWbaframeUnk03 *)&RwEngineInstance[frameModule.unk00])->unk00, arg0);
}

static void rwFrameDestroyRecurse(RWbaframeUnk00 *arg0)
{
    RWbaframeUnk00 *kid;
    RWbaframeUnk00 *after;

    if (arg0 == 0) {
        return;
    }
    for (kid = arg0->unk98; kid != 0; kid = after) {
        after = kid->unk9C;
        rwFrameDestroyRecurse(kid);
    }
    rwFrameDestroyRecurseDestroyLeaf(arg0);
}

int RwFrameDestroyHierarchy(RWbaframeUnk00 *arg0)
{
    rwFrameDestroyRecurse(arg0);
    return 1;
}

RWbaframeUnk00 *RwFrameUpdateObjects(RWbaframeUnk00 *arg0)
{
    unsigned int state = arg0->unkA0->unk03;
    RWbaframeUnk01 *link;

    if ((state & 3) == 0) {
        arg0->unkA0->unk08.unk00 = ((RWbadeviceUnk04 *)RwEngineInstance)->unkBC.unk00;
        arg0->unkA0->unk08.unk04 = &((RWbadeviceUnk04 *)RwEngineInstance)->unkBC;
        ((RWbadeviceUnk04 *)RwEngineInstance)->unkBC.unk00->unk04 = &arg0->unkA0->unk08;
        link = &arg0->unkA0->unk08;
        ((RWbadeviceUnk04 *)RwEngineInstance)->unkBC.unk00 = link;
    }
    arg0->unkA0->unk03 = state | 3;
    arg0->unk03 = ((RWbaframeUnk00 *)arg0)->unk03 | 0xC;
    return arg0;
}

RWbavectorUnk03 *RwFrameGetLTM(RWbaframeUnk00 *arg0)
{
    if ((arg0->unkA0->unk03 & 1) != 0) {
        _rwFrameSyncHierarchyLTM(arg0->unkA0);
    }
    return &arg0->unk50;
}

RWbaframeUnk00 *RwFrameGetRoot(RWbaframeUnk00 *arg0)
{
    return arg0->unkA0;
}

RWbaframeUnk00 *RwFrameAddChildNoUpdate(RWbaframeUnk00 *arg0, RWbaframeUnk00 *arg1)
{
    if (arg1->unk04 != 0) {
        RwFrameRemoveChild(arg1);
    }
    arg1->unk9C = arg0->unk98;
    (arg0->unk98 = arg1)->unk04 = arg0;
    rwSetHierarchyRoot(arg1, arg0->unkA0);
    return arg0;
}

RWbaframeUnk00 *RwFrameAddChild(RWbaframeUnk00 *arg0, RWbaframeUnk00 *arg1)
{
    RWbaframeUnk01 *before;

    if (arg1->unk04 != 0) {
        RwFrameRemoveChild(arg1);
    }
    arg1->unk9C = arg0->unk98;
    (arg0->unk98 = arg1)->unk04 = arg0;
    rwSetHierarchyRoot(arg1, arg0->unkA0);
    if ((((RWbaframeUnk00 *)arg1)->unk03 & 3) != 0) {
        arg1->unk08.unk04->unk00 = arg1->unk08.unk00;
        before = arg1->unk08.unk04;
        arg1->unk08.unk00->unk04 = before;
        arg1->unk03 = ((RWbaframeUnk00 *)arg1)->unk03 & ~3;
    }
    RwFrameUpdateObjects(arg1);
    return arg0;
}

RWbaframeUnk00 *RwFrameRemoveChild(RWbaframeUnk00 *arg0)
{
    RWbaframeUnk00 *prior = arg0->unk04->unk98;

    if (prior == arg0) {
        arg0->unk04->unk98 = arg0->unk9C;
    } else {
        while (prior->unk9C != arg0) {
            prior = prior->unk9C;
        }
        prior->unk9C = arg0->unk9C;
    }
    arg0->unk04 = 0;
    arg0->unk9C = 0;
    rwSetHierarchyRoot(arg0, arg0);
    RwFrameUpdateObjects(arg0);
    return arg0;
}

RWbaframeUnk00 *RwFrameForAllChildren(RWbaframeUnk00 *arg0, RWCBFrameChild arg1, void *arg2)
{
    RWbaframeUnk00 *kid;
    RWbaframeUnk00 *after;

    for (kid = arg0->unk98; kid != 0; kid = after) {
        after = kid->unk9C;
        if (arg1(kid, arg2) == 0) {
            return arg0;
        }
    }
    return arg0;
}

RWbaframeUnk00 *RwFrameTranslate(RWbaframeUnk00 *arg0, RWbavectorUnk02 *arg1, int arg2)
{
    RwMatrixTranslate(&arg0->unk10, arg1, arg2);
    RwFrameUpdateObjects(arg0);
    return arg0;
}

RWbaframeUnk00 *RwFrameScale(RWbaframeUnk00 *arg0, RWbavectorUnk02 *arg1, int arg2)
{
    RwMatrixScale(&arg0->unk10, arg1, arg2);
    RwFrameUpdateObjects(arg0);
    return arg0;
}

RWbaframeUnk00 *RwFrameTransform(RWbaframeUnk00 *arg0, RWbavectorUnk03 *arg1, int arg2)
{
    RwMatrixTransform(&arg0->unk10, arg1, arg2);
    RwFrameUpdateObjects(arg0);
    return arg0;
}

RWbaframeUnk00 *RwFrameRotate(RWbaframeUnk00 *arg0, RWbavectorUnk02 *arg1, float arg2, int arg3)
{
    RwMatrixRotate(&arg0->unk10, arg1, arg2, arg3);
    RwFrameUpdateObjects(arg0);
    return arg0;
}

RWbaframeUnk00 *RwFrameSetIdentity(RWbaframeUnk00 *arg0)
{
    arg0->unk10.unk00.unk00 = arg0->unk10.unk10.unk04 = arg0->unk10.unk20.unk08 = 1.0f;
    arg0->unk10.unk00.unk04 = arg0->unk10.unk00.unk08 = arg0->unk10.unk10.unk00 = 0.0f;
    arg0->unk10.unk10.unk08 = arg0->unk10.unk20.unk00 = arg0->unk10.unk20.unk04 = 0.0f;
    arg0->unk10.unk30.unk00 = arg0->unk10.unk30.unk04 = arg0->unk10.unk30.unk08 = 0.0f;
    arg0->unk10.unk0C = arg0->unk10.unk0C | 0x20003;
    RwFrameUpdateObjects(arg0);
    return arg0;
}

RWbaframeUnk00 *RwFrameOrthoNormalize(RWbaframeUnk00 *arg0)
{
    RwMatrixOrthoNormalize(&arg0->unk10, &arg0->unk10);
    RwFrameUpdateObjects(arg0);
    return arg0;
}

RWbaframeUnk00 *RwFrameForAllObjects(RWbaframeUnk00 *arg0, RWCBFrameObject arg1, void *arg2)
{
    RWbaframeUnk01 *node;
    RWbaframeUnk01 *after;
    RWbaframeUnk01 *head;
    void *holder;

    node = arg0->unk90.unk00;
    head = &arg0->unk90;
    for (; node != head; node = after) {
        after = node->unk00;
        holder = (unsigned char *)node - 8;
        if (arg1(holder, arg2) == 0) {
            return arg0;
        }
    }
    return arg0;
}

int RwFrameRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                          RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int offset = _rwPluginRegistryAddPlugin(&frameTKList, arg0, arg1, arg2, arg3, arg4);

    return offset;
}
