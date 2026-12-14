#include "gameware/instanceworld.h"
#include "gameware/badevice.h"
#include "gameware/dltoken.h"
#include "gameware/gcpipe.h"
#include "gameware/geomcond.h"
#include "gameware/geominst.h"
#include "gameware/ibuffer.h"
#include "gameware/itools.h"
#include "gameware/vbuffer.h"
#include "gameware/vtools.h"
#include "gameware/vtxdesc.h"
#include "gameware/vtxfmt.h"
#include "gameware/imports.h"

static RWvtxdescUnk00 VtxDesc;

static int ReconditionVertexIndexData(RWbaworldUnk00 *arg0, RWbasectorUnk01 *arg1, RWgeomcondUnk01 **arg2,
                                      unsigned short ****arg3)
{
    int vert;
    RWgeomcondUnk02 lanes[16];
    RWvtxfmtUnk00 *layout;
    int lane;
    int set;
    RWgeomcondUnk00 *maps;
    int pieces;
    unsigned short **scratch;
    RWbameshUnk05 *piece;
    int copy;
    RWbameshUnk05 *part;

    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlWorldVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    lane = 0;
    lanes[lane].unk00 = (unsigned char *)arg1->unk08;
    lanes[lane].unk04 = 8;
    lanes[lane].unk08[0] = -1;
    lane = lane + 1;
    if ((arg0->unk08 & 0x10) != 0) {
        vert = 0;
        while (vert < arg1->unk82) {
            arg1->unk0C[vert].unk03 = 0;
            vert = vert + 1;
        }
        lanes[lane].unk00 = (unsigned char *)arg1->unk0C;
        lanes[lane].unk04 = 4;
        lanes[lane].unk08[0] = -1;
        lane = lane + 1;
    }
    if ((arg0->unk08 & 8) != 0) {
        lanes[lane].unk00 = (unsigned char *)arg1->unk30;
        lanes[lane].unk04 = 4;
        lanes[lane].unk08[0] = -1;
        lane = lane + 1;
    }
    if ((arg0->unk08 & 0x84) != 0) {
        set = 0;
        while (set < arg0->unk20) {
            lanes[lane].unk00 = (unsigned char *)arg1->unk10[set];
            lanes[lane].unk04 = 7;
            lanes[lane].unk08[0] = -1;
            lane = lane + 1;
            set = set + 1;
        }
    }
    maps = VertexDataCreateMaps(lanes, lane, arg1->unk82);
    if (maps == 0) {
        return 0;
    }
    *arg2 = VertexDataCreateRemapped(maps, lanes, lane, arg1->unk82);
    if (*arg2 == 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(maps);
        return 0;
    }
    pieces = arg1->unk78->unk04;
    scratch = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(pieces * sizeof(unsigned short *) * lane, 0x1050D);
    if (scratch == 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(*arg2);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(maps);
        return 0;
    }
    memset(scratch, 0, pieces * sizeof(unsigned short *) * lane);
    set = 0;
    while (set < pieces) {
        piece = &((RWbameshUnk05 *)&arg1->unk78[1])[set];
        copy = 0;
        while (copy < lane) {
            scratch[copy + set * lane] = piece->unk00;
            copy = copy + 1;
        }
        set = set + 1;
    }
    *arg3 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(pieces * sizeof(unsigned short **), 0x1050D);
    if (*arg3 == 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(scratch);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(*arg2);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(maps);
        return 0;
    }
    set = 0;
    while (set < pieces) {
        part = &((RWbameshUnk05 *)&arg1->unk78[1])[set];
        (*arg3)[set] = IndexDataCreateRemapped(maps, &scratch[set * lane], lane, part->unk04);
        if ((*arg3)[set] == 0) {
            while ((set = set - 1) > 0) {
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04((*arg3)[set]);
            }
            return 0;
        }
        set = set + 1;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(scratch);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(maps);
    return 1;
}

static RWvtxdescUnk00 *VtxDescInitOptimized(RWbaworldUnk00 *arg0, RWgeomcondUnk01 *arg1)
{
    int slot;
    RWvtxfmtUnk00 *layout;
    int set;

    slot = 0;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlWorldVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    _rwVertexDescriptorInit(&VtxDesc);
    _rwGCNVertexDescSetVAT(&VtxDesc, 0);
    _rwGCNVertexDescSetElementAttr(&VtxDesc, 9, 1, layout->unk00, layout->unk0C);
    _rwGCNVertexDescSetElementDesc(&VtxDesc, 9, arg1[slot].unk04 >= 0xFF ? 3 : 2);
    slot = slot + 1;
    if ((arg0->unk08 & 0x10) != 0) {
        if (layout->unk0D != 0) {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, 0x19, 1, layout->unk01, 0);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, 0x19, arg1[slot].unk04 >= 0xFF ? 3 : 2);
        } else {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, 0xA, 0, layout->unk01, 0);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, 0xA, arg1[slot].unk04 >= 0xFF ? 3 : 2);
        }
        slot = slot + 1;
    }
    if ((arg0->unk08 & 8) != 0) {
        _rwGCNVertexDescSetElementAttr(&VtxDesc, 0xB, layout->unk0A > 2 ? 1 : 0, layout->unk0A, 0);
        _rwGCNVertexDescSetElementDesc(&VtxDesc, 0xB, arg1[slot].unk04 >= 0xFF ? 3 : 2);
        slot = slot + 1;
    }
    if ((arg0->unk08 & 0x84) != 0) {
        set = 0;
        while (set < arg0->unk20) {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, set + 0xD, 1, layout->unk02[set], layout->unk0E[set]);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, set + 0xD, arg1[slot].unk04 >= 0xFF ? 3 : 2);
            slot = slot + 1;
            set = set + 1;
        }
    }
    _rwGCNVertexDescSetNumIndexedAttr(&VtxDesc, slot);
    return &VtxDesc;
}

