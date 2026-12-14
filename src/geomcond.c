#include "gameware/geomcond.h"
#include "gameware/badevice.h"
#include "gameware/imports.h"

static unsigned int TypeGetSize(unsigned int arg0)
{
    switch (arg0) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 6:
        return 4;
    case 7:
        return 8;
    case 8:
        return 12;
    case 9:
        return 16;
    case 10:
        return 4;
    default:
        return 0;
    }
}

static int TypeCheckEqual(unsigned int arg0, unsigned char *arg1, unsigned char *arg2)
{
    switch (arg0) {
    case 1:
        return *arg1 == *arg2;
    case 2:
        return *(unsigned short *)arg1 == *(unsigned short *)arg2;
    case 3:
        return *arg1 == *arg2 && *(arg1 + 1) == *(arg2 + 1) && *(arg1 + 2) == *(arg2 + 2);
    case 4:
        return *(unsigned int *)arg1 == *(unsigned int *)arg2;
    case 6:
        return *(unsigned int *)arg1 == *(unsigned int *)arg2;
    case 7:
        return *(unsigned int *)arg1 == *(unsigned int *)arg2 &&
               *(unsigned int *)(arg1 + 4) == *(unsigned int *)(arg2 + 4);
    case 8:
        return *(unsigned int *)arg1 == *(unsigned int *)arg2 &&
               *(unsigned int *)(arg1 + 4) == *(unsigned int *)(arg2 + 4) &&
               *(unsigned int *)(arg1 + 8) == *(unsigned int *)(arg2 + 8);
    case 9:
        return *(unsigned int *)arg1 == *(unsigned int *)arg2 &&
               *(unsigned int *)(arg1 + 4) == *(unsigned int *)(arg2 + 4) &&
               *(unsigned int *)(arg1 + 8) == *(unsigned int *)(arg2 + 8) &&
               *(unsigned int *)(arg1 + 12) == *(unsigned int *)(arg2 + 12);
    case 10:
        return *(unsigned int *)arg1 == *(unsigned int *)arg2;
    default:
        return 0;
    }
}

static void IndicesRemap(unsigned short *arg0, unsigned short *arg1, int *arg2, unsigned int arg3)
{
    unsigned int at;
    unsigned short below;
    int dropped;
    unsigned short vertex;

    for (at = 0; at < arg3; at++) {
        dropped = 0;
        if (arg2[arg1[at]] != -1) {
            vertex = arg2[arg1[at]];
        } else {
            vertex = arg1[at];
        }
        for (below = 0; below < vertex; below++) {
            if (arg2[below] != -1) {
                dropped = dropped + 1;
            }
        }
        arg0[at] = (unsigned short)(vertex - dropped);
    }
}

unsigned short **IndexDataCreateRemapped(RWgeomcondUnk00 *arg0, unsigned short **arg1, unsigned int arg2,
                                         unsigned int arg3)
{
    unsigned int at;
    unsigned short **table;
    unsigned int cursor;
    unsigned int bytes = arg2 * sizeof(unsigned short *);

    bytes = bytes + arg2 * (arg3 * 2);
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x3050D);
    if (table == 0) {
        return 0;
    }
    memset(table, 0, arg2 * sizeof(unsigned short *));
    cursor = arg2 * sizeof(unsigned short *);
    for (at = 0; at < arg2; at++) {
        table[at] = (unsigned short *)&((unsigned char *)table)[cursor];
        cursor = cursor + arg3 * 2;
    }
    for (at = 0; at < arg2; at++) {
        IndicesRemap(table[at], arg1[at], arg0[at].unk00, arg3);
    }
    return table;
}

RWgeomcondUnk01 *VertexDataCreateRemapped(RWgeomcondUnk00 *arg0, RWgeomcondUnk02 *arg1, unsigned int arg2,
                                          unsigned int arg3)
{
    RWgeomcondUnk01 *table;
    unsigned int bytes = arg2 * sizeof(RWgeomcondUnk01);
    unsigned int cursor;
    unsigned int at;
    unsigned int vertex;
    unsigned char *from;
    unsigned char *to;

    for (at = 0; at < arg2; at++) {
        bytes = bytes + TypeGetSize(arg1[at].unk04) * arg0[at].unk04;
    }
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x3050D);
    if (table == 0) {
        return 0;
    }
    memset(table, 0, arg2 * sizeof(RWgeomcondUnk01));
    cursor = arg2 * sizeof(RWgeomcondUnk01);
    for (at = 0; at < arg2; at++) {
        table[at].unk00 = &((unsigned char *)table)[cursor];
        cursor = cursor + TypeGetSize(arg1[at].unk04) * arg0[at].unk04;
    }
    for (at = 0; at < arg2; at++) {
        bytes = TypeGetSize(arg1[at].unk04);
        from = arg1[at].unk00;
        to = table[at].unk00;
        for (vertex = 0; vertex < arg3; vertex++) {
            if (arg0[at].unk00[vertex] == -1) {
                memcpy(to, from, bytes);
                to = to + bytes;
            }
            from = from + bytes;
        }
        table[at].unk04 = arg0[at].unk04;
    }
    return table;
}

RWgeomcondUnk00 *VertexDataCreateMaps(RWgeomcondUnk02 *arg0, unsigned int arg1, unsigned int arg2)
{
    RWgeomcondUnk00 *table;
    unsigned int cells;
    unsigned int bytes;
    unsigned int cursor;
    unsigned int at;
    unsigned int first;
    unsigned int other;
    int match;
    signed char slot;
    signed char peer;
    unsigned int peerBytes;

    cells = arg1 * arg2;
    bytes = arg1 * sizeof(RWgeomcondUnk00) + cells * sizeof(int);
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x3050D);
    if (table == 0) {
        return 0;
    }
    memset(table, 0, arg1 * sizeof(RWgeomcondUnk00));
    cursor = arg1 * sizeof(RWgeomcondUnk00);
    for (at = 0; at < cells; at++) {
        ((int *)&table[arg1])[at] = -1;
    }
    for (at = 0; at < arg1; at++) {
        table[at].unk00 = (int *)&((unsigned char *)table)[cursor];
        table[at].unk04 = arg2;
        cursor = cursor + arg2 * 4;
    }
    for (at = 0; at < arg1; at++) {
        bytes = TypeGetSize(arg0[at].unk04);
        for (first = 0; first < arg2; first++) {
            if (table[at].unk00[first] == -1) {
                for (other = first; other < arg2; other++) {
                    if (first == other) {
                        continue;
                    }
                    if (TypeCheckEqual(arg0[at].unk04, &arg0[at].unk00[bytes * first],
                                       &arg0[at].unk00[bytes * other]) == 0) {
                        continue;
                    }
                    match = 1;
                    slot = 0;
                    peer = arg0[at].unk08[slot];
                    peerBytes = TypeGetSize(arg0[peer].unk04);
                    while (peer >= 0) {
                        if (TypeCheckEqual(arg0[peer].unk04, &arg0[peer].unk00[peerBytes * first],
                                           &arg0[peer].unk00[peerBytes * other]) == 0) {
                            match = 0;
                            break;
                        }
                        slot += 1;
                        peer = arg0[at].unk08[slot];
                        peerBytes = TypeGetSize(arg0[peer].unk04);
                    }
                    if (match != 0) {
                        table[at].unk00[other] = first;
                        table[at].unk04 -= 1;
                    }
                }
            }
        }
    }
    return table;
}
