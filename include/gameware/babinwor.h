#ifndef GAMEWARE_BABINWOR_H
#define GAMEWARE_BABINWOR_H

typedef struct RWbabinworUnk00 {
    int unk00;
    int unk04;
} RWbabinworUnk00;

void *_rpReadWorldRights(void *arg0, int arg1, void *arg2, int arg3, int arg4);
void *_rpWriteWorldRights(void *arg0, int arg1, void *arg2, int arg3, int arg4);
int _rpSizeWorldRights(void *arg0, int arg1, int arg2);
void *_rpReadSectRights(void *arg0, int arg1, void *arg2, int arg3, int arg4);
void *_rpWriteSectRights(void *arg0, int arg1, void *arg2, int arg3, int arg4);
int _rpSizeSectRights(void *arg0, int arg1, int arg2);
void *_rpBinaryWorldClose(void *arg0, int arg1, int arg2);
void *_rpBinaryWorldOpen(void *arg0, int arg1, int arg2);

#endif
