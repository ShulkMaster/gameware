#include "gameware/multiTexGcn.h"
#include "gameware/multiTex.h"
#include "gameware/multiTexGcnData.h"
#include "gameware/multiTexGcnPipe.h"

int _rpMultiTexturePlatformPluginsAttach(void)
{
    int attached;

    attached = _rpMultiTexturePluginAttach();
    if (attached == 0) {
        return 0;
    }
    attached = _rpMaterialRegisterMultiTexturePlugin(6, 0x129, 12);
    if (attached == 0) {
        return 0;
    }
    attached = _rpGameCubeMTDataPluginAttach();
    if (attached == 0) {
        return 0;
    }
    attached = _rpGameCubeMTPipePluginAttach();
    return attached;
}
