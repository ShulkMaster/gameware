#include "gameware/palquant.h"
#include "gameware/badevice.h"
#include "gameware/bamemory.h"

static unsigned int QuantDepth = 6;
static unsigned long splice[256];

static void ToMatchSpace(RWpalquantUnk00 *arg0)
{
    arg0->unk00 *= 0.5093697f;
    arg0->unk08 *= 0.19420783f;
}

static void FromMatchSpace(RWpalquantUnk00 *arg0)
{
    arg0->unk00 = arg0->unk00 / 0.5093697f;
    arg0->unk08 = arg0->unk08 / 0.19420783f;
}

static void InitLeaf(RWpalquantUnk01 *arg0)
{
    arg0->unk18 = 0;
    arg0->unk00 = 0.0f;
    arg0->unk04 = 0.0f;
    arg0->unk08 = 0.0f;
    arg0->unk0C = 0.0f;
    arg0->unk10 = 0.0f;
    arg0->unk14 = 0.0f;
}

static void LeafAddPixel(RWpalquantUnk01 *arg0, RWbaimageUnk01 *arg1, float arg2)
{
    unsigned char low;
    RWbaimageUnk01 trimmed;
    RWpalquantUnk00 tone;

    low = (1 << (8 - QuantDepth)) - 1;
    trimmed.unk00 = arg1->unk00 & low;
    trimmed.unk01 = arg1->unk01 & low;
    trimmed.unk02 = arg1->unk02 & low;
    trimmed.unk03 = arg1->unk03 & low;
    tone.unk00 = trimmed.unk00 * 0.003921569f;
    tone.unk04 = trimmed.unk01 * 0.003921569f;
    tone.unk08 = trimmed.unk02 * 0.003921569f;
    tone.unk0C = trimmed.unk03 * 0.003921569f;
    ToMatchSpace(&tone);
    arg0->unk00 = arg0->unk00 + arg2;
    arg0->unk14 = arg0->unk14 +
                  (tone.unk00 * tone.unk00 + tone.unk04 * tone.unk04 + tone.unk08 * tone.unk08 +
                          tone.unk0C * tone.unk0C) * arg2;
    tone.unk00 = tone.unk00 * arg2;
    tone.unk04 = tone.unk04 * arg2;
    tone.unk08 = tone.unk08 * arg2;
    tone.unk0C = tone.unk0C * arg2;
    arg0->unk04 = arg0->unk04 + tone.unk00;
    arg0->unk08 = arg0->unk08 + tone.unk04;
    arg0->unk0C = arg0->unk0C + tone.unk08;
    arg0->unk10 = arg0->unk10 + tone.unk0C;
}

static void LeafCalcStats(RWpalquantUnk01 *arg0, RWbaimageUnk01 *arg1)
{
    RWpalquantUnk00 tone;

    arg0->unk14 = arg0->unk14 - (arg0->unk04 * arg0->unk04 + arg0->unk08 * arg0->unk08 +
                                 arg0->unk0C * arg0->unk0C + arg0->unk10 * arg0->unk10) /
                                    arg0->unk00;
    if (arg0->unk14 < 0.0f) {
        arg0->unk14 = 0.0f;
    }
    tone.unk00 = arg1->unk00 * 0.003921569f;
    tone.unk04 = arg1->unk01 * 0.003921569f;
    tone.unk08 = arg1->unk02 * 0.003921569f;
    tone.unk0C = arg1->unk03 * 0.003921569f;
    ToMatchSpace(&tone);
    tone.unk00 = tone.unk00 * arg0->unk00;
    tone.unk04 = tone.unk04 * arg0->unk00;
    tone.unk08 = tone.unk08 * arg0->unk00;
    tone.unk0C = tone.unk0C * arg0->unk00;
    arg0->unk04 = arg0->unk04 + tone.unk00;
    arg0->unk08 = arg0->unk08 + tone.unk04;
    arg0->unk0C = arg0->unk0C + tone.unk08;
    arg0->unk10 = arg0->unk10 + tone.unk0C;
}

