#include "gameware/instanceskin.h"
#include "gameware/badevice.h"
#include "gameware/dltoken.h"
#include "gameware/gcpipe.h"
#include "gameware/geomcond.h"
#include "gameware/geominst.h"
#include "gameware/ibuffer.h"
#include "gameware/itools.h"
#include "gameware/rpskin.h"
#include "gameware/vbuffer.h"
#include "gameware/vtools.h"
#include "gameware/vtxdesc.h"
#include "gameware/vtxfmt.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
void *memcpy(void *arg0, const void *arg1, unsigned int arg2);
void DCFlushRange(void *arg0, unsigned int arg1);
void GXInvalidateVtxCache(void);

static RWvtxdescUnk00 VtxDesc;

static int ReconditionVertexIndexData(RWbageometUnk00 *arg0, RWgeomcondUnk01 **arg1, unsigned short ****arg2)
{
    RWgeomcondUnk02 lanes[16];
    RWvtxfmtUnk00 *layout;
    RWbageometUnk01 *pose;
    int lane;
    int set;
    RWrpskinUnk00 *rig;
    RWgeomcondUnk00 *maps;
    int pieces;
    unsigned short **scratch;
    RWbameshUnk05 *piece;
    unsigned int copy;
    RWbameshUnk05 *part;

    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    pose = arg0->unk5C;
    lane = 0;
    lanes[lane].unk00 = (unsigned char *)pose->unk14;
    lanes[lane].unk04 = 8;
    lanes[lane].unk08[0] = -1;
    lane += 1;
    if ((arg0->unk08 & 0x10) != 0) {
        lanes[lane].unk00 = (unsigned char *)pose->unk18;
        lanes[lane].unk04 = 8;
        lanes[lane].unk08[0] = -1;
        lane += 1;
    }
    if ((arg0->unk08 & 8) != 0) {
        lanes[lane].unk00 = (unsigned char *)arg0->unk30;
        lanes[lane].unk04 = 4;
        lanes[lane].unk08[0] = -1;
        lane += 1;
    }
    if ((arg0->unk08 & 0x84) != 0) {
        for (set = 0; set < arg0->unk1C; set++) {
            lanes[lane].unk00 = (unsigned char *)arg0->unk34[set];
            lanes[lane].unk04 = 7;
            lanes[lane].unk08[0] = -1;
            lane += 1;
        }
    }
    rig = RpSkinGeometryGetSkin(arg0);
    if (rig->unk10 > 1) {
        lanes[lane].unk00 = rig->unk28;
        switch (rig->unk10) {
        case 1:
            lanes[lane].unk04 = 1;
            break;
        case 2:
            lanes[lane].unk04 = 2;
            break;
        case 3:
            lanes[lane].unk04 = 3;
            break;
        case 4:
            lanes[lane].unk04 = 4;
            break;
        }
    } else {
        lanes[lane].unk00 = (unsigned char *)rig->unk14;
        lanes[lane].unk04 = 4;
    }
    lanes[lane].unk08[0] = -1;
    lane += 1;
    if (rig->unk10 > 1) {
        lanes[lane].unk00 = rig->unk24;
        lanes[lane].unk04 = lanes[lane - 1].unk04;
        lanes[lane].unk08[0] = -1;
        lane += 1;
    } else {
        lanes[lane].unk00 = (unsigned char *)rig->unk18;
        lanes[lane].unk04 = 9;
        lanes[lane].unk08[0] = -1;
        lane += 1;
    }
    if ((arg0->unk08 & 0x10) != 0) {
        lanes[0].unk08[0] = 1;
        lanes[0].unk08[1] = lane - 2;
        lanes[0].unk08[2] = lane - 1;
        lanes[0].unk08[3] = -1;
        lanes[1].unk08[0] = 0;
        lanes[1].unk08[1] = lane - 2;
        lanes[1].unk08[2] = lane - 1;
        lanes[1].unk08[3] = -1;
        lanes[lane - 2].unk08[0] = 0;
        lanes[lane - 2].unk08[1] = 1;
        lanes[lane - 2].unk08[2] = lane - 1;
        lanes[lane - 2].unk08[3] = -1;
        lanes[lane - 1].unk08[0] = 0;
        lanes[lane - 1].unk08[1] = 1;
        lanes[lane - 1].unk08[2] = lane - 2;
        lanes[lane - 1].unk08[3] = -1;
    } else {
        lanes[0].unk08[0] = lane - 2;
        lanes[0].unk08[1] = lane - 1;
        lanes[0].unk08[2] = -1;
        lanes[lane - 2].unk08[0] = 0;
        lanes[lane - 2].unk08[1] = lane - 1;
        lanes[lane - 2].unk08[2] = -1;
        lanes[lane - 1].unk08[0] = 0;
        lanes[lane - 1].unk08[1] = lane - 2;
        lanes[lane - 1].unk08[2] = -1;
    }
    maps = VertexDataCreateMaps(lanes, lane, arg0->unk14);
    if (maps == 0) {
        return 0;
    }
    *arg1 = VertexDataCreateRemapped(maps, lanes, lane, arg0->unk14);
    if (*arg1 == 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(maps);
        return 0;
    }
    lane -= 2;
    pieces = arg0->unk54->unk04;
    scratch = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(lane * (pieces * 4), 0x10116);
    if (scratch == 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(*arg1);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(maps);
        return 0;
    }
    memset(scratch, 0, lane * (pieces * 4));
    for (set = 0; set < pieces; set++) {
        piece = &((RWbameshUnk05 *)&arg0->unk54[1])[set];
        for (copy = 0; copy < lane; copy++) {
            scratch[copy + set * lane] = piece->unk00;
        }
    }
    *arg2 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(pieces * 4, 0x30116);
    if (*arg2 == 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(scratch);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(*arg1);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(maps);
        return 0;
    }
    for (set = 0; set < pieces; set++) {
        part = &((RWbameshUnk05 *)&arg0->unk54[1])[set];
        (*arg2)[set] = IndexDataCreateRemapped(maps, &scratch[set * lane], lane, part->unk04);
        if ((*arg2)[set] == 0) {
            while (--set > 0) {
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04((*arg2)[set]);
            }
            return 0;
        }
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(scratch);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(maps);
    return 1;
}

static RWvtxdescUnk00 *VtxDescInitOptimized(RWbageometUnk00 *arg0, RWgeomcondUnk01 *arg1)
{
    int slot;
    RWrpskinUnk00 *rig;
    RWvtxfmtUnk00 *layout;
    int set;

    slot = 0;
    rig = RpSkinGeometryGetSkin(arg0);
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    _rwVertexDescriptorInit(&VtxDesc);
    _rwGCNVertexDescSetVAT(&VtxDesc, 0);
    if (rig->unk10 == 1) {
        _rwGCNVertexDescSetElementDesc(&VtxDesc, 0, 1);
    }
    _rwGCNVertexDescSetElementAttr(&VtxDesc, 9, 1, layout->unk00, layout->unk0C);
    _rwGCNVertexDescSetElementDesc(&VtxDesc, 9, arg1[slot].unk04 >= 0xFF ? 3 : 2);
    slot += 1;
    if ((arg0->unk08 & 0x10) != 0) {
        if (layout->unk0D != 0) {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, 0x19, 1, layout->unk01, 0);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, 0x19, arg1[slot].unk04 >= 0xFF ? 3 : 2);
        } else {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, 0xA, 0, layout->unk01, 0);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, 0xA, arg1[slot].unk04 >= 0xFF ? 3 : 2);
        }
        slot += 1;
    }
    if ((arg0->unk08 & 8) != 0) {
        _rwGCNVertexDescSetElementAttr(&VtxDesc, 0xB, layout->unk0A > 2 ? 1 : 0, layout->unk0A, 0);
        _rwGCNVertexDescSetElementDesc(&VtxDesc, 0xB, arg1[slot].unk04 >= 0xFF ? 3 : 2);
        slot += 1;
    }
    if ((arg0->unk08 & 0x84) != 0) {
        for (set = 0; set < arg0->unk1C; set++) {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, set + 0xD, 1, layout->unk02[set], layout->unk0E[set]);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, set + 0xD, arg1[slot].unk04 >= 0xFF ? 3 : 2);
            slot += 1;
        }
    }
    _rwGCNVertexDescSetNumIndexedAttr(&VtxDesc, slot);
    return &VtxDesc;
}

