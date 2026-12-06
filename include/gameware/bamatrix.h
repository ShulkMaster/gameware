#ifndef GAMEWARE_BAMATRIX_H
#define GAMEWARE_BAMATRIX_H

#include "gameware/bamemory.h"
#include "gameware/bavector.h"

typedef struct RWbamatrixUnk00 {
    int unk00;
    int unk04;
} RWbamatrixUnk00;

typedef struct RWbamatrixUnk01 {
    float unk00;
    float unk04;
    float unk08;
} RWbamatrixUnk01;

typedef void (*RWCBMatrixMultiply)(RWbavectorUnk03 *, RWbavectorUnk03 *, RWbavectorUnk03 *);

typedef struct RWbamatrixUnk02 {
    RWbamemoryUnk00 *unk00;
    unsigned int unk04;
    RWCBMatrixMultiply unk08;
    RWbamatrixUnk01 unk0C;
} RWbamatrixUnk02;

int _rwMatrixSetMultFn(RWCBMatrixMultiply arg0);
int _rwMatrixSetOptimizations(unsigned int arg0);
float _rwMatrixDeterminant(RWbavectorUnk03 *arg0);
float _rwMatrixOrthogonalError(RWbavectorUnk03 *arg0);
float _rwMatrixNormalError(RWbavectorUnk03 *arg0);
float _rwMatrixIdentityError(RWbavectorUnk03 *arg0);
void *_rwMatrixClose(void *arg0, int arg1, int arg2);
void *_rwMatrixOpen(void *arg0, int arg1, int arg2);
int RwEngineSetMatrixTolerances(RWbamatrixUnk01 *arg0);
RWbavectorUnk03 *RwMatrixOptimize(RWbavectorUnk03 *arg0, RWbamatrixUnk01 *arg1);
RWbavectorUnk03 *RwMatrixUpdate(RWbavectorUnk03 *arg0);
RWbavectorUnk03 *RwMatrixMultiply(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1, RWbavectorUnk03 *arg2);
RWbavectorUnk03 *RwMatrixOrthoNormalize(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1);
RWbavectorUnk03 *RwMatrixRotateOneMinusCosineSine(RWbavectorUnk03 *arg0, RWbavectorUnk02 *arg1, float arg2, float arg3,
                                                  int arg4);
RWbavectorUnk03 *RwMatrixRotate(RWbavectorUnk03 *arg0, RWbavectorUnk02 *arg1, float arg2, int arg3);
RWbavectorUnk03 *RwMatrixInvert(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1);
RWbavectorUnk03 *RwMatrixScale(RWbavectorUnk03 *arg0, RWbavectorUnk02 *arg1, int arg2);
RWbavectorUnk03 *RwMatrixTranslate(RWbavectorUnk03 *arg0, RWbavectorUnk02 *arg1, int arg2);
RWbavectorUnk03 *RwMatrixTransform(RWbavectorUnk03 *arg0, RWbavectorUnk03 *arg1, int arg2);

#endif