static void VertexDataSetupOptimized(RWvtoolsUnk00 *arg0, RWgeomcondUnk01 *arg1, RWbaworldUnk00 *arg2)
{
    int slot;
    unsigned int traits;
    unsigned char sets;
    RWvtxfmtUnk00 *layout;
    unsigned int set;

    slot = 0;
    traits = arg2->unk08;
    sets = arg2->unk20;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg2 + _rpDlWorldVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    arg0->unk00[9] = arg1[slot].unk04;
    arg0->unk68[9] = arg1[slot].unk00;
    slot = slot + 1;
    if ((traits & 0x10) != 0) {
        arg0->unk00[10] = arg1[slot].unk04;
        arg0->unk68[10] = arg1[slot].unk00;
        slot = slot + 1;
    }
    if ((traits & 8) != 0) {
        arg0->unk00[11] = arg1[slot].unk04;
        arg0->unk68[11] = arg1[slot].unk00;
        slot = slot + 1;
    }
    if ((traits & 0x84) != 0) {
        set = 0;
        while (set < sets) {
            arg0->unk00[set + 13] = arg1[slot].unk04;
            arg0->unk68[set + 13] = arg1[slot].unk00;
            slot = slot + 1;
            set = set + 1;
        }
    }
}

static void IndexDataSetupOptimized(RWitoolsUnk00 *arg0, unsigned short **arg1, RWbaworldUnk00 *arg2)
{
    int slot;
    unsigned int traits;
    unsigned char sets;
    RWvtxfmtUnk00 *layout;
    unsigned int set;

    slot = 0;
    traits = arg2->unk08;
    sets = arg2->unk20;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg2 + _rpDlWorldVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    arg0->unk00[9] = arg1[slot];
    slot = slot + 1;
    if ((traits & 0x10) != 0) {
        arg0->unk00[10] = arg1[slot];
        slot = slot + 1;
    }
    if ((traits & 8) != 0) {
        arg0->unk00[11] = arg1[slot];
        slot = slot + 1;
    }
    if ((traits & 0x84) != 0) {
        set = 0;
        while (set < sets) {
            arg0->unk00[set + 13] = arg1[slot];
            slot = slot + 1;
            set = set + 1;
        }
    }
}

