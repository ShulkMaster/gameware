#include "gameware/babinwor.h"
#include "gameware/baworld.h"
#include "gameware/basector.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

static RWbabinworUnk00 binWorldModule;
static int lastSeenWorldRightsPluginId;
static int lastSeenWorldExtraData;
static int lastSeenSectRightsPluginId;
static int lastSeenSectExtraData;

void *_rpReadWorldRights(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    if (RwStreamReadInt32(arg0, &lastSeenWorldRightsPluginId, 4) == 0) {
        return 0;
    }
    if (arg1 == 8 && RwStreamReadInt32(arg0, &lastSeenWorldExtraData, 4) == 0) {
        return 0;
    }
    return arg0;
}

void *_rpWriteWorldRights(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbaworldUnk00 *holder = arg2;

    if (RwStreamWriteInt32(arg0, (const int *)&holder->renderPipe->unk2C, 4) == 0) {
        return 0;
    }
    if (!RwStreamWriteInt32(arg0, &holder->renderPipe->unk30, 4)) {
        return 0;
    }
    return arg0;
}

int _rpSizeWorldRights(void *arg0, int arg1, int arg2)
{
    RWbaworldUnk00 *holder = arg0;

    if (holder->renderPipe != 0) {
        if (holder->renderPipe->unk2C != 0) {
            return 8;
        }
    }
    return 0;
}

void *_rpReadSectRights(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    if (RwStreamReadInt32(arg0, &lastSeenSectRightsPluginId, 4) == 0) {
        return 0;
    }
    if (arg1 == 8 && RwStreamReadInt32(arg0, &lastSeenSectExtraData, 4) == 0) {
        return 0;
    }
    return arg0;
}

void *_rpWriteSectRights(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbasectorUnk01 *holder = arg2;

    if (RwStreamWriteInt32(arg0, (const int *)&holder->renderPipe->unk2C, 4) == 0) {
        return 0;
    }
    if (!RwStreamWriteInt32(arg0, &holder->renderPipe->unk30, 4)) {
        return 0;
    }
    return arg0;
}

int _rpSizeSectRights(void *arg0, int arg1, int arg2)
{
    RWbasectorUnk01 *holder = arg0;

    if (holder->renderPipe != 0) {
        if (holder->renderPipe->unk2C != 0) {
            return 8;
        }
    }
    return 0;
}

void *_rpBinaryWorldClose(void *arg0, int arg1, int arg2)
{
    binWorldModule.unk04 -= 1;
    return arg0;
}

void *_rpBinaryWorldOpen(void *arg0, int arg1, int arg2)
{
    binWorldModule.unk04 += 1;
    return arg0;
}
