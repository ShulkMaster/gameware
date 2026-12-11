#include "gameware/p2dep.h"
#include "gameware/p2define.h"
#include "gameware/p2resort.h"
#include "gameware/p2altmdl.h"
#include "gameware/baerr.h"

void *memset(void *arg0, int arg1, unsigned int arg2);

static RWp2depUnk00 *_ReqCreate(RWp2coreUnk02 *arg0, unsigned int arg1)
{
    RWp2depUnk00 *set;

    set = StalacTiteAlloc(sizeof(RWp2depUnk00));
    if (set != 0) {
        set->unk0C = StalacTiteAlloc(arg1 * sizeof(RWp2depUnk01));
        if (set->unk0C != 0) {
            set->unk04 = arg1;
            set->unk00 = 0;
            set->unk10 = arg0;
            set->unk08 = 0;
            return set;
        }
    }
    return 0;
}

static RWp2depUnk01 *_ReqSearch4Cluster(RWp2depUnk00 *arg0, RWp2coreUnk10 *arg1)
{
    RWp2depUnk01 *row;
    unsigned int k;

    if (arg0->unk00 != 0) {
        row = arg0->unk0C;
        k = arg0->unk00;
        for (k = 0; k < arg0->unk00; k++) {
            if (row->unk00 == arg1) {
                return row;
            }
            row = row + 1;
        }
    }
    return 0;
}

static RWp2depUnk01 *_ReqAddEntry(RWp2depUnk00 *arg0, RWp2coreUnk10 *arg1, int arg2, unsigned int arg3,
                                  RWp2coreUnk02 *arg4)
{
    RWp2depUnk01 *row;

    row = _ReqSearch4Cluster(arg0, arg1);
    if (row != 0) {
        if (arg2 == 1) {
            row->unk04 = 1;
            row->unk20 = arg4;
        }
        return row;
    }
    row = arg0->unk0C + arg0->unk00;
    arg0->unk00 += 1;
    row->unk00 = arg1;
    row->unk04 = arg2;
    row->unk08 = arg3;
    row->unk10 = 0;
    row->unk14 = arg0;
    row->unk0C = 0;
    row->unk18 = 0;
    row->unk1C = 0xFFFFFFFF;
    row->unk20 = arg4;
    return row;
}

static void _ReqDeleteEntry(RWp2depUnk00 *arg0, RWp2depUnk01 *arg1)
{
    if (arg1 != arg0->unk0C + (arg0->unk00 - 1)) {
        *arg1 = arg0->unk0C[arg0->unk00 - 1];
    }
    arg0->unk00 = arg0->unk00 - 1;
}

static unsigned int _IoSpecSearch4Cluster(RWp2coreUnk07 *arg0, RWp2coreUnk10 *arg1)
{
    unsigned int k;

    for (k = 0; k < arg0->unk00; k++) {
        if (arg0->unk04[k].unk00 == arg1) {
            return k;
        }
    }
    return 0xFFFFFFFF;
}

static void _PropDownElimPath(RWp2coreUnk01 *arg0, RWp2coreUnk02 *arg1, RWp2coreUnk10 *arg2)
{
    RWp2depUnk01 *row;
    unsigned int o;
    RWp2coreUnk07 *ports;
    RWp2coreUnk09 *leg;
    unsigned int at;
    int mode;

    ports = &arg1->unk00->unk20;
    row = _ReqSearch4Cluster(arg1->unk1C->unk08, arg2);
    if (row != 0 && (row->unk08 -= 1) == 0) {
        _ReqDeleteEntry(arg1->unk1C->unk08, row);
        for (o = 0; o < arg1->unk04; o++) {
            if (arg1->unk08[o] != 0xFFFFFFFF) {
                leg = arg1->unk00->unk20.unk10 + o;
                at = _IoSpecSearch4Cluster(ports, arg2);
                mode = at == 0xFFFFFFFF ? leg->unk08 : leg->unk04[at];
                if (mode == 0) {
                    _PropDownElimPath(arg0, arg0->unk08 + arg1->unk08[o], arg2);
                }
            }
        }
    }
}

static RWp2depUnk02 *_ScopeTraceCreate(RWp2depUnk02 **arg0)
{
    RWp2depUnk02 *trace;

    trace = StalacTiteAlloc(sizeof(RWp2depUnk02));
    if (trace != 0) {
        trace->unk04 = 0;
        trace->unk00 = 0;
        trace->unk0C = 0;
        trace->unk08 = *arg0;
        *arg0 = trace;
        return trace;
    }
    return 0;
}

