#include "gameware/baimage.h"
#include "gameware/badevice.h"
#include "gameware/bafsys.h"
#include "gameware/bamemory.h"
#include "gameware/baerr.h"
#include "gameware/batkreg.h"
#include "gameware/osintf.h"
#include "gameware/rwstring.h"

void *memcpy(void *arg0, const void *arg1, unsigned int arg2);
float powf(float arg0, float arg1);

static RWbatkregUnk00 imageTKList = {sizeof(RWbaimageUnk00), sizeof(RWbaimageUnk00)};
static unsigned int _rwImageFreeListBlockSize = 0x80;
static unsigned int _rwImageFreeListPreallocBlocks = 1;
static unsigned int _rwImageFormatFreeListPreallocBlocks = 1;
static RWbamemoryUnk00 _rwImageFreeList;
static RWbamemoryUnk00 _rwImageFormatFreeList;
static RWbaimageUnk02 imageModule;

void *_rwImageOpen(void *arg0, int arg1, int arg2)
{
    imageModule.unk00 = arg1;
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00 = RwFreeListCreateAndPreallocateSpace(
        imageTKList.unk00, _rwImageFreeListBlockSize, 4, _rwImageFreeListPreallocBlocks, &_rwImageFreeList, 0x40018);
    if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00 == 0) {
        return 0;
    }
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218 =
        RwFreeListCreateAndPreallocateSpace(sizeof(RWbaimageUnk03), _rwImageFreeListBlockSize, 4,
                                            _rwImageFormatFreeListPreallocBlocks, &_rwImageFormatFreeList, 0x40406);
    if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218 == 0) {
        RwFreeListDestroy(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00 = 0;
        return 0;
    }
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk08 = 0x100;
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04 =
        ((RWbadeviceUnk05 *)RwEngineInstance)
            ->unk134.unk00.unk00(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk08, 0x1040406);
    if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04 == 0) {
        RwFreeListDestroy(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218 = 0;
        RwFreeListDestroy(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00 = 0;
        return 0;
    }
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04[0] = 0;
    imageModule.unk04 += 1;
    RwImageSetGamma(1.0f);
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk21C = 0;
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk214 = 0x100;
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210 =
        ((RWbadeviceUnk05 *)RwEngineInstance)
            ->unk134.unk00.unk00(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk214, 0x1040018);
    if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210 == 0) {
        ((RWbadeviceUnk05 *)RwEngineInstance)
            ->unk134.unk00.unk04(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04 = 0;
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk08 = 0;
        RwFreeListDestroy(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218 = 0;
        RwFreeListDestroy(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00 = 0;
        return 0;
    }
    return arg0;
}

void *_rwImageClose(void *arg0, int arg1, int arg2)
{
    RWbaimageUnk03 *entry;

    if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210 != 0) {
        ((RWbadeviceUnk05 *)RwEngineInstance)
            ->unk134.unk00.unk04(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210 = 0;
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk214 = 0;
    }
    if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04 != 0) {
        ((RWbadeviceUnk05 *)RwEngineInstance)
            ->unk134.unk00.unk04(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04 = 0;
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk08 = 0;
    }
    while (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk21C != 0) {
        entry = ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk21C;
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk21C = entry->unk30;
        ((RWbadeviceUnk05 *)RwEngineInstance)
            ->unk134.unk14(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218, entry);
    }
    if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218 != 0) {
        RwFreeListDestroy(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk218 = 0;
    }
    if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00 != 0) {
        RwFreeListDestroy(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00);
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00 = 0;
    }
    imageModule.unk04 -= 1;
    return arg0;
}

static char *ImageGetScratchMem(int arg0)
{
    char *grown;

    if (arg0 > ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk214) {
        if (((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210 != 0) {
            grown = ((RWbadeviceUnk05 *)RwEngineInstance)
                ->unk134.unk00.unk08(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210, arg0, 0x1040018);
        } else {
            grown = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(arg0, 0x1040018);
        }
        if (grown == 0) {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000013, arg0);
            RwErrorSet(&err);
            return 0;
        }
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210 = grown;
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk214 = arg0;
    }
    return ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk210;
}

void _rwImageGammaCorrectArrayOfRGBA(RWbaimageUnk01 *arg0, RWbaimageUnk01 *arg1, int arg2)
{
    unsigned char *lut;

    lut = ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk0C;
    for (; arg2-- != 0; arg0++, arg1++) {
        arg0->unk00 = lut[arg1->unk00];
        arg0->unk01 = lut[arg1->unk01];
        arg0->unk02 = lut[arg1->unk02];
        arg0->unk03 = arg1->unk03;
    }
}

RWbaimageUnk00 *RwImageCreate(int arg0, int arg1, int arg2)
{
    RWbaimageUnk00 *made;

    made = ((RWbadeviceUnk05 *)RwEngineInstance)
        ->unk134.unk10(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00, 0x30018);
    if (made == 0) {
        return 0;
    }
    made->unk04 = arg0;
    made->unk08 = arg1;
    made->unk0C = arg2;
    made->unk14 = 0;
    made->unk18 = 0;
    made->unk00 = 0;
    _rwPluginRegistryInitObject(&imageTKList, made);
    return made;
}

int RwImageDestroy(RWbaimageUnk00 *arg0)
{
    if ((arg0->unk00 & 1) != 0) {
        RwImageFreePixels(arg0);
    }
    _rwPluginRegistryDeInitObject(&imageTKList, arg0);
    ((RWbadeviceUnk05 *)RwEngineInstance)
        ->unk134.unk14(((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk00, arg0);
    return 1;
}

RWbaimageUnk00 *RwImageAllocatePixels(RWbaimageUnk00 *arg0)
{
    unsigned int bits;
    int indexed;
    int rows;
    int total;
    int lutBytes;

    bits = arg0->unk0C;
    indexed = bits == 4 || bits == 8;
    lutBytes = indexed != 0 ? sizeof(RWbaimageUnk01) * (1 << bits) : 0;
    arg0->unk10 = (arg0->unk0C + 7) >> 3;
    arg0->unk10 = arg0->unk10 * arg0->unk04;
    arg0->unk10 = (arg0->unk10 + 3) & ~3;
    rows = arg0->unk10 * arg0->unk08;
    total = rows + lutBytes;
    arg0->unk14 = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(total, 0x30018);
    if (arg0->unk14 == 0) {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000013, total);
        RwErrorSet(&err);
        return 0;
    }
    arg0->unk18 = indexed != 0 ? (RWbaimageUnk01 *)(arg0->unk14 + rows) : 0;
    arg0->unk00 = arg0->unk00 | 1;
    return arg0;
}

RWbaimageUnk00 *RwImageFreePixels(RWbaimageUnk00 *arg0)
{
    ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(arg0->unk14);
    arg0->unk14 = 0;
    arg0->unk18 = 0;
    arg0->unk00 = arg0->unk00 & ~1;
    return arg0;
}

RWbaimageUnk00 *RwImageMakeMask(RWbaimageUnk00 *arg0)
{
    int n;
    RWbaimageUnk01 *lut;
    RWbaimageUnk01 *texel;
    int col;
    int peak;
    int brightest;
    unsigned char *row;
    int count;

    switch (arg0->unk0C) {
    case 4:
    case 8:
        count = 1 << arg0->unk0C;
        lut = arg0->unk18;
        for (n = 0; n < count; n++) {
            peak = lut[n].unk00;
            if (lut[n].unk01 > peak) {
                peak = lut[n].unk01;
            }
            if (lut[n].unk02 > peak) {
                peak = lut[n].unk02;
            }
            lut[n].unk03 = peak;
        }
        break;
    case 32:
        row = arg0->unk14;
        for (n = 0; n < arg0->unk08; n++) {
            texel = (RWbaimageUnk01 *)row;
            for (col = 0; col < arg0->unk04; col++) {
                brightest = texel[col].unk00;
                if (texel[col].unk01 > brightest) {
                    brightest = texel[col].unk01;
                }
                if (texel[col].unk02 > brightest) {
                    brightest = texel[col].unk02;
                }
                texel[col].unk03 = brightest;
            }
            row += arg0->unk10;
        }
        break;
    }
    return arg0;
}

RWbaimageUnk00 *RwImageApplyMask(RWbaimageUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    RWbaimageUnk00 *wide;
    RWbaimageUnk01 *outTexel;
    unsigned char *srcRow;
    int line;
    int col;
    unsigned char *idx;
    RWbaimageUnk01 *inTexel;
    RWbaimageUnk01 *lut;
    unsigned char *dstRow;

    if (arg0->unk04 != arg1->unk04 || arg0->unk08 != arg1->unk08) {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000A);
        RwErrorSet(&err);
        return 0;
    }
    switch (arg0->unk0C) {
    case 4:
    case 8:
        wide = RwImageCreate(arg0->unk04, arg0->unk08, arg0->unk0C);
        if (wide == 0) {
            return 0;
        }
        if (RwImageAllocatePixels(wide) == 0) {
            RwImageDestroy(wide);
            return 0;
        }
        RwImageCopy(wide, arg0);
        if ((arg0->unk00 & 1) != 0) {
            RwImageFreePixels(arg0);
        }
        arg0->unk0C = 32;
        RwImageAllocatePixels(arg0);
        RwImageCopy(arg0, wide);
        RwImageFreePixels(wide);
        RwImageDestroy(wide);
    case 32:
        srcRow = arg1->unk14;
        lut = arg1->unk18;
        dstRow = arg0->unk14;
        for (line = 0; line < arg0->unk08; line++) {
            outTexel = (RWbaimageUnk01 *)dstRow;
            switch (arg1->unk0C) {
            case 4:
            case 8:
                idx = srcRow;
                for (col = 0; col < arg0->unk04; col++) {
                    outTexel->unk03 = (unsigned char)lut[*idx].unk03;
                    idx++;
                    outTexel++;
                }
                break;
            case 32:
                inTexel = (RWbaimageUnk01 *)srcRow;
                for (col = 0; col < arg0->unk04; col++) {
                    outTexel->unk03 = (unsigned char)inTexel->unk03;
                    inTexel++;
                    outTexel++;
                }
                break;
            }
            dstRow += arg0->unk10;
            srcRow += arg1->unk10;
        }
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000009);
        RwErrorSet(&err);
        return 0;
    }
    }
    return arg0;
}

static char *ImagePathForAllFullNames(char *arg0, int arg1, RWCBNameVisitor arg2, void *arg3)
{
    char *dirs;
    char *buf;
    char *sep;
    int span;
    int need;

    dirs = ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk04;
    if (_rwpathisabsolute(arg0) != 0 || dirs == 0 || *dirs == 0) {
        need = arg1 + ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0);
        buf = ImageGetScratchMem(need);
        if (buf == 0) {
            return 0;
        }
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk08(buf, arg0);
        arg2(buf, arg3);
    } else {
        for (; dirs != 0 && *dirs != 0; dirs = sep) {
            sep = ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk1C(dirs, ';');
            sep = ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk1C(dirs, ';');
            if (sep != 0) {
                span = sep - dirs;
                sep = sep + 1;
            } else {
                span = ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(dirs);
            }
            need = span + ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) + arg1;
            buf = ImageGetScratchMem(need);
            if (buf == 0) {
                return 0;
            }
            memcpy(buf, dirs, span);
            ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk08(buf + span, arg0);
            if (arg2(buf, arg3) == 0) {
                return arg0;
            }
        }
    }
    return arg0;
}

