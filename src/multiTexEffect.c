#include "gameware/multiTexEffect.h"
#include "gameware/multiTex.h"
#include "gameware/baerr.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/bastream.h"
#include "gameware/rwstring.h"
#include "gameware/version.h"
#include "gameware/imports.h"

static RWmultiTexEffectUnk00 EffectRegEntries[10];
static RWmultiTexEffectUnk02 *DummyDict;

int _rpMTEffectSystemInit(void)
{
    memset(EffectRegEntries, 0, 0xC8);
    return 1;
}

int _rpMTEffectRegisterPlatform(int arg0, void *arg1, void *arg2, void *arg3, RWCBMTEffectDestroy arg4)
{
    RWmultiTexEffectUnk00 *entry;

    entry = &EffectRegEntries[arg0];
    entry->unk00 = arg0;
    entry->unk08 = arg1;
    entry->unk0C = arg2;
    entry->unk10 = arg3;
    entry->unk04 = arg4;
    return 1;
}

int _rpMTEffectOpen(void)
{
    RWmultiTexEffectUnk03 *block;
    RWbaerrUnk01 err;
    int slots;
    int size;
    char *table;

    ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00.unk00 =
        &((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00;
    block = (RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00];
    ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00.unk04 = &block->unk00;
    DummyDict = RpMTEffectDictCreate();
    if (DummyDict == 0) {
        return 0;
    }
    ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk08 = DummyDict;
    slots = 0x100;
    size = slots * 2 + 0x20;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(size, 0x4012C);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    table = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(size);
#endif
    if (table == 0) {
        RpMTEffectDictDestroy(((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk08);
        err.unk00 = 0x120;
        err.unk04 = _rwerror(0x80000013, size);
        RwErrorSet(&err);
        return 0;
    }
    memset(table, 0, size);
    ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk10 = table;
    ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk14 = table + 0x100;
    ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk0C = slots;
    return 1;
}

int _rpMTEffectClose(void)
{
    struct {
        RWbamemoryUnk01 *node;
        RWbamemoryUnk01 *anchor;
    } iter;
    RWmultiTexEffectUnk02 *holder;
    int hasDicts;

    if (((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk10) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk10);
        ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk10 = 0;
        ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk14 = 0;
        ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk0C = 0;
    }
    iter.anchor = &((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00;
    iter.node = ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00.unk00;
    while (iter.node != iter.anchor) {
        holder = (RWmultiTexEffectUnk02 *)((char *)iter.node - 8);
        if (holder == DummyDict) {
            RpMTEffectDictDestroy(DummyDict);
            DummyDict = 0;
            break;
        }
        iter.node = iter.node->unk00;
    }
    hasDicts = ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00.unk00 != &((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00;
    return 1;
}

void *_rpMTEffectInit(void *arg0, int arg1)
{
    RWbamemoryUnk01 *owner;

    memset(arg0, 0, sizeof(RWmultiTexEffectUnk01));
    ((RWmultiTexEffectUnk01 *)arg0)->unk00 = arg1;
    ((RWmultiTexEffectUnk01 *)arg0)->unk04 = 1;
    ((RWmultiTexEffectUnk01 *)arg0)->unk28.unk04 = 0;
    owner = 0;
    ((RWmultiTexEffectUnk01 *)arg0)->unk28.unk00 = owner;
    if (arg1 != 0 && ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk08 != 0) {
        RpMTEffectDictAddEffect(((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk08, arg0);
    }
    return arg0;
}

RWmultiTexEffectUnk02 *RpMTEffectDictCreate(void)
{
    RWmultiTexEffectUnk02 *fresh;
    RWbaerrUnk01 allocErr;
    RWbamemoryUnk01 *contents;
    RWbamemoryUnk01 *link;
    int size;

    size = sizeof(RWmultiTexEffectUnk02);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    fresh = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(size, 0x3012C);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    fresh = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(size);
#endif
    if (fresh == 0) {
        allocErr.unk00 = 0x120;
        allocErr.unk04 = _rwerror(0x80000013, size);
        RwErrorSet(&allocErr);
        return 0;
    }
    fresh->unk00.unk00 = &fresh->unk00;
    fresh->unk00.unk04 = &fresh->unk00;
    contents = &fresh->unk00;
    (void)contents;
    fresh->unk08.unk00 = ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00.unk00;
    fresh->unk08.unk04 = &((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00;
    ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00.unk00->unk04 = &fresh->unk08;
    link = &fresh->unk08;
    ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00.unk00 = link;
    return fresh;
}

void RpMTEffectDictDestroy(RWmultiTexEffectUnk02 *arg0)
{
    struct {
        RWmultiTexEffectUnk01 *item;
        RWbamemoryUnk01 *node;
        RWbamemoryUnk01 *anchor;
    } walk;
    RWbamemoryUnk01 *prev;

    if (arg0 == ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk08) {
        ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk08 = 0;
    }
    walk.anchor = &arg0->unk00;
    walk.node = arg0->unk00.unk00;
    while (walk.node != walk.anchor) {
        walk.item = (RWmultiTexEffectUnk01 *)((char *)walk.node - GW_OFFSETOF(RWmultiTexEffectUnk01, unk28));
        walk.node = walk.node->unk00;
        RpMTEffectDictRemoveEffect(walk.item);
    }
    arg0->unk08.unk04->unk00 = arg0->unk08.unk00;
    prev = arg0->unk08.unk04;
    arg0->unk08.unk00->unk04 = prev;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
}

RWmultiTexEffectUnk02 *RpMTEffectDictAddEffect(RWmultiTexEffectUnk02 *arg0, RWmultiTexEffectUnk01 *arg1)
{
    RWbamemoryUnk01 *prev;
    RWbamemoryUnk01 *added;

    if (arg1->unk28.unk00) {
        arg1->unk28.unk04->unk00 = arg1->unk28.unk00;
        prev = arg1->unk28.unk04;
        arg1->unk28.unk00->unk04 = prev;
        RpMTEffectDestroy(arg1);
    }
    arg1->unk28.unk00 = arg0->unk00.unk00;
    arg1->unk28.unk04 = &arg0->unk00;
    arg0->unk00.unk00->unk04 = &arg1->unk28;
    added = &arg1->unk28;
    arg0->unk00.unk00 = added;
    RpMTEffectAddRef(arg1);
    return arg0;
}

RWmultiTexEffectUnk01 *RpMTEffectDictRemoveEffect(RWmultiTexEffectUnk01 *arg0)
{
    RWbamemoryUnk01 *prev;

    if (arg0->unk28.unk00) {
        arg0->unk28.unk04->unk00 = arg0->unk28.unk00;
        prev = arg0->unk28.unk04;
        arg0->unk28.unk00->unk04 = prev;
        RpMTEffectDestroy(arg0);
    }
    return arg0;
}

RWmultiTexEffectUnk01 *RpMTEffectDictFindNamedEffect(RWmultiTexEffectUnk02 *arg0, char *arg1)
{
    struct {
        RWmultiTexEffectUnk01 *item;
        RWbamemoryUnk01 *node;
        RWbamemoryUnk01 *anchor;
    } it;

    it.anchor = &arg0->unk00;
    it.node = arg0->unk00.unk00;
    while (it.node != it.anchor) {
        it.item = (RWmultiTexEffectUnk01 *)((char *)it.node - GW_OFFSETOF(RWmultiTexEffectUnk01, unk28));
        if (((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk24(it.item->unk08, arg1) == 0) {
            return it.item;
        }
        it.node = it.node->unk00;
    }
    return 0;
}

RWmultiTexEffectUnk01 *RpMTEffectCreateDummy(void)
{
    int size = 0x30;
    RWbaerrUnk01 allocErr;
    RWmultiTexEffectUnk01 *dummy;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    dummy = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(size, 0x3012C);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    dummy = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(size);
#endif
    if (dummy == 0) {
        allocErr.unk00 = 0x120;
        allocErr.unk04 = _rwerror(0x80000013, size);
        RwErrorSet(&allocErr);
        return 0;
    }
    _rpMTEffectInit(dummy, 0);
    return dummy;
}

void RpMTEffectDestroy(RWmultiTexEffectUnk01 *arg0)
{
    RWmultiTexEffectUnk00 *entry;

    arg0->unk04--;
    if (arg0->unk04 != 0) {
        return;
    }
    RpMTEffectDictRemoveEffect(arg0);
    if (arg0->unk00 != 0) {
        entry = &EffectRegEntries[arg0->unk00];
        if (entry->unk04 != 0) {
            entry->unk04(arg0);
            return;
        }
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
}

RWmultiTexEffectUnk01 *RpMTEffectStreamRead(RWbastreamUnk02 *arg0)
{
    unsigned int effectType;
    unsigned int chunkVersion;
    unsigned int chunkSize;
    char effectName[0x20];
    RWmultiTexEffectUnk00 *entry;
    RWmultiTexEffectUnk01 *loaded;

    if (RwStreamFindChunk(arg0, 1, 0, 0) == 0 || RwStreamRead(arg0, &effectType, 4) == 0) {
        return 0;
    }
    RwMemNative32(&effectType, 4);
    entry = &EffectRegEntries[effectType];
    if (entry->unk08 == 0) {
        return 0;
    }
    if (_rwStringStreamFindAndRead(effectName, arg0) == 0) {
        return 0;
    }
    if (RwStreamFindChunk(arg0, 3, &chunkSize, &chunkVersion) == 0) {
        return 0;
    }
    loaded = entry->unk08(arg0, effectType, chunkVersion, chunkSize);
    if (loaded == 0) {
        return 0;
    }
    RpMTEffectSetName(loaded, effectName);
    return loaded;
}

RWmultiTexEffectUnk01 *RpMTEffectFind(char *arg0)
{
    RWmultiTexEffectUnk01 *result = 0;

    if (((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk08 != 0) {
        result = RpMTEffectDictFindNamedEffect(((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk08, arg0);
    } else {
        struct {
            RWbamemoryUnk01 *node;
            RWbamemoryUnk01 *anchor;
        } it;
        it.anchor = &((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00;
        it.node = ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk00.unk00;
        while (it.node != it.anchor) {
            RWmultiTexEffectUnk02 *holder = (RWmultiTexEffectUnk02 *)((char *)it.node - 8);
            result = RpMTEffectDictFindNamedEffect(holder, arg0);
            if (result != 0) {
                break;
            }
            it.node = it.node->unk00;
        }
    }

    if (result != 0) {
        RpMTEffectAddRef(result);
        return result;
    } else {
        char *fullName = ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk14;
        RWbastreamUnk02 *input;

        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk08(fullName, ((RWmultiTexEffectUnk03 *)&RwEngineInstance[_rpMultiTextureModule.unk00])->unk10);
        ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk14(fullName, arg0, 0x1F);
        input = RwStreamOpen(2, 1, fullName);
        if (input == 0) {
            return 0;
        }
        if (RwStreamFindChunk(input, 0x20, 0, 0) == 0) {
            RwStreamClose(input, 0);
            return 0;
        }
        result = RpMTEffectStreamRead(input);
        RwStreamClose(input, 0);
        return result;
    }
}

RWmultiTexEffectUnk01 *RpMTEffectSetName(RWmultiTexEffectUnk01 *arg0, char *arg1)
{
    ((RWrwstringUnk00 *)&RwEngineInstance[stkStringTable])->unk0C(arg0->unk08, arg1, 0x1F);
    return arg0;
}

void RpMTEffectAddRef(RWmultiTexEffectUnk01 *arg0)
{
    arg0->unk04 = arg0->unk04 + 1;
}
