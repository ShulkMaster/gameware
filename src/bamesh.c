#include "gameware/bamesh.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/bamemory.h"
#include "gameware/version.h"

void *RwStreamReadInt32(void *arg0, int *arg1, unsigned int arg2);
void *RwStreamWriteInt32(void *arg0, const int *arg1, unsigned int arg2);

static RWbamemoryUnk00 *MeshStatic[1] = { 0 };
RWbameshUnk00 meshModule;

static void MeshFreeListsDestroy(void)
{
    if (MeshStatic[0] != 0) {
        RwFreeListDestroy(MeshStatic[0]);
        MeshStatic[0] = 0;
    }
}

static int MeshFreeListsCreate(void)
{
    int made;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    MeshStatic[0] = RwFreeListCreate(sizeof(RWbameshUnk03), 0x32, 4, 0x40502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    MeshStatic[0] = RwFreeListCreate(sizeof(RWbameshUnk03), 0x32, 0);
#endif
    made = 0 != MeshStatic[0];
    return made;
}

void _rpMeshHeaderDestroy(RWbameshUnk01 *arg0)
{
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
    arg0 = 0;
}

RWbameshUnk01 *_rpMeshHeaderCreate(unsigned int arg0)
{
    RWbameshUnk01 *made;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0);
#endif
    return made;
}

void *_rpMeshClose(void *arg0, int arg1, int arg2)
{
    meshModule.unk04 -= 1;
    if (meshModule.unk04 == 0) {
        MeshFreeListsDestroy();
    }
    return arg0;
}

void *_rpMeshOpen(void *arg0, int arg1, int arg2)
{
    meshModule.unk00 = arg1;
    if (meshModule.unk04 == 0 && !MeshFreeListsCreate()) {
        MeshFreeListsDestroy();
        arg0 = 0;
        return arg0;
    }
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk00 = 1;
    meshModule.unk04 += 1;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk08[0] = 3;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk08[1] = 4;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk08[2] = 5;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk08[4] = 1;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk08[8] = 2;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk08[16] = 6;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk28[0] = 4;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk28[1] = 8;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk28[2] = 0;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk28[3] = 1;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk28[4] = 2;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk28[5] = 16;
    return arg0;
}

