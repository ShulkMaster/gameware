#include "gameware/multiTex.h"
#include "gameware/baerr.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/bamateri.h"
#include "gameware/bastream.h"
#include "gameware/rpmatfx.h"
#include "gameware/rwstring.h"
#include "gameware/imports.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

RWmultiTexUnk01 RegEntries[10];
RWbatkregUnk02 _rpMultiTextureModule = { 0, 0 };

static void *MultiTextureOpen(void *engine, int offset, int size)
{
    _rpMultiTextureModule.unk04 += 1;
    _rpMTEffectOpen();
    return engine;
}

static void *MultiTextureClose(void *instance, int offset, int size)
{
    _rpMTEffectClose();
    _rpMultiTextureModule.unk04 -= 1;
    return instance;
}

static RWmultiTexUnk02 *MultiTextureCreate(RWmultiTexUnk01 *entry, int effect)
{
    unsigned int size;
    RWmultiTexUnk02 *made;

    size = entry->unk0C + sizeof(RWmultiTexUnk02);
    made = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(size, 0x103012C);
    if (made == 0) {
        RWbaerrUnk01 err;

        err.unk00 = 0x120;
        err.unk04 = _rwerror(0x80000013, size);
        RwErrorSet(&err);
        return 0;
    }
    memset(made, 0, size);
    made->unk00 = entry;
    made->unk04 = effect;
    if (entry->unk0C != 0) {
        made->unk34 = made + 1;
    }
    return made;
}

static void MultiTextureDestroy(RWmultiTexUnk02 *arg0)
{
    unsigned int i;

    for (i = 0; i < arg0->unk04; i++) {
        if (arg0->unk08[i] != 0) {
            RwTextureDestroy(arg0->unk08[i]);
            arg0->unk08[i] = 0;
        }
    }
    if (arg0->unk30 != 0) {
        RpMTEffectDestroy(arg0->unk30);
        arg0->unk30 = 0;
    }
    ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(arg0);
}

static void *MultiTextureConstructor(void *arg0, int arg1, int arg2)
{
    RWmultiTexUnk02 **slot = (RWmultiTexUnk02 **)((char *)arg0 + arg1);
    slot[0] = 0;
    return arg0;
}

static void *MultiTextureDestructor(void *material, int offset, int size)
{
    RWmultiTexUnk02 **slot;

    slot = (RWmultiTexUnk02 **)((unsigned char *)material + offset);
    if (*slot != 0) {
        MultiTextureDestroy(*slot);
        *slot = 0;
    }
    return material;
}

static void *MultiTextureCopy(void *arg0, void *arg1, int arg2, int arg3)
{
    RWmultiTexUnk02 *source = *(RWmultiTexUnk02 **)((char *)arg1 + arg2);
    RWmultiTexUnk02 *copy;
    unsigned int layer;

    if (source == 0) {
        return arg0;
    }
    copy = MultiTextureCreate(source->unk00, source->unk04);
    if (copy == 0) {
        return 0;
    }
    *(RWmultiTexUnk02 **)((char *)arg0 + arg2) = copy;
    for (layer = 0; layer < source->unk04; layer++) {
        RpMultiTextureSetTexture(copy, layer, RpMultiTextureGetTexture(source, layer));
        RpMultiTextureSetCoords(copy, layer, RpMultiTextureGetCoords(source, layer));
    }
    RpMultiTextureSetEffect(copy, RpMultiTextureGetEffect(source));
    return arg0;
}

static int MultiTextureStreamGetSize(void *object, int offset, int size)
{
    RWmultiTexUnk02 *multiTex;
    int total;
    unsigned int i;

    total = 0;
    multiTex = *(RWmultiTexUnk02 **)((unsigned char *)object + offset);
    if (multiTex != 0) {
        total += 8;
        total += multiTex->unk04;
        for (i = 0; i < multiTex->unk04; i++) {
            total += _rpMatFXStreamSizeTexture(multiTex->unk08[i]);
        }
        if (multiTex->unk30 != 0) {
            total += _rwStringStreamGetSize(multiTex->unk30->unk08) + 12;
        }
    }
    return total;
}

static void *MultiTextureStreamWrite(void *stream, int binaryLength, void *object, int offset, int size)
{
    RWmultiTexUnk02 *multiTex;
    int version;
    unsigned char header[4];
    unsigned int i;

    multiTex = *(RWmultiTexUnk02 **)((unsigned char *)object + offset);
    if (multiTex != 0) {
        version = RwEngineGetVersion();
        if (RwStreamWriteInt32(stream, &version, 4) == 0) {
            return 0;
        }
        header[0] = multiTex->unk00->unk00;
        header[1] = multiTex->unk04;
        header[2] = multiTex->unk30 != 0 ? 1 : 0;
        header[3] = 0;
        if (RwStreamWrite(stream, header, 4) == 0) {
            return 0;
        }
        if (multiTex->unk04 != 0) {
            if (RwStreamWrite(stream, multiTex->unk28, multiTex->unk04) == 0) {
                return 0;
            }
            for (i = 0; i < multiTex->unk04; i++) {
                _rpMatFXStreamWriteTexture(stream, multiTex->unk08[i]);
            }
        }
        if (multiTex->unk30 != 0 && _rwStringStreamWrite(multiTex->unk30->unk08, stream) == 0) {
            return 0;
        }
    }
    return stream;
}

