#include "gameware/bamatlst.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);

RWbamatlstUnk00 *_rpMaterialListDeinitialize(RWbamatlstUnk00 *arg0)
{
    RWbamateriUnk00 **entries = arg0->unk00;
    int total;
    int pos;

    if (entries != 0) {
        total = arg0->unk04;
        pos = 0;
        while (pos < total) {
            RpMaterialDestroy(entries[pos]);
            entries[pos] = 0;
            pos++;
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(entries);
        entries = 0;
        arg0->unk00 = entries;
    }
    arg0->unk04 = 0;
    arg0->unk08 = 0;
    return arg0;
}

RWbamatlstUnk00 *_rpMaterialListInitialize(RWbamatlstUnk00 *arg0)
{
    arg0->unk08 = 0;
    arg0->unk00 = 0;
    arg0->unk04 = 0;
    return arg0;
}

RWbamateriUnk00 **_rpMaterialListAlloc(int arg0)
{
    RWbamateriUnk00 **made;
    int bytes;

    made = 0;
    bytes = arg0 * 4;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x1030008);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes);
#endif
    return made;
}

RWbamateriUnk00 *_rpMaterialListGetMaterial(RWbamatlstUnk00 *arg0, int arg1)
{
    return arg0->unk00[arg1];
}

RWbamatlstUnk00 *_rpMaterialListSetSize(RWbamatlstUnk00 *arg0, int arg1)
{
    RWbamateriUnk00 **grown;
    int bytes;
    RWbaerrUnk01 err;

    if (arg0->unk08 < arg1) {
        bytes = arg1 * 4;
        if (arg0->unk00 != 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(arg0->unk00, bytes,
                                                                                          0x1030008);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(arg0->unk00, bytes);
#endif
        } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x1030008);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes);
#endif
        }
        if (grown == 0) {
            err.unk00 = 2;
            err.unk04 = _rwerror(0x80000013, bytes);
            RwErrorSet(&err);
            return 0;
        }
        arg0->unk00 = grown;
        arg0->unk08 = arg1;
    }
    return arg0;
}

int _rpMaterialListAppendMaterial(RWbamatlstUnk00 *arg0, RWbamateriUnk00 *arg1)
{
    int want;
    int bytes;
    RWbamateriUnk00 **slot;
    RWbaerrUnk01 err;

    if (arg0->unk08 > arg0->unk04) {
        slot = arg0->unk00 + arg0->unk04;
        *slot = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        (void)(arg1->unk18 += 1, arg1);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        arg1->unk18 += 1;
#endif
        arg0->unk04 += 1;
        return arg0->unk04 - 1;
    } else {
        want = arg0->unk08 + 20;
        bytes = want * 4;
        if (arg0->unk00 != 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            slot = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(arg0->unk00, bytes, 0x1030008);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            slot = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(arg0->unk00, bytes);
#endif
        } else {
            slot = _rpMaterialListAlloc(want);
        }
        if (slot == 0) {
            err.unk00 = 2;
            err.unk04 = _rwerror(0x80000013, bytes);
            RwErrorSet(&err);
            return -1;
        }
        arg0->unk00 = slot;
        arg0->unk08 = arg0->unk08 + 20;
        slot[arg0->unk04] = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        (void)(arg1->unk18 += 1, arg1);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        arg1->unk18 += 1;
#endif
        arg0->unk04 += 1;
        return arg0->unk04 - 1;
    }
}

int _rpMaterialListFindMaterialIndex(RWbamatlstUnk00 *arg0, RWbamateriUnk00 *arg1)
{
    int at;

    for (at = arg0->unk04; at-- > 0;) {
        if (arg0->unk00[at] == arg1) {
            break;
        }
    }
    return at;
}

RWbamatlstUnk00 *_rpMaterialListStreamRead(void *arg0, RWbamatlstUnk00 *arg1)
{
    int ok;
    int idx;
    int *ids;
    int listed;
    unsigned int bodyLen;
    unsigned int stamp;
    RWbamateriUnk00 *mat;
    RWbaerrUnk01 itemErr;
    RWbaerrUnk01 listErr;

    if (RwStreamFindChunk(arg0, 1, &bodyLen, &stamp) == 0) {
        return 0;
    }
    if (stamp >= stkStreamOldest && stamp <= stkStreamNewest) {
        ok = 0 != RwStreamReadInt32(arg0, &listed, 4);
        if (ok == 0) {
            return 0;
        }
        _rpMaterialListInitialize(arg1);
        if (listed == 0) {
            return arg1;
        }
        if (_rpMaterialListSetSize(arg1, listed) == 0) {
            _rpMaterialListDeinitialize(arg1);
            return 0;
        }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        ids = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(listed * 4, 0x10501);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        ids = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(listed * 4);
#endif
        ok = 0 != RwStreamReadInt32(arg0, ids, listed * 4);
        if (ok == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(ids);
            _rpMaterialListDeinitialize(arg1);
            return 0;
        }
        idx = 0;
        while (idx < listed) {
            if (ids[idx] < 0) {
                if (RwStreamFindChunk(arg0, 7, 0, &stamp) == 0) {
                    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(ids);
                    _rpMaterialListDeinitialize(arg1);
                    return 0;
                }
                if (stamp >= stkStreamOldest && stamp <= stkStreamNewest) {
                    if ((mat = RpMaterialStreamRead(arg0)) == 0) {
                        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(ids);
                        _rpMaterialListDeinitialize(arg1);
                        return 0;
                    }
                } else {
                    itemErr.unk00 = 2;
                    itemErr.unk04 = _rwerror(0x80000004);
                    RwErrorSet(&itemErr);
                    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(ids);
                    _rpMaterialListDeinitialize(arg1);
                    return 0;
                }
            } else {
                mat = _rpMaterialListGetMaterial(arg1, ids[idx]);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                (void)(mat->unk18 += 1, mat);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                mat->unk18 += 1;
#endif
            }
            _rpMaterialListAppendMaterial(arg1, mat);
            RpMaterialDestroy(mat);
            idx++;
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(ids);
        return arg1;
    }
    listErr.unk00 = 2;
    listErr.unk04 = _rwerror(0x80000004);
    RwErrorSet(&listErr);
    return 0;
}