RWbameshUnk03 *_rpBuildMeshCreate(unsigned int arg0)
{
    RWbameshUnk03 *built;
    unsigned int span;
    RWbaerrUnk01 bufErr;
    RWbaerrUnk01 meshErr;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    built = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(MeshStatic[0], 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    built = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(MeshStatic[0]);
#endif
    if (built != 0) {
        built->unk04 = 0;
        if (arg0 != 0) {
            span = arg0 * sizeof(RWbameshUnk04);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            built->unk08 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(span, 0x1030502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            built->unk08 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(span);
#endif
            if (built->unk08 == 0) {
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(MeshStatic[0], built);
                bufErr.unk00 = 2;
                bufErr.unk04 = _rwerror(0x80000013, span);
                RwErrorSet(&bufErr);
                return 0;
            }
            built->unk00 = arg0;
        } else {
            built->unk08 = 0;
            built->unk00 = 0;
        }
        return built;
    }
    meshErr.unk00 = 2;
    meshErr.unk04 = _rwerror(0x80000013, 0xC);
    RwErrorSet(&meshErr);
    return 0;
}

int _rpBuildMeshDestroy(RWbameshUnk03 *arg0)
{
    if (arg0->unk08 != 0) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0->unk08);
        arg0->unk08 = 0;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(MeshStatic[0], arg0);
    arg0 = 0;
    return 1;
}

int _rpMeshDestroy(RWbameshUnk01 *arg0)
{
    if (arg0->unk00 != 0 || arg0->unk04 != 0 || arg0->unk06 != 0 || arg0->unk08 != 0 || arg0->unk0C != 0) {
        _rpMeshHeaderDestroy(arg0);
    }
    return 1;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
RWbameshUnk03 *_rpBuildMeshAddTriangle(RWbameshUnk03 *arg0, RWbamateriUnk00 *arg1, int arg2, int arg3, int arg4,
                                       unsigned short arg5, unsigned short arg6, unsigned short arg7,
                                       unsigned short arg8)
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWbameshUnk03 *_rpBuildMeshAddTriangle(RWbameshUnk03 *arg0, RWbamateriUnk00 *arg1, int arg2, int arg3, int arg4)
#endif
{
    RWbameshUnk04 *grown;
    unsigned int span;
    RWbaerrUnk01 err;

    if (arg0->unk04 >= arg0->unk00) {
        span = (arg0->unk04 + 1) * sizeof(RWbameshUnk04);
        if (arg0->unk04 != 0) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(arg0->unk08, span,
                                                                                         0x1030502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk08(arg0->unk08, span);
#endif
        } else {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(span, 0x1030502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            grown = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(span);
#endif
        }
        if (grown == 0) {
            err.unk00 = 2;
            err.unk04 = _rwerror(0x80000013, span);
            RwErrorSet(&err);
            return 0;
        }
        arg0->unk08 = grown;
        arg0->unk00 = arg0->unk04 + 1;
    }
    arg0->unk08[arg0->unk04].unk08 = arg1;
    arg0->unk08[arg0->unk04].unk00 = (short)arg2;
    arg0->unk08[arg0->unk04].unk02 = (short)arg3;
    arg0->unk08[arg0->unk04].unk04 = (short)arg4;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    arg0->unk08[arg0->unk04].unk0C = arg5;
    arg0->unk08[arg0->unk04].unk0E = arg6;
    arg0->unk08[arg0->unk04].unk10 = arg7;
    arg0->unk08[arg0->unk04].unk12 = arg8;
#endif
    arg0->unk04 += 1;
    return arg0;
}

RWbameshUnk01 *_rpMeshHeaderForAllMeshes(RWbameshUnk01 *arg0, RWCBSortPolygonsInTriListMesh arg1, void *arg2)
{
    int left;
    RWbameshUnk05 *item;

    left = arg0->unk04;
    item = (RWbameshUnk05 *)((char *)&arg0[1] + arg0->unk0C);
    while (left-- != 0) {
        if (arg1(item, arg0, arg2) == 0) {
            return arg0;
        }
        item++;
    }
    return arg0;
}

void *_rpMeshWrite(RWbameshUnk01 *arg0, void *arg1, void *arg2, RWbamatlstUnk00 *arg3)
{
    int words[256];
    int hdrRec[3];
    int rec[2];
    unsigned int left;
    unsigned int todo;
    unsigned int chunk;
    unsigned int k;
    RWbameshUnk05 *item;
    unsigned short *from;

    hdrRec[0] = arg0->unk00;
    hdrRec[1] = arg0->unk04;
    hdrRec[2] = arg0->unk08;
    if (RwStreamWriteInt32(arg2, hdrRec, 12) == 0) {
        return 0;
    }
    item = (RWbameshUnk05 *)&arg0[1];
    for (left = arg0->unk04; left-- != 0; item++) {
        rec[0] = item->unk04;
        rec[1] = _rpMaterialListFindMaterialIndex(arg3, item->unk08);
        if (rec[1] < 0) {
            rec[1] = 0;
        }
        if (RwStreamWriteInt32(arg2, rec, 8) == 0) {
            return 0;
        }
        if ((((RWbameshUnk06 *)arg1)->unk00 == 8 && (((RWbameshUnk06 *)arg1)->unk08 & 0x1000000) == 0) ||
            (((RWbameshUnk06 *)arg1)->unk00 == 7 && (((RWbameshUnk06 *)arg1)->unk08 & 0x1000000) == 0)) {
            todo = item->unk04;
            from = item->unk00;
            while (todo != 0) {
                chunk = todo < 256 ? todo : 256;
                k = 0;
                while (k < chunk) {
                    words[k] = *from++;
                    k++;
                }
                if (RwStreamWriteInt32(arg2, words, chunk * 4) == 0) {
                    return 0;
                }
                todo -= chunk;
            }
        }
    }
    return arg2;
}

RWbameshUnk01 *_rpMeshRead(void *arg0, void *arg1, RWbamatlstUnk00 *arg2)
{
    int words[256];
    int hdrRec[3];
    int rec[2];
    unsigned int span;
    RWbameshUnk01 *head;
    RWbameshUnk05 *item;
    unsigned short *slot;
    unsigned int left;
    unsigned int todo;
    int *word;
    unsigned int chunk;

    if (RwStreamReadInt32(arg0, hdrRec, 12) == 0) {
        return 0;
    }
    span = hdrRec[1] * 16 + 16;
    if ((((RWbameshUnk06 *)arg1)->unk00 == 8 && (((RWbameshUnk06 *)arg1)->unk08 & 0x1000000) == 0) ||
        (((RWbameshUnk06 *)arg1)->unk00 == 7 && (((RWbameshUnk06 *)arg1)->unk08 & 0x1000000) == 0)) {
        span = span + hdrRec[2] * 2;
    }
    head = _rpMeshHeaderCreate(span);
    if (head != 0) {
        item = (RWbameshUnk05 *)&head[1];
        slot = (unsigned short *)&item[hdrRec[1]];
        head->unk00 = hdrRec[0];
        head->unk04 = hdrRec[1];
        head->unk06 = ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk00;
        head->unk08 = hdrRec[2];
        head->unk0C = 0;
        ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk00 += 1;
        for (left = head->unk04; left-- != 0; item++) {
            if (RwStreamReadInt32(arg0, rec, 8) == 0) {
                return 0;
            }
            item->unk04 = rec[0];
            item->unk08 = _rpMaterialListGetMaterial(arg2, rec[1]);
            item->unk00 = slot;
            if ((((RWbameshUnk06 *)arg1)->unk00 == 8 && (((RWbameshUnk06 *)arg1)->unk08 & 0x1000000) == 0) ||
                (((RWbameshUnk06 *)arg1)->unk00 == 7 && (((RWbameshUnk06 *)arg1)->unk08 & 0x1000000) == 0)) {
                todo = item->unk04;
                while (todo != 0) {
                    word = words;
                    chunk = todo < 256 ? todo : 256;
                    if (RwStreamReadInt32(arg0, word, chunk * 4) == 0) {
                        return 0;
                    }
                    todo -= chunk;
                    while (chunk-- != 0) {
                        *slot++ = *word++;
                    }
                }
            }
        }
    }
    return head;
}

int _rpMeshSize(RWbameshUnk01 *arg0, RWbameshUnk06 *arg1)
{
    int span;

    if ((arg1->unk00 == 8 && (arg1->unk08 & 0x1000000) != 0) || (arg1->unk00 == 7 && (arg1->unk08 & 0x1000000) != 0)) {
        span = arg0->unk04 * 8 + 12;
    } else {
        span = arg0->unk04 * 8 + 12 + arg0->unk08 * 4;
    }
    return span;
}
