#include "gameware/babinfrm.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/bamatrix.h"
#include "gameware/bastream.h"
#include "gameware/batkbin.h"
#include "gameware/version.h"

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
static int _rwFrameListDirtyListUpdate = 1;
#endif

int RwFrameRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3)
{
    int offset = _rwPluginRegistryAddPluginStream(&frameTKList, arg0, arg1, arg2, arg3);

    return offset;
}

RWbabinfrmUnk00 *_rwFrameListDeinitialize(RWbabinfrmUnk00 *arg0)
{
    if (arg0->unk04 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk00);
    }
    return arg0;
}

RWbabinfrmUnk00 *_rwFrameListStreamRead(void *arg0, RWbabinfrmUnk00 *arg1)
{
    int count;
    unsigned int total;
    unsigned int stamp;
    int slot;
    RWbaerrUnk01 allocErr;
    RWbaerrUnk01 stampErr;
    RWbabinfrmUnk01 rec;
    RWbaframeUnk00 *made;
    RWbavectorUnk03 *xform;
    RWbaframeUnk00 *entry;

    if (RwStreamFindChunk(arg0, 1, &total, &stamp) == 0) {
        return 0;
    }
    if (stamp >= stkStreamOldest && stamp <= stkStreamNewest) {
        if (RwStreamRead(arg0, &count, 4) != 4) {
            return 0;
        }
#ifdef GW_PLATFORM_GCN
        RwMemNative32(&count, 4);
#endif
        arg1->unk04 = count;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        arg1->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(count * sizeof(RWbaframeUnk00 *), 0x3000E);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        arg1->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(count * sizeof(RWbaframeUnk00 *));
#endif
        if (arg1->unk00 == 0) {
            allocErr.unk00 = 1;
            allocErr.unk04 = _rwerror(0x80000013, count * sizeof(RWbaframeUnk00 *));
            RwErrorSet(&allocErr);
            return 0;
        }
        slot = 0;
        while (slot < count) {
            if (RwStreamRead(arg0, &rec, 0x38) != 0x38) {
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg1->unk00);
                return 0;
            }
#ifdef GW_PLATFORM_GCN
            RwMemNative32(&rec, 0x38);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            RwMemFloat32ToReal(&rec.unk00[0], 0xC);
            RwMemFloat32ToReal(&rec.unk00[1], 0xC);
            RwMemFloat32ToReal(&rec.unk00[2], 0xC);
            RwMemFloat32ToReal(&rec.unk00[3], 0xC);
#endif
            made = RwFrameCreate();
            if (made == 0) {
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg1->unk00);
                return 0;
            }
            xform = &made->unk10;
            xform->unk00 = rec.unk00[0];
            xform->unk10 = rec.unk00[1];
            xform->unk20 = rec.unk00[2];
            xform->unk30 = rec.unk00[3];
            if (0.01f >= _rwMatrixNormalError(xform) && 0.01f >= _rwMatrixOrthogonalError(xform) &&
                0.99f <= _rwMatrixDeterminant(xform)) {
                xform->unk0C &= ~0x20000;
            } else {
                xform->unk0C &= ~0x20003;
            }
            arg1->unk00[slot] = made;
            if (rec.unk30 >= 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                if (_rwFrameListDirtyListUpdate != 0) {
                    RwFrameAddChild(arg1->unk00[rec.unk30], made);
                } else {
                    RwFrameAddChildNoUpdate(arg1->unk00[rec.unk30], made);
                }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                RwFrameAddChild(arg1->unk00[rec.unk30], made);
#endif
            }
            slot++;
        }
    } else {
        stampErr.unk00 = 1;
        stampErr.unk04 = _rwerror(0x80000004);
        RwErrorSet(&stampErr);
        return 0;
    }
    slot = 0;
    while (slot < count) {
        entry = arg1->unk00[slot];
        if (_rwPluginRegistryReadDataChunks(&frameTKList, arg0, entry) == 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            RwFrameDestroyHierarchy(*arg1->unk00);
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg1->unk00);
#endif
            return 0;
        }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
        if (entry == RwFrameGetRoot(entry)) {
            if (_rwFrameListDirtyListUpdate == 1) {
                RwFrameUpdateObjects(entry);
            }
        }
#endif
        slot++;
    }
    return arg1;
}