static void VertexDataSetupOptimized(RWvtoolsUnk00 *arg0, RWgeomcondUnk01 *arg1, RWbageometUnk00 *arg2)
{
    int slot;
    unsigned int traits;
    unsigned char sets;
    RWvtxfmtUnk00 *layout;
    unsigned int set;

    slot = 0;
    traits = arg2->unk08;
    sets = arg2->unk1C;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg2 + _rpDlGeomVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    arg0->unk00[9] = arg1[slot].unk04;
    arg0->unk68[9] = arg1[slot].unk00;
    slot += 1;
    if ((traits & 0x10) != 0) {
        arg0->unk00[10] = arg1[slot].unk04;
        arg0->unk68[10] = arg1[slot].unk00;
        slot += 1;
    }
    if ((traits & 8) != 0) {
        arg0->unk00[11] = arg1[slot].unk04;
        arg0->unk68[11] = arg1[slot].unk00;
        slot += 1;
    }
    if ((traits & 0x84) != 0) {
        for (set = 0; set < sets; set++) {
            arg0->unk00[set + 13] = arg1[slot].unk04;
            arg0->unk68[set + 13] = arg1[slot].unk00;
            slot += 1;
        }
    }
}

static void IndexDataSetupOptimized(RWitoolsUnk00 *arg0, unsigned short **arg1, RWbageometUnk00 *arg2,
                                    unsigned short *arg3)
{
    int slot;
    unsigned int traits;
    unsigned char sets;
    RWvtxfmtUnk00 *layout;
    unsigned int set;

    slot = 0;
    traits = arg2->unk08;
    sets = arg2->unk1C;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg2 + _rpDlGeomVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    if (arg3 != 0) {
        arg0->unk00[0] = arg3;
    }
    arg0->unk00[9] = arg1[slot];
    slot += 1;
    if ((traits & 0x10) != 0) {
        arg0->unk00[10] = arg1[slot];
        slot += 1;
    }
    if ((traits & 8) != 0) {
        arg0->unk00[11] = arg1[slot];
        slot += 1;
    }
    if ((traits & 0x84) != 0) {
        for (set = 0; set < sets; set++) {
            arg0->unk00[set + 13] = arg1[slot];
            slot += 1;
        }
    }
}

