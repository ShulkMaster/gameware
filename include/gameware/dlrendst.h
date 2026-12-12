#ifndef GAMEWARE_DLRENDST_H
#define GAMEWARE_DLRENDST_H

extern struct RWbarasterUnk00 *_RwDlRasterWhite;
extern struct RWbatexturUnk00 *_RwDlTexture;

void _rwDlTextureRasterFlush(void);
void _rwDlRenderStateSetZCompLoc(int arg0);
int _rwDlRenderStateFogEnable(int arg0);
int _rwDlGetRenderState(int arg0, void *arg1);
int _rwDlSetRenderState(int arg0, void *arg1);
void _rwDlSetRenderStateSrcDestBlend(int arg0, int arg1);
void _rwDlRenderStateOpen(void);
void _rwDlRenderStateClose(void);

#endif
