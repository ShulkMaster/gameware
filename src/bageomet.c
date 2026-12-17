#include "gameware/bageomet.h"
#include "gameware/babinary.h"
#include "gameware/badevice.h"
#include "gameware/baerr.h"
#include "gameware/bameshop.h"
#include "gameware/bastream.h"
#include "gameware/batkbin.h"
#include "gameware/batextur.h"
#include "gameware/p2core.h"
#include "gameware/version.h"
#include "gameware/imports.h"

enum {
    stkMorphTargetSize = sizeof(RWbageometUnk01)
};

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
RWbatkregUnk00 geometryTKList = {sizeof(RWbageometUnk00), sizeof(RWbageometUnk00)};
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
RWbatkregUnk00 geometryTKList = {0x6C, 0x6C};
#endif
static RWbatkregUnk02 geometryModule;

static int GeometryAnnihilate(RWbageometUnk00 *arg0)
{
    arg0->unk0E += 1;
    RpGeometryLock(arg0, 0xFFF);
    _rwPluginRegistryDeInitObject(&geometryTKList, arg0);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    if (arg0->unk5C != 0) {
        ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(arg0->unk5C);
        arg0->unk5C = 0;
    }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    if (arg0->unk68 != 0) {
        ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(arg0->unk68);
        arg0->unk68 = 0;
    }
#endif
    _rpMaterialListDeinitialize(&arg0->unk20);
    arg0->unk0E -= 1;
    ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(arg0);
    return 1;
}

void *_rpGeometryOpen(void *arg0, int arg1, int arg2)
{
    geometryModule.unk00 = arg1;
    geometryModule.unk04 += 1;
    return arg0;
}

void *_rpGeometryClose(void *arg0, int arg1, int arg2)
{
    geometryModule.unk04 -= 1;
    return arg0;
}

int RpGeometryAddMorphTargets(RWbageometUnk00 *arg0, int arg1)
{
    int stride;
    unsigned int total;
    unsigned char *block;
    unsigned char *from;
    unsigned char *to;
    int left;
    int index;
    unsigned char *cursor;
    RWbageometUnk01 *target;
    RWbageometUnk01 *fresh;
    RWbaerrUnk01 growErr;
    RWbaerrUnk01 makeErr;

    if (arg0->unk08 & 0x1000000) {
        stride = stkMorphTargetSize;
    } else {
        stride = arg0->unk14 * 0xC + stkMorphTargetSize;
        if (arg0->unk08 & 0x10) {
            stride = stride + arg0->unk14 * 0xC;
        }
    }
    total = stride * (arg0->unk18 + arg1);
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    if (arg0->unk5C != 0) {
        block = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk08(arg0->unk5C, total, 0x3000F);
        if (block == 0) {
            growErr.unk00 = 2;
            growErr.unk04 = _rwerror(0x80000013, total);
            RwErrorSet(&growErr);
            return -1;
        }
        from = block - 1 + stride * arg0->unk18;
        to = from + arg1 * stkMorphTargetSize;
        left = stride * arg0->unk18 - arg0->unk18 * stkMorphTargetSize;
        while (left-- != 0) {
            *to-- = *from--;
        }
    } else {
        block = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(total, 0x3000F);
        if (block == 0) {
            makeErr.unk00 = 2;
            makeErr.unk04 = _rwerror(0x80000013, total);
            RwErrorSet(&makeErr);
            return -1;
        }
    }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    if (arg0->unk68 != 0) {
        block = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk08(arg0->unk68, total);
        if (block == 0) {
            growErr.unk00 = 2;
            growErr.unk04 = _rwerror(0x80000013, total);
            RwErrorSet(&growErr);
            return -1;
        }
        from = block - 1 + stride * arg0->unk18;
        to = from + arg1 * stkMorphTargetSize;
        left = stride * arg0->unk18;
        left -= arg0->unk18 * stkMorphTargetSize;
        while (left-- != 0) {
            *to-- = *from--;
        }
    } else {
        block = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(total);
        if (block == 0) {
            makeErr.unk00 = 2;
            makeErr.unk04 = _rwerror(0x80000013, total);
            RwErrorSet(&makeErr);
            return -1;
        }
    }
#endif
    arg0->unk18 += arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    arg0->unk5C = (RWbageometUnk01 *)block;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    arg0->unk68 = (RWbageometUnk01 *)block;
#endif
    cursor = block + arg0->unk18 * stkMorphTargetSize;
    for (index = 0; index < arg0->unk18; index++) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        target = &arg0->unk5C[index];
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        target = &arg0->unk68[index];
#endif
        target->unk14 = 0;
        target->unk18 = 0;
        if (!(arg0->unk08 & 0x1000000) && arg0->unk14 != 0) {
            target->unk14 = (float *)cursor;
            cursor += arg0->unk14 * 0xC;
            if (arg0->unk08 & 0x10) {
                target->unk18 = (float *)cursor;
                cursor += arg0->unk14 * 0xC;
            }
        }
    }
    for (index = arg0->unk18 - arg1; index < arg0->unk18; index++) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        fresh = &arg0->unk5C[index];
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        fresh = &arg0->unk68[index];
#endif
        fresh->unk04.unk00.unk00 = 0.0f;
        fresh->unk04.unk00.unk04 = 0.0f;
        fresh->unk04.unk00.unk08 = 0.0f;
        fresh->unk04.unk0C = 0.0f;
        fresh->unk00 = arg0;
    }
    return arg0->unk18 - arg1;
}