static unsigned short *CreateMatrixIndexListOptimized(RWrpskinUnk00 *arg0, unsigned short *arg1, unsigned int *arg2,
                                                      int arg3, unsigned int arg4)
{
    unsigned char bones[10];
    unsigned char first;
    unsigned char groups;
    unsigned char *out;
    int at;
    unsigned char start;
    unsigned char len;
    unsigned char step;
    unsigned short *table;
    unsigned int pick;

    if (arg0->split.unk04 != 0) {
        first = arg0->split.unk10[arg4 * 2] * 2;
        groups = arg0->split.unk10[arg4 * 2 + 1];
        out = bones;
        for (at = 0; at < groups; at++) {
            start = arg0->split.unk14[first + at * 2];
            len = arg0->split.unk14[first + at * 2 + 1];
            for (step = 0; step < len; step++) {
                *out = start + step;
                out++;
            }
        }
        table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg3 * 2, 0x30116);
        for (at = 0; at < arg3; at++) {
            for (pick = 0; pick < 10; pick++) {
                if ((arg2[arg1[at]] & 0xFF) == bones[pick]) {
                    table[at] = pick * 3;
                    break;
                }
            }
        }
    } else {
        table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg3 * 2, 0x30116);
        for (at = 0; at < arg3; at++) {
            for (pick = 0; pick < arg0->unk04; pick++) {
                if ((arg2[arg1[at]] & 0xFF) == arg0->unk08[pick]) {
                    table[at] = pick * 3;
                    break;
                }
            }
        }
    }
    return table;
}

