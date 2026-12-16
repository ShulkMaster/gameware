#ifndef GAMEWARE_BATKREG_H
#define GAMEWARE_BATKREG_H

typedef void *(*RWCBPluginDefaultConstructor)(void *, int, int);
typedef void *(*RWCBPluginDefaultDestructor)(void *, int, int);
typedef void *(*RWCBPluginDefaultCopy)(void *, void *, int, int);
typedef void *(*RWCBStreamRead)(void *, int, void *, int, int);
typedef void *(*RWCBStreamWrite)(void *, int, void *, int, int);
typedef int (*RWCBStreamSize)(void *, int, int);
typedef int (*RWCBSkinAtomicAlways)(void *, int, int);
typedef int (*RWCBSkinAtomicRights)(void *, int, int, int);

typedef struct RWbatkregUnk02 {
    int unk00;
    int unk04;
} RWbatkregUnk02;

typedef struct RWbatkregUnk00 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    struct RWbatkregUnk01 *unk10;
    struct RWbatkregUnk01 *unk14;
} RWbatkregUnk00;

typedef struct RWbatkregUnk01 {
    int unk00;
    int unk04;
    unsigned int unk08;
    RWCBStreamRead unk0C;
    RWCBStreamWrite unk10;
    RWCBStreamSize unk14;
    RWCBSkinAtomicAlways unk18;
    RWCBSkinAtomicRights unk1C;
    RWCBPluginDefaultConstructor unk20;
    RWCBPluginDefaultDestructor unk24;
    RWCBPluginDefaultCopy unk28;
    int unk2C;
    struct RWbatkregUnk01 *unk30;
    struct RWbatkregUnk01 *unk34;
    RWbatkregUnk00 *unk38;
} RWbatkregUnk01;

int _rwPluginRegistryOpen(void);
int _rwPluginRegistryClose(void);
int _rwPluginRegistryGetPluginOffset(RWbatkregUnk00 *arg0, unsigned int arg1);
int _rwPluginRegistryAddPlugin(RWbatkregUnk00 *arg0, int arg1, unsigned int arg2, RWCBPluginDefaultConstructor arg3,
                               RWCBPluginDefaultDestructor arg4, RWCBPluginDefaultCopy arg5);
RWbatkregUnk00 *_rwPluginRegistryInitObject(RWbatkregUnk00 *arg0, void *arg1);
RWbatkregUnk00 *_rwPluginRegistryDeInitObject(RWbatkregUnk00 *arg0, void *arg1);

#endif
