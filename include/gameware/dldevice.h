#ifndef GAMEWARE_DLDEVICE_H
#define GAMEWARE_DLDEVICE_H

#include "gameware/bavector.h"
#include "gameware/badevice.h"

extern RWbavectorUnk03 _RwDlInvCamLTM;

int _rwDeviceRegisterPlugin(void);
RWbadeviceUnk07 *_rwDeviceGetHandle(void);
void _rwDlTransformSetup(RWbavectorUnk03 *arg0, int arg1);

#endif