RWbaresourUnk03 *_rwDlGeometrySkinInstanceOptimized(RWbageometUnk00 *arg0, void *arg1, RWbaresourUnk03 **arg2)
{
    unsigned int total;
    RWvtxdescUnk00 *attrs;
    RWvtoolsUnk00 feeds;
    unsigned int headBytes;
    unsigned int tableBytes;
    unsigned int arrayBytes;
    RWibufferUnk00 *cmdLists;
    RWgeomcondUnk01 *lanes;
    unsigned short ***renumbered;
    unsigned char opcode;
    unsigned int piece;
    unsigned int runs;
    unsigned int verts;
    unsigned int count;
    RWbaresourUnk03 *block;
    unsigned char *cursor;
    RWvbufferUnk01 *arrays;
    RWvtxfmtUnk00 *layout;
    int point;
    RWrpskinUnk00 *rig;
    unsigned short *palette;
    unsigned int runs2;
    unsigned int verts2;
    unsigned int step;
    unsigned int cmdBytes;
    int boneLane;
    int set;
    RWitoolsUnk00 routes;
    int stripped;
    int copyLane;
    int set2;

    total = 0;
    ReconditionVertexIndexData(arg0, &lanes, &renumbered);
    attrs = VtxDescInitOptimized(arg0, lanes);
    VertexDataSetupOptimized(&feeds, lanes, arg0);
    headBytes = _rwGCNVertexBufferHeaderGetSize(attrs);
    total += headBytes;
    tableBytes = arg0->unk54->unk04 * sizeof(RWibufferUnk00);
    total += tableBytes;
    total += 0x1F;
    if ((arg0->unk08 & 1) != 0) {
        opcode = 0x98;
    } else {
        opcode = 0x90;
    }
    for (piece = 0; piece < arg0->unk54->unk04; piece++) {
        if ((arg0->unk08 & 1) != 0) {
            _rwGCNTriStripGetStats(renumbered[piece][0], ((RWbameshUnk05 *)&arg0->unk54[1])[piece].unk04, &runs, &verts, 1);
            total += _rwGCNDisplayListGetSize(attrs, runs, verts);
        } else {
            count = ((RWbameshUnk05 *)&arg0->unk54[1])[piece].unk04;
            total += _rwGCNDisplayListGetSize(attrs, 1, count);
        }
    }
    arrayBytes = _rwGCNVertexBufferGetSize(attrs, feeds.unk00);
    total += arrayBytes;
    block = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(total + 0x18, 0x30116);
    block->unk00.unk00 = 0;
    block->unk00.unk04 = 0;
    block->unk0C = arg1;
    block->unk08 = total;
    block->unk10 = arg2;
    block->unk14 = _rxGCResEntryWaitDone;
    *arg2 = block;
    cursor = (unsigned char *)&block[1];
    memset(cursor, 0, total);
    arrays = (RWvbufferUnk01 *)cursor;
    arrays->unk00 = (unsigned short)_RwDlTokenLastSeen;
    arrays->unk02 = arg0->unk54->unk06;
    arrays->unk04 = 0;
    if ((arg0->unk08 & 8) != 0) {
        layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00;
        if (layout == 0) {
            arrays->unk04 &= ~1;
            for (point = 0; point < arg0->unk14; point++) {
                if (((RWgeominstUnk02 *)arg0->unk30)[point].unk03 < 0xFF) {
                    arrays->unk04 |= 1;
                    break;
                }
            }
        } else {
            if (layout->unk0A > 2) {
                arrays->unk04 |= 1;
            } else {
                arrays->unk04 &= ~1;
            }
        }
    }
    cursor += headBytes;
    cmdLists = (RWibufferUnk00 *)cursor;
    cursor += tableBytes;
    cursor = (unsigned char *)(((unsigned int)cursor + 0x1F) & ~0x1F);
    rig = RpSkinGeometryGetSkin(arg0);
    for (piece = 0; piece < arg0->unk54->unk04; piece++) {
        palette = 0;
        if ((arg0->unk08 & 1) != 0) {
            _rwGCNTriStripGetStats(renumbered[piece][0], ((RWbameshUnk05 *)&arg0->unk54[1])[piece].unk04, &runs2, &verts2, 1);
        } else {
            verts2 = ((RWbameshUnk05 *)&arg0->unk54[1])[piece].unk04;
            runs2 = 1;
        }
        cmdBytes = _rwGCNDisplayListGetSize(attrs, runs2, verts2);
        _rwGCNDisplayListInitialize(&cmdLists[piece], piece, cmdBytes, cursor);
        if (rig->unk10 > 1) {
            IndexDataSetupOptimized(&routes, renumbered[piece], arg0, 0);
        } else {
            boneLane = 0;
            boneLane += 1;
            if ((arg0->unk08 & 0x10) != 0) {
                boneLane += 1;
            }
            if ((arg0->unk08 & 8) != 0) {
                boneLane += 1;
            }
            if ((arg0->unk08 & 0x84) != 0) {
                for (set = 0; set < arg0->unk1C; set++) {
                    boneLane += 1;
                }
            }
            palette = CreateMatrixIndexListOptimized(rig, renumbered[piece][0], (unsigned int *)lanes[boneLane].unk00,
                                                     ((RWbameshUnk05 *)&arg0->unk54[1])[piece].unk04, piece);
            IndexDataSetupOptimized(&routes, renumbered[piece], arg0, palette);
        }
        step = _rwGCNDisplayListGetStride(attrs);
        if ((arg0->unk08 & 1) != 0) {
            stripped = 1;
        } else {
            stripped = 0;
        }
        _rwGCNDisplayListFill(attrs, &cmdLists[piece], &routes, ((RWbameshUnk05 *)&arg0->unk54[1])[piece].unk04,
                              stripped, step, 1, opcode, 0);
        if (palette != 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(palette);
            palette = 0;
        }
        cursor += cmdBytes;
    }
    _rwGCNVertexBufferInitialize(attrs, arrays, feeds.unk00, cursor);
    _rwGCNVertexBufferFill(attrs, arrays, &feeds, 0, 0);
    if (rig->unk10 > 1) {
        copyLane = 0;
        copyLane += 1;
        if ((arg0->unk08 & 0x10) != 0) {
            copyLane += 1;
        }
        if ((arg0->unk08 & 8) != 0) {
            copyLane += 1;
        }
        if ((arg0->unk08 & 0x84) != 0) {
            for (set2 = 0; set2 < arg0->unk1C; set2++) {
                copyLane += 1;
            }
        }
        memcpy(rig->unk28, lanes[copyLane].unk00, rig->unk10 * lanes[copyLane].unk04);
        memcpy(rig->unk24, lanes[copyLane + 1].unk00, rig->unk10 * lanes[copyLane + 1].unk04);
    }
    arg0->unk14 = lanes[0].unk04;
    DCFlushRange(arrays, total);
    GXInvalidateVtxCache();
    for (piece = 0; piece < arg0->unk54->unk04; piece++) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(renumbered[piece]);
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(renumbered);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(lanes);
    return block;
}

