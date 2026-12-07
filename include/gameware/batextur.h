#ifndef GAMEWARE_BATEXTUR_H
#define GAMEWARE_BATEXTUR_H

#include "gameware/baimage.h"
#include "gameware/bamemory.h"
#include "gameware/baraster.h"
#include "gameware/batkreg.h"

typedef struct RWbatexturUnk00 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    void *unk04;
    RWbamemoryUnk01 unk08;
    RWbamemoryUnk01 unk10;
} RWbatexturUnk00;

typedef struct RWbatexturUnk01 {
    RWbarasterUnk00 *unk00;
    RWbatexturUnk00 *unk04;
    RWbamemoryUnk01 unk08;
    char unk10[0x20];
    char unk30[0x20];
    unsigned int unk50;
    int unk54;
} RWbatexturUnk01;

typedef RWbatexturUnk01 *(*RWCBTextureRead)(char *, char *);
typedef RWbatexturUnk01 *(*RWCBTextureFind)(const char *);
typedef RWbarasterUnk00 *(*RWCBTextureMipmapGeneration)(RWbarasterUnk00 *, RWbaimageUnk00 *);
typedef int (*RWCBTextureMipmapName)(char *, char *, unsigned char, int);
typedef RWbatexturUnk01 *(*RWCBTextureEach)(RWbatexturUnk01 *, void *);

typedef struct RWbatexturUnk02 {
    RWbamemoryUnk01 unk00;
    RWbamemoryUnk00 *unk08;
    RWbamemoryUnk00 *unk0C;
    RWbatexturUnk00 *unk10;
    RWCBTextureRead unk14;
    RWCBTextureFind unk18;
    int unk1C;
    int unk20;
    void *unk24;
    unsigned short unk28;
    RWCBTextureMipmapGeneration unk2C;
    RWCBTextureMipmapName unk30;
} RWbatexturUnk02;

typedef struct RWbatexturUnk03 {
    int unk00;
    int unk04;
} RWbatexturUnk03;

extern RWbatkregUnk00 textureTKList;
extern RWbatkregUnk00 texDictTKList;

int RwTextureSetFindCallBack(RWCBTextureFind arg0);
int RwTextureSetReadCallBack(RWCBTextureRead arg0);
int RwTextureSetMipmapping(int arg0);
int RwTextureGetMipmapping(void);
int RwTextureSetAutoMipmapping(int arg0);
int RwTextureGetAutoMipmapping(void);
RWbatexturUnk01 *RwTextureSetRaster(RWbatexturUnk01 *arg0, RWbarasterUnk00 *arg1);
RWbatexturUnk00 *RwTexDictionaryCreate(void);
int RwTexDictionaryDestroy(RWbatexturUnk00 *arg0);
RWbatexturUnk00 *RwTexDictionaryForAllTextures(RWbatexturUnk00 *arg0, RWCBTextureEach arg1, void *arg2);
RWbatexturUnk01 *RwTextureCreate(RWbarasterUnk00 *arg0);
int RwTextureDestroy(RWbatexturUnk01 *arg0);
RWbatexturUnk01 *RwTextureSetName(RWbatexturUnk01 *arg0, char *arg1);
RWbatexturUnk01 *RwTextureSetMaskName(RWbatexturUnk01 *arg0, char *arg1);
RWbatexturUnk01 *RwTexDictionaryAddTexture(RWbatexturUnk00 *arg0, RWbatexturUnk01 *arg1);
void RwTexDictionaryRemoveTexture(RWbatexturUnk01 *arg0);
RWbatexturUnk01 *RwTexDictionaryFindNamedTexture(RWbatexturUnk00 *arg0, const char *arg1);
void RwTexDictionarySetCurrent(RWbatexturUnk00 *arg0);
RWbatexturUnk00 *RwTexDictionaryGetCurrent(void);
int RwTextureGenerateMipmapName(char *arg0, char *arg1, unsigned char arg2, int arg3);
RWbatexturUnk01 *RwTextureRead(char *arg0, char *arg1);
int RwTextureRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                            RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RwTextureSetMipmapGenerationCallBack(RWCBTextureMipmapGeneration arg0);
int RwTextureSetMipmapNameCallBack(RWCBTextureMipmapName arg0);
int RwTextureRasterGenerateMipmaps(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1);
void *_rwTextureClose(void *arg0, int arg1, int arg2);
void *_rwTextureOpen(void *arg0, int arg1, int arg2);

#endif
