#ifndef GAMEWARE_GEOMCOND_H
#define GAMEWARE_GEOMCOND_H

typedef struct RWgeomcondUnk00 {
    int *unk00;
    unsigned int unk04;
} RWgeomcondUnk00;

typedef struct RWgeomcondUnk01 {
    unsigned char *unk00;
    unsigned int unk04;
} RWgeomcondUnk01;

typedef struct RWgeomcondUnk02 {
    unsigned char *unk00;
    unsigned int unk04;
    signed char unk08[4];
    unsigned char unk0C[0xC];
} RWgeomcondUnk02;

unsigned short **IndexDataCreateRemapped(RWgeomcondUnk00 *arg0, unsigned short **arg1, unsigned int arg2,
                                         unsigned int arg3);
RWgeomcondUnk01 *VertexDataCreateRemapped(RWgeomcondUnk00 *arg0, RWgeomcondUnk02 *arg1, unsigned int arg2,
                                          unsigned int arg3);
RWgeomcondUnk00 *VertexDataCreateMaps(RWgeomcondUnk02 *arg0, unsigned int arg1, unsigned int arg2);

#endif
