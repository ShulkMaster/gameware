#include "gameware/alphapass.h"
#include "gameware/babinary.h"
#include "gameware/babintex.h"
#include "gameware/badevice.h"
#include "gameware/bamateri.h"
#include "gameware/bastream.h"
#include "gameware/dlraster.h"
#include "gameware/dlrendst.h"
#include "gameware/dltextur.h"
#include "gameware/imports.h"

unsigned int alphaPassPluginOffset = -1;

static RWbatkregUnk02 AlphaPassModule;

static void *AlphaPassOpen(void *arg0, int arg1, int arg2)
{
    ++AlphaPassModule.unk04;
    return arg0;
}

static void *AlphaPassClose(void *arg0, int arg1, int arg2)
{
    AlphaPassModule.unk04--;
    return arg0;
}

static void *AlphaPassConstructor(void *arg0, int arg1, int arg2)
{
    if (alphaPassPluginOffset != 0) {
        RWalphapassUnk01 *record = (RWalphapassUnk01 *)(((unsigned long)arg0 + alphaPassPluginOffset + 15) & ~15);
        record->unk00 = 0;
        record->unk04 = 0;
    }
    return arg0;
}

static void *AlphaPassDestructor(void *arg0, int arg1, int arg2)
{
    return arg0;
}

static void *AlphaPassCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWbamateriUnk00 *src = arg1;
    RWbamateriUnk00 *dst = arg0;

    RpMaterialSetAlphaPassTexture(dst, RpMaterialGetAlphaPassTexture(src));
    return arg0;
}

static int AlphaPassStreamWriteTexture(RWbastreamUnk02 *arg0, RWbatexturUnk00 *arg1)
{
    int total = 0;
    int writeFlag = (RWbatexturUnk00 *)0 != arg1;
    int chunk = 4;
    RWbatexturUnk00 *written;

    RwStreamWrite(arg0, &writeFlag, chunk);
    total += chunk;
    if (writeFlag) {
        chunk = RwTextureStreamGetSize(arg1) + 12;
        written = RwTextureStreamWrite(arg1, arg0);
        total += chunk;
    }
    return total;
}

static int AlphaPassStreamReadTexture(RWbastreamUnk02 *arg0, RWbatexturUnk00 **arg1)
{
    int total = 0;
    int flagSize = 4;
    int readFlag;
    unsigned int chunkSize;

    RwStreamRead(arg0, &readFlag, flagSize);
    total += flagSize;
    if (readFlag != 0) {
        if (RwStreamFindChunk(arg0, 6, &chunkSize, 0)) {
            *arg1 = RwTextureStreamRead(arg0);
        }
        total += chunkSize + 12;
    } else {
        *arg1 = 0;
    }
    return total;
}

static int AlphaPassStreamSizeTexture(RWbatexturUnk00 *arg0)
{
    int total;
    int chunkSize;

    total = 0;
    total += 4;
    if (arg0 != 0) {
        chunkSize = RwTextureStreamGetSize(arg0) + 12;
        total += chunkSize;
    }
    return total;
}

static void *AlphaPassMaterialStreamWrite(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    int total;
    RWbamateriUnk00 *owner;
    RWbatexturUnk00 *entry;
    RWalphapassUnk01 *record;

    total = 0;
    owner = arg2;
    record = (RWalphapassUnk01 *)(((unsigned int)owner + alphaPassPluginOffset + 0xF) & ~0xF);
    entry = RpMaterialGetAlphaPassTexture(owner);
    total += AlphaPassStreamWriteTexture(arg0, entry);
    entry = RpMaterialGetDualAlphaPassTexture(owner);
    total += AlphaPassStreamWriteTexture(arg0, entry);
    return arg0;
}

static void *AlphaPassMaterialStreamRead(void *arg0, int arg1, void *arg2, int arg3, int arg4)
{
    RWbamateriUnk00 *owner;
    RWbatexturUnk00 *entry;
    RWalphapassUnk01 *record;
    int total;

    owner = arg2;
    record = (RWalphapassUnk01 *)(((unsigned int)owner + alphaPassPluginOffset + 15) & ~15);
    if (record == 0) {
        return 0;
    }
    total = 0;
    total += AlphaPassStreamReadTexture(arg0, &entry);
    if (entry != 0) {
        RpMaterialSetAlphaPassTexture(owner, entry);
    }
    total += AlphaPassStreamReadTexture(arg0, &entry);
    if (entry != 0) {
        RpMaterialSetDualAlphaPassTexture(owner, entry);
    }
    return arg0;
}

