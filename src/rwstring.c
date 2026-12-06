#include "gameware/rwstring.h"
#include "gameware/badevice.h"
#include "gameware/babinary.h"
#include "gameware/bastream.h"
#include "gameware/baerr.h"
#include "gameware/version.h"

int sprintf(char *arg0, const char *arg1, ...);
int vsprintf(char *arg0, const char *arg1, void *arg2);
char *strcpy(char *arg0, const char *arg1);
char *strncpy(char *arg0, const char *arg1, unsigned int arg2);
char *strcat(char *arg0, const char *arg1);
char *strncat(char *arg0, const char *arg1, unsigned int arg2);
char *strstr(const char *arg0, const char *arg1);
int strcmp(const char *arg0, const char *arg1);
int strncmp(const char *arg0, const char *arg1, unsigned int arg2);
unsigned int strlen(const char *arg0);
char *strtok(char *arg0, const char *arg1);
int sscanf(const char *arg0, const char *arg1, ...);

static const char nullString[] = "";

static int StrICmp(const char *arg0, const char *arg1)
{
    char lhs;
    char rhs;

    if (arg0 != 0) {
        if (arg1 != 0) {
            do {
                lhs = *arg0;
                rhs = *arg1;
                if (lhs >= 'A' && lhs <= 'Z') {
                    lhs += 0x20;
                }
                if (rhs >= 'A' && rhs <= 'Z') {
                    rhs += 0x20;
                }
                if (lhs != rhs) {
                    return lhs - rhs;
                }
                arg0++;
                arg1++;
            } while (lhs && rhs);
            if (lhs != rhs) {
                return lhs - rhs;
            }
        }
    }
    return 0;
}

static char *StrUpr(char *arg0)
{
    char *cursor;
    char byte;

    if (arg0 != 0) {
        for (cursor = arg0; *cursor != 0; cursor++) {
            byte = *cursor;
            if (byte >= 'a' && byte <= 'z') {
                byte -= 0x20;
                *cursor = byte;
            }
        }
    }
    return arg0;
}

static char *StrLwr(char *arg0)
{
    char *cursor;
    char byte;

    if (arg0 != 0) {
        for (cursor = arg0; *cursor != 0; cursor++) {
            byte = *cursor;
            if (byte >= 'A' && byte <= 'Z') {
                byte += 0x20;
                *cursor = byte;
            }
        }
    }
    return arg0;
}

static char *StrChr(const char *arg0, int arg1)
{
    RWrwstringUnk01 hit;
    char want;
    char byte;

    want = arg1;
    hit.unk00 = 0;
    do {
        byte = *arg0;
        if (byte == want) {
            hit.unk00 = (char *)arg0;
            break;
        }
        arg0++;
    } while (byte != 0);
    return hit.unk00;
}

static char *StrRChr(const char *arg0, int arg1)
{
    RWrwstringUnk01 hit;
    char want;
    char byte;

    want = arg1;
    hit.unk00 = 0;
    do {
        byte = *arg0;
        if (byte == want) {
            hit.unk00 = (char *)arg0;
        }
        arg0++;
    } while (byte);
    return hit.unk00;
}

int _rwStringOpen(void)
{
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk00 = sprintf;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk04 = vsprintf;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk08 = strcpy;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C = strncpy;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk10 = strcat;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk14 = strncat;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk18 = StrRChr;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk1C = StrChr;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk20 = strstr;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk24 = strcmp;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk28 = strncmp;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk2C = StrICmp;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30 = strlen;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk34 = StrUpr;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk38 = StrLwr;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk3C = strtok;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk40 = sscanf;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk28 = StrICmp;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk2C = strlen;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30 = StrUpr;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk34 = StrLwr;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk38 = strtok;
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk3C = sscanf;
#endif
    return 1;
}

void _rwStringClose(void)
{
}

unsigned int _rwStringStreamGetSize(const char *arg0)
{
    if (arg0 == 0) {
        arg0 = nullString;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    return (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk30(arg0) + 4) & ~3;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    return (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk2C(arg0) + 4) & ~3;
#endif
}

const char *_rwStringStreamWrite(const char *arg0, void *arg1)
{
    unsigned int size;

    if (arg0 == 0) {
        arg0 = nullString;
    }
    size = _rwStringStreamGetSize(arg0);
    if (_rwStreamWriteVersionedChunkHeader(arg1, 2, size, stkStreamNewest, 0xFFFF) == 0) {
        return 0;
    }
    if (!RwStreamWrite(arg1, arg0, size)) {
        return 0;
    }
    return arg0;
}

static char *StringStreamRead(char *arg0, void *arg1, unsigned int arg2)
{
    signed char staging[64] __attribute__((aligned(64)));
    RWbaerrUnk01 err;
    char *dst;
    int owned;
    unsigned int step;
    unsigned int i;

    if (arg0 == 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        arg0 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg2, 0x30002);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        arg0 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg2);
#endif
        if (arg0 == 0) {
            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000013, arg2);
            RwErrorSet(&err);
            return 0;
        }
        owned = 1;
    }
    dst = arg0;
    while (arg2 != 0) {
        step = arg2 > sizeof(staging) ? sizeof(staging) : arg2;
        if (step != RwStreamRead(arg1, staging, step)) {
            return 0;
        }
        arg2 -= step;
        for (i = 0; i < step; i++) {
            dst[i] = staging[i];
        }
        dst += step;
    }
    return arg0;
}

static char *UnicodeStringStreamRead(char *arg0, void *arg1, unsigned int arg2)
{
    unsigned short staging[64] __attribute__((aligned(64)));
    RWbaerrUnk01 err;
    char *dst;
    int owned;
    unsigned int step;
    unsigned int i;
    unsigned int count;

    owned = 0;
    if (arg0 == 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        arg0 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg2, 0x30002);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        arg0 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg2);
#endif
        if (arg0 == 0) {
            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000013, arg2);
            RwErrorSet(&err);
            return 0;
        }
        owned = 1;
    }
    dst = arg0;
    while (arg2 != 0) {
        step = arg2 > sizeof(staging) ? sizeof(staging) : arg2;
        if (step != RwStreamRead(arg1, staging, step)) {
            if (owned != 0) {
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
            }
            return 0;
        }
        arg2 -= step;
        count = step / sizeof(staging[0]);
        for (i = 0; i < count; i++) {
            dst[i] = staging[i];
        }
        dst += count;
    }
    return arg0;
}

char *_rwStringStreamFindAndRead(char *arg0, void *arg1)
{
    RWbaerrUnk01 err;
    unsigned int id;
    unsigned int bytes;
    unsigned int stamp;
    int known;

    while (_rwStreamReadChunkHeader(arg1, &id, &bytes, &stamp, 0) != 0) {
        known = stamp >= stkStreamOldest && stamp <= stkStreamNewest;
        if (known == 0) {
            err.unk00 = 1;
            err.unk04 = _rwerror(0x80000004);
            RwErrorSet(&err);
            return 0;
        }
        if (id == 2) {
            return StringStreamRead(arg0, arg1, bytes);
        }
        if (id == 0x13) {
            return UnicodeStringStreamRead(arg0, arg1, bytes);
        }
        if (RwStreamSkip(arg1, bytes) == 0) {
            return 0;
        }
    }
    return 0;
}
