#ifndef GAMEWARE_BAIMAGE_H
#define GAMEWARE_BAIMAGE_H

#include "gameware/bamemory.h"

typedef struct RWbaimageUnk01 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
} RWbaimageUnk01;

typedef struct RWbaimageUnk00 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    unsigned char *unk14;
    RWbaimageUnk01 *unk18;
} RWbaimageUnk00;

typedef struct RWbaimageUnk02 {
    int unk00;
    int unk04;
} RWbaimageUnk02;

typedef RWbaimageUnk00 *(*RWCBImageLoader)(char *);
typedef char *(*RWCBNameVisitor)(char *, void *);

typedef struct RWbaimageUnk03 {
    char unk00[0x14];
    char unk14[0x14];
    RWCBImageLoader unk28;
    unsigned char unk2C[4];
    struct RWbaimageUnk03 *unk30;
} RWbaimageUnk03;

typedef struct RWbaimageUnk04 {
    RWbamemoryUnk00 *unk00;
    char *unk04;
    int unk08;
    unsigned char unk0C[0x100];
    unsigned char unk10C[0x100];
    float unk20C;
    char *unk210;
    int unk214;
    RWbamemoryUnk00 *unk218;
    RWbaimageUnk03 *unk21C;
} RWbaimageUnk04;

typedef struct RWbaimageUnk05 {
    RWCBImageLoader unk00;
    RWbaimageUnk00 *unk04;
} RWbaimageUnk05;

void *_rwImageOpen(void *arg0, int arg1, int arg2);
void *_rwImageClose(void *arg0, int arg1, int arg2);
void _rwImageGammaCorrectArrayOfRGBA(RWbaimageUnk01 *arg0, RWbaimageUnk01 *arg1, int arg2);
RWbaimageUnk00 *RwImageCreate(int arg0, int arg1, int arg2);
int RwImageDestroy(RWbaimageUnk00 *arg0);
RWbaimageUnk00 *RwImageAllocatePixels(RWbaimageUnk00 *arg0);
RWbaimageUnk00 *RwImageFreePixels(RWbaimageUnk00 *arg0);
RWbaimageUnk00 *RwImageMakeMask(RWbaimageUnk00 *arg0);
RWbaimageUnk00 *RwImageApplyMask(RWbaimageUnk00 *arg0, RWbaimageUnk00 *arg1);
RWbaimageUnk00 *RwImageRead(char *arg0);
char *RwImageFindFileType(char *arg0);
RWbaimageUnk00 *RwImageReadMaskedImage(char *arg0, char *arg1);
RWbaimageUnk01 *RwRGBASetFromPixel(RWbaimageUnk01 *arg0, int arg1, int arg2);
RWbaimageUnk00 *RwImageCopy(RWbaimageUnk00 *arg0, RWbaimageUnk00 *arg1);
RWbaimageUnk00 *RwImageGammaCorrect(RWbaimageUnk00 *arg0);
int RwImageSetGamma(float arg0);

#endif