static void StatsAdd(RWpalquantUnk01 *arg0, RWpalquantUnk01 *arg1, RWpalquantUnk01 *arg2)
{
    float inv1;
    float inv2;
    RWpalquantUnk00 mean1;
    RWpalquantUnk00 mean2;

    arg0->unk14 = arg1->unk14 + arg2->unk14;
    if (arg1->unk00 > 0.0f) {
        if (arg2->unk00 > 0.0f) {
            inv1 = 1.0f / arg1->unk00;
            inv2 = 1.0f / arg2->unk00;
            mean1.unk00 = arg1->unk04 * inv1;
            mean1.unk04 = arg1->unk08 * inv1;
            mean1.unk08 = arg1->unk0C * inv1;
            mean1.unk0C = arg1->unk10 * inv1;
            mean2.unk00 = arg2->unk04 * inv2;
            mean2.unk04 = arg2->unk08 * inv2;
            mean2.unk08 = arg2->unk0C * inv2;
            mean2.unk0C = arg2->unk10 * inv2;
            mean1.unk00 = mean1.unk00 - mean2.unk00;
            mean1.unk04 = mean1.unk04 - mean2.unk04;
            mean1.unk08 = mean1.unk08 - mean2.unk08;
            mean1.unk0C = mean1.unk0C - mean2.unk0C;
            arg0->unk14 = arg0->unk14 + (mean1.unk00 * mean1.unk00 + mean1.unk04 * mean1.unk04 +
                                         mean1.unk08 * mean1.unk08 + mean1.unk0C * mean1.unk0C) /
                                            (inv1 + inv2);
        }
    }
    arg0->unk04 = arg1->unk04 + arg2->unk04;
    arg0->unk08 = arg1->unk08 + arg2->unk08;
    arg0->unk0C = arg1->unk0C + arg2->unk0C;
    arg0->unk10 = arg1->unk10 + arg2->unk10;
    arg0->unk00 = arg1->unk00 + arg2->unk00;
}

static void StatsSub(RWpalquantUnk01 *arg0, RWpalquantUnk01 *arg1, RWpalquantUnk01 *arg2)
{
    float inv2;
    float inv0;
    RWpalquantUnk00 mean2;
    RWpalquantUnk00 mean0;

    arg0->unk00 = arg1->unk00 - arg2->unk00;
    arg0->unk04 = arg1->unk04 - arg2->unk04;
    arg0->unk08 = arg1->unk08 - arg2->unk08;
    arg0->unk0C = arg1->unk0C - arg2->unk0C;
    arg0->unk10 = arg1->unk10 - arg2->unk10;
    arg0->unk14 = arg1->unk14 - arg2->unk14;
    if (arg0->unk00 > 0.0f) {
        if (arg2->unk00 > 0.0f) {
            inv2 = 1.0f / arg2->unk00;
            inv0 = 1.0f / arg0->unk00;
            mean2.unk00 = arg2->unk04 * inv2;
            mean2.unk04 = arg2->unk08 * inv2;
            mean2.unk08 = arg2->unk0C * inv2;
            mean2.unk0C = arg2->unk10 * inv2;
            mean0.unk00 = arg0->unk04 * inv0;
            mean0.unk04 = arg0->unk08 * inv0;
            mean0.unk08 = arg0->unk0C * inv0;
            mean0.unk0C = arg0->unk10 * inv0;
            mean2.unk00 = mean2.unk00 - mean0.unk00;
            mean2.unk04 = mean2.unk04 - mean0.unk04;
            mean2.unk08 = mean2.unk08 - mean0.unk08;
            mean2.unk0C = mean2.unk0C - mean0.unk0C;
            arg0->unk14 = arg0->unk14 - (mean2.unk00 * mean2.unk00 + mean2.unk04 * mean2.unk04 +
                                         mean2.unk08 * mean2.unk08 + mean2.unk0C * mean2.unk0C) /
                                            (inv2 + inv0);
        }
    }
}

static void RepresentativeColor(RWbaimageUnk01 *arg0, RWpalquantUnk01 *arg1)
{
    RWpalquantUnk00 tone;
    int level[4];

    tone.unk00 = arg1->unk04 * (1.0f / arg1->unk00);
    tone.unk04 = arg1->unk08 * (1.0f / arg1->unk00);
    tone.unk08 = arg1->unk0C * (1.0f / arg1->unk00);
    tone.unk0C = arg1->unk10 * (1.0f / arg1->unk00);
    FromMatchSpace(&tone);
    level[0] = tone.unk00 * 255.99f;
    level[1] = tone.unk04 * 255.99f;
    level[2] = tone.unk08 * 255.99f;
    level[3] = tone.unk0C * 255.99f;
    arg0->unk00 = 0xFF;
    if (level[0] < 0xFF) {
        arg0->unk00 = level[0];
    }
    arg0->unk01 = 0xFF;
    if (level[1] < 0xFF) {
        arg0->unk01 = level[1];
    }
    arg0->unk02 = 0xFF;
    if (level[2] < 0xFF) {
        arg0->unk02 = level[2];
    }
    arg0->unk03 = 0xFF;
    if (level[3] < 0xFF) {
        arg0->unk03 = level[3];
    }
}

