#ifndef GAMEWARE_BAMATLST_H
#define GAMEWARE_BAMATLST_H

#include "gameware/bamateri.h"

typedef struct RWbamatlstUnk00 {
    RWbamateriUnk00 **unk00;
    int unk04;
    int unk08;
} RWbamatlstUnk00;

RWbamatlstUnk00 *_rpMaterialListDeinitialize(RWbamatlstUnk00 *arg0);
RWbamatlstUnk00 *_rpMaterialListInitialize(RWbamatlstUnk00 *arg0);
RWbamateriUnk00 **_rpMaterialListAlloc(int arg0);
RWbamateriUnk00 *_rpMaterialListGetMaterial(RWbamatlstUnk00 *arg0, int arg1);
RWbamatlstUnk00 *_rpMaterialListSetSize(RWbamatlstUnk00 *arg0, int arg1);
int _rpMaterialListAppendMaterial(RWbamatlstUnk00 *arg0, RWbamateriUnk00 *arg1);
int _rpMaterialListFindMaterialIndex(RWbamatlstUnk00 *arg0, RWbamateriUnk00 *arg1);
RWbamatlstUnk00 *_rpMaterialListStreamRead(void *arg0, RWbamatlstUnk00 *arg1);

#endif
