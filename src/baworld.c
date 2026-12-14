#include "gameware/baworld.h"
#include "gameware/baclump.h"
#include "gameware/babinwor.h"
#include "gameware/badevice.h"
#include "gameware/bageomet.h"
#include "gameware/balight.h"
#include "gameware/bamateri.h"
#include "gameware/bamatlst.h"
#include "gameware/bamemory.h"
#include "gameware/bamesh.h"
#include "gameware/bameshop.h"
#include "gameware/bapipe.h"
#include "gameware/bapipew.h"
#include "gameware/basector.h"
#include "gameware/baworobj.h"
#include "gameware/wrldpipe.h"
#include "gameware/imports.h"

static RWbamemoryUnk00 _rpWorldListFreeList;
RWbatkregUnk00 worldTKList = {sizeof(RWbaworldUnk00), sizeof(RWbaworldUnk00)};
static RWbaworldUnk06 worldModule;

static RWbasectorUnk01 *WorldFindSector(RWbasectorUnk01 *arg0, void *arg1)
{
    RWbaworldUnk05 *search = arg1;

    if (search->unk00 == arg0) {
        search->unk04 = 1;
        return 0;
    }
    return arg0;
}

static RWbaworldUnk00 *WorldBuildMeshAtomicSector(RWbaworldUnk00 *arg0, RWbameshUnk03 *arg1, RWbasectorUnk01 *arg2,
                                                  RWbamateriUnk00 **arg3)
{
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
    int tri;
    unsigned short texUsed = 0;
    unsigned short rasUsed = 0;
    unsigned short pipeUsed = 0;
    unsigned int count;

    count = arg0->unk10.unk04;
    if (count != 0) {
        texs = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(count * 4, 0x10006);
        rasters = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(count * 4, 0x10507);
        pipes = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(count * 4, 0x10507);
        for (tri = 0; tri < arg2->unk84; tri++) {
            pipe = 0;
            tex = 0;
            ras = 0;
            face = &arg2->unk04[tri];
            faceMat = arg3[face->unk06];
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
            _rpBuildMeshAddTriangle(arg1, faceMat, face->unk00, face->unk02, face->unk04, face->unk06, texAt, rasAt,
                                    pipeAt);
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(texs);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(rasters);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(pipes);
    }
    if (arg0->unk08 & 1) {
        mesh = _rpMeshOptimise(arg1, 1);
    } else {
        mesh = _rpMeshOptimise(arg1, 0);
    }
    if (mesh != 0) {
        arg2->unk78 = mesh;
    } else {
        _rpBuildMeshDestroy(arg1);
        return 0;
    }
    return arg0;
}

void _rpWorldSectorDeinstanceAll(RWbaworldUnk02 *arg0)
{
    RWbasectorUnk01 *sector;
    RWbaframeUnk01 *link;
    RWbaworldUnk02 *plane;
    RWbaframeUnk01 *end;

    switch (arg0->unk00) {
    case -1:
        sector = (RWbasectorUnk01 *)arg0;
        if (sector->unk34 != 0) {
            RwResourcesFreeResEntry(sector->unk34);
        }
        link = sector->unk38.unk00;
        end = &sector->unk38;
        while (link != end) {
            RWbaworobjUnk04 *tie = (RWbaworobjUnk04 *)link;

            link = link->unk00;
            _rpTieDestroy(tie);
        }
        link = sector->unk40.unk00;
        end = &sector->unk40;
        while (link != end) {
            RWbaworobjUnk04 *lightTie = (RWbaworobjUnk04 *)link;

            link = link->unk00;
            _rpLightTieDestroy(lightTie);
        }
        _rwPluginRegistryDeInitObject(&sectorTKList, sector);
        if (sector->unk78 != 0) {
            _rpMeshDestroy(sector->unk78);
            sector->unk78 = 0;
        }
        break;
    case -2:
        break;
    default:
        plane = arg0;
        if (plane->unk08 != 0) {
            _rpWorldSectorDeinstanceAll(plane->unk08);
        }
        if (plane->unk0C != 0) {
            _rpWorldSectorDeinstanceAll(plane->unk0C);
        }
        break;
    }
}

void _rpWorldSectorDestroyRecurse(RWbaworldUnk02 *arg0)
{
    RWbasectorUnk01 *atomicSector;
    RWbaworldUnk02 *plane;
    RWbaframeUnk01 *cur;
    int i;
    RWbaframeUnk01 *head;

    switch (arg0->unk00) {
    case -1:
        atomicSector = (RWbasectorUnk01 *)arg0;
        if (atomicSector->unk34 != 0) {
            RwResourcesFreeResEntry(atomicSector->unk34);
        }
        cur = atomicSector->unk38.unk00;
        head = &atomicSector->unk38;
        while (cur != head) {
            RWbaworobjUnk04 *tie = (RWbaworobjUnk04 *)cur;

            cur = cur->unk00;
            _rpTieDestroy(tie);
        }
        cur = atomicSector->unk40.unk00;
        head = &atomicSector->unk40;
        while (cur != head) {
            RWbaworobjUnk04 *lightTie = (RWbaworobjUnk04 *)cur;

            cur = cur->unk00;
            _rpLightTieDestroy(lightTie);
        }
        _rwPluginRegistryDeInitObject(&sectorTKList, atomicSector);
        if (atomicSector->unk08 != 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(atomicSector->unk08);
            atomicSector->unk08 = 0;
        }
        if (atomicSector->unk0C != 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(atomicSector->unk0C);
            atomicSector->unk0C = 0;
        }
        if (atomicSector->unk30 != 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(atomicSector->unk30);
            atomicSector->unk30 = 0;
        }
        if (atomicSector->unk04 != 0) {
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(atomicSector->unk04);
            atomicSector->unk04 = 0;
        }
        for (i = 0; i < 8; i++) {
            if (atomicSector->unk10[i] != 0) {
                ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(atomicSector->unk10[i]);
                atomicSector->unk10[i] = 0;
            }
        }
        if (atomicSector->unk78 != 0) {
            _rpMeshDestroy(atomicSector->unk78);
            atomicSector->unk78 = 0;
        }
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(atomicSector);
        break;
    case -2:
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
        break;
    default:
        plane = arg0;
        if (plane->unk08 != 0) {
            _rpWorldSectorDestroyRecurse(plane->unk08);
        }
        plane->unk08 = 0;
        if (plane->unk0C != 0) {
            _rpWorldSectorDestroyRecurse(plane->unk0C);
        }
        plane->unk0C = 0;
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(plane);
        break;
    }
}

static void *WorldClose(void *arg0, int arg1, int arg2)
{
    if (((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk00 != 0) {
        RwFreeListDestroy(((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk00);
        ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk00 = 0;
    }
    _rpWorldPipelineClose();
    worldModule.unk04--;
    return arg0;
}

static void *WorldOpen(void *arg0, int arg1, int arg2)
{
    worldModule.unk00 = arg1;
    if (_rpWorldPipelineOpen() == 0) {
        return 0;
    }
    ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk00 =
        RwFreeListCreateAndPreallocateSpace(16, 8, 4, 1, &_rpWorldListFreeList, 0x4000b);
    if (((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk00 == 0) {
        return 0;
    }
    (void)(((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04.unk00 =
               &((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04,
           ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04.unk04 =
               &((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04);
    worldModule.unk04 += 1;
    return arg0;
}

RWbasectorUnk01 *_rpSectorDefaultRenderCallBack(RWbasectorUnk01 *arg0)
{
    RWp2coreUnk01 *pipe;

    pipe = 0;
    if (arg0->unk84 == 0) {
        return arg0;
    }
    if (arg0->renderPipe != 0) {
        pipe = arg0->renderPipe;
    } else if (((RWbadeviceUnk05 *)RwEngineInstance)->unk04->renderPipe != 0) {
        pipe = ((RWbadeviceUnk05 *)RwEngineInstance)->unk04->renderPipe;
    } else {
        pipe = ((RWp2coreUnk00 *)&RwEngineInstance[_rxPipelineGlobalsOffset])->unk40;
    }
    if (RxPipelineExecute(pipe, arg0, 1) != 0) {
        return arg0;
    }
    return 0;
}

void _rpWorldRegisterWorld(RWbaworldUnk00 *arg0, int arg1)
{
    RWbaworldUnk03 *entry;
    RWbaframeUnk01 *link;

    entry = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk10(
        ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk00, 0x40507);
    if (entry != 0) {
        entry->unk00 = arg0;
        entry->unk04 = arg1;
        entry->unk08.unk00 = ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04.unk00;
        entry->unk08.unk04 = &((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04;
        ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04.unk00->unk04 = &entry->unk08;
        link = &entry->unk08;
        ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04.unk00 = link;
    }
}

void _rpWorldUnregisterWorld(RWbaworldUnk00 *arg0)
{
    RWbaframeUnk01 *link = ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04.unk00;
    RWbaframeUnk01 *tail = &((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04;

    for (; link != tail; link = link->unk00) {
        RWbaworldUnk03 *entry = (RWbaworldUnk03 *)((char *)link - 8);

        if (entry->unk00 == arg0) {
            RWbaframeUnk01 *prev;

            entry->unk08.unk04->unk00 = entry->unk08.unk00;
            prev = entry->unk08.unk04;
            entry->unk08.unk00->unk04 = prev;
            ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk14(
                ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk00, entry);
            break;
        }
    }
}

RWbaworldUnk00 *RpWorldLock(RWbaworldUnk00 *arg0)
{
    RWbaworldUnk02 *node;
    RWbaworldUnk02 *pending[64];
    int depth = 0;

    node = arg0->unk1C;
    if (node == 0) {
        return 0;
    }
    do {
        if (node->unk00 < 0) {
            RWbasectorUnk01 *leaf = (RWbasectorUnk01 *)node;

            if (leaf->unk78 != 0) {
                _rpMeshDestroy(leaf->unk78);
                leaf->unk78 = 0;
            }
            node = pending[depth--];
        } else {
            RWbaworldUnk02 *plane = node;

            node = plane->unk08;
            pending[++depth] = plane->unk0C;
        }
    } while (depth >= 0);
    return arg0;
}

RWbaworldUnk00 *RpWorldUnlock(RWbaworldUnk00 *arg0)
{
    RWbaworldUnk02 *stack[64];
    int top = 0;
    RWbaworldUnk02 *node;
    RWbaworldUnk02 *plane;
    RWbasectorUnk01 *leaf;
    RWbamateriUnk00 **materials;
    RWbameshUnk03 *mesh;

    node = arg0->unk1C;
    if (node == 0) {
        return 0;
    }
    do {
        if (node->unk00 < 0) {
            leaf = (RWbasectorUnk01 *)node;
            materials = arg0->unk10.unk00 + leaf->unk80;
            if (leaf->unk78 == 0) {
                mesh = _rpBuildMeshCreate(leaf->unk84);
                if (mesh != 0) {
                    arg0 = WorldBuildMeshAtomicSector(arg0, mesh, leaf, materials);
                    if (arg0 == 0) {
                        return 0;
                    }
                } else {
                    return 0;
                }
            }
            node = stack[top--];
        } else {
            plane = node;
            node = plane->unk08;
            stack[++top] = plane->unk0C;
        }
    } while (top >= 0);
    return arg0;
}

RWbaworldUnk00 *RpWorldSectorGetWorld(RWbasectorUnk01 *arg0)
{
    RWbaframeUnk01 *link;
    RWbaframeUnk01 *end;
    RWbaworldUnk05 search;
    RWbaworldUnk03 *entry;
    char *worldEnd;

    link = ((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04.unk00;
    end = &((RWbaworldUnk04 *)&RwEngineInstance[worldModule.unk00])->unk04;
    for (; link != end; link = link->unk00) {
        entry = (RWbaworldUnk03 *)((char *)link - 8);
        if (entry->unk00->unk00[3] & 1) {
            if ((char *)arg0 >= (char *)entry->unk00) {
                worldEnd = (char *)entry->unk00 + entry->unk04;
                if ((char *)arg0 < worldEnd) {
                    return entry->unk00;
                }
            }
        } else {
            search.unk00 = arg0;
            search.unk04 = 0;
            RpWorldForAllWorldSectors(entry->unk00, WorldFindSector, &search);
            if (search.unk04 != 0) {
                return entry->unk00;
            }
        }
    }
    return 0;
}

int RpWorldDestroy(RWbaworldUnk00 *arg0)
{
    _rpWorldUnregisterWorld(arg0);
    RpWorldLock(arg0);
    _rpMaterialListDeinitialize(&arg0->unk10);
    if (arg0->unk00[3] & 1) {
        if (arg0->unk1C != 0) {
            _rpWorldSectorDeinstanceAll(arg0->unk1C);
        }
        _rwPluginRegistryDeInitObject(&worldTKList, arg0);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
    } else {
        if (arg0->unk1C != 0) {
            _rpWorldSectorDestroyRecurse(arg0->unk1C);
        }
        _rwPluginRegistryDeInitObject(&worldTKList, arg0);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(arg0);
    }
    return 1;
}

void RpWorldSetSectorRenderCallBack(RWbaworldUnk00 *arg0, RWCBRpSectorDefaultRenderCallBack arg1)
{
    if (arg1 == 0) {
        arg1 = _rpSectorDefaultRenderCallBack;
    }
    arg0->unk68 = arg1;
}

RWbaworldUnk00 *RpWorldCreate(RWbaworldUnk01 *arg0)
{
    RWbaworldUnk00 *world;
    RWbasectorUnk01 *sector;
    RWbaerrUnk01 worldErr;
    RWbaerrUnk01 sectorErr;

    world = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(worldTKList.unk00, 0x3000B);
    if (world == 0) {
        worldErr.unk00 = 2;
        worldErr.unk04 = _rwerror(0x80000013, worldTKList.unk00);
        RwErrorSet(&worldErr);
        return 0;
    }
    world->unk00[0] = 7;
    world->unk00[1] = 0;
    world->unk00[2] = 0;
    world->unk00[3] = 0;
    world->unk04 = 0;
    _rpMaterialListInitialize(&world->unk10);
    (void)(world->unk0C = 2, world);
    (void)(world->unk08 = 0, world);
    sector = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk00(sectorTKList.unk00, 0x3000B);
    if (sector == 0) {
        sectorErr.unk00 = 2;
        sectorErr.unk04 = _rwerror(0x80000013, 4);
        RwErrorSet(&sectorErr);
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(world);
        return 0;
    }
    sector->unk00 = -1;
    sector->unk34 = 0;
    sector->unk78 = 0;
    (void)(sector->unk38.unk00 = &sector->unk38, sector->unk38.unk04 = &sector->unk38);
    (void)(sector->unk40.unk00 = &sector->unk40, sector->unk40.unk04 = &sector->unk40);
    sector->unk82 = 0;
    sector->unk84 = 0;
    sector->unk08 = 0;
    sector->unk04 = 0;
    sector->unk0C = 0;
    memset(sector->unk10, 0, 0x20);
    sector->unk30 = 0;
    sector->unk54 = arg0->unk0C;
    sector->unk48 = arg0->unk00;
    sector->unk6C = arg0->unk0C;
    sector->unk60 = arg0->unk00;
    sector->renderPipe = 0;
    world->unk1C = (RWbaworldUnk02 *)sector;
    world->unk20 = 0;
    world->unk44.unk00 = world->unk44.unk04 = world->unk44.unk08 = 0.0f;
    world->unk50.unk0C = arg0->unk0C;
    world->unk50.unk00 = arg0->unk00;
    (void)(world->unk2C.unk00 = &world->unk2C, world->unk2C.unk04 = &world->unk2C);
    world->unk24 = 0;
    world->unk28 = &world->unk2C;
    (void)(world->unk34.unk00 = &world->unk34, world->unk34.unk04 = &world->unk34);
    (void)(world->unk3C.unk00 = &world->unk3C, world->unk3C.unk04 = &world->unk3C);
    RpWorldSetSectorRenderCallBack(world, 0);
    world->renderPipe = 0;
    _rpWorldRegisterWorld(world, worldTKList.unk00);
    _rwPluginRegistryInitObject(&worldTKList, world);
    _rwPluginRegistryInitObject(&sectorTKList, sector);
    if (RpWorldUnlock(world) == 0) {
        RpWorldDestroy(world);
        return 0;
    }
    return world;
}

RWbaworldUnk00 *RpWorldForAllLights(RWbaworldUnk00 *arg0, RWCBWorldLight arg1, void *arg2)
{
    RWbaframeUnk01 *node;
    RWbaframeUnk01 *head;
    RWbaframeUnk01 *after;
    RWbalightUnk03 *globalLight;
    RWbalightUnk03 *localLight;

    if (arg0->unk3C.unk00 != &arg0->unk3C) {
        node = arg0->unk3C.unk00;
        head = &arg0->unk3C;
        for (; head != node; node = after) {
            globalLight = (RWbalightUnk03 *)((char *)node - GW_OFFSETOF(RWbalightUnk03, unk34));
            after = node->unk00;
            if (arg1(globalLight, arg2) == 0) {
                return arg0;
            }
        }
    }
    if (arg0->unk34.unk00 != &arg0->unk34) {
        node = arg0->unk34.unk00;
        head = &arg0->unk34;
        for (; head != node; node = after) {
            localLight = (RWbalightUnk03 *)((char *)node - GW_OFFSETOF(RWbalightUnk03, unk34));
            after = node->unk00;
            if (arg1(localLight, arg2) == 0) {
                return arg0;
            }
        }
    }
    return arg0;
}

RWbaworldUnk00 *RpWorldForAllWorldSectors(RWbaworldUnk00 *arg0, RWCBWorldFindSector arg1, void *arg2)
{
    RWbaworldUnk02 *pending[64];
    int top = 0;
    RWbaworldUnk02 *split;
    RWbaworldUnk02 *node = arg0->unk1C;

    do {
        if (node->unk00 < 0) {
            if (arg1((RWbasectorUnk01 *)node, arg2) == 0) {
                return arg0;
            }
            node = pending[top--];
        } else {
            split = node;
            node = split->unk08;
            pending[++top] = split->unk0C;
        }
    } while (top >= 0);

    return arg0;
}

int RpWorldRegisterPlugin(int arg0, unsigned int arg1, RWCBPluginDefaultConstructor arg2,
                          RWCBPluginDefaultDestructor arg3, RWCBPluginDefaultCopy arg4)
{
    int offset = _rwPluginRegistryAddPlugin(&worldTKList, arg0, arg1, arg2, arg3, arg4);
    return offset;
}

int RpWorldRegisterPluginStream(unsigned int arg0, RWCBStreamRead arg1, RWCBStreamWrite arg2, RWCBStreamSize arg3)
{
    return 0;
}

int RpWorldPluginAttach(void)
{
    int failed = 0;

    failed |= RwEngineRegisterPlugin(4, 0x501, _rpMaterialOpen, _rpMaterialClose);
    failed |= RwEngineRegisterPlugin(0x30, 0x502, _rpMeshOpen, _rpMeshClose);
    failed |= RwEngineRegisterPlugin(4, 0x503, _rpGeometryOpen, _rpGeometryClose);
    failed |= RwEngineRegisterPlugin(8, 0x504, _rpClumpOpen, _rpClumpClose);
    failed |= RwEngineRegisterPlugin(4, 0x505, _rpLightOpen, _rpLightClose);
    failed |= RwEngineRegisterPlugin(0, 0x50a, _rpSectorOpen, _rpSectorClose);
    failed |= RwEngineRegisterPlugin(0xc, 0x507, WorldOpen, WorldClose);
    failed |= RwEngineRegisterPlugin(0, 0x50b, _rpBinaryWorldOpen, _rpBinaryWorldClose);

    if (failed < 0) {
        return 0;
    }
    if (_rpWorldObjRegisterExtensions() == 0) {
        return 0;
    }
    if (_rpClumpRegisterExtensions() == 0) {
        return 0;
    }
    if (_rxWorldDevicePluginAttach() == 0) {
        return 0;
    }
    return 1;
}
