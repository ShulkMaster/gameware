#ifndef GAMEWARE_RWSTRING_H
#define GAMEWARE_RWSTRING_H

typedef char *(*RWCBStrcpy)(char *, const char *);
typedef char *(*RWCBStrRChr)(char *, char);
typedef char *(*RWCBStrChr)(char *, char);
typedef int (*RWCBStrcmp)(const char *, const char *);
typedef unsigned int (*RWCBStrlen)(const char *);

typedef struct RWrwstringUnk00 {
    unsigned char unk00[8];
    RWCBStrcpy unk08;
    unsigned char unk0C[0xC];
    RWCBStrRChr unk18;
    RWCBStrChr unk1C;
    unsigned char unk20[4];
    RWCBStrcmp unk24;
    unsigned char unk28[8];
    RWCBStrlen unk30;
    unsigned char unk34[0x10];
} RWrwstringUnk00;

enum {
    stkStringTable = 0xF0
};

#endif