static int AlphaPassMaterialStreamGetSize(void *arg0, int arg1, int arg2)
{
    int total = 0;
    RWbamateriUnk00 *owner = arg0;
    RWbatexturUnk00 *entry;

    entry = RpMaterialGetAlphaPassTexture(owner);
    total += AlphaPassStreamSizeTexture(entry);
    entry = RpMaterialGetDualAlphaPassTexture(owner);
    total += AlphaPassStreamSizeTexture(entry);
    return total;
}

int RpMatGCAlphaPassAttach(void)
{
    int materialSize = sizeof(RWalphapassUnk01) + 15;
    int registered;

    registered = RwEngineRegisterPlugin(0, 0xE3, AlphaPassOpen, AlphaPassClose);
    if (registered < 0) {
        return 0;
    }
    if (alphaPassPluginOffset == -1) {
        alphaPassPluginOffset = RpMaterialRegisterPlugin(materialSize, 0xE3, AlphaPassConstructor, AlphaPassDestructor, AlphaPassCopy);
    }
    if (alphaPassPluginOffset == 0) {
        return 0;
    }
    registered = RpMaterialRegisterPluginStream(0xE3, AlphaPassMaterialStreamRead, AlphaPassMaterialStreamWrite, AlphaPassMaterialStreamGetSize);
    if (registered < 0) {
        return 0;
    }
    return 1;
}

RWbatexturUnk00 *RpMaterialGetAlphaPassTexture(RWbamateriUnk00 *arg0)
{
    RWalphapassUnk01 *record = (RWalphapassUnk01 *)(((unsigned int)arg0 + alphaPassPluginOffset + 0xF) & ~0xF);
    return record->unk00;
}

RWbatexturUnk00 *RpMaterialSetAlphaPassTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1)
{
    RWalphapassUnk01 *record = (RWalphapassUnk01 *)(((unsigned int)arg0 + alphaPassPluginOffset + 15) & ~15);

    record->unk00 = arg1;
    return record->unk00;
}

RWbatexturUnk00 *RpMaterialGetDualAlphaPassTexture(RWbamateriUnk00 *arg0)
{
    RWalphapassUnk01 *record = (RWalphapassUnk01 *)(((unsigned int)arg0 + alphaPassPluginOffset + 15) & ~15);
    return record->unk04;
}

RWbatexturUnk00 *RpMaterialSetDualAlphaPassTexture(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1)
{
    RWalphapassUnk01 *record = (RWalphapassUnk01 *)(((unsigned int)arg0 + alphaPassPluginOffset + 15) & ~15);
    record->unk04 = arg1;
    return record->unk04;
}

