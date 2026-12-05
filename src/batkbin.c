#include "gameware/batkbin.h"
#include "gameware/babinary.h"
#include "gameware/bastream.h"
#include "gameware/baerr.h"

int _rwPluginRegistryAddPluginStream(RWbatkregUnk00 *arg0, unsigned int arg1, RWCBStreamRead arg2,
                                     RWCBStreamWrite arg3, RWCBStreamSize arg4)
{
    RWbatkregUnk01 *node;

    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk08 == arg1) {
            break;
        }
    }
    if (node != 0) {
        node->unk0C = arg2;
        node->unk10 = arg3;
        node->unk14 = arg4;
        return node->unk00;
    }
    return -1;
}

int _rwPluginRegistryAddPlgnStrmlwysCB(RWbatkregUnk00 *arg0, unsigned int arg1, RWCBSkinAtomicAlways arg2)
{
    RWbatkregUnk01 *node;

    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk08 == arg1) {
            break;
        }
    }
    if (node != 0) {
        node->unk18 = arg2;
        return node->unk00;
    }
    return -1;
}

int _rwPluginRegistryAddPlgnStrmRightsCB(RWbatkregUnk00 *arg0, unsigned int arg1, RWCBSkinAtomicRights arg2)
{
    RWbatkregUnk01 *node;

    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk08 == arg1) {
            break;
        }
    }
    if (node != 0) {
        node->unk1C = arg2;
        return node->unk00;
    }
    return -1;
}

RWbatkregUnk00 *_rwPluginRegistryReadDataChunks(RWbatkregUnk00 *arg0, void *arg1, void *arg2)
{
    RWbaerrUnk01 err;
    unsigned int total;
    unsigned int stamp;
    unsigned int id;
    unsigned int len;
    RWbatkregUnk01 *node;

    if (RwStreamFindChunk(arg1, 3, &total, &stamp) == 0) {
        return 0;
    }
    if (stamp >= stkStreamOldest && stamp <= stkStreamNewest) {
        for (; total != 0; total -= len + 12) {
            if (_rwStreamReadChunkHeader(arg1, &id, &len, 0, 0) == 0) {
                return 0;
            }
            for (node = arg0->unk10; node != 0; node = node->unk30) {
                if (node->unk08 == id) {
                    break;
                }
            }
            if (node != 0 && node->unk0C != 0) {
                if (node->unk0C(arg1, len, arg2, node->unk00, node->unk04) == 0) {
                    return 0;
                }
            } else if (RwStreamSkip(arg1, len) == 0) {
                return 0;
            }
        }
        for (node = arg0->unk10; node != 0; node = node->unk30) {
            if (node->unk18 != 0 && node->unk18(arg2, node->unk00, node->unk04) == 0) {
                return 0;
            }
        }
        return arg0;
    }
    err.unk00 = 1;
    err.unk04 = _rwerror(0x80000004);
    RwErrorSet(&err);
    return 0;
}

RWbatkregUnk00 *_rwPluginRegistryInvokeRights(RWbatkregUnk00 *arg0, unsigned int arg1, void *arg2, int arg3)
{
    RWbatkregUnk01 *node;

    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk08 == arg1) {
            break;
        }
    }
    if (node != 0) {
        if (node->unk1C != 0) {
            if (!node->unk1C(arg2, node->unk00, node->unk04, arg3)) {
                return 0;
            }
            return arg0;
        }
    }
    return 0;
}

int _rwPluginRegistryGetSize(RWbatkregUnk00 *arg0, void *arg1)
{
    int bytes;
    int total;
    RWbatkregUnk01 *node;

    total = 0;
    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk14 == 0) {
            continue;
        }
        bytes = node->unk14(arg1, node->unk00, node->unk04);
        if (bytes <= 0) {
            continue;
        }
        total += bytes + 12;
    }
    return total;
}

RWbatkregUnk00 *_rwPluginRegistryWriteDataChunks(RWbatkregUnk00 *arg0, void *arg1, void *arg2)
{
    RWbatkregUnk01 *node;
    int bytes;

    if (_rwStreamWriteVersionedChunkHeader(arg1, 3, _rwPluginRegistryGetSize(arg0, arg2), stkStreamNewest, 0xFFFF) == 0) {
        return 0;
    }
    for (node = arg0->unk10; node != 0; node = node->unk30) {
        if (node->unk14 == 0 || node->unk10 == 0) {
            continue;
        }
        bytes = node->unk14(arg2, node->unk00, node->unk04);
        if (bytes <= 0) {
            continue;
        }
        if (_rwStreamWriteVersionedChunkHeader(arg1, node->unk08, bytes, stkStreamNewest, 0xFFFF) == 0) {
            return 0;
        }
        if (node->unk10(arg1, bytes, arg2, node->unk00, node->unk04) == 0) {
            return 0;
        }
    }
    return arg0;
}

RWbatkregUnk00 *_rwPluginRegistrySkipDataChunks(RWbatkregUnk00 *arg0, void *arg1)
{
    unsigned int total;
    unsigned int len;

    if (RwStreamFindChunk(arg1, 3, &total, 0) == 0) {
        return 0;
    }
    for (; total != 0; total -= len + 12) {
        if (_rwStreamReadChunkHeader(arg1, 0, &len, 0, 0) == 0) {
            return 0;
        }
        if (RwStreamSkip(arg1, len) == 0) {
            return 0;
        }
    }
    return arg0;
}
