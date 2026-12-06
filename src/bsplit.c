#include "gameware/bsplit.h"
#include "gameware/rpskin.h"
#include "gameware/badevice.h"
#include "gameware/bastream.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

RWrpskinUnk00 *_rpSkinSplitDataCreate(RWrpskinUnk00 *arg0, int arg1, unsigned int arg2, unsigned int arg3,
                                      unsigned int arg4)
{
    RWbsplitUnk00 *part = &arg0->split;
    unsigned int bytes;

    _rpSkinSplitDataDestroy(arg0);
    bytes = arg2 + arg3 * 2 + arg4 * 2;
    part->unk0C = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x30116);
    if (part->unk0C == 0) {
        return 0;
    }
    memset(part->unk0C, 0, bytes);
    part->unk00 = arg1;
    part->unk04 = arg3;
    part->unk08 = arg4;
    part->unk10 = &part->unk0C[arg2];
    part->unk14 = &part->unk10[arg3 * 2];
    return arg0;
}

int _rpSkinSplitDataDestroy(RWrpskinUnk00 *arg0)
{
    RWbsplitUnk00 *part = &arg0->split;

    if (part->unk0C != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(part->unk0C);
    }
    part->unk00 = 0;
    part->unk04 = 0;
    part->unk08 = 0;
    part->unk0C = 0;
    part->unk10 = 0;
    part->unk14 = 0;
    return 1;
}

void *_rpSkinSplitDataStreamWrite(void *arg0, RWrpskinUnk00 *arg1)
{
    RWbsplitUnk00 *part = &arg1->split;
    unsigned int bytes;

    if (RwStreamWriteInt32(arg0, &part->unk00, 4) == 0) {
        return 0;
    }
    if (RwStreamWriteInt32(arg0, (const int *)&part->unk04, 4) == 0) {
        return 0;
    }
    if (RwStreamWriteInt32(arg0, (const int *)&part->unk08, 4) == 0) {
        return 0;
    }
    if (arg1->split.unk04 != 0) {
        bytes = arg1->unk00 + part->unk04 * 2 + part->unk08 * 2;
        if (RwStreamWrite(arg0, part->unk0C, bytes) == 0) {
            return 0;
        }
    }
    return arg0;
}

void *_rpSkinSplitDataStreamRead(void *arg0, RWrpskinUnk00 *arg1)
{
    RWbsplitUnk00 *part = &arg1->split;
    int in04;
    int in08;
    int in00;
    unsigned int bytes;

    if (RwStreamReadInt32(arg0, &in00, 4) == 0) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &in04, 4) == 0) {
        return 0;
    }
    if (RwStreamReadInt32(arg0, &in08, 4) == 0) {
        return 0;
    }
    if (in04 > 0) {
        if (_rpSkinSplitDataCreate(arg1, in00, arg1->unk00, in04, in08) == 0) {
            return 0;
        }
        bytes = arg1->unk00 + part->unk04 * 2 + part->unk08 * 2;
        if (RwStreamRead(arg0, part->unk0C, bytes) == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(part);
            return 0;
        }
    }
    return arg0;
}

int _rpSkinSplitDataStreamGetSize(RWrpskinUnk00 *arg0)
{
    int total = 12;

    if (arg0->split.unk04 != 0) {
        total += arg0->unk00 + arg0->split.unk04 * 2 + arg0->split.unk08 * 2;
    }
    return total;
}