void _rxGCTevAlphaPassSetup(RWgcpipeUnk00 *arg0)
{
    RWgcpipeUnk00 *tevPipe = arg0;
    int tevId;
    static int ca = 15;
    static int cb = 15;
    static int cc = 15;
    static int cd = 0;
    static int aa = 7;
    static int ab = 0;
    static int ac = 4;
    static int ad = 7;

    if ((tevPipe->unk08 & 8) && (tevPipe->unk08 & 0x84) && tevPipe->unk1C) {
        tevId = 2;
    } else {
        tevId = 1;
    }
    GXSetNumTevStages((unsigned char)tevId + 1);
    GXSetTevSwapModeTable(3, 0, 3, 2, 1);
    GXSetTevSwapMode(tevId, 0, 3);
    GXSetTevOrder(tevId, 0, 1, 4);
    GXSetTevColorIn(tevId, ca, cb, cc, cd);
    GXSetTevColorOp(tevId, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(tevId, aa, ab, ac, ad);
    GXSetTevAlphaOp(tevId, 0, 0, 0, 1, 0);
}

void _rxGCTevAlphaMultiPassSetup(RWgcpipeUnk00 *arg0)
{
    RWgcpipeUnk00 *tevPipe = arg0;
    static int ca = 15;
    static int cb = 15;
    static int cc = 15;
    static int cd = 0;
    static int aa = 7;
    static int ab = 0;
    static int ac = 4;
    static int ad = 7;
    int tevId;
    if ((tevPipe->unk08 & 8) && (tevPipe->unk08 & 0x84) && tevPipe->unk1C) {
        tevId = 2;
    } else {
        tevId = 1;
    }
    GXSetNumTevStages((unsigned char)tevId + 1);
    GXSetTevSwapModeTable(3, 0, 3, 2, 1);
    GXSetTevSwapMode(tevId, 0, 3);
    GXSetTevOrder(tevId, 0, 1, 4);
    GXSetTevColorIn(tevId, ca, cb, cc, cd);
    GXSetTevColorOp(tevId, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(tevId, aa, ab, ac, ad);
    GXSetTevAlphaOp(tevId, 0, 0, 0, 1, 0);
}

void _rxGCTevAlphaPassCleanup(RWgcpipeUnk00 *arg0)
{
    int tevStages;
    RWgcpipeUnk00 *tevPipe = arg0;

    if ((tevPipe->unk08 & 8) && (tevPipe->unk08 & 0x84) && tevPipe->unk1C) {
        tevStages = 2;
    } else {
        tevStages = 1;
    }
    GXSetNumTevStages(tevStages);
    GXSetTevSwapMode(tevStages - 1, 0, 0);
    GXSetTevSwapMode(tevStages, 0, 0);
    _rwDlTextureSet(0, 1);
}

void _rxGCTevAlphaMultiPassCleanup(RWgcpipeUnk00 *arg0)
{
    RWgcpipeUnk00 *tevPipe = arg0;
    int tevStages;

    if (tevPipe->unk08 & 0x8 && tevPipe->unk08 & 0x84 && tevPipe->unk1C != 0) {
        tevStages = 2;
    } else {
        tevStages = 1;
    }
    GXSetNumTevStages(tevStages);
    GXSetTevSwapMode(tevStages - 1, 0, 0);
    GXSetTevSwapMode(tevStages, 0, 0);
    _rwDlTextureSet(0, 1);
}

void SetSingleTextureAlphaPassWithAlphaComp(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1, RWgcpipeUnk00 *arg2)
{
    static int renderMe = 1;
    static int noTex = 0;
    RWdlrasterUnk00 *gcRaster;
    RWgcpipeUnk00 *tevPipe;

    if (noTex) {
        arg0 = 0;
    }
    tevPipe = arg2;
    _rwDlTextureSet(arg0, 0);
    if (arg1 != 0 && renderMe) {
        _rxGCTevAlphaPassSetup(tevPipe);
        _rwDlTextureSet(arg1, 1);
    }
    if (arg0 != 0 && arg0->unk00 != 0) {
        gcRaster = (RWdlrasterUnk00 *)((unsigned char *)arg0->unk00->unk00 + _RwGameCubeRasterExtOffset);
        if ((gcRaster->unk14 & 1) != 0 || arg1 != 0) {
            _rwDlRenderStateSetZCompLoc(0);
            return;
        }
    }
    _rwDlRenderStateSetZCompLoc(1);
}

void SetFirstTextureAlphaPassWithAlphaComp(RWbatexturUnk00 *arg0, RWbatexturUnk00 *arg1, RWgcpipeUnk00 *arg2)
{
    static int renderMe = 1;
    static int noTex = 0;
    RWdlrasterUnk00 *gcRaster;
    RWgcpipeUnk00 *tevPipe;

    tevPipe = arg2;

    if (noTex != 0) {
        arg0 = 0;
    }
    _rwDlTextureSet(arg0, 0);
    if (arg1 != 0 && renderMe != 0) {
        _rxGCTevAlphaMultiPassSetup(tevPipe);
        _rwDlTextureSet(arg1, 1);
    }
    if (arg0 != 0 && arg0->unk00 != 0) {
        gcRaster = (RWdlrasterUnk00 *)((unsigned char *)arg0->unk00->unk00 + _RwGameCubeRasterExtOffset);
        if ((gcRaster->unk14 & 1) != 0 || arg1 != 0) {
            _rwDlRenderStateSetZCompLoc(0);
        }
    } else {
        _rwDlRenderStateSetZCompLoc(1);
    }
}