static void _ScopeTraceAddEntry(RWp2depUnk02 *arg0, RWp2depUnk01 *arg1)
{
    arg1->unk10 = arg0->unk00;
    arg0->unk00 = arg1;
}

static void _ScopeTraceMerge(RWp2depUnk02 **arg0, RWp2depUnk02 *arg1, RWp2depUnk02 *arg2)
{
    RWp2depUnk02 *tail;
    RWp2depUnk02 *keep;
    RWp2depUnk02 *drop;

    keep = arg1;
    drop = arg2;
    for (; keep->unk0C != 0; keep = keep->unk0C) {
    }
    for (; drop->unk0C != 0; drop = drop->unk0C) {
    }
    if (keep != drop) {
        for (tail = keep; tail->unk04 != 0; tail = tail->unk04) {
        }
        tail->unk04 = drop;
        drop->unk0C = keep;
        for (; *arg0 != drop; arg0 = &(*arg0)->unk08) {
        }
        *arg0 = (*arg0)->unk08;
    }
}

static unsigned int _PropagateDependenciesAndKillDeadPaths(RWp2coreUnk01 *arg0)
{
    unsigned int left;
    RWp2coreUnk02 *cur;
    RWp2coreUnk07 *ports;
    unsigned int k;
    unsigned int w;
    RWp2coreUnk10 *want;
    RWp2coreUnk10 *twin;
    unsigned int kinds;
    RWp2coreUnk02 *down;
    RWp2coreUnk09 *leg;
    RWp2depUnk01 *row;
    unsigned int at;
    int mode;
    unsigned int more;
    RWbaerrUnk01 noCluster;
    RWbaerrUnk01 twice;
    RWbaerrUnk01 noSet;
    RWbaerrUnk01 noPass;
    RWbaerrUnk01 clash;
    RWbaerrUnk01 noInput;

    left = arg0->unk04;
    cur = arg0->unk08 + (arg0->unk04 - 1);
    for (;;) {
        ports = &cur->unk00->unk20;
        for (k = 0; k < cur->unk00->unk20.unk00; k++) {
            want = cur->unk00->unk20.unk04[k].unk00;
            if (want == 0) {
                noCluster.unk00 = 1;
                noCluster.unk04 = _rwerror(0x1F, cur->unk00->unk00, k);
                RwErrorSet(&noCluster);
                return 0x1F;
            }
            for (w = k + 1; w < cur->unk00->unk20.unk00; w++) {
                twin = cur->unk00->unk20.unk04[w].unk00;
                if (want == twin) {
                    twice.unk00 = 1;
                    twice.unk04 = _rwerror(0x1E, cur->unk00->unk00, twin->unk00);
                    RwErrorSet(&twice);
                    return 0x1E;
                }
            }
        }
        kinds = PipelineCalcNumUniqueClusters(arg0);
        if ((cur->unk1C->unk08 = _ReqCreate(cur, kinds)) == 0) {
            noSet.unk00 = 1;
            noSet.unk04 = _rwerror(0x20);
            RwErrorSet(&noSet);
            return 0x20;
        }
        for (k = 0; k < cur->unk04; k++) {
            if (cur->unk08[k] != 0xFFFFFFFF) {
                down = arg0->unk08 + cur->unk08[k];
                leg = cur->unk00->unk20.unk10 + k;
                if (down->unk1C->unk08 == 0) {
                }
                for (w = 0; w < down->unk1C->unk08->unk00; w++) {
                    row = w < down->unk1C->unk08->unk00 ? down->unk1C->unk08->unk0C + w : 0;
                    at = _IoSpecSearch4Cluster(ports, row->unk00);
                    mode = at == 0xFFFFFFFF ? leg->unk08 : leg->unk04[at];
                    if (mode == 0) {
                        if (_ReqAddEntry(cur->unk1C->unk08, row->unk00, row->unk04, cur->unk1C->unk00,
                                         row->unk20) == 0) {
                            noPass.unk00 = 1;
                            noPass.unk04 = _rwerror(0x20);
                            RwErrorSet(&noPass);
                            return 0x20;
                        }
                    } else if (row->unk04 == 1) {
                        if (mode != 1) {
                            clash.unk00 = 1;
                            clash.unk04 = _rwerror(0x1D, row->unk00->unk00, row->unk20->unk00->unk00,
                                                   cur->unk00->unk00, k, leg->unk00);
                            RwErrorSet(&clash);
                            return 0x1D;
                        }
                    } else if (mode == 2) {
                        _PropDownElimPath(arg0, down, row->unk00);
                    }
                }
            }
        }
        for (k = 0; k < ports->unk00; k++) {
            if (ports->unk08[k] != 0 &&
                _ReqAddEntry(cur->unk1C->unk08, ports->unk04[k].unk00, ports->unk08[k], cur->unk1C->unk00, cur) == 0) {
                noInput.unk00 = 1;
                noInput.unk04 = _rwerror(0x20);
                RwErrorSet(&noInput);
                return 0x20;
            }
        }
        cur = cur - 1;
        more = --left;
        if (more == 0) {
            break;
        }
    }
    return 0;
}