static void *MultiTextureStreamRead(void *stream, int binaryLength, void *object, int offset, int size)
{
    int stamp;
    unsigned char header[4];
    char effectName[32];
    RWmultiTexUnk01 *entry;
    RWmultiTexUnk02 *multiTexture;
    RWmultiTexEffectUnk01 *effect;
    unsigned int i;

    if (RwStreamReadInt32(stream, &stamp, 4) == 0) {
        return 0;
    }
    if (RwStreamRead(stream, header, 4) == 0) {
        return 0;
    }
    entry = &RegEntries[header[0]];
    multiTexture = MultiTextureCreate(entry, header[1]);
    if (multiTexture == 0) {
        return 0;
    }
    if (header[1] != 0) {
        if (RwStreamRead(stream, multiTexture->unk28, multiTexture->unk04) == 0) {
            MultiTextureDestroy(multiTexture);
            return 0;
        }
        for (i = 0; i < multiTexture->unk04; i++) {
            if (_rpMatFXStreamReadTexture(stream, &multiTexture->unk08[i]) == 0) {
                MultiTextureDestroy(multiTexture);
                return 0;
            }
        }
    }
    if ((header[2] & 1) != 0) {
        if (_rwStringStreamFindAndRead(effectName, stream) == 0) {
            MultiTextureDestroy(multiTexture);
            return 0;
        }
        effect = RpMTEffectFind(effectName);
        if (effect == 0) {
            effect = RpMTEffectCreateDummy();
            if (effect == 0) {
                MultiTextureDestroy(multiTexture);
                return 0;
            }
            RpMTEffectSetName(effect, effectName);
        }
        RpMultiTextureSetEffect(multiTexture, effect);
        RpMTEffectDestroy(effect);
    }
    *(RWmultiTexUnk02 **)((char *)object + offset) = multiTexture;
    return stream;
}

int _rpMultiTexturePluginAttach(void)
{
    if (_rpMTEffectSystemInit() == 0) {
        return 0;
    }
    memset(RegEntries, 0, sizeof(RegEntries));
    _rpMultiTextureModule.unk00 = RwEngineRegisterPlugin(sizeof(RWmultiTexEffectUnk03), 0x12c, MultiTextureOpen, MultiTextureClose);
    if (_rpMultiTextureModule.unk00 < 0) {
        return 0;
    } else {
        return 1;
    }
}

int _rpMaterialRegisterMultiTexturePlugin(int slot, int pluginID, int pluginSize)
{
    RWmultiTexUnk01 *entry;
    int result;

    result = RpMaterialRegisterPlugin(sizeof(RWmultiTexUnk02 *), pluginID, MultiTextureConstructor,
                                      MultiTextureDestructor, MultiTextureCopy);
    if (result < 0) {
        return 0;
    }
    entry = &RegEntries[slot];
    entry->unk08 = result;
    result = RpMaterialRegisterPluginStream(pluginID, MultiTextureStreamRead, MultiTextureStreamWrite, MultiTextureStreamGetSize);
    if (result < 0) {
        return 0;
    }
    entry->unk00 = slot;
    entry->unk04 = pluginID;
    entry->unk0C = pluginSize;
    return 1;
}

RWmultiTexUnk02 *RpMultiTextureSetEffect(RWmultiTexUnk02 *multiTexture, RWmultiTexEffectUnk01 *effect)
{
    if (multiTexture->unk30) {
        RpMTEffectDestroy(multiTexture->unk30);
    }
    multiTexture->unk30 = effect;
    if (effect) {
        RpMTEffectAddRef(multiTexture->unk30);
    }
    return multiTexture;
}

RWmultiTexEffectUnk01 *RpMultiTextureGetEffect(RWmultiTexUnk02 *multiTexture)
{
    return multiTexture->unk30;
}

RWmultiTexUnk02 *RpMultiTextureSetTexture(RWmultiTexUnk02 *multiTexture, int index, RWbatexturUnk00 *texture)
{
    if (multiTexture->unk08[index] != 0) {
        RwTextureDestroy(multiTexture->unk08[index]);
    }
    multiTexture->unk08[index] = texture;
    if (texture != 0) {
        (void)(texture->unk54 += 1, texture);
    }
    return multiTexture;
}

RWbatexturUnk00 *RpMultiTextureGetTexture(RWmultiTexUnk02 *arg0, int arg1)
{
    return arg0->unk08[arg1];
}

void RpMultiTextureSetCoords(RWmultiTexUnk02 *multiTexture, int stage, int coordSet)
{
    multiTexture->unk28[stage] = coordSet;
}

unsigned int RpMultiTextureGetCoords(RWmultiTexUnk02 *multiTex, int index)
{
    return multiTex->unk28[index];
}

RWmultiTexUnk02 *RpMaterialGetMultiTexture(RWbamateriUnk00 *arg0, int arg1)
{
    RWmultiTexUnk01 *entry = &RegEntries[arg1];
    RWmultiTexUnk02 **slot;

    if (entry->unk04 != 0) {
        slot = (RWmultiTexUnk02 **)((char *)arg0 + entry->unk08);
        return *slot;
    }
    return 0;
}