static RWvtxdescUnk00 *VtxDescInitFast(RWbageometUnk00 *arg0)
{
    int slot;
    unsigned int verts;
    RWvtxfmtUnk00 *layout;
    int set;

    slot = 0;
    verts = arg0->unk14;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    _rwVertexDescriptorInit(&VtxDesc);
    _rwGCNVertexDescSetVAT(&VtxDesc, 0);
    _rwGCNVertexDescSetElementDesc(&VtxDesc, 0, 1);
    _rwGCNVertexDescSetElementAttr(&VtxDesc, 9, 1, layout->unk00, layout->unk0C);
    _rwGCNVertexDescSetElementDesc(&VtxDesc, 9, verts >= 0xFF ? 3 : 2);
    slot += 1;
    if ((arg0->unk08 & 0x10) != 0) {
        if (layout->unk0D != 0) {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, 0x19, 1, layout->unk01, 0);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, 0x19, verts >= 0xFF ? 3 : 2);
        } else {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, 0xA, 0, layout->unk01, 0);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, 0xA, verts >= 0xFF ? 3 : 2);
        }
        slot += 1;
    }
    if ((arg0->unk08 & 8) != 0) {
        _rwGCNVertexDescSetElementAttr(&VtxDesc, 0xB, layout->unk0A > 2 ? 1 : 0, layout->unk0A, 0);
        _rwGCNVertexDescSetElementDesc(&VtxDesc, 0xB, verts >= 0xFF ? 3 : 2);
        slot += 1;
    }
    if ((arg0->unk08 & 0x84) != 0) {
        for (set = 0; set < arg0->unk1C; set++) {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, set + 0xD, 1, layout->unk02[set], layout->unk0E[set]);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, set + 0xD, verts >= 0xFF ? 3 : 2);
            slot += 1;
        }
    }
    _rwGCNVertexDescSetNumIndexedAttr(&VtxDesc, slot);
    return &VtxDesc;
}