static unsigned int _ForAllNodeReqsAddOutputClustersAndBuildContinuityBitfields(RWp2coreUnk01 *arg0)
{
    unsigned int left;
    RWp2coreUnk02 *cur;
    unsigned int k;
    RWp2coreUnk02 *down;
    RWp2coreUnk07 *ports;
    unsigned int w;
    RWp2coreUnk09 *leg;
    RWp2depUnk01 *row;
    unsigned int at;
    int mode;
    RWp2depUnk01 *hit;
    unsigned int more;
    RWbaerrUnk01 noOutput;
    RWbaerrUnk01 noPass;

    left = arg0->unk04;
    cur = arg0->unk08;
    for (;;) {
        ports = &cur->unk00->unk20;
        for (k = 0; k < ports->unk00; k++) {
            if (ports->unk04[k].unk04 != 0 && _ReqAddEntry(cur->unk1C->unk08, ports->unk04[k].unk00, 0, 1, cur) == 0) {
                noOutput.unk00 = 1;
                noOutput.unk04 = _rwerror(0x20);
                RwErrorSet(&noOutput);
                return 0x20;
            }
        }
        for (k = 0; k < cur->unk04; k++) {
            if (cur->unk08[k] != 0xFFFFFFFF) {
                down = arg0->unk08 + cur->unk08[k];
                leg = cur->unk00->unk20.unk10 + k;
                for (w = 0; w < down->unk1C->unk08->unk00; w++) {
                    row = w < down->unk1C->unk08->unk00 ? down->unk1C->unk08->unk0C + w : 0;
                    at = _IoSpecSearch4Cluster(ports, row->unk00);
                    mode = at == 0xFFFFFFFF ? leg->unk08 : leg->unk04[at];
                    if (mode == 2) {
                        continue;
                    }
                    if (mode != 0) {
                        if ((hit = _ReqAddEntry(cur->unk1C->unk08, row->unk00, 0, 1, cur)) == 0) {
                            noPass.unk00 = 1;
                            noPass.unk04 = _rwerror(0x20);
                            RwErrorSet(&noPass);
                            return 0x20;
                        }
                    } else {
                        hit = _ReqSearch4Cluster(cur->unk1C->unk08, row->unk00);
                    }
                    if (hit != 0) {
                        hit->unk18 |= 1U << k;
                    }
                }
            }
        }
        cur = cur + 1;
        more = --left;
        if (more == 0) {
            break;
        }
    }
    return 0;
}

static unsigned int _TraceClusterScopes(RWp2coreUnk01 *arg0, RWp2depUnk02 **arg1)
{
    unsigned int left;
    unsigned int w;
    RWp2coreUnk02 *cur;
    RWp2depUnk01 *row;
    unsigned int k;
    RWp2coreUnk02 *down;
    RWp2depUnk01 *need;
    RWp2depUnk01 *feed;
    unsigned int more;
    RWbaerrUnk01 noScope;

    left = arg0->unk04;
    cur = arg0->unk08;
    for (;;) {
        for (w = 0; w < cur->unk1C->unk08->unk00; w++) {
            row = w < cur->unk1C->unk08->unk00 ? cur->unk1C->unk08->unk0C + w : 0;
            if (row->unk0C == 0) {
                if ((row->unk0C = _ScopeTraceCreate(arg1)) == 0) {
                    noScope.unk00 = 1;
                    noScope.unk04 = _rwerror(0x20);
                    RwErrorSet(&noScope);
                    return 0x20;
                }
                _ScopeTraceAddEntry(row->unk0C, row);
            }
        }
        for (k = 0; k < cur->unk04; k++) {
            if (cur->unk08[k] != 0xFFFFFFFF) {
                down = arg0->unk08 + cur->unk08[k];
                for (w = 0; w < down->unk1C->unk08->unk00; w++) {
                    need = w < down->unk1C->unk08->unk00 ? down->unk1C->unk08->unk0C + w : 0;
                    if (need->unk04 != 0) {
                        feed = _ReqSearch4Cluster(cur->unk1C->unk08, need->unk00);
                        if (feed != 0) {
                            if ((feed->unk18 & (1U << k)) != 0) {
                                if (need->unk0C == 0) {
                                    _ScopeTraceAddEntry(feed->unk0C, need);
                                    need->unk0C = feed->unk0C;
                                } else {
                                    _ScopeTraceMerge(arg1, need->unk0C, feed->unk0C);
                                }
                            }
                        }
                    }
                }
            }
        }
        cur = cur + 1;
        more = --left;
        if (more == 0) {
            break;
        }
    }
    return 0;
}

