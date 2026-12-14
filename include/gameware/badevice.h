#ifndef GAMEWARE_BADEVICE_H
#define GAMEWARE_BADEVICE_H

#include "gameware/version.h"
#include "gameware/bamemory.h"
#include "gameware/baframe.h"
#include "gameware/batkreg.h"

#ifdef GW_PLATFORM_GCN
extern char *RwEngineInstance;
#endif

#ifdef GW_PLATFORM_PS2
extern char RwEngineInstance[];
#endif

typedef struct RWbadeviceUnk00 {
    RWbamemoryUnk02 unk00;
    RWCBFreeListAlloc unk10;
    RWCBFreeListFree unk14;
} RWbadeviceUnk00;

typedef struct RWbadeviceUnk01 {
    int unk00;
    unsigned int unk04;
} RWbadeviceUnk01;

typedef int (*RWCBDeviceTableEntry)(void *, void *, int);

typedef struct RWbadeviceUnk02 {
    RWCBDeviceTableEntry unk00;
    RWCBDeviceTableEntry unk04;
    RWCBDeviceTableEntry unk08;
    RWCBDeviceTableEntry unk0C;
    RWCBDeviceTableEntry unk10;
    RWCBDeviceTableEntry unk14;
    RWCBDeviceTableEntry unk18;
    RWCBDeviceTableEntry unk1C;
    RWCBDeviceTableEntry unk20;
    RWCBDeviceTableEntry unk24;
    RWCBDeviceTableEntry unk28;
    RWCBDeviceTableEntry unk2C;
    RWCBDeviceTableEntry unk30;
    RWCBDeviceTableEntry unk34;
    RWCBDeviceTableEntry unk38;
    RWCBDeviceTableEntry unk3C;
    RWCBDeviceTableEntry unk40;
    RWCBDeviceTableEntry unk44;
    RWCBDeviceTableEntry unk48;
    RWCBDeviceTableEntry unk4C;
    RWCBDeviceTableEntry unk50;
    RWCBDeviceTableEntry unk54;
    RWCBDeviceTableEntry unk58;
    RWCBDeviceTableEntry unk5C;
    RWCBDeviceTableEntry unk60;
    RWCBDeviceTableEntry unk64;
    RWCBDeviceTableEntry unk68;
    RWCBDeviceTableEntry unk6C;
    RWCBDeviceTableEntry unk70;
} RWbadeviceUnk02;

typedef struct RWbadeviceUnk03 {
    unsigned short unk00;
} RWbadeviceUnk03;

struct RWdl2drendUnk00;

typedef int (*RWCBRwDlSystem)(int, void *, void *, int);
typedef int (*RWCBRwDlSetRenderState)(int, void *);
typedef int (*RWCBRwDlGetRenderState)(int, void *);
typedef int (*RWCBRwDlIm2DRenderLine)(struct RWdl2drendUnk00 *, int, int, int);
typedef int (*RWCBRwDlIm2DRenderTriangle)(struct RWdl2drendUnk00 *, int, int, int, int);
typedef int (*RWCBRwDlIm2DRenderPrimitive)(int, struct RWdl2drendUnk00 *, int);
typedef int (*RWCBRwDlIm2DRenderIndexedPrimitive)(int, struct RWdl2drendUnk00 *, int, unsigned short *, int);

typedef struct RWbadeviceUnk07 {
    float unk00;
    RWCBRwDlSystem unk04;
    float unk08;
    float unk0C;
    RWCBRwDlSetRenderState unk10;
    RWCBRwDlGetRenderState unk14;
    RWCBRwDlIm2DRenderLine unk18;
    RWCBRwDlIm2DRenderTriangle unk1C;
    RWCBRwDlIm2DRenderPrimitive unk20;
    RWCBRwDlIm2DRenderIndexedPrimitive unk24;
    int unk28[4];
} RWbadeviceUnk07;

typedef void (*RWCBEngineFunc)(void);

typedef struct RWbadeviceUnk05 {
    struct RWbacameraUnk04 *unk00;
    struct RWbaworldUnk00 *unk04;
    unsigned short unk08;
    unsigned short unk0A;
    unsigned char unk0C[4];
    RWbadeviceUnk07 unk10;
    RWbadeviceUnk02 unk48;
    RWbaframeUnk01 unkBC;
    RWCBEngineFunc unkC4[11];
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    RWCBEngineFunc unkF0[17];
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWCBEngineFunc unkF0[16];
#endif
    RWbadeviceUnk00 unk134;
    unsigned char unk14C[4];
    RWbadeviceUnk01 unk150;
} RWbadeviceUnk05;

enum {
    stkEngineLightPass = GW_OFFSETOF(RWbadeviceUnk05, unk0A),
    stkDeviceTable = GW_OFFSETOF(RWbadeviceUnk05, unk48),
    stkFileTable = GW_OFFSETOF(RWbadeviceUnk05, unkC4),
    stkStringTable = GW_OFFSETOF(RWbadeviceUnk05, unkF0),
    stkEngineMemory = GW_OFFSETOF(RWbadeviceUnk05, unk134),
    stkEnginePhase = GW_OFFSETOF(RWbadeviceUnk05, unk150)
};

int RwEngineInit(RWbamemoryUnk02 *arg0, unsigned int arg1, unsigned int arg2);
int RwEngineOpen(void *arg0);
int RwEngineStart(void);
int RwEngineClose(void);
int RwEngineTerm(void);
int RwEngineGetVersion(void);
void *RwEngineGetVideoModeInfo(void *arg0, int arg1);
int RwEngineGetCurrentVideoMode(void);
int _rwDeviceSystemRequest(RWbadeviceUnk07 *arg0, int arg1, void *arg2, void *arg3, int arg4);
unsigned int _rwGetNumEngineInstances(void);
int RwEngineRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3);
int RwEngineGetPluginOffset(unsigned int arg0);

#endif