RWbaresourUnk03 *_rwDlWorldSectorInstanceOptimized(RWbaworldUnk00 *arg0, RWbasectorUnk01 *arg1, void *arg2,
                                                   RWbaresourUnk03 **arg3)
{
    unsigned int arrayBytes;
    unsigned int total;
    RWvtxdescUnk00 *attrs;
    RWvtoolsUnk00 channels;
    unsigned int headBytes;
    unsigned int tableBytes;
    RWibufferUnk00 *cmdLists;
    RWgeomcondUnk01 *lanes;
    unsigned short ***renumbered;
    unsigned char opcode;
    unsigned int piece;
    unsigned int sizeRuns;
    unsigned int sizeVerts;
    unsigned int count;
    RWbaresourUnk03 *block;
    unsigned char *cursor;
    RWvbufferUnk01 *arrays;
    RWvtxfmtUnk00 *layout;
    int point;
    unsigned int runs;
    unsigned int verts;
    unsigned int cmdBytes;
    RWitoolsUnk00 lookups;
    unsigned int step;
    int stripped;

    total = 0;
    ReconditionVertexIndexData(arg0, arg1, &lanes, &renumbered);
    attrs = VtxDescInitOptimized(arg0, lanes);
    VertexDataSetupOptimized(&channels, lanes, arg0);
    headBytes = _rwGCNVertexBufferHeaderGetSize(attrs);
    total = total + headBytes;
    tableBytes = arg1->unk78->unk04 * sizeof(RWibufferUnk00);
    total = total + tableBytes;
    total = total + 0x1F;
    if ((arg0->unk08 & 1) != 0) {
        opcode = 0x98;
    } else {
        opcode = 0x90;
    }
    piece = 0;
    while (piece < arg1->unk78->unk04) {
        if ((arg0->unk08 & 1) != 0) {
            _rwGCNTriStripGetStats(renumbered[piece][0], ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk04, &sizeRuns,
                                   &sizeVerts, 1);
            total = total + _rwGCNDisplayListGetSize(attrs, sizeRuns, sizeVerts);
        } else {
            count = ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk04;
            total = total + _rwGCNDisplayListGetSize(attrs, 1, count);
        }
        piece = piece + 1;
    }
    arrayBytes = _rwGCNVertexBufferGetSize(attrs, channels.unk00);
    total = total + arrayBytes;
    block = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(total + sizeof(RWbaresourUnk03), 0x3050D);
    block->unk00.unk00 = 0;
    block->unk00.unk04 = 0;
    block->unk0C = arg1;
    block->unk08 = total;
    block->unk10 = &arg1->unk34;
    block->unk14 = _rxGCResEntryWaitDone;
    arg1->unk34 = block;
    cursor = (unsigned char *)&block[1];
    memset(cursor, 0, total);
    arrays = (RWvbufferUnk01 *)cursor;
    arrays->unk00 = (unsigned short)_RwDlTokenLastSeen;
    arrays->unk02 = arg1->unk78->unk06;
    arrays->unk04 = 0;
    if ((arg0->unk08 & 8) != 0) {
        layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlWorldVtxFmtOffset))->unk00;
        if (layout == 0) {
            arrays->unk04 &= ~1;
            point = 0;
            while (point < arg1->unk82) {
                if (arg1->unk30[point].unk03 < 0xFF) {
                    arrays->unk04 |= 1;
                    break;
                }
                point = point + 1;
            }
        } else {
            if (layout->unk0A > 2) {
                arrays->unk04 |= 1;
            } else {
                arrays->unk04 &= ~1;
            }
        }
    }
    cursor = cursor + headBytes;
    cmdLists = (RWibufferUnk00 *)cursor;
    cursor = cursor + tableBytes;
    cursor = (unsigned char *)(((unsigned int)cursor + 0x1F) & ~0x1F);
    piece = 0;
    while (piece < arg1->unk78->unk04) {
        if ((arg0->unk08 & 1) != 0) {
            _rwGCNTriStripGetStats(renumbered[piece][0], ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk04, &runs, &verts,
                                   1);
        } else {
            verts = ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk04;
            runs = 1;
        }
        cmdBytes = _rwGCNDisplayListGetSize(attrs, runs, verts);
        _rwGCNDisplayListInitialize(&cmdLists[piece], piece, cmdBytes, cursor);
        IndexDataSetupOptimized(&lookups, renumbered[piece], arg0);
        step = _rwGCNDisplayListGetStride(attrs);
        if ((arg0->unk08 & 1) != 0) {
            stripped = 1;
        } else {
            stripped = 0;
        }
        _rwGCNDisplayListFill(attrs, &cmdLists[piece], &lookups, ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk04,
                              stripped, step, 1, opcode, &arg1->unk6C);
        cursor = cursor + cmdBytes;
        piece = piece + 1;
    }
    _rwGCNVertexBufferInitialize(attrs, arrays, channels.unk00, cursor);
    _rwGCNVertexBufferFill(attrs, arrays, &channels, 1, &arg1->unk6C);
    DCFlushRange(arrays, total);
    GXInvalidateVtxCache();
    piece = 0;
    while (piece < arg1->unk78->unk04) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(renumbered[piece]);
        piece = piece + 1;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(renumbered);
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(lanes);
    return block;
}

