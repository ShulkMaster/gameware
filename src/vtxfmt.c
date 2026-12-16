#include "gameware/vtxfmt.h"
#include "gameware/badevice.h"
#include "gameware/baworld.h"
#include "gameware/vbuffer.h"
#include "gameware/imports.h"

static RWbatkregUnk02 _RpVtxFmtModule;
static RWvtxfmtUnk00 _RpDlVtxFmtDefault;
int _rpDlWorldVtxFmtOffset;
int _rpDlGeomVtxFmtOffset;

void _rwDlVtxFmtSetup(RWvtxfmtUnk00 *arg0, RWgcpipeUnk00 *arg1)
{
    unsigned int used;
    RWvbufferUnk01 *buffer;
    int channel;
    int hasAlpha;

    used = 0;
    if (arg0 == 0) {
        arg0 = &_RpDlVtxFmtDefault;
    }
    buffer = (RWvbufferUnk01 *)(arg1->unk00 + 1);
    GXClearVtxDesc();
    GXSetVtxDesc(9, buffer->unk0C[used].unk06);
    GXSetVtxAttrFmt(0, 9, 1, arg0->unk00, arg0->unk0C);
    GXSetArray(9, buffer->unk0C[used].unk00, buffer->unk0C[used].unk05);
    used += 1;
    if ((arg1->unk08 & 0x10) != 0) {
        if (arg0->unk0D != 0) {
            GXSetVtxDesc(25, buffer->unk0C[used].unk06);
            GXSetVtxAttrFmt(0, 25, 1, arg0->unk01, 0);
            GXSetArray(25, buffer->unk0C[used].unk00, buffer->unk0C[used].unk05);
            used += 1;
        } else {
            GXSetVtxDesc(10, buffer->unk0C[used].unk06);
            GXSetVtxAttrFmt(0, 10, 0, arg0->unk01, 0);
            GXSetArray(10, buffer->unk0C[used].unk00, buffer->unk0C[used].unk05);
            used += 1;
        }
    }
    if ((arg1->unk08 & 8) != 0) {
        GXSetVtxDesc(11, buffer->unk0C[used].unk06);
        if (arg0->unk0A > 2) {
            hasAlpha = 1;
        } else {
            hasAlpha = 0;
        }
        GXSetVtxAttrFmt(0, 11, hasAlpha, arg0->unk0A, 0);
        GXSetArray(11, buffer->unk0C[used].unk00, buffer->unk0C[used].unk05);
        used += 1;
    }
    if ((arg1->unk08 & 0x84) != 0) {
        channel = 13;
        while (used < buffer->unk08) {
            GXSetVtxDesc(channel, buffer->unk0C[used].unk06);
            GXSetVtxAttrFmt(0, channel, 1, arg0->unk02[channel - 13], arg0->unk0E[channel - 13]);
            GXSetArray(channel, buffer->unk0C[used].unk00, buffer->unk0C[used].unk05);
            used += 1;
            channel += 1;
        }
    }
}

RWvtxfmtUnk00 *_rpGameCubeVtxFmtGetDefault(void)
{
    return &_RpDlVtxFmtDefault;
}

static void *_rxDlVertexFmtConst(void *arg0, int arg1, int arg2)
{
    ((RWvtxfmtUnk01 *)((unsigned char *)arg0 + arg1))->unk00 = 0;
    return arg0;
}

static void *_rxDlVertexFmtDest(void *arg0, int arg1, int arg2)
{
    RWvtxfmtUnk01 *ext;

    ext = (RWvtxfmtUnk01 *)((unsigned char *)arg0 + arg1);
    if (ext->unk00 != 0) {
        RpGameCubeVtxFmtDestroy(ext->unk00);
    }
    return arg0;
}

static void *_rpDlVtxFmtOpen(void *arg0, int arg1, int arg2)
{
    _RpVtxFmtModule.unk04 += 1;
    if (_RpVtxFmtModule.unk04 == 1) {
        RpGameCubeVtxFmtInit(&_RpDlVtxFmtDefault);
    }
    return arg0;
}

static void *_rpDlVtxFmtClose(void *arg0, int arg1, int arg2)
{
    _RpVtxFmtModule.unk04 -= 1;
    return arg0;
}

int _rpDlVtxFmtPluginAttach(void)
{
    int registered = RwEngineRegisterPlugin(0, 0x511, _rpDlVtxFmtOpen, _rpDlVtxFmtClose);

    if (registered < 0) {
        return 0;
    }
    _rpDlGeomVtxFmtOffset = RpGeometryRegisterPlugin(sizeof(RWvtxfmtUnk01), 0x511, _rxDlVertexFmtConst, _rxDlVertexFmtDest, 0);
    if (_rpDlGeomVtxFmtOffset < 0) {
        return 0;
    }
    _rpDlWorldVtxFmtOffset = RpWorldRegisterPlugin(sizeof(RWvtxfmtUnk01), 0x511, _rxDlVertexFmtConst, _rxDlVertexFmtDest, 0);
    if (_rpDlWorldVtxFmtOffset < 0) {
        return 0;
    }
    return 1;
}

void RpGameCubeVtxFmtSetPosition(RWvtxfmtUnk00 *arg0, int arg1, unsigned char arg2)
{
    arg0->unk00 = arg1;
    arg0->unk0C = arg2;
}

void RpGameCubeVtxFmtSetNormal(RWvtxfmtUnk00 *arg0, int arg1, int arg2)
{
    arg0->unk01 = arg1;
    arg0->unk0D = arg2;
}

void RpGameCubeVtxFmtSetTexCoord(RWvtxfmtUnk00 *arg0, int arg1, int arg2, unsigned char arg3)
{
    arg0->unk02[arg1 - 1] = arg2;
    arg0->unk0E[arg1 - 1] = arg3;
}

void RpGameCubeVtxFmtInit(RWvtxfmtUnk00 *arg0)
{
    int set;

    arg0->unk00 = 4;
    arg0->unk01 = 4;
    set = 0;
    while (set < 8) {
        arg0->unk02[set] = 4;
        set += 1;
    }
    arg0->unk0A = 5;
    arg0->unk0B = 1;
    arg0->unk0C = 0;
    set = 0;
    while (set < 8) {
        arg0->unk0E[set] = 0;
        set += 1;
    }
    arg0->unk0D = 0;
    arg0->unk16 = 1;
}

RWvtxfmtUnk00 *RpGameCubeVtxFmtCreate(void)
{
    RWvtxfmtUnk00 *made = ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk00(sizeof(RWvtxfmtUnk00), 0x3050D);

    RpGameCubeVtxFmtInit(made);
    return made;
}

void RpGameCubeVtxFmtDestroy(RWvtxfmtUnk00 *arg0)
{
    if (arg0->unk16 == 1) {
        ((RWbadeviceUnk05 *)RwEngineInstance)->unk134.unk00.unk04(arg0);
    } else {
        arg0->unk16 -= 1;
    }
}

void RpGameCubeGeometrySetVtxFmt(RWbageometUnk00 *arg0, RWvtxfmtUnk00 *arg1)
{
    RWvtxfmtUnk01 *ext;

    ext = (RWvtxfmtUnk01 *)((unsigned char *)arg0 + _rpDlGeomVtxFmtOffset);
    if (ext->unk00 != 0) {
        RpGameCubeVtxFmtDestroy(ext->unk00);
    }
    ext->unk00 = arg1;
    ext->unk00->unk16 += 1;
}
