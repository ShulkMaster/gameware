#include "gameware/version.h"
#include "gameware/basync.h"
#include "gameware/badevice.h"
#include "gameware/bamatrix.h"
#include "gameware/batypehf.h"

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
static void *SyncObject(void *arg0, void *arg1)
{
    ((RWbatypehfUnk00 *)arg0)->unk10(arg0);
    return arg0;
}
#endif

static void FrameSyncHierarchyRecurse(RWbaframeUnk00 *arg0, int arg1)
{
    int seen;

    for (; arg0 != 0; arg0 = arg0->unk9C) {
        seen = arg1 | ((RWbaframeUnk00 *)arg0)->unk03;
        if ((seen & 4) != 0) {
            if ((((RWbaframeUnk00 *)arg0)->unk03 & 0x20) != 0) {
                arg0->unk50 = arg0->unk10;
                RwV3dTransformPoints(&arg0->unk50.unk30, &arg0->unk10.unk30, 1, &arg0->unk04->unk50);
                RwMatrixUpdate(&arg0->unk50);
            } else {
                RwMatrixMultiply(&arg0->unk50, &arg0->unk10, &arg0->unk04->unk50);
            }
        }
        if (arg0->unk90.unk00 != &arg0->unk90) {
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            RwFrameForAllObjects(arg0, SyncObject, 0);
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            RWbamemoryUnk01 *node = arg0->unk90.unk00;
            RWbamemoryUnk01 *head = &arg0->unk90;
            void *holder;

            for (; node != head; node = node->unk00) {
                holder = (unsigned char *)node - GW_OFFSETOF(RWbatypehfUnk00, unk08);
                ((RWbatypehfUnk00 *)holder)->unk10(holder);
            }
#endif
        }
        arg0->unk03 = ((RWbaframeUnk00 *)arg0)->unk03 & ~0xC;
        FrameSyncHierarchyRecurse(arg0->unk98, seen);
    }
}

static void FrameSyncHierarchyRecurseNoLTM(RWbaframeUnk00 *arg0)
{
    for (; arg0 != 0; arg0 = arg0->unk9C) {
        if (arg0->unk90.unk00 != &arg0->unk90) {
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            RwFrameForAllObjects(arg0, SyncObject, 0);
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            RWbamemoryUnk01 *node = arg0->unk90.unk00;
            RWbamemoryUnk01 *head = &arg0->unk90;
            void *holder;

            for (; node != head; node = node->unk00) {
                holder = (unsigned char *)node - GW_OFFSETOF(RWbatypehfUnk00, unk08);
                ((RWbatypehfUnk00 *)holder)->unk10(holder);
            }
#endif
        }
        arg0->unk03 = arg0->unk03 & ~8;
        FrameSyncHierarchyRecurseNoLTM(arg0->unk98);
    }
}

static void FrameSyncHierarchy(RWbaframeUnk00 *arg0)
{
    int bits;

    bits = arg0->unk03;
    if ((bits & 1) != 0) {
        if ((bits & 4) != 0) {
            arg0->unk50 = arg0->unk10;
        }
        if (arg0->unk90.unk00 != &arg0->unk90) {
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            RwFrameForAllObjects(arg0, SyncObject, 0);
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            RWbamemoryUnk01 *node = arg0->unk90.unk00;
            RWbamemoryUnk01 *head = &arg0->unk90;
            void *holder;

            for (; node != head; node = node->unk00) {
                holder = (unsigned char *)node - GW_OFFSETOF(RWbatypehfUnk00, unk08);
                ((RWbatypehfUnk00 *)holder)->unk10(holder);
            }
#endif
        }
        FrameSyncHierarchyRecurse(arg0->unk98, bits & 4);
    } else {
        if (arg0->unk90.unk00 != &arg0->unk90) {
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            RwFrameForAllObjects(arg0, SyncObject, 0);
#endif
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            RWbamemoryUnk01 *node = arg0->unk90.unk00;
            RWbamemoryUnk01 *head = &arg0->unk90;
            void *holder;

            for (; node != head; node = node->unk00) {
                holder = (unsigned char *)node - GW_OFFSETOF(RWbatypehfUnk00, unk08);
                ((RWbatypehfUnk00 *)holder)->unk10(holder);
            }
#endif
        }
        FrameSyncHierarchyRecurseNoLTM(arg0->unk98);
    }
    arg0->unk03 = bits & ~0xF;
}

int _rwFrameSyncDirty(void)
{
    RWbamemoryUnk01 *node;
    RWbamemoryUnk01 *head;
    RWbaframeUnk00 *root;
    RWbamemoryUnk01 *empty;

    node = ((RWbadeviceUnk05 *)RwEngineInstance)->unkBC.unk00;
    head = &((RWbadeviceUnk05 *)RwEngineInstance)->unkBC;
    for (; node != head; node = node->unk00) {
        root = (RWbaframeUnk00 *)((unsigned char *)node - GW_OFFSETOF(RWbaframeUnk00, unk08));
        FrameSyncHierarchy(root);
    }
    ((RWbadeviceUnk05 *)RwEngineInstance)->unkBC.unk00 = &((RWbadeviceUnk05 *)RwEngineInstance)->unkBC;
    empty = &((RWbadeviceUnk05 *)RwEngineInstance)->unkBC;
    ((RWbadeviceUnk05 *)RwEngineInstance)->unkBC.unk04 = empty;
    return 1;
}

static void FrameSyncHierarchyLTMRecurse(RWbaframeUnk00 *arg0, int arg1)
{
    int seen;

    for (; arg0 != 0; arg0 = arg0->unk9C) {
        seen = arg1 | ((RWbaframeUnk00 *)arg0)->unk03;
        if ((seen & 4) != 0) {
            if ((((RWbaframeUnk00 *)arg0)->unk03 & 0x20) != 0) {
                arg0->unk50 = arg0->unk10;
                RwV3dTransformPoints(&arg0->unk50.unk30, &arg0->unk10.unk30, 1, &arg0->unk04->unk50);
                RwMatrixUpdate(&arg0->unk50);
            } else {
                RwMatrixMultiply(&arg0->unk50, &arg0->unk10, &arg0->unk04->unk50);
            }
            arg0->unk03 = ((RWbaframeUnk00 *)arg0)->unk03 & ~4;
        }
        FrameSyncHierarchyLTMRecurse(arg0->unk98, seen);
    }
}

void _rwFrameSyncHierarchyLTM(RWbaframeUnk00 *arg0)
{
    int bits;

    bits = arg0->unk03;
    if ((bits & 4) != 0) {
        arg0->unk50 = arg0->unk10;
    }
    FrameSyncHierarchyLTMRecurse(arg0->unk98, bits);
    arg0->unk03 = bits & ~5;
}