static RWvtxdescUnk00 *VtxDescInitFast(RWbaworldUnk00 *arg0, RWbasectorUnk01 *arg1)
{
    int slot;
    unsigned int verts;
    RWvtxfmtUnk00 *layout;
    int set;

    slot = 0;
    verts = arg1->unk82;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlWorldVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    _rwVertexDescriptorInit(&VtxDesc);
    _rwGCNVertexDescSetVAT(&VtxDesc, 0);
    _rwGCNVertexDescSetElementAttr(&VtxDesc, 9, 1, layout->unk00, layout->unk0C);
    _rwGCNVertexDescSetElementDesc(&VtxDesc, 9, verts >= 0xFF ? 3 : 2);
    slot = slot + 1;
    if ((arg0->unk08 & 0x10) != 0) {
        if (layout->unk0D != 0) {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, 0x19, 1, layout->unk01, 0);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, 0x19, verts >= 0xFF ? 3 : 2);
        } else {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, 0xA, 0, layout->unk01, 0);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, 0xA, verts >= 0xFF ? 3 : 2);
        }
        slot = slot + 1;
    }
    if ((arg0->unk08 & 8) != 0) {
        _rwGCNVertexDescSetElementAttr(&VtxDesc, 0xB, layout->unk0A > 2 ? 1 : 0, layout->unk0A, 0);
        _rwGCNVertexDescSetElementDesc(&VtxDesc, 0xB, verts >= 0xFF ? 3 : 2);
        slot = slot + 1;
    }
    if ((arg0->unk08 & 0x84) != 0) {
        set = 0;
        while (set < arg0->unk20) {
            _rwGCNVertexDescSetElementAttr(&VtxDesc, set + 0xD, 1, layout->unk02[set], layout->unk0E[set]);
            _rwGCNVertexDescSetElementDesc(&VtxDesc, set + 0xD, verts >= 0xFF ? 3 : 2);
            slot = slot + 1;
            set = set + 1;
        }
    }
    _rwGCNVertexDescSetNumIndexedAttr(&VtxDesc, slot);
    return &VtxDesc;
}

static void VertexDataFastSetup(RWvtoolsUnk00 *arg0, RWbaworldUnk00 *arg1, RWbasectorUnk01 *arg2)
{
    int slot;
    RWvtxfmtUnk00 *layout;
    int set;

    slot = 0;
    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg1 + _rpDlWorldVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    arg0->unk00[9] = arg2->unk82;
    arg0->unk68[9] = arg2->unk08;
    slot = slot + 1;
    if ((arg1->unk08 & 0x10) != 0) {
        arg0->unk00[10] = arg2->unk82;
        arg0->unk68[10] = arg2->unk0C;
        slot = slot + 1;
    }
    if ((arg1->unk08 & 8) != 0) {
        arg0->unk00[11] = arg2->unk82;
        arg0->unk68[11] = arg2->unk30;
        slot = slot + 1;
    }
    if ((arg1->unk08 & 0x84) != 0) {
        set = 0;
        while (set < arg1->unk20) {
            arg0->unk00[set + 13] = arg2->unk82;
            arg0->unk68[set + 13] = arg2->unk10[set];
            slot = slot + 1;
            set = set + 1;
        }
    }
}

static void IndexDataSetupFast(RWitoolsUnk00 *arg0, unsigned short *arg1, RWbaworldUnk00 *arg2)
{
    RWvtxfmtUnk00 *layout;
    int set;

    layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg2 + _rpDlWorldVtxFmtOffset))->unk00;
    if (layout == 0) {
        layout = _rpGameCubeVtxFmtGetDefault();
    }
    arg0->unk00[9] = arg1;
    if ((arg2->unk08 & 0x10) != 0) {
        arg0->unk00[10] = arg1;
    }
    if ((arg2->unk08 & 8) != 0) {
        arg0->unk00[11] = arg1;
    }
    if ((arg2->unk08 & 0x84) != 0) {
        set = 0;
        while (set < arg2->unk20) {
            arg0->unk00[set + 13] = arg1;
            set = set + 1;
        }
    }
}

