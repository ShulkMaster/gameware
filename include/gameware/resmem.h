#ifndef GAMEWARE_RESMEM_H
#define GAMEWARE_RESMEM_H

typedef struct RWresmemUnk00 {
    struct RWresmemUnk01 *unk00;
    struct RWresmemUnk00 *unk04;
    struct RWresmemUnk00 *unk08;
    unsigned int unk0C;
    int unk10;
} RWresmemUnk00;

typedef struct RWresmemUnk01 {
    RWresmemUnk00 *unk00;
    RWresmemUnk00 *unk04;
} RWresmemUnk01;

int _rwResHeapInit(void *arg0, unsigned int arg1);
int _rwResHeapClose(void *arg0);
void _rwResHeapFree(void *arg0);
void *_rwResHeapAlloc(void *arg0, unsigned int arg1);

#endif
