#ifndef GAMEWARE_RWSTRING_H
#define GAMEWARE_RWSTRING_H

#include "gameware/version.h"

typedef int (*RWCBSprintf)(char *, const char *, ...);
typedef int (*RWCBVsprintf)(char *, const char *, void *);
typedef char *(*RWCBStrcpy)(char *, const char *);
typedef char *(*RWCBStrncpy)(char *, const char *, unsigned int);
typedef char *(*RWCBStrcat)(char *, const char *);
typedef char *(*RWCBStrncat)(char *, const char *, unsigned int);
typedef char *(*RWCBStrRChr)(const char *, int);
typedef char *(*RWCBStrChr)(const char *, int);
typedef char *(*RWCBStrstr)(const char *, const char *);
typedef int (*RWCBStrcmp)(const char *, const char *);
typedef int (*RWCBStrICmp)(const char *, const char *);
typedef unsigned int (*RWCBStrlen)(const char *);
typedef char *(*RWCBStrUpr)(char *);
typedef char *(*RWCBStrLwr)(char *);
typedef char *(*RWCBStrtok)(char *, const char *);
typedef int (*RWCBSscanf)(const char *, const char *, ...);

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
typedef int (*RWCBStrncmp)(const char *, const char *, unsigned int);
#endif

typedef struct RWrwstringUnk01 {
    char *unk00;
} RWrwstringUnk01;

typedef struct RWrwstringUnk00 {
    RWCBSprintf unk00;
    RWCBVsprintf unk04;
    RWCBStrcpy unk08;
    RWCBStrncpy unk0C;
    RWCBStrcat unk10;
    RWCBStrncat unk14;
    RWCBStrRChr unk18;
    RWCBStrChr unk1C;
    RWCBStrstr unk20;
    RWCBStrcmp unk24;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWCBStrncmp unk28;
    RWCBStrICmp unk2C;
    RWCBStrlen unk30;
    RWCBStrUpr unk34;
    RWCBStrLwr unk38;
    RWCBStrtok unk3C;
    RWCBSscanf unk40;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWCBStrICmp unk28;
    RWCBStrlen unk2C;
    RWCBStrUpr unk30;
    RWCBStrLwr unk34;
    RWCBStrtok unk38;
    RWCBSscanf unk3C;
#endif
} RWrwstringUnk00;

enum {
    stkStringTable = 0xF0
};

int _rwStringOpen(void);
void _rwStringClose(void);
unsigned int _rwStringStreamGetSize(const char *arg0);
const char *_rwStringStreamWrite(const char *arg0, void *arg1);
char *_rwStringStreamFindAndRead(char *arg0, void *arg1);

#endif
