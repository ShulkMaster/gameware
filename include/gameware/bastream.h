#ifndef GAMEWARE_BASTREAM_H
#define GAMEWARE_BASTREAM_H

typedef void (*RWCBCustomClose)(void *);
typedef unsigned int (*RWCBCustomRead)(void *, void *, unsigned int);
typedef int (*RWCBCustomWrite)(void *, const void *, unsigned int);
typedef int (*RWCBCustomSkip)(void *, unsigned int);

typedef struct RWbastreamUnk00 {
    int unk00;
    int unk04;
} RWbastreamUnk00;

typedef struct RWbastreamUnk01 {
    struct RWbamemoryUnk00 *unk00;
} RWbastreamUnk01;

typedef struct RWbastreamUnk03 {
    unsigned char *unk00;
    unsigned int unk04;
} RWbastreamUnk03;

typedef struct RWbastreamUnk04 {
    RWCBCustomClose unk00;
    RWCBCustomRead unk04;
    RWCBCustomWrite unk08;
    RWCBCustomSkip unk0C;
    void *unk10;
} RWbastreamUnk04;

typedef struct RWbastreamUnk05 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned char *unk08;
} RWbastreamUnk05;

typedef union RWbastreamUnk06 {
    void *handle;
    RWbastreamUnk05 span;
    RWbastreamUnk04 hooks;
} RWbastreamUnk06;

typedef struct RWbastreamUnk02 {
    int unk00;
    int unk04;
    unsigned char unk08[4];
    RWbastreamUnk06 unk0C;
    int unk20;
} RWbastreamUnk02;

void *_rwStreamModuleOpen(void *arg0, int arg1, int arg2);
void *_rwStreamModuleClose(void *arg0, int arg1, int arg2);
RWbastreamUnk02 *_rwStreamInitialize(RWbastreamUnk02 *arg0, int arg1, int arg2, int arg3, void *arg4);
unsigned int RwStreamRead(RWbastreamUnk02 *arg0, void *arg1, unsigned int arg2);
RWbastreamUnk02 *RwStreamWrite(RWbastreamUnk02 *arg0, const void *arg1, unsigned int arg2);
RWbastreamUnk02 *RwStreamSkip(RWbastreamUnk02 *arg0, unsigned int arg1);
int RwStreamClose(RWbastreamUnk02 *arg0, void *arg1);
RWbastreamUnk02 *RwStreamOpen(int arg0, int arg1, void *arg2);

#endif