int RpGeometryAddMorphTarget(RWbageometUnk00 *arg0)
{
    return RpGeometryAddMorphTargets(arg0, 1);
}

RWbageometUnk00 *RpGeometryForAllMaterials(RWbageometUnk00 *arg0, RWCBMaterialVisitor arg1, void *arg2)
{
    int count;
    int index;
    RWbamateriUnk00 *entry;

    count = arg0->unk20.unk04;
    for (index = 0; index < count; index++) {
        entry = arg0->unk20.unk00[index];
        if (arg1(entry, arg2) == 0) {
            return arg0;
        }
    }
    return arg0;
}

RWbageometUnk00 *RpGeometryLock(RWbageometUnk00 *arg0, int arg1)
{
    arg0->unk0C |= arg1;
    if (arg1 & 1) {
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
        if (arg0->unk54 != 0) {
            _rpMeshDestroy(arg0->unk54);
            arg0->unk54 = 0;
        }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
        if (arg0->unk60 != 0) {
            _rpMeshDestroy(arg0->unk60);
            arg0->unk60 = 0;
        }
#endif
    }
    return arg0;
}

RWbageometUnk00 *RpGeometryUnlock(RWbageometUnk00 *arg0)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3 && defined(GW_PLATFORM_GCN)
    RWbameshUnk01 *mesh;
    RWbamateriUnk00 *faceMat;
    RWp2coreUnk01 *pipe;
    RWbarasterUnk00 *ras;
    RWbageometUnk03 *face;
    unsigned short texAt;
    unsigned short rasAt;
    unsigned short pipeAt;
    RWbatexturUnk00 *tex;
    RWbatexturUnk00 **texs;
    RWbarasterUnk00 **rasters;
    RWp2coreUnk01 **pipes;
    RWbameshUnk03 *build;
    unsigned short texUsed = 0;
    unsigned short rasUsed = 0;
    unsigned short pipeUsed = 0;
    int tri;
    int count;

    if (arg0->unk54 == 0) {
        build = _rpBuildMeshCreate(arg0->unk10);
        if (build != 0) {
            count = arg0->unk20.unk04;
            if (count > 0) {
                texs = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(count * sizeof(RWbatexturUnk00 *), 0x10006);
                rasters = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(count * sizeof(RWbarasterUnk00 *), 0x10503);
                pipes = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(count * sizeof(RWp2coreUnk01 *), 0x10503);
                for (tri = 0; tri < arg0->unk10; tri++) {
                    face = &arg0->unk2C[tri];
                    pipe = 0;
                    tex = 0;
                    ras = 0;
                    faceMat = _rpMaterialListGetMaterial(&arg0->unk20, face->unk06);
                    tex = faceMat->unk00;
                    for (texAt = 0; texAt < texUsed; texAt++) {
                        if (texs[texAt] == tex) {
                            break;
                        }
                    }
                    if (texAt == texUsed) {
                        texs[texAt] = tex;
                        texUsed += 1;
                    }
                    if (tex != 0) {
                        ras = tex->unk00;
                    }
                    for (rasAt = 0; rasAt < rasUsed; rasAt++) {
                        if (rasters[rasAt] == ras) {
                            break;
                        }
                    }
                    if (rasAt == rasUsed) {
                        rasters[rasAt] = ras;
                        rasUsed += 1;
                    }
                    (void)(pipe = faceMat->unk08, faceMat);
                    for (pipeAt = 0; pipeAt < pipeUsed; pipeAt++) {
                        if (pipes[pipeAt] == pipe) {
                            break;
                        }
                    }
                    if (pipeAt == pipeUsed) {
                        pipes[pipeAt] = pipe;
                        pipeUsed += 1;
                    }
                    _rpBuildMeshAddTriangle(build, faceMat, face->unk00, face->unk02, face->unk04, face->unk06,
                                            texAt, rasAt, pipeAt);
                }
                ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(texs);
                ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(rasters);
                ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(pipes);
            }
            if (arg0->unk08 & 1) {
                mesh = _rpMeshOptimise(build, 1);
            } else {
                mesh = _rpMeshOptimise(build, 0);
            }
            if (mesh != 0) {
                arg0->unk54 = mesh;
                return arg0;
            }
            _rpBuildMeshDestroy(build);
            return 0;
        }
        return 0;
    }
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    RWbameshUnk01 *mesh;
    RWbameshUnk03 *build;
    int tri;
    RWbageometUnk03 *face;
    RWbamateriUnk00 *faceMat;

    if (arg0->unk60 == 0) {
        build = _rpBuildMeshCreate(arg0->unk10);
        if (build != 0) {
            for (tri = 0; tri < arg0->unk10; tri++) {
                face = &arg0->unk2C[tri];
                if (face->unk06 != -1) {
                    faceMat = _rpMaterialListGetMaterial(&arg0->unk20, face->unk06);
                } else {
                    faceMat = 0;
                }
                _rpBuildMeshAddTriangle(build, faceMat, face->unk00, face->unk02, face->unk04);
            }
            if (arg0->unk08 & 1) {
                mesh = _rpMeshOptimise(build, 1);
            } else {
                mesh = _rpMeshOptimise(build, 0);
            }
            if (mesh != 0) {
                arg0->unk60 = mesh;
                return arg0;
            }
            _rpBuildMeshDestroy(build);
            return 0;
        }
        return 0;
    }
