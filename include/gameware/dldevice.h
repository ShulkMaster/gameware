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

extern RWbavectorUnk03 _RwDlInvCamLTM;
extern RWdldeviceUnk00 *_RwDlRenderMode;
extern int _RwDlFSAA;
extern int _RwDlFSAATop;
extern int _RwDlHalfHeight;
extern int _RwDlPixelFormat;
extern int _RwDlCurPixelFormat;

int _rwDeviceRegisterPlugin(void);
RWbadeviceUnk07 *_rwDeviceGetHandle(void);
void _rwDlTransformSetup(RWbavectorUnk03 *arg0, int arg1);

#endif
