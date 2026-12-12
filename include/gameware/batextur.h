#ifndef GAMEWARE_BATEXTUR_H
#define GAMEWARE_BATEXTUR_H

#include "gameware/version.h"
#include "gameware/baimage.h"
#include "gameware/bamemory.h"
#include "gameware/baraster.h"
#include "gameware/batkreg.h"

typedef struct RWbatexturUnk01 {
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    void *unk04;
    RWbamemoryUnk01 unk08;
    RWbamemoryUnk01 unk10;
} RWbatexturUnk01;

typedef struct RWbatexturUnk00 {
    RWbarasterUnk00 *unk00;
    RWbatexturUnk01 *unk04;
    RWbamemoryUnk01 unk08;
    char unk10[0x20];
    char unk30[0x20];
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    unsigned int unk50;
    int unk54;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
#endif
} RWbatexturUnk00;

typedef RWbatexturUnk00 *(*RWCBTextureDefaultRead)(char *, char *);
typedef RWbatexturUnk00 *(*RWCBTextureDefaultFind)(const char *);
typedef RWbarasterUnk00 *(*RWCBTextureRasterDefaultBuildMipmaps)(RWbarasterUnk00 *, RWbaimageUnk00 *);
typedef int (*RWCBTextureDefaultMipmapName)(char *, char *, unsigned char, int);
typedef RWbatexturUnk00 *(*RWCBRwTextureDestroy)(RWbatexturUnk00 *, void *);

typedef struct RWbatexturUnk02 {
    RWbamemoryUnk01 unk00;
    RWbamemoryUnk00 *unk08;
    RWbamemoryUnk00 *unk0C;
    RWbatexturUnk01 *unk10;
    RWCBTextureDefaultRead unk14;
    RWCBTextureDefaultFind unk18;
    int unk1C;
    int unk20;
    void *unk24;
    unsigned short unk28;
    RWCBTextureRasterDefaultBuildMipmaps unk2C;
    RWCBTextureDefaultMipmapName unk30;
} RWbatexturUnk02;

typedef struct RWbatexturUnk03 {
    int unk00;
    int unk04;
} RWbatexturUnk03;

extern RWbatkregUnk00 textureTKList;
extern RWbatkregUnk00 texDictTKList;

int RwTextureSetFindCallBack(RWCBTextureDefaultFind arg0);
int RwTextureSetReadCallBack(RWCBTextureDefaultRead arg0);
int RwTextureSetMipmapping(int arg0);
int RwTextureGetMipmapping(void);
int RwTextureSetAutoMipmapping(int arg0);
int RwTextureGetAutoMipmapping(void);
RWbatexturUnk00 *RwTextureSetRaster(RWbatexturUnk00 *arg0, RWbarasterUnk00 *arg1);
RWbatexturUnk01 *RwTexDictionaryCreate(void);
int RwTexDictionaryDestroy(RWbatexturUnk01 *arg0);
RWbatexturUnk01 *RwTexDictionaryForAllTextures(RWbatexturUnk01 *arg0, RWCBRwTextureDestroy arg1, void *arg2);
RWbatexturUnk00 *RwTextureCreate(RWbarasterUnk00 *arg0);
int RwTextureDestroy(RWbatexturUnk00 *arg0);
RWbatexturUnk00 *RwTextureSetName(RWbatexturUnk00 *arg0, char *arg1);
RWbatexturUnk00 *RwTextureSetMaskName(RWbatexturUnk00 *arg0, char *arg1);
RWbatexturUnk00 *RwTexDictionaryAddTexture(RWbatexturUnk01 *arg0, RWbatexturUnk00 *arg1);
RWbatexturUnk00 *RwTexDictionaryRemoveTexture(RWbatexturUnk00 *arg0);
RWbatexturUnk00 *RwTexDictionaryFindNamedTexture(RWbatexturUnk01 *arg0, const char *arg1);
RWbatexturUnk01 *RwTexDictionarySetCurrent(RWbatexturUnk01 *arg0);
RWbatexturUnk01 *RwTexDictionaryGetCurrent(void);
int RwTextureGenerateMipmapName(char *arg0, char *arg1, unsigned char arg2, int arg3);
RWbatexturUnk00 *RwTextureRead(char *arg0, char *arg1);
int RwTextureRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                            RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4);
int RwTextureSetMipmapGenerationCallBack(RWCBTextureRasterDefaultBuildMipmaps arg0);
int RwTextureSetMipmapNameCallBack(RWCBTextureDefaultMipmapName arg0);
int RwTextureRasterGenerateMipmaps(RWbarasterUnk00 *arg0, RWbaimageUnk00 *arg1);
void *_rwTextureOpen(void *arg0, int arg1, int arg2);
void *_rwTextureClose(void *arg0, int arg1, int arg2);

#endif
