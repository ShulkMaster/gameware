#include "gameware/stdkey.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/version.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

static inline void fn_rotationFromQuat(RWbavectorUnk03 *arg0, RWrtquatUnk00 *arg1)
{
    float qr;
    float qk;
    float qj;
    float qi;
    float terms[9];

    qi = arg1->unk00;
    qj = arg1->unk04;
    qk = arg1->unk08;
    qr = arg1->unk0C;
    terms[6] = qi * qi;
    terms[7] = qj * qj;
    terms[8] = qk * qk;
    terms[3] = qj * qk;
    terms[4] = qk * qi;
    terms[5] = qi * qj;
    terms[0] = qr * qi;
    terms[1] = qr * qj;
    terms[2] = qr * qk;
    arg0->unk00.unk00 = 1.0f - (terms[7] + terms[8]) * 2.0f;
    arg0->unk00.unk04 = (terms[5] + terms[2]) * 2.0f;
    arg0->unk00.unk08 = (terms[4] - terms[1]) * 2.0f;
    arg0->unk10.unk00 = (terms[5] - terms[2]) * 2.0f;
    arg0->unk10.unk04 = 1.0f - (terms[6] + terms[8]) * 2.0f;
    arg0->unk10.unk08 = (terms[3] + terms[0]) * 2.0f;
    arg0->unk20.unk00 = (terms[4] + terms[1]) * 2.0f;
    arg0->unk20.unk04 = (terms[3] - terms[0]) * 2.0f;
    arg0->unk20.unk08 = 1.0f - (terms[6] + terms[7]) * 2.0f;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void RpHAnimKeyFrameApply(void *arg0, void *arg1)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void RpHAnimStdKeyFrameToMatrix(void *arg0, void *arg1)
#endif
{
    RWstdkeyUnk00 *src;

    src = arg1;
    fn_rotationFromQuat(arg0, &src->unk08);
    ((RWbavectorUnk03 *)arg0)->unk30.unk00 = 0.0f;
    ((RWbavectorUnk03 *)arg0)->unk30.unk04 = 0.0f;
    ((RWbavectorUnk03 *)arg0)->unk30.unk08 = 0.0f;
    ((RWbavectorUnk03 *)arg0)->unk0C = 3;
    ((RWbavectorUnk03 *)arg0)->unk30.unk00 = src->unk18.unk00;
    ((RWbavectorUnk03 *)arg0)->unk30.unk04 = src->unk18.unk04;
    ((RWbavectorUnk03 *)arg0)->unk30.unk08 = src->unk18.unk08;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void RpHAnimKeyFrameInterpolate(void *arg0, void *arg1, void *arg2, float arg3)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void RpHAnimStdKeyFrameInterpolate(void *arg0, void *arg1, void *arg2, float arg3)
#endif
{
    RWstdkeyUnk00 *dst;
    RWstdkeyUnk00 *first;
    RWstdkeyUnk00 *second;
    float take;
    float cosine;
    float keep;
    float arc;
    float scale;
    int opposite;
    int straight;
    float sum;
    float fix;
    float probe;
    int raw;
    int mag;
    float sqr;
    float numer;
    float denom;
    float quot;
    float root;
    float head;
    float headCopy;
    int headRaw;
    int headCut;
    float sqA;
    float cubeA;
    float polyA;
    float sqB;
    float cubeB;
    float polyB;
    float sqC;
    float cubeC;
    float polyC;

    dst = arg0;
    first = arg1;
    second = arg2;
    cosine = first->unk08.unk00 * second->unk08.unk00 + first->unk08.unk04 * second->unk08.unk04 + first->unk08.unk08 * second->unk08.unk08 + first->unk08.unk0C * second->unk08.unk0C;
    take = (arg3 - first->unk04) / (second->unk04 - first->unk04);
    dst->unk18.unk00 = first->unk18.unk00 + take * (second->unk18.unk00 - first->unk18.unk00);
    dst->unk18.unk04 = first->unk18.unk04 + take * (second->unk18.unk04 - first->unk18.unk04);
    dst->unk18.unk08 = first->unk18.unk08 + take * (second->unk18.unk08 - first->unk18.unk08);
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    dst->unk04 = arg3;
#endif
    opposite = cosine < 0.0f;
    if (opposite) {
        cosine = -cosine;
        second->unk08.unk00 = -second->unk08.unk00;
        second->unk08.unk04 = -second->unk08.unk04;
        second->unk08.unk08 = -second->unk08.unk08;
        second->unk08.unk0C = -second->unk08.unk0C;
    }
    keep = 1.0f - take;
    straight = cosine >= 0.999f;
    if (!straight) {
        probe = cosine;
        raw = *(int *)&probe;
        mag = raw & ~0x80000000;
        if (mag >= 0x3F800000) {
            if (raw > 0) {
                arc = 0.0f;
            } else {
                arc = 3.14159274f;
            }
        } else if (mag < 0x3F000000) {
            if (mag <= 0x23000000) {
                arc = 1.57079637f;
            } else {
                sqr = cosine * cosine;
                numer = (0.166666672f + sqr * (-0.325565815f + sqr * (0.201212525f + sqr * (-0.0400555357f + sqr * (0.000791535014f + sqr * 3.47933092e-05f))))) * sqr;
                denom = sqr * (-2.40339494f + sqr * (2.02094579f + sqr * (-0.68828398f + sqr * 0.077038154f))) + 1.0f;
                quot = numer / denom;
                arc = 1.57079625f - (cosine - (7.54978942e-08f - cosine * quot));
            }
        } else if (raw < 0) {
            sqr = 0.5f * (1.0f + cosine);
            numer = (0.166666672f + sqr * (-0.325565815f + sqr * (0.201212525f + sqr * (-0.0400555357f + sqr * (0.000791535014f + sqr * 3.47933092e-05f))))) * sqr;
            denom = sqr * (-2.40339494f + sqr * (2.02094579f + sqr * (-0.68828398f + sqr * 0.077038154f))) + 1.0f;
            root = _rwSqrt(sqr);
            quot = numer / denom;
            sum = quot * root - 7.54978942e-08f;
            arc = 3.1415925f - (root + sum) * 2.0f;
        } else {
            sqr = 0.5f * (1.0f - cosine);
            root = _rwSqrt(sqr);
            head = root;
            headCopy = head;
            headRaw = *(int *)&headCopy;
            headCut = headRaw & 0xFFFFF000;
            head = *(float *)&headCut;
            fix = (sqr - head * head) / (root + head);
            numer = (0.166666672f + sqr * (-0.325565815f + sqr * (0.201212525f + sqr * (-0.0400555357f + sqr * (0.000791535014f + sqr * 3.47933092e-05f))))) * sqr;
            denom = sqr * (-2.40339494f + sqr * (2.02094579f + sqr * (-0.68828398f + sqr * 0.077038154f))) + 1.0f;
            quot = numer / denom;
            sum = fix + quot * root;
            arc = (head + sum) * 2.0f;
        }
        sqA = arc * arc;
        cubeA = sqA * arc;
        polyA = 0.00833333377f + sqA * (-0.000198412701f + sqA * (2.75573143e-06f + sqA * (-2.50507597e-08f + sqA * 1.58969102e-10f)));
        scale = cubeA * (-0.166666672f + sqA * polyA) + arc;
        scale = 1.0f / scale;
        keep = keep * arc;
        sqB = keep * keep;
        cubeB = sqB * keep;
        polyB = 0.00833333377f + sqB * (-0.000198412701f + sqB * (2.75573143e-06f + sqB * (-2.50507597e-08f + sqB * 1.58969102e-10f)));
        keep = cubeB * (-0.166666672f + sqB * polyB) + keep;
        keep = keep * scale;
        take = take * arc;
        sqC = take * take;
        cubeC = sqC * take;
        polyC = 0.00833333377f + sqC * (-0.000198412701f + sqC * (2.75573143e-06f + sqC * (-2.50507597e-08f + sqC * 1.58969102e-10f)));
        take = cubeC * (-0.166666672f + sqC * polyC) + take;
        take = take * scale;
    }
    dst->unk08.unk00 = keep * first->unk08.unk00 + take * second->unk08.unk00;
    dst->unk08.unk04 = keep * first->unk08.unk04 + take * second->unk08.unk04;
    dst->unk08.unk08 = keep * first->unk08.unk08 + take * second->unk08.unk08;
    dst->unk08.unk0C = keep * first->unk08.unk0C + take * second->unk08.unk0C;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void RpHAnimKeyFrameBlend(void *arg0, void *arg1, void *arg2, float arg3)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void RpHAnimStdKeyFrameBlend(void *arg0, void *arg1, void *arg2, float arg3)
#endif
{
    RWstdkeyUnk00 *dst;
    RWstdkeyUnk00 *first;
    RWstdkeyUnk00 *second;
    float arc;
    float cosine;
    float keep;
    float scale;
    int opposite;
    int straight;
    float sum;
    float fix;
    float probe;
    int raw;
    int mag;
    float sqr;
    float numer;
    float denom;
    float quot;
    float root;
    float head;
    float headCopy;
    int headRaw;
    int headCut;
    float sqA;
    float cubeA;
    float polyA;
    float sqB;
    float cubeB;
    float polyB;
    float sqC;
    float cubeC;
    float polyC;

    dst = arg0;
    first = arg1;
    second = arg2;
    cosine = first->unk08.unk00 * second->unk08.unk00 + first->unk08.unk04 * second->unk08.unk04 + first->unk08.unk08 * second->unk08.unk08 + first->unk08.unk0C * second->unk08.unk0C;
    dst->unk18.unk00 = first->unk18.unk00 + arg3 * (second->unk18.unk00 - first->unk18.unk00);
    dst->unk18.unk04 = first->unk18.unk04 + arg3 * (second->unk18.unk04 - first->unk18.unk04);
    dst->unk18.unk08 = first->unk18.unk08 + arg3 * (second->unk18.unk08 - first->unk18.unk08);
    opposite = cosine < 0.0f;
    if (opposite) {
        cosine = -cosine;
        second->unk08.unk00 = -second->unk08.unk00;
        second->unk08.unk04 = -second->unk08.unk04;
        second->unk08.unk08 = -second->unk08.unk08;
        second->unk08.unk0C = -second->unk08.unk0C;
    }
    keep = 1.0f - arg3;
    straight = cosine >= 0.999f;
    if (!straight) {
        probe = cosine;
        raw = *(int *)&probe;
        mag = raw & ~0x80000000;
        if (mag >= 0x3F800000) {
            if (raw > 0) {
                arc = 0.0f;
            } else {
                arc = 3.14159274f;
            }
        } else if (mag < 0x3F000000) {
            if (mag <= 0x23000000) {
                arc = 1.57079637f;
            } else {
                sqr = cosine * cosine;
                numer = (0.166666672f + sqr * (-0.325565815f + sqr * (0.201212525f + sqr * (-0.0400555357f + sqr * (0.000791535014f + sqr * 3.47933092e-05f))))) * sqr;
                denom = sqr * (-2.40339494f + sqr * (2.02094579f + sqr * (-0.68828398f + sqr * 0.077038154f))) + 1.0f;
                quot = numer / denom;
                arc = 1.57079625f - (cosine - (7.54978942e-08f - cosine * quot));
            }
        } else if (raw < 0) {
            sqr = 0.5f * (1.0f + cosine);
            numer = (0.166666672f + sqr * (-0.325565815f + sqr * (0.201212525f + sqr * (-0.0400555357f + sqr * (0.000791535014f + sqr * 3.47933092e-05f))))) * sqr;
            denom = sqr * (-2.40339494f + sqr * (2.02094579f + sqr * (-0.68828398f + sqr * 0.077038154f))) + 1.0f;
            root = _rwSqrt(sqr);
            quot = numer / denom;
            sum = quot * root - 7.54978942e-08f;
            arc = 3.1415925f - (root + sum) * 2.0f;
        } else {
            sqr = 0.5f * (1.0f - cosine);
            root = _rwSqrt(sqr);
            head = root;
            headCopy = head;
            headRaw = *(int *)&headCopy;
            headCut = headRaw & 0xFFFFF000;
            head = *(float *)&headCut;
            fix = (sqr - head * head) / (root + head);
            numer = (0.166666672f + sqr * (-0.325565815f + sqr * (0.201212525f + sqr * (-0.0400555357f + sqr * (0.000791535014f + sqr * 3.47933092e-05f))))) * sqr;
            denom = sqr * (-2.40339494f + sqr * (2.02094579f + sqr * (-0.68828398f + sqr * 0.077038154f))) + 1.0f;
            quot = numer / denom;
            sum = fix + quot * root;
            arc = (head + sum) * 2.0f;
        }
        sqA = arc * arc;
        cubeA = sqA * arc;
        polyA = 0.00833333377f + sqA * (-0.000198412701f + sqA * (2.75573143e-06f + sqA * (-2.50507597e-08f + sqA * 1.58969102e-10f)));
        scale = cubeA * (-0.166666672f + sqA * polyA) + arc;
        scale = 1.0f / scale;
        keep = keep * arc;
        sqB = keep * keep;
        cubeB = sqB * keep;
        polyB = 0.00833333377f + sqB * (-0.000198412701f + sqB * (2.75573143e-06f + sqB * (-2.50507597e-08f + sqB * 1.58969102e-10f)));
        keep = cubeB * (-0.166666672f + sqB * polyB) + keep;
        keep = keep * scale;
        arg3 = arg3 * arc;
        sqC = arg3 * arg3;
        cubeC = sqC * arg3;
        polyC = 0.00833333377f + sqC * (-0.000198412701f + sqC * (2.75573143e-06f + sqC * (-2.50507597e-08f + sqC * 1.58969102e-10f)));
        arg3 = cubeC * (-0.166666672f + sqC * polyC) + arg3;
        arg3 = arg3 * scale;
    }
    dst->unk08.unk00 = keep * first->unk08.unk00 + arg3 * second->unk08.unk00;
    dst->unk08.unk04 = keep * first->unk08.unk04 + arg3 * second->unk08.unk04;
    dst->unk08.unk08 = keep * first->unk08.unk08 + arg3 * second->unk08.unk08;
    dst->unk08.unk0C = keep * first->unk08.unk0C + arg3 * second->unk08.unk0C;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
RWrtanimUnk00 *RpHAnimKeyFrameStreamRead(void *arg0, RWrtanimUnk00 *arg1)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWrtanimUnk00 *RpHAnimStdKeyFrameStreamRead(void *arg0, RWrtanimUnk00 *arg1)
#endif
{
    int index;
    RWstdkeyUnk00 *keys;
    int offset;

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    arg1->unk10 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg1->unk04 * sizeof(RWstdkeyUnk00));
    if (arg1->unk10 == 0) {
        return 0;
    }
#endif
    keys = arg1->unk10;
    index = 0;
    while (index < arg1->unk04) {
        if (RwStreamReadReal(arg0, &(keys + index)->unk04, 0x20) == 0) {
            return 0;
        }
        if (RwStreamReadInt32(arg0, &offset, 4) == 0) {
            return 0;
        }
        (keys + index)->unk00 = keys + offset / sizeof(RWstdkeyUnk00);
        index++;
    }
    return arg1;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
int RpHAnimKeyFrameStreamWrite(RWrtanimUnk00 *arg0, void *arg1)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
int RpHAnimStdKeyFrameStreamWrite(RWrtanimUnk00 *arg0, void *arg1)
#endif
{
    int index;
    RWstdkeyUnk00 *keys;
    int offset;

    keys = arg0->unk10;
    index = 0;
    while (index < arg0->unk04) {
        if (RwStreamWriteReal(arg1, &(keys + index)->unk04, 0x20) == 0) {
            return 0;
        }
        offset = (char *)(keys + index)->unk00 - (char *)keys;
        if (RwStreamWriteInt32(arg1, &offset, 4) == 0) {
            return 0;
        }
        index++;
    }
    return 1;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
int RpHAnimKeyFrameStreamGetSize(RWrtanimUnk00 *arg0)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
int RpHAnimStdKeyFrameStreamGetSize(RWrtanimUnk00 *arg0)
#endif
{
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    int index;
#endif
    int bytes;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    bytes = sizeof(RWstdkeyUnk00);
    bytes *= arg0->unk04;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    bytes = 0;
    for (index = 0; index < arg0->unk04; index++) {
        bytes += sizeof(RWstdkeyUnk00);
    }
#endif
    return bytes;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void RpHAnimKeyFrameMulRecip(void *arg0, void *arg1)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void RpHAnimStdKeyFrameMulRecip(void *arg0, void *arg1)
#endif
{
    RWstdkeyUnk00 *key;
    RWstdkeyUnk00 *ref;
    RWrtquatUnk00 inverse;
    RWrtquatUnk00 orig;
    float len;

    key = arg0;
    ref = arg1;
    len = ref->unk08.unk00 * ref->unk08.unk00 + ref->unk08.unk04 * ref->unk08.unk04 + ref->unk08.unk08 * ref->unk08.unk08 + ref->unk08.unk0C * ref->unk08.unk0C;
    if (len > 0.0f) {
        len = 1.0f / len;
        inverse.unk0C = ref->unk08.unk0C * len;
        len = -len;
        inverse.unk00 = ref->unk08.unk00 * len;
        inverse.unk04 = ref->unk08.unk04 * len;
        inverse.unk08 = ref->unk08.unk08 * len;
    }
    orig = key->unk08;
    key->unk08.unk0C = inverse.unk0C * orig.unk0C - (inverse.unk00 * orig.unk00 + inverse.unk04 * orig.unk04 + inverse.unk08 * orig.unk08);
    key->unk08.unk00 = inverse.unk04 * orig.unk08 - inverse.unk08 * orig.unk04;
    key->unk08.unk04 = inverse.unk08 * orig.unk00 - inverse.unk00 * orig.unk08;
    key->unk08.unk08 = inverse.unk00 * orig.unk04 - inverse.unk04 * orig.unk00;
    key->unk08.unk00 = orig.unk00 * inverse.unk0C + key->unk08.unk00;
    key->unk08.unk04 = orig.unk04 * inverse.unk0C + key->unk08.unk04;
    key->unk08.unk08 = orig.unk08 * inverse.unk0C + key->unk08.unk08;
    key->unk08.unk00 = inverse.unk00 * orig.unk0C + key->unk08.unk00;
    key->unk08.unk04 = inverse.unk04 * orig.unk0C + key->unk08.unk04;
    key->unk08.unk08 = inverse.unk08 * orig.unk0C + key->unk08.unk08;
    key->unk18.unk00 = key->unk18.unk00 - ref->unk18.unk00;
    key->unk18.unk04 = key->unk18.unk04 - ref->unk18.unk04;
    key->unk18.unk08 = key->unk18.unk08 - ref->unk18.unk08;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
void RpHAnimKeyFrameAdd(void *arg0, void *arg1, void *arg2)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
void RpHAnimStdKeyFrameAdd(void *arg0, void *arg1, void *arg2)
#endif
{
    RWstdkeyUnk00 *lhs;
    RWstdkeyUnk00 *rhs;
    RWstdkeyUnk00 *dst;

    dst = arg0;
    lhs = arg1;
    rhs = arg2;
    dst->unk08.unk0C = lhs->unk08.unk0C * rhs->unk08.unk0C - (lhs->unk08.unk00 * rhs->unk08.unk00 + lhs->unk08.unk04 * rhs->unk08.unk04 + lhs->unk08.unk08 * rhs->unk08.unk08);
    dst->unk08.unk00 = lhs->unk08.unk04 * rhs->unk08.unk08 - lhs->unk08.unk08 * rhs->unk08.unk04;
    dst->unk08.unk04 = lhs->unk08.unk08 * rhs->unk08.unk00 - lhs->unk08.unk00 * rhs->unk08.unk08;
    dst->unk08.unk08 = lhs->unk08.unk00 * rhs->unk08.unk04 - lhs->unk08.unk04 * rhs->unk08.unk00;
    dst->unk08.unk00 = rhs->unk08.unk00 * lhs->unk08.unk0C + dst->unk08.unk00;
    dst->unk08.unk04 = rhs->unk08.unk04 * lhs->unk08.unk0C + dst->unk08.unk04;
    dst->unk08.unk08 = rhs->unk08.unk08 * lhs->unk08.unk0C + dst->unk08.unk08;
    dst->unk08.unk00 = lhs->unk08.unk00 * rhs->unk08.unk0C + dst->unk08.unk00;
    dst->unk08.unk04 = lhs->unk08.unk04 * rhs->unk08.unk0C + dst->unk08.unk04;
    dst->unk08.unk08 = lhs->unk08.unk08 * rhs->unk08.unk0C + dst->unk08.unk08;
    dst->unk18.unk00 = lhs->unk18.unk00 + rhs->unk18.unk00;
    dst->unk18.unk04 = lhs->unk18.unk04 + rhs->unk18.unk04;
    dst->unk18.unk08 = lhs->unk18.unk08 + rhs->unk18.unk08;
}