#endif
    return arg0;
}

RWbageometUnk00 *RpGeometryCreate(int arg0, int arg1, unsigned int arg2)
{
    RWbageometUnk00 *made;
    int mode;
    unsigned int total;
    unsigned int sets;
    unsigned char *cursor;
    unsigned int set;
    int face;
    RWbaerrUnk01 err;

    if (arg0 < 0 || arg0 >= 0x10000 || arg1 < 0) {
        if (arg0 >= 0 && arg0 >= 0x10000) {
            err.unk00 = 2;
            err.unk04 = _rwerror(6);
            RwErrorSet(&err);
        }
        if (arg1 < 0) {
        }
        return 0;
    }
    mode = arg2 & 0xFF;
    total = geometryTKList.unk00;
    sets = (arg2 & 0xFF0000) ? ((arg2 & 0xFF0000) >> 16) : ((arg2 & 0x80) ? 2 : ((arg2 & 4) ? 1 : 0));
    mode = (mode & ~0x84) | ((sets == 1) ? 4 : ((sets > 1) ? 0x80 : 0));
    if (!(arg2 & 0x1000000)) {
        if (mode & 8) {
            total += arg0 * 4;
        }
        if (sets != 0) {
            total += sets * (arg0 * 8);
        }
        total += arg1 * 8;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(total, 0x3000F);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(total);
#endif
    if (made == 0) {
        return 0;
    }
    if (_rpMaterialListInitialize(&made->unk20) == 0) {
        return 0;
    }
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made->unk5C = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made->unk68 = 0;
#endif
    made->unk18 = 0;
    made->unk00[0] = 8;
    made->unk00[1] = 0;
    made->unk00[2] = 0;
    made->unk00[3] = 0;
    made->unk04 = 0;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made->unk58 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made->unk64 = 0;
#endif
    made->unk0C = 0;
    made->unk0E = 1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    made->unk54 = 0;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made->unk60 = 0;
#endif
    made->unk1C = sets;
    memset(made->unk34, 0, sizeof(made->unk34));
    made->unk30 = 0;
    made->unk2C = 0;
    made->unk10 = arg1;
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    (void)(made->unk08 = mode | (arg2 & 0x0F000000), made);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made->unk08 = mode | (arg2 & 0x0F000000);
#endif
    made->unk14 = arg0;
    if (!(arg2 & 0x1000000)) {
        cursor = (unsigned char *)made + geometryTKList.unk00;
        if (mode & 8) {
            if (arg0 != 0) {
                made->unk30 = (RWbaimageUnk01 *)cursor;
                cursor += arg0 * 4;
            }
        }
        if (sets != 0) {
            if (arg0 != 0) {
                for (set = 0; set < sets; set++) {
                    made->unk34[set] = (float *)cursor;
                    cursor += arg0 * 8;
                }
            }
        }
        if (arg1 != 0) {
            made->unk2C = (RWbageometUnk03 *)cursor;
            cursor += arg1 * 8;
            for (face = 0; face < arg1; face++) {
                made->unk2C[face].unk06 = 0xFFFF;
            }
        }
    }
    if (RpGeometryAddMorphTarget(made) < 0) {
        _rpMaterialListDeinitialize(&made->unk20);
        ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(made);
        return 0;
    }
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    made->unk54.unk00 = 1.0f;
    made->unk54.unk08 = 1.0f;
    made->unk54.unk04 = 1.0f;
#endif
    _rwPluginRegistryInitObject(&geometryTKList, made);
    return made;
}

RWbageometUnk00 *_rpGeometryAddRef(RWbageometUnk00 *arg0)
{
    arg0->unk0E += 1;
    return arg0;
}

int RpGeometryDestroy(RWbageometUnk00 *arg0)
{
#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
    int outcome = 1;

    if (arg0->unk0E - 1 <= 0) {
        if (arg0->unk58 != 0) {
            RwResourcesFreeResEntry(arg0->unk58);
        }
        arg0->unk0E -= 1;
        outcome = GeometryAnnihilate(arg0);
    } else {
        arg0->unk0E -= 1;
    }
    return outcome;
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
    int outcome = 1;

    arg0->unk0E -= 1;
    if (arg0->unk0E <= 0) {
        if (arg0->unk64 != 0) {
            RwResourcesFreeResEntry(arg0->unk64);
        }
        outcome = GeometryAnnihilate(arg0);
    }
    return outcome;
#endif
}

int RpGeometryRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                             RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int offset = _rwPluginRegistryAddPlugin(&geometryTKList, arg0, arg1, arg2, arg3, arg4);
    return offset;
}

int RpGeometryRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2,
                                   RWCBStreamSize arg3)
{
    int offset = _rwPluginRegistryAddPluginStream(&geometryTKList, arg0, arg1, arg2, arg3);
    return offset;
}

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
RWbageometUnk00 *RpGeometryStreamRead(void *arg0)
{
    unsigned int stamp;
    RWbageometUnk05 rec;
    RWbamateriUnk01 surface;
    RWbageometUnk06 targetRec;
    RWbaerrUnk01 headErr;
    RWbaerrUnk01 listErr;
    RWbageometUnk00 *made;
    int set;
    int index;
    RWbageometUnk01 *target;

    if (RwStreamFindChunk(arg0, 1, 0, &stamp) == 0) {
        return 0;
    }
    if (!(stamp >= stkStreamOldest && stamp <= stkStreamNewest)) {
        headErr.unk00 = 2;
        headErr.unk04 = _rwerror(0x80000004);
        RwErrorSet(&headErr);
        return 0;
    }
    if (stamp < 0x34001) {
        if (0x10 != RwStreamRead(arg0, &rec, 0x10)) {
            return 0;
        }
        if (0xC != RwStreamRead(arg0, &surface, 0xC)) {
            return 0;
        }
#ifdef GW_PLATFORM_GCN
        RwMemNative32(&surface, 0xC);
#endif
    } else {
        if (0x10 != RwStreamRead(arg0, &rec, 0x10)) {
            return 0;
        }
    }
#ifdef GW_PLATFORM_GCN
    RwMemNative32(&rec, 0x10);
#endif
    made = RpGeometryCreate(rec.unk08, rec.unk04, rec.unk00);
    if (made == 0) {
        return 0;
    }
    if (rec.unk0C > 1) {
        if (RpGeometryAddMorphTargets(made, rec.unk0C - 1) < 0) {
            RpGeometryDestroy(made);
            return 0;
        }
    }
    if (!(made->unk08 & 0x1000000) && made->unk14 != 0) {
        if (rec.unk00 & 8) {
            unsigned int len;

            len = made->unk14 * 4;
            if (len != RwStreamRead(arg0, made->unk30, len)) {
                RpGeometryDestroy(made);
                return 0;
            }
        }
        if (made->unk1C > 0) {
            unsigned int len;

            len = made->unk14 * 8;
            for (set = 0; set < made->unk1C; set++) {
                if (RwStreamReadReal(arg0, made->unk34[set], len) == 0) {
                    RpGeometryDestroy(made);
                    return 0;
                }
            }
        }
        if (made->unk10 != 0) {
            RWbageometUnk03 *face;
            int left;
            unsigned int len;

            left = made->unk10;
            face = made->unk2C;
            len = left * 8;
            if (len != RwStreamRead(arg0, face, len)) {
                RpGeometryDestroy(made);
                return 0;
            }
#ifdef GW_PLATFORM_GCN
            RwMemNative32(face, len);
#endif
            while (left-- != 0) {
                unsigned int *words;
                unsigned short upper;
                unsigned short lower;

                words = (unsigned int *)face;
                upper = (unsigned short)(words[0] >> 16) & 0xFFFF;
                lower = (unsigned short)words[0] & 0xFFFF;
                face->unk00 = upper;
                face->unk02 = lower;
                upper = (unsigned short)(words[1] >> 16) & 0xFFFF;
                lower = (unsigned short)words[1] & 0xFFFF;
                face->unk04 = upper;
                face->unk06 = lower;
                face++;
            }
        }
    }
    for (index = 0; index < made->unk18; index++) {
        target = &made->unk5C[index];
        if (0x18 != RwStreamRead(arg0, &targetRec, 0x18)) {
            RpGeometryDestroy(made);
            return 0;
        }
#ifdef GW_PLATFORM_GCN
        RwMemNative32(&targetRec, 0x18);
#endif
        (void)(target->unk04 = targetRec.unk00, target);
        if (targetRec.unk10 != 0 && targetRec.unk14 != 0) {
            if (RwStreamReadReal(arg0, target->unk14, made->unk14 * 0x18) == 0) {
                RpGeometryDestroy(made);
                return 0;
            }
        } else {
            if (targetRec.unk10 != 0) {
                if (RwStreamReadReal(arg0, target->unk14, made->unk14 * 0xC) == 0) {
                    RpGeometryDestroy(made);
                    return 0;
                }
            }
            if (targetRec.unk14 != 0) {
                if (RwStreamReadReal(arg0, target->unk18, made->unk14 * 0xC) == 0) {
                    RpGeometryDestroy(made);
                    return 0;
                }
            }
        }
    }
    if (RwStreamFindChunk(arg0, 8, 0, &stamp) == 0) {
        return 0;
    }
    if (!(stamp >= stkStreamOldest && stamp <= stkStreamNewest)) {
        RpGeometryDestroy(made);
        listErr.unk00 = 2;
        listErr.unk04 = _rwerror(0x80000004);
        RwErrorSet(&listErr);
        return 0;
    }
    if (stamp < 0x34001) {
        _rpMaterialSetDefaultSurfaceProperties(&surface);
    }
    if (_rpMaterialListStreamRead(arg0, &made->unk20) == 0) {
        RpGeometryDestroy(made);
        return 0;
    }
    if (stamp < 0x34001) {
        _rpMaterialSetDefaultSurfaceProperties(0);
    }
    if (_rwPluginRegistryReadDataChunks(&geometryTKList, arg0, made) == 0) {
        RpGeometryDestroy(made);
        return 0;
    }
    if (RpGeometryUnlock(made) == 0) {
        RpGeometryDestroy(made);
        return 0;
    }
    return made;
}
#endif