static void VertexDataFastSetup(RWvtoolsUnk00 *arg0, RWbageometUnk00 *arg1)
{
    int slot;
    RWvtxfmtUnk00 *layout;
    RWbageometUnk01 *pose;
    int set;

    slot = 0;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg1 + _rpDlGeomVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    pose = arg1->unk5C;
    arg0->unk00[9] = arg1->unk14;
    arg0->unk68[9] = pose->unk14;
    slot += 1;
    if ((arg1->unk08 & 0x10) != 0) {
        arg0->unk00[10] = arg1->unk14;
        arg0->unk68[10] = pose->unk18;
        slot += 1;
    }
    if ((arg1->unk08 & 8) != 0) {
        arg0->unk00[11] = arg1->unk14;
        arg0->unk68[11] = arg1->unk30;
        slot += 1;
    }
    if ((arg1->unk08 & 0x84) != 0) {
        for (set = 0; set < arg1->unk1C; set++) {
            arg0->unk00[set + 13] = arg1->unk14;
            arg0->unk68[set + 13] = arg1->unk34[set];
            slot += 1;
        }
    }
}

static void IndexDataSetupFast(RWitoolsUnk00 *arg0, unsigned short *arg1, unsigned short *arg2, RWbageometUnk00 *arg3)
{
    RWvtxfmtUnk00 *layout;
    int set;

    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg3 + _rpDlGeomVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    arg0->unk00[0] = arg2;
    arg0->unk00[9] = arg1;
    if ((arg3->unk08 & 0x10) != 0) {
        arg0->unk00[10] = arg1;
    }
    if ((arg3->unk08 & 8) != 0) {
        arg0->unk00[11] = arg1;
    }
    if ((arg3->unk08 & 0x84) != 0) {
        for (set = 0; set < arg3->unk1C; set++) {
            arg0->unk00[set + 13] = arg1;
        }
    }
}

static unsigned short *CreateMatrixIndexList(RWrpskinUnk00 *arg0, RWbameshUnk05 *arg1, unsigned int arg2)
{
    unsigned char bones[10];
    unsigned char first;
    unsigned char groups;
    unsigned char *out;
    unsigned int at;
    unsigned char start;
    unsigned char len;
    unsigned char step;
    unsigned short *table;
    unsigned int pick;

    if (arg0->split.unk04 != 0) {
        first = arg0->split.unk10[arg2 * 2] * 2;
        groups = arg0->split.unk10[arg2 * 2 + 1];
        out = bones;
        for (at = 0; at < groups; at++) {
            start = arg0->split.unk14[first + at * 2];
            len = arg0->split.unk14[first + at * 2 + 1];
            for (step = 0; step < len; step++) {
                *out = start + step;
                out++;
            }
        }
        table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg1->unk04 * 2, 0x30116);
        for (at = 0; at < arg1->unk04; at++) {
            for (pick = 0; pick < 10; pick++) {
                if ((arg0->unk14[arg1->unk00[at]] & 0xFF) == bones[pick]) {
                    table[at] = pick * 3;
                    break;
                }
            }
        }
    } else {
        table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg1->unk04 * 2, 0x30116);
        for (at = 0; at < arg1->unk04; at++) {
            for (pick = 0; pick < arg0->unk04; pick++) {
                if ((arg0->unk14[arg1->unk00[at]] & 0xFF) == arg0->unk08[pick]) {
                    table[at] = pick * 3;
                    break;
                }
            }
        }
    }
    return table;
}