static char *ImageAttempRead(char *arg0, void *arg1)
{
    RWbaimageUnk05 *job;

    job = arg1;
    if (((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk00(arg0) != 0) {
        job->unk04 = job->unk00(arg0);
        if (job->unk04 != 0) {
            return 0;
        }
    }
    return arg0;
}

RWbaimageUnk00 *RwImageRead(char *arg0)
{
    char *tail;
    RWbaimageUnk03 *entry;
    char *hit;
    char *dot;
    RWbaimageUnk05 job;

    tail = arg0;
    hit = ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk18(tail, ':');
    tail = hit != 0 ? hit : tail;
    hit = ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk18(tail, '/');
    tail = hit != 0 ? hit : tail;
    hit = ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk18(tail, '\\');
    tail = hit != 0 ? hit : tail;
    dot = ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk18(tail, '.');
    if (dot != 0) {
        for (entry = ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk21C; entry != 0;
             entry = entry->unk30) {
            if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk24(entry->unk00, dot) == 0 ||
                ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk24(entry->unk14, dot) == 0) {
                if (entry->unk28 != 0) {
                    job.unk00 = entry->unk28;
                    job.unk04 = 0;
                    ImagePathForAllFullNames(arg0, 5, ImageAttempRead, &job);
                    return job.unk04;
                }
                return 0;
            }
        }
        return 0;
    }
    return 0;
}

static char *ImageDetermineExtender(char *arg0, void *arg1)
{
    char **found;
    char *end;
    RWbaimageUnk03 *entry;

    found = arg1;
    end = arg0 + ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0);
    for (entry = ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk21C; entry != 0;
         entry = entry->unk30) {
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk08(end, entry->unk00);
        if (((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk00(arg0) != 0) {
            *found = entry->unk00;
            return 0;
        }
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk08(end, entry->unk14);
        if (((RWbafsysUnk00 *)&RwEngineInstance[stkFileTable])->unk00(arg0) != 0) {
            *found = entry->unk14;
            return 0;
        }
    }
    return arg0;
}

char *RwImageFindFileType(char *arg0)
{
    char *found;

    found = 0;
    ImagePathForAllFullNames(arg0, 0x14, ImageDetermineExtender, &found);
    return found;
}

RWbaimageUnk00 *RwImageReadMaskedImage(char *arg0, char *arg1)
{
    RWbaimageUnk00 *base;
    RWbaimageUnk00 *cover;

    base = RwImageRead(arg0);
    if (base != 0) {
        if (arg1 != 0 && *arg1 != 0) {
            cover = RwImageRead(arg1);
            if (cover == 0) {
                RwImageDestroy(base);
                return 0;
            }
            if (RwImageMakeMask(cover) == 0) {
                RwImageDestroy(base);
                RwImageDestroy(cover);
                return 0;
            }
            if (RwImageApplyMask(base, cover) == 0) {
                RwImageDestroy(base);
                RwImageDestroy(cover);
                return 0;
            }
            RwImageDestroy(cover);
        }
        return base;
    }
    return 0;
}

RWbaimageUnk01 *RwRGBASetFromPixel(RWbaimageUnk01 *arg0, int arg1, int arg2)
{
    int packed;

    packed = arg1;
    ((RWbadeviceUnk02 *)&RwEngineInstance[stkDeviceTable])->unk0C(arg0, &packed, arg2);
    return arg0;
}

static int ImageStraightCopy(RWbaimageUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    int line;
    unsigned char *from;
    unsigned char *to;
    int span;

    if (arg0->unk18 != 0 && arg1->unk18 != 0) {
        if (arg1->unk0C <= 8) {
            memcpy(arg0->unk18, arg1->unk18, (1 << arg1->unk0C) * sizeof(RWbaimageUnk01));
        }
    }
    span = ((arg0->unk0C + 7) >> 3) * arg0->unk04;
    from = arg1->unk14;
    to = arg0->unk14;
    for (line = 0; line < arg0->unk08; line++) {
        memcpy(to, from, span);
        to += arg0->unk10;
        from += arg1->unk10;
    }
    return 1;
}

static int ImageConvertDepth(RWbaimageUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    int line;
    unsigned char *from;
    int col;
    unsigned char *to;
    int ok;
    int cols;
    int lines;
    RWbaimageUnk01 *lut;
    RWbaimageUnk01 *texel;
    int pair;

    ok = 0;
    cols = arg0->unk04;
    lines = arg0->unk08;
    lut = arg1->unk18;
    from = arg1->unk14;
    to = arg0->unk14;
    pair = (arg1->unk0C << 8) | arg0->unk0C;
    switch (pair) {
    case 0x404:
    case 0x808:
    case 0x2020:
        ok = 1;
        break;
    case 0x408:
        for (line = 0; line < lines; line++) {
            memcpy(to, from, cols);
            from += arg1->unk10;
            to += arg0->unk10;
        }
        ok = 1;
        break;
    case 0x420:
    case 0x820:
        for (line = 0; line < lines; line++) {
            texel = (RWbaimageUnk01 *)to;
            for (col = 0; col < cols; col++) {
                texel[col] = lut[from[col]];
            }
            from += arg1->unk10;
            to += arg0->unk10;
        }
        ok = 1;
        break;
    case 0x804:
    case 0x2004:
    case 0x2008:
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000009);
        RwErrorSet(&err);
        break;
    }
    }
    return ok;
}