static void InitBranch(RWpalquantUnk02 **arg0)
{
    int slot;

    slot = 0;
    while (slot < 16) {
        arg0[slot] = 0;
        slot++;
    }
}

static unsigned long GetOctAdr(RWbaimageUnk01 *arg0)
{
    int drop;

    drop = 8 - QuantDepth;
    return splice[arg0->unk03 >> drop] |
           ((splice[arg0->unk02 >> drop] << 1) | ((splice[arg0->unk00 >> drop] << 3) | (splice[arg0->unk01 >> drop] << 2)));
}

static RWpalquantUnk02 *AllocateToLeaf(RWpalquantUnk04 *arg0, RWpalquantUnk02 *arg1, unsigned long arg2, int arg3)
{
    RWpalquantUnk02 *made;

    if (!arg3) {
        return arg1;
    }
    if (arg1->unk1C[arg2 & 0xF] == 0) {
        made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(arg0->unk4004, 0x30411);
        arg1->unk1C[arg2 & 0xF] = made;
        InitBranch(made->unk1C);
        if (arg3 == 1) {
            InitLeaf(&made->unk00);
        }
    }
    return AllocateToLeaf(arg0, arg1->unk1C[arg2 & 0xF], arg2 >> 4, arg3 - 1);
}

void RwPalQuantAddImage(RWpalquantUnk04 *arg0, RWbaimageUnk00 *arg1, float arg2)
{
    int drop;
    int pitch;
    unsigned char *row;
    int rows;
    RWbaimageUnk01 *colors;
    int cols;
    unsigned char *pick;
    RWbaimageUnk01 *texel;
    RWbaimageUnk01 *seen;
    RWpalquantUnk02 *cell8;
    unsigned long code8;
    RWpalquantUnk02 *cell32;
    unsigned long code32;

    drop = 8 - QuantDepth;
    pitch = arg1->unk10;
    row = arg1->unk14;
    colors = arg1->unk18;
    rows = arg1->unk08;
    switch (arg1->unk0C) {
    case 4:
    case 8:
        while (rows--) {
            pick = row;
            cols = arg1->unk04;
            while (cols--) {
                seen = &colors[*pick];
                code8 = GetOctAdr(seen);
                cell8 = AllocateToLeaf(arg0, arg0->unk4000, code8, QuantDepth);
                LeafAddPixel(&cell8->unk00, seen, arg2);
                pick++;
            }
            row += pitch;
        }
        break;
    case 32:
        while (rows--) {
            texel = (RWbaimageUnk01 *)row;
            cols = arg1->unk04;
            while (cols--) {
                code32 = GetOctAdr(texel);
                cell32 = AllocateToLeaf(arg0, arg0->unk4000, code32, QuantDepth);
                LeafAddPixel(&cell32->unk00, texel, arg2);
                texel++;
            }
            row += pitch;
        }
        break;
    }
}

