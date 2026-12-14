#include "gameware/bameshop.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/bamemory.h"
#include "gameware/bamesh.h"
#include "gameware/version.h"
#include "gameware/imports.h"

static RWbameshopUnk00 MeshopStatic = { { 0, 0, 0, 0, 0 }, RpBuildMeshGenerateDefaultTriStrip, 0 };

static int SortPolygons(const void *arg0, const void *arg1)
{
    RWbarasterUnk00 *rasA;
    RWbarasterUnk00 *rasB;
    RWbamateriUnk00 *matA;
    RWbamateriUnk00 *matB;
    RWbatexturUnk00 *texA;
    RWbatexturUnk00 *texB;
    unsigned int keyA;
    unsigned int keyB;
    static const unsigned int transBIT = 16;
    RWbameshUnk04 **triA;
    RWbameshUnk04 **triB;
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    void *pipeA;
    void *pipeB;
#endif

    triA = (RWbameshUnk04 **)arg0;
    triB = (RWbameshUnk04 **)arg1;
    matA = triA[0]->unk08;
    matB = triB[0]->unk08;
    rasA = 0;
    rasB = 0;
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    pipeA = 0;
    pipeB = 0;
#endif
    texA = 0;
    texB = 0;
    keyA = 0;
    keyB = 0;
    if (matA == matB) {
        return 0;
    }
    if (matA != 0) {
        if (matA->unk00 != 0) {
            texA = matA->unk00;
            rasA = texA->unk00;
            if ((((unsigned char)rasA->unk23 << 8) & 0xF00) == 0x100 ||
                (((unsigned char)rasA->unk23 << 8) & 0xF00) == 0x300 ||
                (((unsigned char)rasA->unk23 << 8) & 0xF00) == 0x500) {
                keyA |= transBIT;
            }
        }
        if (matA->unk04.unk03 != 0xFF) {
            keyA |= transBIT;
        }
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        pipeA = matA->unk08;
#endif
    }
    if (matB != 0) {
        if (matB->unk00 != 0) {
            texB = matB->unk00;
            rasB = texB->unk00;
            if ((((unsigned char)rasB->unk23 << 8) & 0xF00) == 0x100 ||
                (((unsigned char)rasB->unk23 << 8) & 0xF00) == 0x300 ||
                (((unsigned char)rasB->unk23 << 8) & 0xF00) == 0x500) {
                keyB |= transBIT;
            }
        }
        if (matB->unk04.unk03 != 0xFF) {
            keyB |= transBIT;
        }
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        pipeB = matB->unk08;
#endif
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    keyA |= triA[0]->unk10 > triB[0]->unk10 ? 8 : 0;
    keyB |= triA[0]->unk10 < triB[0]->unk10 ? 8 : 0;
    keyA |= triA[0]->unk12 > triB[0]->unk12 ? 4 : 0;
    keyB |= triA[0]->unk12 < triB[0]->unk12 ? 4 : 0;
    keyA |= triA[0]->unk0E > triB[0]->unk0E ? 2 : 0;
    keyB |= triA[0]->unk0E < triB[0]->unk0E ? 2 : 0;
    keyA |= triA[0]->unk0C > triB[0]->unk0C ? 1 : 0;
    keyB |= triA[0]->unk0C < triB[0]->unk0C ? 1 : 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    keyA |= rasA > rasB ? 8 : 0;
    keyB |= rasA < rasB ? 8 : 0;
    keyA |= pipeA > pipeB ? 4 : 0;
    keyB |= pipeA < pipeB ? 4 : 0;
    keyA |= texA > texB ? 2 : 0;
    keyB |= texA < texB ? 2 : 0;
    keyA |= matA > matB ? 1 : 0;
    keyB |= matA < matB ? 1 : 0;
#endif
    return keyA - keyB;
}

static inline void fn_fillBytes(void *arg0, int arg1, unsigned int arg2)
{
    unsigned int left;
    unsigned char *at;
    unsigned char fill;

    at = arg0;
    fill = arg1;
    left = arg2;
    while (left-- != 0) {
        *at++ = fill;
    }
}

static RWbameshUnk05 *SortPolygonsInTriListMesh(RWbameshUnk05 *arg0, RWbameshUnk01 *arg1, void *arg2)
{
    unsigned int *seen;
    unsigned int triCount;
    unsigned short *out;
    unsigned int mask;
    unsigned int k;
    unsigned long bytes;
    unsigned short *copy;
    unsigned int placed;
    unsigned int t;
    unsigned short *face;

    out = arg0->unk00;
    triCount = arg0->unk04 / 3;
    mask = 0;
    for (k = 0; k < arg0->unk04; k++) {
        mask |= out[k];
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    seen = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00((mask + 31) >> 3, 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    seen = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00((mask + 31) >> 3);
#endif
    if (seen != 0) {
        bytes = arg0->unk04 * sizeof(unsigned short);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        copy = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes, 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        copy = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bytes);
#endif
        if (copy != 0) {
            memcpy(copy, out, bytes);
            placed = 0;
            while (placed < triCount) {
                fn_fillBytes(seen, 0, (mask + 31) >> 3);
                for (t = 0; t < triCount; t++) {
                    face = copy + t * 3;
                    if ((face[0] & face[1] & face[2]) != 0xFFFF &&
                        ((1 << (face[0] & 31)) & seen[face[0] >> 5]) == 0 &&
                        ((1 << (face[1] & 31)) & seen[face[1] >> 5]) == 0 &&
                        ((1 << (face[2] & 31)) & seen[face[2] >> 5]) == 0) {
                        seen[face[0] >> 5] |= 1 << (face[0] & 31);
                        seen[face[1] >> 5] |= 1 << (face[1] & 31);
                        seen[face[2] >> 5] |= 1 << (face[2] & 31);
                        *out++ = face[0];
                        *out++ = face[1];
                        *out++ = face[2];
                        face[0] = face[1] = face[2] = 0xFFFF;
                        placed++;
                    }
                }
            }
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(copy);
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(seen);
        return arg0;
    }
    return arg0;
}

static RWbameshopUnk01 *TriStripAddEdge(RWbamemoryUnk00 *arg0, RWbameshopUnk01 **arg1, unsigned short arg2,
                                        unsigned short arg3, unsigned int arg4, RWbameshopUnk02 **arg5)
{
    RWbameshopUnk01 *link;
    RWbameshopUnk01 *made;

    for (link = *arg1; link != 0; link = link->unk0C) {
        if (arg2 == link->unk02 && arg3 == link->unk00 && link->unk08 == 0) {
            link->unk04->unk20++;
            arg5[arg4]->unk20++;
            link->unk08 = arg5[arg4];
            return link;
        }
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(arg0, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(arg0);
#endif
    made->unk00 = arg2;
    made->unk02 = arg3;
    made->unk04 = arg5[arg4];
    made->unk08 = 0;
    made->unk0C = *arg1;
    *arg1 = made;
    return made;
}

static RWbameshopUnk02 **TriStripBinEntryArrayDestroy(unsigned int arg0, RWbameshopUnk03 *arg1, RWbameshopUnk01 *arg2,
                                                      RWbameshopUnk02 **arg3)
{
    RWbameshopUnk01 *after;
    unsigned int i;

    while (arg2 != 0) {
        after = arg2->unk0C;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(arg1->unk04, arg2);
        arg2 = 0;
        arg2 = after;
    }
    RwFreeListDestroy(arg1->unk04);
    arg1->unk04 = 0;
    for (i = 0; i < arg0; i++) {
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(arg1->unk00, arg3[i]);
        arg3[i] = 0;
    }
    RwFreeListDestroy(arg1->unk00);
    arg1->unk00 = 0;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg3);
    arg3 = 0;
    return arg3;
}

static RWbameshopUnk02 **TriStripBinEntryArrayCreate(unsigned int arg0, RWbameshopUnk03 *arg1, RWbameshopUnk01 **arg2,
                                                     RWbameshUnk04 *arg3)
{
    RWbameshopUnk02 **polys;
    unsigned int i;

    polys = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    polys = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0 * sizeof(RWbameshopUnk02 *), 0x30502);
    arg1->unk00 = RwFreeListCreate(sizeof(RWbameshopUnk02), arg0, 4, 0x30502);
    arg1->unk04 = RwFreeListCreate(sizeof(RWbameshopUnk01), arg0 / 2 + 1, 4, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    polys = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0 * sizeof(RWbameshopUnk02 *));
    arg1->unk00 = RwFreeListCreate(sizeof(RWbameshopUnk02), arg0, 0);
    arg1->unk04 = RwFreeListCreate(sizeof(RWbameshopUnk01), arg0 / 2 + 1, 0);
#endif
    for (i = 0; i < arg0; i++) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        polys[i] = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(arg1->unk00, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        polys[i] = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(arg1->unk00);
#endif
        polys[i]->unk20 = 0;
        polys[i]->unk00 = i;
        polys[i]->unk14 = 0;
        polys[i]->unk10 = 0;
        polys[i]->unk18 = 0;
        polys[i]->unk04[0] = TriStripAddEdge(arg1->unk04, arg2, arg3[i].unk00, arg3[i].unk02, i, polys);
        polys[i]->unk04[1] = TriStripAddEdge(arg1->unk04, arg2, arg3[i].unk02, arg3[i].unk04, i, polys);
        polys[i]->unk04[2] = TriStripAddEdge(arg1->unk04, arg2, arg3[i].unk04, arg3[i].unk00, i, polys);
    }
    return polys;
}

static RWbameshopUnk01 *TriStripGetTriEdge(RWbameshopUnk02 *arg0, unsigned short arg1, unsigned short arg2)
{
    if ((arg0->unk04[0]->unk00 == arg1 && arg0->unk04[0]->unk02 == arg2) ||
        (arg0->unk04[0]->unk00 == arg2 && arg0->unk04[0]->unk02 == arg1)) {
        return arg0->unk04[0];
    }
    if ((arg0->unk04[1]->unk00 == arg1 && arg0->unk04[1]->unk02 == arg2) ||
        (arg0->unk04[1]->unk00 == arg2 && arg0->unk04[1]->unk02 == arg1)) {
        return arg0->unk04[1];
    }
    if ((arg0->unk04[2]->unk00 == arg1 && arg0->unk04[2]->unk02 == arg2) ||
        (arg0->unk04[2]->unk00 == arg2 && arg0->unk04[2]->unk02 == arg1)) {
        return arg0->unk04[2];
    }
    return 0;
}

static void TriStripMarkTriUsed(RWbameshopUnk02 *arg0, RWbameshopUnk02 **arg1, int arg2)
{
    unsigned char k;
    RWbameshopUnk02 *adj;

    if (arg2 < 4) {
        arg0->unk1C = 1;
        return;
    }
    arg0->unk18 = 1;
    if (arg1[arg0->unk20] == arg0) {
        arg1[arg0->unk20] = arg1[arg0->unk20]->unk10;
        if (arg1[arg0->unk20] != 0) {
            arg1[arg0->unk20]->unk14 = 0;
        }
    } else {
        if (arg0->unk10 != 0) {
            arg0->unk10->unk14 = arg0->unk14;
        }
        if (arg0->unk14 != 0) {
            arg0->unk14->unk10 = arg0->unk10;
        }
    }
    for (k = 0; k < 3; k++) {
        adj = 0;
        if (arg0->unk04[k]->unk04 != 0 && arg0->unk04[k]->unk04 != arg0 && arg0->unk04[k]->unk04->unk18 == 0) {
            adj = arg0->unk04[k]->unk04;
        } else if (arg0->unk04[k]->unk08 != 0 && arg0->unk04[k]->unk08->unk18 == 0) {
            adj = arg0->unk04[k]->unk08;
        }
        if (adj != 0) {
            if (arg1[adj->unk20] == adj) {
                arg1[adj->unk20] = arg1[adj->unk20]->unk10;
                if (arg1[adj->unk20] != 0) {
                    arg1[adj->unk20]->unk14 = 0;
                }
            } else {
                if (adj->unk10 != 0) {
                    adj->unk10->unk14 = adj->unk14;
                }
                if (adj->unk14 != 0) {
                    adj->unk14->unk10 = adj->unk10;
                }
            }
            adj->unk20--;
            adj->unk10 = arg1[adj->unk20];
            if (adj->unk10 != 0) {
                adj->unk10->unk14 = adj;
            }
            arg1[adj->unk20] = adj;
            adj->unk14 = 0;
        }
    }
}

static unsigned int TriStripFollow(RWbameshopUnk04 *arg0, RWbameshopUnk01 *arg1, RWbameshopUnk02 **arg2,
                                   RWbameshUnk04 *arg3, int arg4)
{
    unsigned int count;
    RWbameshopUnk01 *other;
    RWbameshopUnk01 *from;
    int swapBlocked;
    int turnAlways;
    RWbameshopUnk02 *poly;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    int side;
#endif
    unsigned short last;
    unsigned short prev;
    unsigned short vtx;
    int go;

    count = 0;
    from = 0;
    other = 0;
    turnAlways = 0;
    swapBlocked = 0;
    while (arg1 != 0) {
        poly = 0;
        vtx = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        side = -1;
#endif
        if (arg0->unk04 & 1) {
            last = arg0->unk00[arg0->unk04 - 1];
            prev = arg0->unk00[arg0->unk04 - 2];
        } else {
            last = arg0->unk00[arg0->unk04 - 2];
            prev = arg0->unk00[arg0->unk04 - 1];
        }
        if (arg4 < 4) {
            if (arg1->unk04 != 0 && arg1->unk04->unk1C == 0) {
                poly = arg1->unk04;
            } else if (arg1->unk08 != 0 && arg1->unk08->unk1C == 0) {
                poly = arg1->unk08;
            }
        } else {
            if (arg1->unk04 != 0 && arg1->unk04->unk18 == 0) {
                poly = arg1->unk04;
            } else if (arg1->unk08 != 0 && arg1->unk08->unk18 == 0) {
                poly = arg1->unk08;
            }
        }
        if (poly == 0) {
            return count;
        }
        count++;
        TriStripMarkTriUsed(poly, arg2, arg4);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        if (arg1 == poly->unk04[0]) {
            side = 0;
        } else if (arg1 == poly->unk04[1]) {
            side = 1;
        } else if (arg1 == poly->unk04[2]) {
            side = 2;
        }
        if (poly->unk04[(side + 1) % 3]->unk04 == poly) {
            vtx = poly->unk04[(side + 1) % 3]->unk02;
        } else {
            vtx = poly->unk04[(side + 1) % 3]->unk00;
        }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        if (last != arg3[poly->unk00].unk00 && prev != arg3[poly->unk00].unk00) {
            vtx = arg3[poly->unk00].unk00;
        }
        if (last != arg3[poly->unk00].unk02 && prev != arg3[poly->unk00].unk02) {
            vtx = arg3[poly->unk00].unk02;
        }
        if (last != arg3[poly->unk00].unk04 && prev != arg3[poly->unk00].unk04) {
            vtx = arg3[poly->unk00].unk04;
        }
#endif
        from = arg1;
        arg1 = TriStripGetTriEdge(poly, arg0->unk00[arg0->unk04 - 1], vtx);
        if (arg4 < 4) {
            go = (arg1 == 0 ||
                  (arg1->unk04 != 0 && arg1->unk04->unk1C == 0) + (arg1->unk08 != 0 && arg1->unk08->unk1C == 0) == 0) ||
                 turnAlways;
        } else {
            go = (arg1 == 0 ||
                  (arg1->unk04 != 0 && arg1->unk04->unk18 == 0) + (arg1->unk08 != 0 && arg1->unk08->unk18 == 0) == 0) ||
                 turnAlways;
        }
        if (go != 0) {
            if (poly->unk04[0] != from && poly->unk04[0] != arg1) {
                other = poly->unk04[0];
            } else if (poly->unk04[1] != from && poly->unk04[1] != arg1) {
                other = poly->unk04[1];
            } else if (poly->unk04[2] != from && poly->unk04[2] != arg1) {
                other = poly->unk04[2];
            }
            if (arg4 < 4) {
                go = (other != 0 &&
                      (other->unk04 != 0 && other->unk04->unk1C == 0) + (other->unk08 != 0 && other->unk08->unk1C == 0) != 0) &&
                     !(swapBlocked && turnAlways);
            } else {
                go = (other != 0 &&
                      (other->unk04 != 0 && other->unk04->unk18 == 0) + (other->unk08 != 0 && other->unk08->unk18 == 0) != 0) &&
                     !(swapBlocked && turnAlways);
            }
            if (go != 0) {
                if (arg0->unk04 & 1) {
                    arg0->unk00[arg0->unk04] = vtx;
                    arg0->unk04++;
                    arg1 = 0;
                } else {
                    arg0->unk00[arg0->unk04] = arg0->unk00[arg0->unk04 - 2];
                    arg0->unk04++;
                    arg0->unk00[arg0->unk04] = vtx;
                    arg0->unk04++;
                    arg1 = other;
                }
            } else {
                arg0->unk00[arg0->unk04] = vtx;
                arg0->unk04++;
                arg1 = 0;
            }
        } else {
            arg0->unk00[arg0->unk04] = vtx;
            arg0->unk04++;
        }
    }
    return count;
}

static int TriStripStripTris(RWbameshUnk04 *arg0, unsigned int arg1, RWbameshopUnk04 **arg2, int arg3)
{
    RWbameshopUnk04 *fwd;
    RWbameshopUnk04 *bwd;
    RWbameshopUnk01 *edges;
    unsigned int base;
    RWbameshopUnk02 **polys;
    RWbameshopUnk01 *ahead;
    RWbameshopUnk01 *behind;
    RWbameshopUnk02 *heads[4];
    RWbameshopUnk03 lists;
    unsigned int i;
    unsigned int j;
    unsigned int link;
    RWbameshopUnk04 *made;
    unsigned int start;
    unsigned int pick;
    int tries;
    unsigned int placed;
    unsigned int best;
    int open;
    unsigned short *verts;
    unsigned int corner;

    edges = 0;
    placed = 0;
    base = 0;
    polys = 0;
    ahead = 0;
    behind = 0;
    best = 0;
    heads[0] = 0;
    heads[1] = 0;
    heads[2] = 0;
    heads[3] = 0;
    lists.unk00 = 0;
    lists.unk04 = 0;
    polys = TriStripBinEntryArrayCreate(arg1, &lists, &edges, arg0);
    for (i = 0; i < arg1; i++) {
        polys[i]->unk10 = heads[polys[i]->unk20];
        if (polys[i]->unk10 != 0) {
            polys[i]->unk10->unk14 = polys[i];
        }
        heads[polys[i]->unk20] = polys[i];
        polys[i]->unk14 = 0;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    fwd = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
              ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    fwd = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
              ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04);
#endif
    fwd->unk08 = arg1 * 2 + 2;
    fwd->unk04 = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    fwd->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(fwd->unk08 * 4, 0x10502);
    bwd = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
              ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    fwd->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(fwd->unk08 * 4);
    bwd = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
              ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04);
#endif
    bwd->unk08 = arg1 * 2 + 2;
    bwd->unk04 = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    bwd->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bwd->unk08 * 4, 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    bwd->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(bwd->unk08 * 4);
#endif
    while (placed < arg1) {
        pick = 0;
        best = 0;
        if (arg3 != 0) {
            tries = 0;
        } else {
            tries = 3;
        }
        if (heads[0] != 0) {
            corner = heads[0]->unk00;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                       ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                       ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04);
#endif
            made->unk0C = *arg2;
            *arg2 = made;
            made->unk08 = 3;
            made->unk04 = 3;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            made->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(0xC, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            made->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(0xC);
#endif
            made->unk00[0] = arg0[corner].unk00;
            made->unk00[1] = arg0[corner].unk02;
            made->unk00[2] = arg0[corner].unk04;
            heads[0]->unk18 = 1;
            heads[0]->unk1C = 1;
            heads[0] = heads[0]->unk10;
            if (heads[0] != 0) {
                heads[0]->unk14 = 0;
            }
            placed++;
        } else {
            for (i = 1; heads[i] == 0; i++) {
            }
            if ((heads[i]->unk04[2]->unk04 != 0 && heads[i]->unk04[2]->unk04->unk18 == 0) +
                        (heads[i]->unk04[2]->unk08 != 0 && heads[i]->unk04[2]->unk08->unk18 == 0) >=
                    2 &&
                (heads[i]->unk04[1]->unk04 != 0 && heads[i]->unk04[1]->unk04->unk18 == 0) +
                        (heads[i]->unk04[1]->unk08 != 0 && heads[i]->unk04[1]->unk08->unk18 == 0) >=
                    2) {
                link = 1;
            } else if ((heads[i]->unk04[0]->unk04 != 0 && heads[i]->unk04[0]->unk04->unk18 == 0) +
                               (heads[i]->unk04[0]->unk08 != 0 && heads[i]->unk04[0]->unk08->unk18 == 0) >=
                           2 &&
                       (heads[i]->unk04[2]->unk04 != 0 && heads[i]->unk04[2]->unk04->unk18 == 0) +
                               (heads[i]->unk04[2]->unk08 != 0 && heads[i]->unk04[2]->unk08->unk18 == 0) >=
                           2) {
                link = 2;
            } else if ((heads[i]->unk04[1]->unk04 != 0 && heads[i]->unk04[1]->unk04->unk18 == 0) +
                               (heads[i]->unk04[1]->unk08 != 0 && heads[i]->unk04[1]->unk08->unk18 == 0) >=
                           2 &&
                       (heads[i]->unk04[0]->unk04 != 0 && heads[i]->unk04[0]->unk04->unk18 == 0) +
                               (heads[i]->unk04[0]->unk08 != 0 && heads[i]->unk04[0]->unk08->unk18 == 0) >=
                           2) {
                link = 0;
            } else if ((heads[i]->unk04[0]->unk04 != 0 && heads[i]->unk04[0]->unk04->unk18 == 0) +
                           (heads[i]->unk04[0]->unk08 != 0 && heads[i]->unk04[0]->unk08->unk18 == 0) >
                       (heads[i]->unk04[1]->unk04 != 0 && heads[i]->unk04[1]->unk04->unk18 == 0) +
                           (heads[i]->unk04[1]->unk08 != 0 && heads[i]->unk04[1]->unk08->unk18 == 0)) {
                if ((heads[i]->unk04[0]->unk04 != 0 && heads[i]->unk04[0]->unk04->unk18 == 0) +
                        (heads[i]->unk04[0]->unk08 != 0 && heads[i]->unk04[0]->unk08->unk18 == 0) >
                    (heads[i]->unk04[2]->unk04 != 0 && heads[i]->unk04[2]->unk04->unk18 == 0) +
                        (heads[i]->unk04[2]->unk08 != 0 && heads[i]->unk04[2]->unk08->unk18 == 0)) {
                    link = 2;
                } else {
                    link = 1;
                }
            } else {
                if ((heads[i]->unk04[1]->unk04 != 0 && heads[i]->unk04[1]->unk04->unk18 == 0) +
                        (heads[i]->unk04[1]->unk08 != 0 && heads[i]->unk04[1]->unk08->unk18 == 0) >
                    (heads[i]->unk04[2]->unk04 != 0 && heads[i]->unk04[2]->unk04->unk18 == 0) +
                        (heads[i]->unk04[2]->unk08 != 0 && heads[i]->unk04[2]->unk08->unk18 == 0)) {
                    link = 0;
                } else {
                    link = 1;
                }
            }
            base = placed;
            start = link;
            pick = link;
            for (;;) {
                placed = base;
                for (j = 0; j < arg1; j++) {
                    polys[j]->unk1C = polys[j]->unk18;
                }
                switch (tries++) {
                case 0:
                    link = start % 3;
                    break;
                case 1:
                    link = (start + 1) % 3;
                    break;
                case 2:
                    link = (start + 2) % 3;
                    break;
                default:
                    link = pick;
                    break;
                }
                switch (link) {
                case 0:
                    ahead = heads[i]->unk04[1];
                    behind = heads[i]->unk04[0];
                    break;
                case 1:
                    ahead = heads[i]->unk04[2];
                    behind = heads[i]->unk04[1];
                    break;
                case 2:
                    ahead = heads[i]->unk04[0];
                    behind = heads[i]->unk04[2];
                    break;
                }
                verts = &arg0[heads[i]->unk00].unk00;
                fwd->unk00[0] = verts[link % 3];
                fwd->unk00[1] = verts[(link + 1) % 3];
                fwd->unk00[2] = verts[(link + 2) % 3];
                fwd->unk04 = 3;
                TriStripMarkTriUsed(heads[i], heads, tries);
                placed++;
                placed += TriStripFollow(fwd, ahead, heads, arg0, tries);
                if (tries < 4) {
                    open = (behind->unk04 != 0 && behind->unk04->unk1C == 0) +
                               (behind->unk08 != 0 && behind->unk08->unk1C == 0) >
                           0;
                } else {
                    open = (behind->unk04 != 0 && behind->unk04->unk18 == 0) +
                               (behind->unk08 != 0 && behind->unk08->unk18 == 0) >
                           0;
                }
                if (open != 0) {
                    bwd->unk00[0] = fwd->unk00[1];
                    bwd->unk00[1] = fwd->unk00[0];
                    bwd->unk04 = 2;
                    placed += TriStripFollow(bwd, behind, heads, arg0, tries);
                    if (bwd->unk04 & 1) {
                        bwd->unk00[bwd->unk04] = bwd->unk00[bwd->unk04 - 2];
                        bwd->unk04++;
                    }
                    if (placed > best) {
                        best = placed;
                        pick = link;
                    }
                    if (tries >= 4) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                        made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                                   ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                        made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                                   ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04);
#endif
                        made->unk0C = *arg2;
                        *arg2 = made;
                        made->unk08 = fwd->unk04 + bwd->unk04 - 2;
                        made->unk04 = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                        made->unk00 =
                            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(made->unk08 * 4, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                        made->unk00 =
                            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(made->unk08 * 4);
#endif
                        while (bwd->unk04 > 2) {
                            made->unk00[made->unk04] = bwd->unk00[bwd->unk04 - 1];
                            made->unk04++;
                            bwd->unk04--;
                        }
                        memcpy(&made->unk00[made->unk04], fwd->unk00, fwd->unk04 * 4);
                        made->unk04 = made->unk08;
                        break;
                    }
                } else {
                    if (placed > best) {
                        best = placed;
                        pick = link;
                    }
                    if (tries >= 4) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                        made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                                   ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                        made = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                                   ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04);
#endif
                        made->unk0C = *arg2;
                        *arg2 = made;
                        made->unk08 = fwd->unk04;
                        made->unk04 = fwd->unk04;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
                        made->unk00 =
                            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(fwd->unk04 * 4, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
                        made->unk00 =
                            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(fwd->unk04 * 4);
#endif
                        memcpy(made->unk00, fwd->unk00, fwd->unk04 * 4);
                        break;
                    }
                }
            }
        }
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(bwd->unk00);
    bwd->unk00 = 0;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
        ->unk14(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, bwd);
    bwd = 0;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(fwd->unk00);
    fwd->unk00 = 0;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
        ->unk14(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, fwd);
    fwd = 0;
    polys = TriStripBinEntryArrayDestroy(arg1, &lists, edges, polys);
    return 1;
}

static int TriStripJoin(RWbameshopUnk04 **arg0, int arg1)
{
    RWbameshopUnk04 *after;
    RWbameshopUnk04 *joined;
    RWbameshopUnk04 *rest;
    RWbameshopUnk04 *prev;
    RWbameshopUnk04 *pick;
    unsigned int k;
    unsigned int m;

    joined = 0;
    if (*arg0 == 0) {
        return 0;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    joined = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                 ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    joined = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                 ->unk10(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04);
#endif
    joined->unk04 = 0;
    joined->unk08 = 0;
    for (rest = *arg0; rest != 0; rest = rest->unk0C) {
        joined->unk08 += rest->unk04 + 6;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    joined->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(joined->unk08 * 4, 0x30502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    joined->unk00 = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(joined->unk08 * 4);
#endif
    rest = *arg0;
    for (k = 0; k < rest->unk04; k++) {
        joined->unk00[joined->unk04] = rest->unk00[k];
        joined->unk04++;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(rest->unk00);
    rest->unk00 = 0;
    after = rest->unk0C;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
        ->unk14(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, rest);
    rest = 0;
    rest = after;
    while (rest != 0) {
        for (pick = rest; pick != 0; pick = pick->unk0C) {
            if (pick->unk00[0] == joined->unk00[joined->unk04 - 1]) {
                if ((joined->unk04 & 1) == 0 || arg1 == 0) {
                    (void)pick;
                    break;
                }
                joined->unk00[joined->unk04] = pick->unk00[0];
                joined->unk04++;
                break;
            }
        }
        if (pick == 0) {
            for (pick = rest; pick != 0; pick = pick->unk0C) {
                if (pick->unk00[0] == joined->unk00[joined->unk04 - 2]) {
                    if ((joined->unk04 & 1) == 0 && arg1 != 0) {
                        joined->unk00[joined->unk04] = pick->unk00[0];
                        joined->unk00[joined->unk04 + 1] = pick->unk00[0];
                        joined->unk04 += 2;
                    } else {
                        joined->unk00[joined->unk04] = pick->unk00[0];
                        joined->unk04++;
                    }
                    break;
                }
            }
        }
        if (pick == 0) {
            pick = rest;
            if ((joined->unk04 & 1) == 0 || arg1 == 0) {
                joined->unk00[joined->unk04] = joined->unk00[joined->unk04 - 1];
                joined->unk00[joined->unk04 + 1] = pick->unk00[0];
                joined->unk04 += 2;
            } else {
                joined->unk00[joined->unk04] = joined->unk00[joined->unk04 - 1];
                joined->unk00[joined->unk04 + 1] = pick->unk00[0];
                joined->unk00[joined->unk04 + 2] = pick->unk00[0];
                joined->unk04 += 3;
            }
        }
        for (m = 0; m < pick->unk04; m++) {
            joined->unk00[joined->unk04] = pick->unk00[m];
            joined->unk04++;
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(pick->unk00);
        pick->unk00 = 0;
        if (rest == pick) {
            rest = rest->unk0C;
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                ->unk14(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, pick);
        } else {
            for (prev = rest; prev->unk0C != pick; prev = prev->unk0C) {
            }
            prev->unk0C = pick->unk0C;
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                ->unk14(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, pick);
        }
    }
    *arg0 = joined;
    joined->unk0C = 0;
    return 1;
}

static RWbameshUnk01 *TriStripMeshGenerate(RWbameshUnk03 *arg0, int arg1, int arg2)
{
    RWbameshUnk01 *head;
    RWbameshUnk05 *piece;
    RWbameshUnk04 **order;
    unsigned int i;
    unsigned short groupsSeen;
    unsigned short meshCount;
    RWbameshUnk05 **built;
    RWbameshUnk05 *groups;
    unsigned int groupCount;
    unsigned int stripsSeen;
    RWbameshUnk04 **cursor;
    RWbameshopUnk04 *strips;
    unsigned int need;
    RWbameshUnk04 *chunk;
    unsigned int total;
    RWbamateriUnk00 *mat;
    unsigned int j;
    RWbameshopUnk04 *run;
    unsigned int span;
    unsigned int bytes;
    unsigned short *slot;

    meshCount = 0;
    groupsSeen = 0;
    built = 0;
    groups = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    order = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0->unk04 * sizeof(RWbameshUnk04 *), 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    order = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0->unk04 * sizeof(RWbameshUnk04 *));
#endif
    if (order == 0) {
        return 0;
    }
    for (i = 0; i < arg0->unk04; i++) {
        order[i] = arg0->unk08 + i;
    }
    qsort(order, arg0->unk04, sizeof(RWbameshUnk04 *), SortPolygons);
    groupCount = 1;
    if (arg0->unk04 >= 2) {
        mat = order[0]->unk08;
        for (i = 1; i < arg0->unk04; i++) {
            if (order[i]->unk08 != mat) {
                mat = order[i]->unk08;
                groupCount++;
            }
        }
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    built = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(groupCount * sizeof(RWbameshUnk05 *), 0x1010502);
    groups = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(groupCount * sizeof(RWbameshUnk05), 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    built = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(groupCount * sizeof(RWbameshUnk05 *));
    groups = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(groupCount * sizeof(RWbameshUnk05));
#endif
    groupsSeen = groupCount;
    groupCount = 1;
    groups[0].unk08 = order[0]->unk08;
    groups[0].unk04 = 0;
    groups[0].unk00 = 0;
    if (arg0->unk04 >= 2) {
        for (i = 0; i < arg0->unk04 - 1; i++) {
            if (order[i]->unk08 != order[i + 1]->unk08) {
                groups[groupCount].unk08 = order[i + 1]->unk08;
                groups[groupCount].unk04 = i + 1;
                groups[groupCount].unk00 = 0;
                groups[groupCount - 1].unk04 = i + 1 - groups[groupCount - 1].unk04;
                groupCount++;
            }
        }
    }
    groups[groupCount - 1].unk04 = arg0->unk04 - groups[groupCount - 1].unk04;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04 = RwFreeListCreate(sizeof(RWbameshopUnk04), arg0->unk04 / 10 + 5, 4, 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04 = RwFreeListCreate(sizeof(RWbameshopUnk04), arg0->unk04 / 10 + 5, 0);
#endif
    stripsSeen = 0;
    cursor = order;
    strips = 0;
    for (i = 0; i < groupCount; i++) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        chunk = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                    ->unk00.unk00(groups[i].unk04 * sizeof(RWbameshUnk04), 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        chunk = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                    ->unk00.unk00(groups[i].unk04 * sizeof(RWbameshUnk04));
#endif
        for (j = 0; j < groups[i].unk04; j++) {
            chunk[j] = **cursor;
            cursor++;
        }
        TriStripStripTris(chunk, groups[i].unk04, &strips, arg1);
        TriStripJoin(&strips, arg2);
        for (run = strips; run != 0; run = run->unk0C) {
            span = run->unk04 * 2 + 12;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            piece = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(span, 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            piece = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(span);
#endif
            piece->unk08 = groups[i].unk08;
            piece->unk04 = run->unk04;
            piece->unk00 = (unsigned short *)&piece[1];
            for (j = 0; j < piece->unk04; j++) {
                piece->unk00[j] = (unsigned short)run->unk00[j];
            }
            built[meshCount] = piece;
            meshCount++;
        }
        while (strips != 0) {
            run = strips;
            strips = run->unk0C;
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(run->unk00);
            run->unk00 = 0;
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                ->unk14(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04, run);
            run = 0;
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(chunk);
        chunk = 0;
    }
    RwFreeListDestroy(((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04);
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk04 = 0;
    need = 0x10;
    total = 0;
    for (i = 0; i < meshCount; i++) {
        bytes = built[i]->unk04 * 2;
        need += bytes + 12;
        total += built[i]->unk04;
    }
    head = _rpMeshHeaderCreate(need);
    head->unk00 = 1;
    head->unk04 = meshCount;
    head->unk06 = ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk00;
    head->unk0C = 0;
    head->unk08 = total;
    ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk00 += 1;
    piece = (RWbameshUnk05 *)&head[1];
    slot = (unsigned short *)&piece[meshCount];
    for (i = 0; i < meshCount; i++) {
        piece->unk00 = slot;
        piece->unk04 = built[i]->unk04;
        piece->unk08 = built[i]->unk08;
        need = built[i]->unk04 * 2;
        memcpy(slot, built[i]->unk00, need);
        slot += piece->unk04;
        piece++;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(built[i]);
        built[i] = 0;
    }
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(order);
    order = 0;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(built);
    built = 0;
    ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(groups);
    groups = 0;
    return head;
}

RWbameshUnk01 *RpBuildMeshGenerateDefaultTriStrip(RWbameshUnk03 *arg0, void *arg1)
{
    return TriStripMeshGenerate(arg0, 0, 1);
}

RWbameshUnk01 *_rpTriListMeshGenerate(RWbameshUnk03 *arg0, void *arg1)
{
    RWbameshUnk04 **order;
    unsigned int i;
    RWbameshUnk01 *head;
    unsigned int count;
    RWbamateriUnk00 *mat;
    RWbameshUnk05 *piece;
    unsigned int need;
    unsigned short *slot;
    RWbaerrUnk01 headErr;
    RWbaerrUnk01 orderErr;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    order = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0->unk04 * sizeof(RWbameshUnk04 *), 0x10502);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    order = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(arg0->unk04 * sizeof(RWbameshUnk04 *));
#endif
    if (order != 0) {
        for (i = 0; i < arg0->unk04; i++) {
            order[i] = arg0->unk08 + i;
        }
        qsort(order, arg0->unk04, sizeof(RWbameshUnk04 *), SortPolygons);
        count = 1;
        if (arg0->unk04 >= 2) {
            mat = order[0]->unk08;
            for (i = 1; i < arg0->unk04; i++) {
                if (order[i]->unk08 != mat) {
                    mat = order[i]->unk08;
                    count++;
                }
            }
        }
        need = count * sizeof(RWbameshUnk05) + arg0->unk04 * (3 * sizeof(unsigned short));
        need = need + sizeof(RWbameshUnk01);
        head = _rpMeshHeaderCreate(need);
        if (head == 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(order);
            headErr.unk00 = 2;
            headErr.unk04 = _rwerror(0x80000013, need);
            RwErrorSet(&headErr);
            return 0;
        }
        head->unk00 = 0;
        head->unk04 = 1;
        head->unk06 = ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk00;
        head->unk0C = 0;
        head->unk08 = arg0->unk04 * 3;
        ((RWbameshUnk02 *)&RwEngineInstance[meshModule.unk00])->unk00 += 1;
        piece = (RWbameshUnk05 *)&head[1];
        slot = (unsigned short *)&piece[count];
        piece->unk04 = 0;
        piece->unk08 = order[0]->unk08;
        piece->unk00 = slot;
        i = 0;
        do {
            if (order[i]->unk08 != piece->unk08) {
                piece++;
                piece->unk04 = 0;
                piece->unk08 = order[i]->unk08;
                piece->unk00 = slot;
                head->unk04++;
            }
            *slot++ = (unsigned short)order[i]->unk00;
            *slot++ = (unsigned short)order[i]->unk02;
            *slot++ = (unsigned short)order[i]->unk04;
            piece->unk04 += 3;
            i++;
        } while (i < arg0->unk04);
        _rpMeshHeaderForAllMeshes(head, SortPolygonsInTriListMesh, 0);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(order);
        return head;
    }
    orderErr.unk00 = 2;
    orderErr.unk04 = _rwerror(0x80000013, arg0->unk04 * sizeof(RWbameshUnk04 *));
    RwErrorSet(&orderErr);
    return 0;
}

RWbameshUnk01 *_rpMeshOptimise(RWbameshUnk03 *arg0, unsigned int arg1)
{
    RWbameshUnk01 *made;
    RWCBRpBuildMeshGenerateDefaultTriStrip gen;
    void *genArg;

    gen = 0;
    genArg = 0;
    if (arg0 != 0) {
        if (arg0->unk04 == 0) {
            _rpBuildMeshDestroy(arg0);
            return &MeshopStatic.unk00;
        }
        if (arg1 & 1) {
            gen = MeshopStatic.unk10;
            genArg = MeshopStatic.unk14;
        } else {
            gen = _rpTriListMeshGenerate;
            genArg = 0;
        }
        made = gen(arg0, genArg);
        if (made != 0) {
            _rpBuildMeshDestroy(arg0);
            return made;
        }
    }
    return 0;
}
