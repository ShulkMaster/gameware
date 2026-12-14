#ifndef GAMEWARE_DLRASTER_H
#define GAMEWARE_DLRASTER_H

struct RWbarasterUnk00;

typedef struct RWdlrasterUnk00 {
    unsigned char unk00[0xC];
    int unk0C;
    int unk10;
    unsigned int unk14;
    unsigned char *unk18;
    unsigned char *unk1C;
    void *unk20;
    unsigned char *unk24;
    unsigned char *unk28;
    void *unk2C;
    unsigned short unk30;
    unsigned char unk32;
    unsigned char unk33;
} RWdlrasterUnk00;

extern int _RwGameCubeRasterExtOffset;

void _rwDlRasterPluginAttach(void);
int _rwDlRasterGetSize(struct RWbarasterUnk00 *arg0);
int _rwDlRasterGetStride(struct RWbarasterUnk00 *arg0, unsigned char arg1);
int _rwDlRasterGetNumMipLevels(int *arg0, struct RWbarasterUnk00 *arg1, int arg2);
int _rwDlRasterLock(void *arg0, void *arg1, int arg2);
int _rwDlRasterUnlock(void *arg0, void *arg1, int arg2);
int _rwDlRasterLockPalette(void *arg0, void *arg1, int arg2);
int _rwDlRasterUnlockPalette(void *arg0, void *arg1, int arg2);
int _rwDlTextureRasterCreate(struct RWbarasterUnk00 *arg0, unsigned char arg1);
int _rwDlRasterCreate(void *arg0, void *arg1, int arg2);
int _rwDlRasterDestroy(void *arg0, void *arg1, int arg2);
int _rwDlTextureSetRaster(void *arg0, void *arg1, int arg2);
int _rwDlRasterSubRaster(void *arg0, void *arg1, int arg2);

#endif