static void assignindex(RWpalquantUnk02 *arg0, int *arg1, int arg2, RWpalquantUnk03 *arg3, int arg4)
{
    int corner[4];
    RWpalquantUnk03 span;
    int delta0;
    int delta1;
    int delta2;
    int delta3;
    int slot;

    if (arg0 == 0) {
        return;
    }
    span.unk00[0] = arg1[0];
    span.unk00[1] = arg1[1];
    span.unk00[2] = arg1[2];
    span.unk00[3] = arg1[3];
    span.unk10[0] = arg1[0] + (1 << arg2);
    span.unk10[1] = arg1[1] + (1 << arg2);
    span.unk10[2] = arg1[2] + (1 << arg2);
    span.unk10[3] = arg1[3] + (1 << arg2);
    delta0 = span.unk10[0] - arg3->unk00[0];
    delta1 = span.unk10[1] - arg3->unk00[1];
    delta2 = span.unk10[2] - arg3->unk00[2];
    delta3 = span.unk10[3] - arg3->unk00[3];
    if (delta0 <= 0 || delta1 <= 0 || delta2 <= 0 || delta3 <= 0) {
        return;
    }
    delta0 = span.unk00[0] - arg3->unk10[0];
    delta1 = span.unk00[1] - arg3->unk10[1];
    delta2 = span.unk00[2] - arg3->unk10[2];
    delta3 = span.unk00[3] - arg3->unk10[3];
    if (delta0 >= 0 || delta1 >= 0 || delta2 >= 0 || delta3 >= 0) {
        return;
    }
    if (arg2 == 0) {
        arg0->unk00.unk18 = arg4;
        return;
    }
    arg2--;
    for (slot = 0; slot < 16; slot++) {
        corner[0] = arg1[0] + (((slot >> 3) & 1) << arg2);
        corner[1] = arg1[1] + (((slot >> 2) & 1) << arg2);
        corner[2] = arg1[2] + (((slot >> 1) & 1) << arg2);
        corner[3] = arg1[3] + ((slot & 1) << arg2);
        assignindex(arg0->unk1C[slot], corner, arg2, arg3, arg4);
    }
}

static void AssignPalIndex(RWpalquantUnk02 *arg0, RWpalquantUnk03 *arg1, int arg2)
{
    int base[4];

    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    base[3] = 0;
    assignindex(arg0, base, QuantDepth, arg1, arg2);
}

static void addvolume(RWpalquantUnk02 *arg0, int *arg1, int arg2, RWpalquantUnk03 *arg3,
                      RWpalquantUnk01 *arg4)
{
    int corner[4];
    RWpalquantUnk03 span;
    int delta0;
    int delta1;
    int delta2;
    int delta3;
    int slot;

    if (arg0 == 0) {
        return;
    }
    span.unk00[0] = arg1[0];
    span.unk00[1] = arg1[1];
    span.unk00[2] = arg1[2];
    span.unk00[3] = arg1[3];
    span.unk10[0] = arg1[0] + (1 << arg2);
    span.unk10[1] = arg1[1] + (1 << arg2);
    span.unk10[2] = arg1[2] + (1 << arg2);
    span.unk10[3] = arg1[3] + (1 << arg2);
    delta0 = span.unk10[0] - arg3->unk00[0];
    delta1 = span.unk10[1] - arg3->unk00[1];
    delta2 = span.unk10[2] - arg3->unk00[2];
    delta3 = span.unk10[3] - arg3->unk00[3];
    if (delta0 <= 0 || delta1 <= 0 || delta2 <= 0 || delta3 <= 0) {
        return;
    }
    delta0 = span.unk00[0] - arg3->unk10[0];
    delta1 = span.unk00[1] - arg3->unk10[1];
    delta2 = span.unk00[2] - arg3->unk10[2];
    delta3 = span.unk00[3] - arg3->unk10[3];
    if (delta0 >= 0 || delta1 >= 0 || delta2 >= 0 || delta3 >= 0) {
        return;
    }
    delta0 = span.unk00[0] - arg3->unk00[0];
    delta1 = span.unk00[1] - arg3->unk00[1];
    delta2 = span.unk00[2] - arg3->unk00[2];
    delta3 = span.unk00[3] - arg3->unk00[3];
    if (delta0 >= 0 && delta1 >= 0 && delta2 >= 0 && delta3 >= 0) {
        delta0 = arg3->unk10[0] - span.unk10[0];
        delta1 = arg3->unk10[1] - span.unk10[1];
        delta2 = arg3->unk10[2] - span.unk10[2];
        delta3 = arg3->unk10[3] - span.unk10[3];
        if (delta0 >= 0 && delta1 >= 0 && delta2 >= 0 && delta3 >= 0) {
            StatsAdd(arg4, arg4, &arg0->unk00);
            return;
        }
    }
    if (arg2 > 0) {
        arg2--;
        for (slot = 0; slot < 16; slot++) {
            corner[0] = arg1[0] + (((slot >> 3) & 1) << arg2);
            corner[1] = arg1[1] + (((slot >> 2) & 1) << arg2);
            corner[2] = arg1[2] + (((slot >> 1) & 1) << arg2);
            corner[3] = arg1[3] + ((slot & 1) << arg2);
            addvolume(arg0->unk1C[slot], corner, arg2, arg3, arg4);
        }
    }
}

