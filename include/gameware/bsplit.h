#ifndef GAMEWARE_BSPLIT_H
#define GAMEWARE_BSPLIT_H

typedef struct RWbsplitUnk00 {
    int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned char *unk0C;
    unsigned char *unk10;
    unsigned char *unk14;
} RWbsplitUnk00;

struct RWrpskinUnk00;

struct RWrpskinUnk00 *_rpSkinSplitDataCreate(struct RWrpskinUnk00 *arg0, int arg1, unsigned int arg2, unsigned int arg3,
                                            unsigned int arg4);
int _rpSkinSplitDataDestroy(struct RWrpskinUnk00 *arg0);
void *_rpSkinSplitDataStreamWrite(void *arg0, struct RWrpskinUnk00 *arg1);
void *_rpSkinSplitDataStreamRead(void *arg0, struct RWrpskinUnk00 *arg1);
int _rpSkinSplitDataStreamGetSize(struct RWrpskinUnk00 *arg0);

#endif
