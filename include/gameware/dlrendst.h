#ifndef GAMEWARE_DLRENDST_H
#define GAMEWARE_DLRENDST_H

typedef struct RWdlrendstUnk00 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    unsigned int unk18;
    unsigned char unk1C[4];
    int unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    unsigned char unk4C;
    unsigned char unk4D;
    unsigned char unk4E;
    unsigned char unk4F;
} RWdlrendstUnk00;

extern RWdlrendstUnk00 _RwDlStateCache;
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
