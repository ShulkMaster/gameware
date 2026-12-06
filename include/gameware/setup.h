#ifndef GAMEWARE_SETUP_H
#define GAMEWARE_SETUP_H

typedef void (*RWCBMatFunc)(float *arg0, unsigned char *arg1, float arg2);

RWCBMatFunc _rwDlObjectRenderSetup(unsigned int arg0, unsigned int arg1, int arg2, int arg3);

#endif
