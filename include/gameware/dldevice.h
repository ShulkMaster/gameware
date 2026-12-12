#ifndef GAMEWARE_DLDEVICE_H
#define GAMEWARE_DLDEVICE_H

#include "gameware/bavector.h"
#include "gameware/badevice.h"

typedef struct RWdldeviceUnk00 {
    unsigned int unk00;
    unsigned short unk04;
    unsigned short unk06;
    unsigned short unk08;
    unsigned char unk0A[0xE];
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1A[12][2];
    unsigned char unk32[7];
    unsigned char unk39[3];
} RWdldeviceUnk00;

typedef struct RWdldeviceUnk01 {
    void *unk00;
    void *unk04;
} RWdldeviceUnk01;

typedef struct RWdldeviceUnk02 {
    int unk00;
    RWCBDeviceTableEntry unk04;
} RWdldeviceUnk02;

typedef struct RWdldeviceUnk03 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
} RWdldeviceUnk03;

typedef struct RWdldeviceUnk04 {
    RWdldeviceUnk00 *unk00;
    int unk04;
    int unk08;
} RWdldeviceUnk04;

typedef struct RWdldeviceUnk05 {
    struct RWbacameraUnk04 *unk00;
    void *unk04;
} RWdldeviceUnk05;

extern RWbavectorUnk03 _RwDlInvCamLTM;
extern RWdldeviceUnk05 dgGGlobals;
extern RWdldeviceUnk00 *_RwDlRenderMode;
extern int _RwDlFSAA;
extern int _RwDlFSAATop;
extern int _RwDlHalfHeight;
extern int _RwDlPixelFormat;
extern int _RwDlCurPixelFormat;
extern int _RwGameCubeVideoMode;
extern int _RwDlFifoSize;
extern void *_RwDl_FIFO_XFB;
extern unsigned char *_RwDlDefaultFifo;
extern struct GXFifoObj *_RwDlDefaultFifoObj;
extern unsigned char *_RwGCXFB1;
extern unsigned char *_RwGCXFB2;
extern unsigned char *_RwGCXFBCopy;
extern unsigned char *_RwGCXFBDisp;

int _rwDeviceRegisterPlugin(void);
RWbadeviceUnk07 *_rwDeviceGetHandle(void);
void _rwDlTransformSetup(RWbavectorUnk03 *arg0, int arg1);
int _rwDlCameraClear(void *arg0, void *arg1, int arg2);
int _rwDlCameraBeginUpdate(void *arg0, void *arg1, int arg2);
int _rwDlCameraEndUpdate(void *arg0, void *arg1, int arg2);
int _rwDlRasterShowRaster(void *arg0, void *arg1, int arg2);
void RwGameCubeCameraTextureFlush(struct RWbarasterUnk00 *arg0, int arg1);
void RwGameCubeGetXFBs(void **arg0, void **arg1);

#endif