static unsigned int _AssignClusterSlots(RWp2coreUnk01 *arg0, RWp2depUnk02 **arg1)
{
    unsigned int width;
    RWp2depUnk02 *trace;
    RWp2depUnk02 *part;
    unsigned int busy;
    unsigned int bit;
    RWp2depUnk01 *row;
    RWp2depUnk01 *walk;

    width = 0;
    trace = *arg1;
    while (trace != 0) {
        busy = 0;
        part = trace;
        do {
            row = part->unk00;
            while (row != 0) {
                busy = busy | row->unk14->unk08;
                row = row->unk10;
            }
            part = part->unk04;
        } while (part != 0);
        for (bit = 0; (busy & 1) != 0; bit++) {
            busy = busy >> 1;
        }
        if (bit >= width) {
            width = bit + 1;
        }
        part = trace;
        do {
            walk = part->unk00;
            while (walk != 0) {
                walk->unk1C = bit;
                walk->unk14->unk08 |= 1U << bit;
                walk = walk->unk10;
            }
            part = part->unk04;
        } while (part != 0);
        trace = trace->unk08;
    }
    arg0->unk0C = width;
    return 0;
}

static unsigned int _EnumPipelineClusters(RWp2depUnk02 *arg0, RWCBClusterEnum arg1, void *arg2)
{
    unsigned int tally;
    RWp2depUnk02 *trace;
    RWp2depUnk02 *seen;

    tally = 0;
    trace = arg0;
    while (trace != 0) {
        seen = arg0;
        while (seen != trace) {
            if (seen->unk00->unk00 == trace->unk00->unk00) {
                break;
            }
            seen = seen->unk08;
        }
        if (seen == trace) {
            if (arg1 != 0) {
                arg1(trace->unk00->unk00, tally, arg2);
            }
            tally++;
        }
        trace = trace->unk08;
    }
    return tally;
}

static unsigned int _CountHeadNodeRqdsAndOpts(RWp2coreUnk01 *arg0)
{
    RWp2coreUnk02 *head;
    unsigned int tally;
    unsigned int k;
    RWp2depUnk01 *row;

    head = arg0->unk08;
    tally = 0;
    for (k = 0; k < head->unk1C->unk08->unk00; k++) {
        row = k < head->unk1C->unk08->unk00 ? head->unk1C->unk08->unk0C + k : 0;
        if (row->unk04 == 1 || row->unk04 == 2) {
            tally++;
        }
    }
    return tally;
}

static void _WriteHeadNodeRqdsAndOpts2PipelineRequirements(RWp2coreUnk01 *arg0)
{
    unsigned int fill;
    unsigned int k;
    RWp2coreUnk02 *head;
    RWp2depUnk01 *row;
    RWp2depUnk04 *dst;

    head = arg0->unk08;
    fill = 0;
    for (k = 0; k < head->unk1C->unk08->unk00; k++) {
        row = k < head->unk1C->unk08->unk00 ? head->unk1C->unk08->unk0C + k : 0;
        if (row->unk04 == 1 || row->unk04 == 2) {
            dst = arg0->unk1C + fill++;
            dst->unk00 = row->unk00;
            dst->unk04 = row->unk04;
            dst->unk08 = row->unk1C;
        }
    }
    arg0->unk18 = fill;
    _rx_rxRadixExchangeSort(arg0->unk1C, arg0->unk18, sizeof(RWp2depUnk04), 0, 0, 0xFFFFFFFF);
}