RWbaresourUnk03 *_rwDlGeometrySkinInstanceFast(RWbageometUnk00 *arg0, void *arg1, RWbaresourUnk03 **arg2)
{
    unsigned int arrayBytes;
    unsigned int total;
    RWrpskinUnk00 *rig;
    RWvtxdescUnk00 *attrs;
    RWvtoolsUnk00 feeds;
    unsigned int headBytes;
    unsigned int tableBytes;
    RWibufferUnk00 *cmdLists;
    unsigned char opcode;
    unsigned int piece;
    unsigned int count;
    RWbaresourUnk03 *block;
    unsigned char *cursor;
    RWvbufferUnk01 *arrays;
    RWvtxfmtUnk00 *layout;
    int point;
    RWbameshUnk05 *part;
    unsigned int cmdBytes;
    unsigned short *palette;
    RWitoolsUnk00 routes;

    total = 0;
    rig = RpSkinGeometryGetSkin(arg0);
    attrs = VtxDescInitFast(arg0);
    VertexDataFastSetup(&feeds, arg0);
    headBytes = _rwGCNVertexBufferHeaderGetSize(attrs);
    total += headBytes;
    tableBytes = arg0->unk54->unk04 * sizeof(RWibufferUnk00);
    total += tableBytes;
    total += 0x1F;
    if ((arg0->unk08 & 1) != 0) {
        opcode = 0x98;
    } else {
        opcode = 0x90;
    }
    for (piece = 0; piece < arg0->unk54->unk04; piece++) {
        count = ((RWbameshUnk05 *)&arg0->unk54[1])[piece].unk04;
        total += _rwGCNDisplayListGetSize(attrs, 1, count);
    }
    arrayBytes = _rwGCNVertexBufferGetSize(attrs, feeds.unk00);
    total += arrayBytes;
    if ((arg0->unk08 & 0x02000000) != 0) {
        block = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(total + 0x18, 0x30116);
        block->unk00.unk00 = 0;
        block->unk00.unk04 = 0;
        block->unk0C = arg1;
        block->unk08 = total;
        block->unk10 = arg2;
        block->unk14 = _rxGCResEntryWaitDone;
        *arg2 = block;
    } else {
        block = RwResourcesAllocateResEntry(arg1, arg2, total, _rxGCResEntryWaitDone);
    }
    cursor = (unsigned char *)&block[1];
    memset(cursor, 0, total);
    arrays = (RWvbufferUnk01 *)cursor;
    arrays->unk00 = (unsigned short)_RwDlTokenLastSeen;
    arrays->unk02 = arg0->unk54->unk06;
    arrays->unk04 = 0;
    if ((arg0->unk08 & 8) != 0) {
        layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset))->unk00;
        if (layout == 0) {
            arrays->unk04 &= ~1;
            for (point = 0; point < arg0->unk14; point++) {
                if (((RWgeominstUnk02 *)arg0->unk30)[point].unk03 < 0xFF) {
                    arrays->unk04 |= 1;
                    break;
                }
            }
        } else {
            if (layout->unk0A > 2) {
                arrays->unk04 |= 1;
            } else {
                arrays->unk04 &= ~1;
            }
        }
    }
    cursor += headBytes;
    cmdLists = (RWibufferUnk00 *)cursor;
    cursor += tableBytes;
    cursor = (unsigned char *)(((unsigned int)cursor + 0x1F) & ~0x1F);
    for (piece = 0; piece < arg0->unk54->unk04; piece++) {
        part = &((RWbameshUnk05 *)&arg0->unk54[1])[piece];
        cmdBytes = _rwGCNDisplayListGetSize(attrs, 1, part->unk04);
        _rwGCNDisplayListInitialize(&cmdLists[piece], piece, cmdBytes, cursor);
        palette = CreateMatrixIndexList(rig, part, piece);
        IndexDataSetupFast(&routes, part->unk00, palette, arg0);
        _rwGCNDisplayListFill(attrs, &cmdLists[piece], &routes, ((RWbameshUnk05 *)&arg0->unk54[1])[piece].unk04, 0,
                              _rwGCNDisplayListGetStride(attrs), 1, opcode, 0);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(palette);
        cursor += cmdBytes;
    }
    _rwGCNVertexBufferInitialize(attrs, arrays, feeds.unk00, cursor);
    _rwGCNVertexBufferFill(attrs, arrays, &feeds, 0, 0);
    DCFlushRange(arrays, total);
    GXInvalidateVtxCache();
    return block;
}
