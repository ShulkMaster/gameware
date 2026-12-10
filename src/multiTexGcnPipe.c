#include "gameware/multiTexGcnPipe.h"
#include "gameware/badevice.h"

void *memset(void *arg0, int arg1, unsigned int arg2);

enum {
    stkEngineBlockSize = 8
};

int _rpGameCubeMTEngineOffset;

static void *GameCubeMTOpen(void *arg0, int arg1, int arg2)
{
    memset(RwEngineInstance + _rpGameCubeMTEngineOffset, 0, stkEngineBlockSize);
    return arg0;
}

static void *GameCubeMTClose(void *arg0, int arg1, int arg2)
{
    return arg0;
}

int _rpGameCubeMTPipePluginAttach(void)
{
    _rpGameCubeMTEngineOffset = RwEngineRegisterPlugin(stkEngineBlockSize, 0x129, GameCubeMTOpen, GameCubeMTClose);
    if (_rpGameCubeMTEngineOffset < 0) {
        return 0;
    } else {
        return 1;
    }
}