static void _MyEnumPipelineClustersCallBack(RWp2coreUnk10 *arg0, unsigned int arg1, void *arg2)
{
    RWp2depUnk03 **first;
    RWp2depUnk03 *record;

    first = arg2;
    record = StalacMiteAlloc(sizeof(RWp2depUnk03));
    if (*first == 0) {
        *first = record;
    }
    record->unk00 = arg0;
    record->unk04 = arg0->unk08;
}

static unsigned int _ForAllNodesWriteClusterAllocations(RWp2coreUnk01 *arg0, RWp2depUnk02 *arg1)
{
    unsigned int heads;
    unsigned int unique;
    unsigned char *high;
    unsigned char *low;
    RWp2depUnk03 *records;
    RWp2coreUnk02 *cur;
    unsigned int pos;
    unsigned int q;
    unsigned int common;
    RWp2depUnk01 *row;
    unsigned int c;
    RWp2depUnk03 *hit;

    heads = _CountHeadNodeRqdsAndOpts(arg0);
    unique = _EnumPipelineClusters(arg1, 0, 0);
    high = StalacTiteAlloc(0);
    low = StalacMiteAlloc(0);
    pos = high - low;
    memset(low, 0, pos);
    arg0->unk14 = StalacMiteAlloc((arg0->unk0C - 1) * sizeof(RWp2altmdlUnk01) + sizeof(RWp2altmdlUnk02));
    arg0->unk14->unk02 = arg0->unk0C;
    arg0->unk14->unk04 = arg0;
    arg0->unk10 = 0;
    records = 0;
    _EnumPipelineClusters(arg1, _MyEnumPipelineClustersCallBack, &records);
    for (pos = 0; pos < arg0->unk04; pos++) {
        cur = arg0->unk08 + pos;
        if (arg0->unk0C != 0) {
            cur->unk0C = StalacMiteAlloc(arg0->unk0C * sizeof(RWp2depUnk03 *));
        }
        cur->unk10 = StalacMiteAlloc((arg0->unk0C + 1) * sizeof(unsigned int));
        if (cur->unk00->unk20.unk00 != 0) {
            cur->unk18 = StalacMiteAlloc(cur->unk00->unk20.unk00 * sizeof(unsigned int));
        }
        if (cur->unk00->unk34 != 0) {
            q = (cur->unk00->unk34 + 3) & 0xFFFFFFFC;
            cur->unk14 = StalacMiteAlloc(q);
        }
        common = 0xFFFFFFFF;
        for (q = 0; q < cur->unk1C->unk08->unk00; q++) {
            hit = 0;
            row = q < cur->unk1C->unk08->unk00 ? cur->unk1C->unk08->unk0C + q : 0;
            for (c = 0; c < unique; c++) {
                if (records[c].unk00 == row->unk00) {
                    hit = records + c;
                    break;
                }
            }
            cur->unk0C[row->unk1C] = hit;
            cur->unk10[row->unk1C + 1] = row->unk18;
            common = common & row->unk18;
        }
        *cur->unk10 = common;
        for (q = 0; q < cur->unk00->unk20.unk00; q++) {
            cur->unk18[q] = 0xFFFFFFFF;
            for (c = 0; c < arg0->unk0C; c++) {
                if (cur->unk0C[c] != 0) {
                    if (cur->unk0C[c]->unk00 == cur->unk00->unk20.unk04[q].unk00) {
                        cur->unk18[q] = c;
                        break;
                    }
                }
            }
        }
    }
    if (heads != 0) {
        arg0->unk1C = StalacMiteAlloc(heads * sizeof(RWp2depUnk04));
    }
    _WriteHeadNodeRqdsAndOpts2PipelineRequirements(arg0);
    return 0;
}

unsigned int _rxChaseDependencies(RWp2coreUnk01 *arg0)
{
    RWp2depUnk02 *traces;
    unsigned int status;

    traces = 0;
    status = _PropagateDependenciesAndKillDeadPaths(arg0);
    if (status == 0) {
        status = _ForAllNodeReqsAddOutputClustersAndBuildContinuityBitfields(arg0);
        if (status == 0) {
            status = _TraceClusterScopes(arg0, &traces);
            if (status == 0) {
                status = _AssignClusterSlots(arg0, &traces);
                if (status == 0) {
                    status = _ForAllNodesWriteClusterAllocations(arg0, traces);
                    if (status != 0) {
                    }
                }
            }
        }
    }
    return status;
}