RWbaresourUnk03 *_rwDlWorldSectorInstanceFast(RWbaworldUnk00 *arg0, RWbasectorUnk01 *arg1, void *arg2,
                                              RWbaresourUnk03 **arg3)
{
    unsigned int arrayBytes;
    unsigned int total;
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
    unsigned int cmdBytes;
    RWitoolsUnk00 routes;

    total = 0;
    attrs = VtxDescInitFast(arg0, arg1);
    VertexDataFastSetup(&feeds, arg0, arg1);
    headBytes = _rwGCNVertexBufferHeaderGetSize(attrs);
    total = total + headBytes;
    tableBytes = arg1->unk78->unk04 * sizeof(RWibufferUnk00);
    total = total + tableBytes;
    total = total + 0x1F;
    if ((arg0->unk08 & 1) != 0) {
        opcode = 0x98;
    } else {
        opcode = 0x90;
    }
    piece = 0;
    while (piece < arg1->unk78->unk04) {
        count = ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk04;
        total = total + _rwGCNDisplayListGetSize(attrs, 1, count);
        piece = piece + 1;
    }
    arrayBytes = _rwGCNVertexBufferGetSize(attrs, feeds.unk00);
    total = total + arrayBytes;
    if ((arg0->unk08 & 0x02000000) != 0) {
        block = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(total + sizeof(RWbaresourUnk03), 0x3050D);
        block->unk00.unk00 = 0;
        block->unk00.unk04 = 0;
        block->unk0C = arg1;
        block->unk08 = total;
        block->unk10 = &arg1->unk34;
        block->unk14 = _rxGCResEntryWaitDone;
        arg1->unk34 = block;
    } else {
        block = RwResourcesAllocateResEntry(arg2, arg3, total, _rxGCResEntryWaitDone);
    }
    cursor = (unsigned char *)&block[1];
    memset(cursor, 0, total);
    arrays = (RWvbufferUnk01 *)cursor;
    arrays->unk00 = (unsigned short)_RwDlTokenLastSeen;
    arrays->unk02 = arg1->unk78->unk06;
    arrays->unk04 = 0;
    if ((arg0->unk08 & 8) != 0) {
        layout = ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlWorldVtxFmtOffset))->unk00;
        if (layout == 0) {
            arrays->unk04 &= ~1;
            point = 0;
            while (point < arg1->unk82) {
                if (arg1->unk30[point].unk03 < 0xFF) {
                    arrays->unk04 |= 1;
                    break;
                }
                point = point + 1;
            }
        } else {
            if (layout->unk0A > 2) {
                arrays->unk04 |= 1;
            } else {
                arrays->unk04 &= ~1;
            }
        }
    }
    cursor = cursor + headBytes;
    cmdLists = (RWibufferUnk00 *)cursor;
    cursor = cursor + tableBytes;
    cursor = (unsigned char *)(((unsigned int)cursor + 0x1F) & ~0x1F);
    piece = 0;
    while (piece < arg1->unk78->unk04) {
        cmdBytes = _rwGCNDisplayListGetSize(attrs, 1, ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk04);
        _rwGCNDisplayListInitialize(&cmdLists[piece], piece, cmdBytes, cursor);
        IndexDataSetupFast(&routes, ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk00, arg0);
        _rwGCNDisplayListFill(attrs, &cmdLists[piece], &routes, ((RWbameshUnk05 *)&arg1->unk78[1])[piece].unk04, 0,
                              _rwGCNDisplayListGetStride(attrs), 1, opcode, &arg1->unk6C);
        cursor = cursor + cmdBytes;
        piece = piece + 1;
    }
    _rwGCNVertexBufferInitialize(attrs, arrays, feeds.unk00, cursor);
    _rwGCNVertexBufferFill(attrs, arrays, &feeds, 1, &arg1->unk6C);
    DCFlushRange(arrays, total);
    GXInvalidateVtxCache();
    return block;
}