RWbaimageUnk00 *RwImageCopy(RWbaimageUnk00 *arg0, RWbaimageUnk00 *arg1)
{
    if (arg0->unk0C == arg1->unk0C) {
        if (ImageStraightCopy(arg0, arg1) == 0) {
            arg0 = 0;
        }
    } else if (ImageConvertDepth(arg0, arg1) == 0) {
        arg0 = 0;
    }
    arg0->unk00 = arg0->unk00 & ~2;
    arg0->unk00 = arg0->unk00 | (arg1->unk00 & 2);
    return arg0;
}

RWbaimageUnk00 *RwImageGammaCorrect(RWbaimageUnk00 *arg0)
{
    unsigned char *row;
    RWbaimageUnk01 *lut;
    int line;
    int count;
    int cols;
    int lines;

    switch (arg0->unk0C) {
    case 4:
    case 8:
        lut = arg0->unk18;
        count = 1 << arg0->unk0C;
        if (lut == 0) {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000016);
            RwErrorSet(&err);
            return 0;
        }
        _rwImageGammaCorrectArrayOfRGBA(lut, lut, count);
        break;
    case 32:
        row = arg0->unk14;
        cols = arg0->unk04;
        lines = arg0->unk08;
        if (row == 0) {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000016);
            RwErrorSet(&err);
            return 0;
        }
        for (line = 0; line < lines; line++) {
            _rwImageGammaCorrectArrayOfRGBA((RWbaimageUnk01 *)row, (RWbaimageUnk01 *)row, cols);
            row += arg0->unk10;
        }
        break;
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x80000008);
        RwErrorSet(&err);
        return 0;
    }
    }
    arg0->unk00 = arg0->unk00 | 2;
    return arg0;
}

int RwImageSetGamma(float arg0)
{
    float curve;
    float exponent;
    float ratio;
    float inverse;
    int step;
    int level;

    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk20C = arg0;
    exponent = arg0;
    inverse = 1.0f / exponent;
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk0C[0] = 0;
    ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk10C[0] = 0;
    for (step = 1; step < 0x100; step++) {
        ratio = step / 255.0f;
        curve = powf(ratio, inverse) * 255.0f;
        level = 0.5f + curve;
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk0C[step] = level;
        curve = powf(ratio, exponent) * 255.0f;
        level = 0.5f + curve;
        ((RWbaimageUnk04 *)&RwEngineInstance[imageModule.unk00])->unk10C[step] = level;
    }
    return 1;
}
