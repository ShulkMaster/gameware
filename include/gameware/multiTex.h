#ifndef GAMEWARE_MULTITEX_H
#define GAMEWARE_MULTITEX_H

typedef struct RWmultiTexUnk00 {
    int unk00;
    int unk04;
} RWmultiTexUnk00;

extern RWmultiTexUnk00 _rpMultiTextureModule;

int _rpMultiTexturePluginAttach(void);
int _rpMaterialRegisterMultiTexturePlugin(int arg0, int arg1, int arg2);

#endif
