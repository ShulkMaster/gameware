#ifndef GAMEWARE_MULTITEXEFFECT_H
#define GAMEWARE_MULTITEXEFFECT_H

#include "gameware/bamemory.h"
#include "gameware/bastream.h"

typedef struct RWmultiTexEffectUnk01 RWmultiTexEffectUnk01;

typedef void (*RWCBMTEffectDestroy)(RWmultiTexEffectUnk01 *);
typedef RWmultiTexEffectUnk01 *(*RWCBGameCubeMTEffectStreamRead)(RWbastreamUnk02 *, unsigned int, unsigned int, unsigned int);

typedef struct RWmultiTexEffectUnk00 {
    int unk00;
    RWCBMTEffectDestroy unk04;
    RWCBGameCubeMTEffectStreamRead unk08;
    void *unk0C;
    void *unk10;
} RWmultiTexEffectUnk00;

struct RWmultiTexEffectUnk01 {
    int unk00;
    unsigned int unk04;
    char unk08[0x20];
    RWbamemoryUnk01 unk28;
};

typedef struct RWmultiTexEffectUnk02 {
    RWbamemoryUnk01 unk00;
    RWbamemoryUnk01 unk08;
} RWmultiTexEffectUnk02;

typedef struct RWmultiTexEffectUnk03 {
    RWbamemoryUnk01 unk00;
    RWmultiTexEffectUnk02 *unk08;
    int unk0C;
    char *unk10;
    char *unk14;
} RWmultiTexEffectUnk03;

int _rpMTEffectSystemInit(void);
int _rpMTEffectRegisterPlatform(int arg0, void *arg1, void *arg2, void *arg3, RWCBMTEffectDestroy arg4);
int _rpMTEffectOpen(void);
int _rpMTEffectClose(void);
RWmultiTexEffectUnk01 *_rpMTEffectInit(RWmultiTexEffectUnk01 *arg0, int arg1);
RWmultiTexEffectUnk02 *RpMTEffectDictCreate(void);
void RpMTEffectDictDestroy(RWmultiTexEffectUnk02 *arg0);
RWmultiTexEffectUnk02 *RpMTEffectDictAddEffect(RWmultiTexEffectUnk02 *arg0, RWmultiTexEffectUnk01 *arg1);
RWmultiTexEffectUnk01 *RpMTEffectDictRemoveEffect(RWmultiTexEffectUnk01 *arg0);
RWmultiTexEffectUnk01 *RpMTEffectDictFindNamedEffect(RWmultiTexEffectUnk02 *arg0, char *arg1);
RWmultiTexEffectUnk01 *RpMTEffectCreateDummy(void);
void RpMTEffectDestroy(RWmultiTexEffectUnk01 *arg0);
RWmultiTexEffectUnk01 *RpMTEffectStreamRead(RWbastreamUnk02 *arg0);
RWmultiTexEffectUnk01 *RpMTEffectFind(char *arg0);
RWmultiTexEffectUnk01 *RpMTEffectSetName(RWmultiTexEffectUnk01 *arg0, char *arg1);
void RpMTEffectAddRef(RWmultiTexEffectUnk01 *arg0);

#endif