static RWpalquantUnk01 *BoxStats(RWpalquantUnk01 *arg0, RWpalquantUnk02 *arg1, RWpalquantUnk03 *arg2)
{
    int base[4];

    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    base[3] = 0;
    InitLeaf(arg0);
    addvolume(arg1, base, QuantDepth, arg2, arg0);
    return arg0;
}

static float FindBestCut(RWpalquantUnk02 *arg0, RWpalquantUnk03 *arg1, int arg2, int *arg3, RWpalquantUnk01 *arg4)
{
    RWpalquantUnk03 trial;
    RWpalquantUnk01 part;
    RWpalquantUnk01 rest;
    float least;
    float sum;
    int mid;
    int low;
    int high;

    least = arg4->unk14;
    trial = *arg1;
    low = arg1->unk00[arg2];
    high = arg1->unk10[arg2];
    while (high - low > 1) {
        mid = low + ((high - low) >> 1);
        trial.unk10[arg2] = mid;
        BoxStats(&part, arg0, &trial);
        StatsSub(&rest, arg4, &part);
        if (part.unk00 == 0.0f) {
            low = mid;
            continue;
        }
        if (rest.unk00 == 0.0f) {
            high = mid;
            continue;
        }
        sum = part.unk14 + rest.unk14;
        if (sum < least) {
            least = sum;
            arg3[arg2] = trial.unk10[arg2];
        }
        if (part.unk14 < rest.unk14) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return least;
}

static int nCut(RWpalquantUnk02 *arg0, RWpalquantUnk01 *arg1, RWpalquantUnk03 *arg2, RWpalquantUnk03 *arg3)
{
    float scores[4];
    int splitAt[4];
    int lane;
    int pick;

    scores[0] = FindBestCut(arg0, arg2, 0, splitAt, arg1);
    scores[1] = FindBestCut(arg0, arg2, 1, splitAt, arg1);
    scores[2] = FindBestCut(arg0, arg2, 2, splitAt, arg1);
    scores[3] = FindBestCut(arg0, arg2, 3, splitAt, arg1);
    pick = 0;
    for (lane = 0; lane < 4; lane++) {
        if (scores[lane] < scores[pick]) {
            pick = lane;
        }
    }
    if (scores[pick] < arg1->unk14) {
        *arg3 = *arg2;
        arg2->unk10[pick] = arg3->unk00[pick] = (unsigned char)splitAt[pick];
        return 1;
    }
    return 0;
}

static RWpalquantUnk01 *CalcNodeWeights(RWpalquantUnk02 *arg0, RWbaimageUnk01 *arg1, int arg2)
{
    RWbaimageUnk01 corner;
    RWpalquantUnk01 *total;
    RWpalquantUnk01 *part;
    int scale;
    int slot;

    total = 0;
    if (arg0 != 0) {
        total = &arg0->unk00;
        if (arg2 > 0) {
            InitLeaf(total);
            for (slot = 0; slot < 16; slot++) {
                scale = arg2 - 1 + (8 - QuantDepth);
                corner.unk00 = arg1->unk00 + (((slot >> 3) & 1) << scale);
                corner.unk01 = arg1->unk01 + (((slot >> 2) & 1) << scale);
                corner.unk02 = arg1->unk02 + (((slot >> 1) & 1) << scale);
                corner.unk03 = arg1->unk03 + ((slot & 1) << scale);
                part = CalcNodeWeights(arg0->unk1C[slot], &corner, arg2 - 1);
                if (part != 0) {
                    StatsAdd(total, total, part);
                }
            }
        } else {
            LeafCalcStats(total, arg1);
        }
    }
    return total;
}

static int CountLeafs(RWpalquantUnk02 *arg0, int arg1)
{
    int slot;
    int found;

    found = 0;
    if (arg0 != 0) {
        if (arg1 > 0) {
            for (slot = 0; slot < 16; slot++) {
                found = found + CountLeafs(arg0->unk1C[slot], arg1 - 1);
            }
        } else {
            found = 1;
        }
    }
    return found;
}

static int ExtractNodes(RWpalquantUnk02 *arg0, RWbaimageUnk01 *arg1, int arg2, int arg3)
{
    int slot;

    if (arg0 != 0) {
        if (arg3 > 0) {
            for (slot = 0; slot < 16; slot++) {
                arg2 = ExtractNodes(arg0->unk1C[slot], arg1, arg2, arg3 - 1);
            }
        } else {
            RepresentativeColor(&arg1[arg2], &arg0->unk00);
            arg0->unk00.unk18 = arg2;
            arg2 = arg2 + 1;
        }
    }
    return arg2;
}

static unsigned char GetIndex(RWpalquantUnk02 *arg0, unsigned long arg1, int arg2)
{
    unsigned char found;

    if (arg2 == 0) {
        found = arg0->unk00.unk18;
    } else {
        found = GetIndex(arg0->unk1C[arg1 & 0xF], arg1 >> 4, arg2 - 1);
    }
    return found;
}

int RwPalQuantResolvePalette(RWbaimageUnk01 *arg0, int arg1, RWpalquantUnk04 *arg2)
{
    RWbaimageUnk01 start = {0, 0, 0, 0};
    int slot;
    int kept;
    int leaves;
    int pick;
    float peak;
    int scan;

    CalcNodeWeights(arg2->unk4000, &start, QuantDepth);
    for (slot = 0; slot < arg1; slot++) {
        arg0[slot].unk00 = 0;
        arg0[slot].unk01 = 0;
        arg0[slot].unk02 = 0;
        arg0[slot].unk03 = 0;
    }
    kept = arg1;
    leaves = CountLeafs(arg2->unk4000, QuantDepth);
    if (leaves <= kept) {
        kept = leaves;
        ExtractNodes(arg2->unk4000, arg0, 0, QuantDepth);
    } else {
        arg2->unk0000[0].unk00[0] = 0;
        arg2->unk0000[0].unk00[1] = 0;
        arg2->unk0000[0].unk00[2] = 0;
        arg2->unk0000[0].unk00[3] = 0;
        arg2->unk0000[0].unk10[0] = 1 << QuantDepth;
        arg2->unk0000[0].unk10[1] = 1 << QuantDepth;
        arg2->unk0000[0].unk10[2] = 1 << QuantDepth;
        arg2->unk0000[0].unk10[3] = 1 << QuantDepth;
        BoxStats(arg2->unk2400, arg2->unk4000, arg2->unk0000);
        arg2->unk2000[0] = arg2->unk2400[0].unk14;
        for (slot = 1; slot < kept; slot++) {
            pick = -1;
            peak = 0.0f;
            for (scan = 0; scan < slot; scan++) {
                if (arg2->unk2000[scan] > peak) {
                    peak = arg2->unk2000[scan];
                    pick = scan;
                }
            }
            if (pick == -1) {
                break;
            }
            if (nCut(arg2->unk4000, &arg2->unk2400[pick], &arg2->unk0000[pick], &arg2->unk0000[slot]) != 0) {
                BoxStats(&arg2->unk2400[pick], arg2->unk4000, &arg2->unk0000[pick]);
                BoxStats(&arg2->unk2400[slot], arg2->unk4000, &arg2->unk0000[slot]);
                arg2->unk2000[pick] = arg2->unk2400[pick].unk14;
                arg2->unk2000[slot] = arg2->unk2400[slot].unk14;
            } else {
                arg2->unk2000[pick] = 0.0f;
                slot = slot - 1;
            }
        }
        for (slot = 0; slot < kept; slot++) {
            AssignPalIndex(arg2->unk4000, &arg2->unk0000[slot], slot);
            RepresentativeColor(&arg0[slot], &arg2->unk2400[slot]);
        }
    }
    return kept;
}

void RwPalQuantMatchImage(unsigned char *arg0, int arg1, int arg2, int arg3, RWpalquantUnk04 *arg4,
                          RWbaimageUnk00 *arg5)
{
    int colors;
    int pitch;
    unsigned char *row;
    unsigned int rows;
    unsigned char *out;
    unsigned int cols;
    unsigned int pos;
    unsigned long code;
    unsigned char hit;

    pitch = arg5->unk10;
    row = arg5->unk14;
    colors = 1 << arg2;
    if (arg2 == 4 && arg3 == 1) {
        switch (arg5->unk0C) {
        case 4:
        case 8: {
            RWbaimageUnk01 *table;

            table = arg5->unk18;
            rows = arg5->unk08;
            while (rows--) {
                unsigned char *pick;

                pick = row;
                out = arg0;
                cols = arg5->unk04;
                for (pos = 0; pos < cols; pos++) {
                    RWbaimageUnk01 *seen;

                    seen = &table[*pick++];
                    code = GetOctAdr(seen);
                    hit = GetIndex(arg4->unk4000, code, QuantDepth);
                    if (pos & 1) {
                        *out &= 0x0F;
                        *out |= (hit & 0x0F) << 4;
                        out++;
                    } else {
                        *out &= 0xF0;
                        *out |= hit & 0x0F;
                    }
                }
                row += pitch;
                arg0 += arg1;
            }
            break;
        }
        case 32: {
            rows = arg5->unk08;
            while (rows--) {
                RWbaimageUnk01 *texel;

                texel = (RWbaimageUnk01 *)row;
                out = arg0;
                cols = arg5->unk04;
                for (pos = 0; pos < cols; pos++) {
                    RWbaimageUnk01 *seen;

                    seen = texel++;
                    code = GetOctAdr(seen);
                    hit = GetIndex(arg4->unk4000, code, QuantDepth);
                    if (pos & 1) {
                        *out &= 0x0F;
                        *out |= (hit & 0x0F) << 4;
                        out++;
                    } else {
                        *out &= 0xF0;
                        *out |= hit & 0x0F;
                    }
                }
                row += pitch;
                arg0 += arg1;
            }
            break;
        }
        }
    } else {
        switch (arg5->unk0C) {
        case 4:
        case 8: {
            RWbaimageUnk01 *table;

            table = arg5->unk18;
            rows = arg5->unk08;
            while (rows--) {
                unsigned char *pick;

                pick = row;
                out = arg0;
                cols = arg5->unk04;
                while (cols--) {
                    RWbaimageUnk01 *seen;

                    seen = &table[*pick++];
                    code = GetOctAdr(seen);
                    hit = GetIndex(arg4->unk4000, code, QuantDepth);
                    *out = hit;
                    out++;
                }
                row += pitch;
                arg0 += arg1;
            }
            break;
        }
        case 32: {
            rows = arg5->unk08;
            while (rows--) {
                RWbaimageUnk01 *texel;

                texel = (RWbaimageUnk01 *)row;
                out = arg0;
                cols = arg5->unk04;
                while (cols--) {
                    RWbaimageUnk01 *seen;

                    seen = texel++;
                    code = GetOctAdr(seen);
                    hit = GetIndex(arg4->unk4000, code, QuantDepth);
                    *out = hit;
                    out++;
                }
                row += pitch;
                arg0 += arg1;
            }
            break;
        }
        }
    }
}

int RwPalQuantInit(RWpalquantUnk04 *arg0)
{
    unsigned int entry;
    unsigned int bit;
    unsigned int count;
    unsigned long spread;
    int part;

    count = 1 << QuantDepth;
    for (entry = 0; entry < count; entry++) {
        spread = 0;
        for (bit = 0; bit < QuantDepth; bit++) {
            if (entry & (1 << bit)) {
                part = 1 << (4 * (QuantDepth - 1 - bit));
            } else {
                part = 0;
            }
            spread = spread | part;
        }
        splice[entry] = spread;
    }
    arg0->unk4004 = RwFreeListCreate(sizeof(RWpalquantUnk02), 0x400, 4, 0x30411);
    arg0->unk4000 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(arg0->unk4004, 0x30411);
    InitBranch(arg0->unk4000->unk1C);
    return 1;
}

static void DeleteOctTree(RWpalquantUnk04 *arg0, RWpalquantUnk02 *arg1, int arg2)
{
    int slot;

    if (arg1 == 0) {
        return;
    }
    if (arg2 > 0) {
        for (slot = 0; slot < 16; slot++) {
            DeleteOctTree(arg0, arg1->unk1C[slot], arg2 - 1);
        }
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(arg0->unk4004, arg1);
}

void RwPalQuantTerm(RWpalquantUnk04 *arg0)
{
    DeleteOctTree(arg0, arg0->unk4000, QuantDepth);
    arg0->unk4000 = 0;
    RwFreeListDestroy(arg0->unk4004);
}
