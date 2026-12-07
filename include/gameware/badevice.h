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

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
enum {
    stkEngineMemory = 0x134,
    stkEnginePhase = 0x150
};
#endif

#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
enum {
    stkEngineMemory = 0x130,
    stkEnginePhase = 0x14C
};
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

enum {
    stkDeviceTable = 0x48
};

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

enum {
    stkEngineLightPass = 0xA
};

typedef struct RWbadeviceUnk03 {
    unsigned short unk00;
} RWbadeviceUnk03;

typedef struct RWbadeviceUnk04 {
    unsigned char unk00[0xBC];
    RWbaframeUnk01 unkBC;
} RWbadeviceUnk04;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
typedef struct RWbadeviceUnk05 {
    unsigned char unk00[0x134];
    RWbadeviceUnk00 unk134;
} RWbadeviceUnk05;
#endif

typedef struct RWbadeviceUnk06 {
    struct RWbacameraUnk04 *unk00;
    unsigned char unk04[0x14];
    float unk18;
    float unk1C;
} RWbadeviceUnk06;

unsigned int _rwGetNumEngineInstances(void);
int RwEngineRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                           RWCBPluginDefaultDestructor arg3);

#endif
