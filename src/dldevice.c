#include "gameware/dldevice.h"
#include "gameware/bacamera.h"
#include "gameware/baerr.h"
#include "gameware/bamatrix.h"
#include "gameware/baraster.h"
#include "gameware/dl2drend.h"
#include "gameware/dlbrkpt.h"
#include "gameware/dlconvrt.h"
#include "gameware/dlraster.h"
#include "gameware/dlrendst.h"
#include "gameware/dlsprite.h"
#include "gameware/dltexdic.h"
#include "gameware/dltextur.h"
#include "gameware/dltoken.h"
#include "gameware/imports.h"

static RWdldeviceUnk01 _RwGCFrameQueue[3];
static RWdldeviceUnk00 _RwGameCubeRenderModeObj;
RWbavectorUnk03 _RwDlInvCamLTM;

static RWdldeviceUnk03 _RwDlVideoModes[4] = {
    {0x280, 0x1E0, 0x18, 1, 0, 0},
    {0x280, 0x210, 0x18, 1, 0, 0},
    {0x280, 0x1E0, 0x18, 1, 0, 0},
    {0, 0, 0, 1, 0, 0},
};

static int _RwDlCopyClear = 0;
int _RwDlPixelFormat = 0;
int _RwDlCurPixelFormat = 0;
int _RwGameCubeVideoMode = 0;
int _RwDlFSAA = 0;
void *_RwDl_FIFO_XFB = 0;
unsigned char *_RwGCXFB1 = 0;
unsigned char *_RwGCXFB2 = 0;
unsigned char *_RwGCXFBCopy = 0;
unsigned char *_RwGCXFBDisp = 0;
static int _RwDlFrameCurrent = 0;
static int _RwDlFrameNew = 0;
static int _RwDlFrameTokenNew = 0;
static int _RwDlFrameTokenCurrent = 0;
static int _RwDlBreakPointEnabled = 0;
static int _RwDlFrameReadyOnToken = 0;
static int _RwDlFrameWait = 0;
static int _RwDlFrameGo = 0;
RWdldeviceUnk05 dgGGlobals;
RWdldeviceUnk00 *_RwDlRenderMode;
int _RwDlHalfHeight;
GXFifoObj *_RwDlDefaultFifoObj;
unsigned char *_RwDlDefaultFifo;
static unsigned short _RwDlFrameSwap[3];
static OSThreadQueue _RwDlWaitingDoneRender;

int _RwDlFSAATop = 1;
int _RwDlFifoSize = 0x40000;
static int _RwDlFirstFrame = 1;
static int _RwDlLatency = 3;
static unsigned char _RwDlRetraceCount = 1;
static unsigned char _RwDlRetraceMinCount = 1;

static void _rwDlBreakNext(void)
{
    static int swap = 0;
    int nextFrame = (_RwDlFrameCurrent + 1) % _RwDlLatency;

    if (nextFrame == _RwDlFrameNew) {
        MWY_GCN_RW_RestartFromGxBreakPtCurrent();
        _RwDlBreakPointEnabled = 0;
    } else {
        MWY_GCN_RW_ActivateGxBreakPt(_RwGCFrameQueue[nextFrame].unk04);
        MWY_GCN_RW_RestartFromGxBreakPtCurrent();
    }
    _RwDlFrameCurrent = nextFrame;
    OSWakeupThread(&_RwDlWaitingDoneRender);
    if (_RwDlFSAA == 0) {
        _RwDlFrameReadyOnToken = 1;
    } else if (swap == 1) {
        _RwDlFrameReadyOnToken = 1;
        swap = 0;
    } else {
        swap = 1;
    }
}

static void _rwDlBreakPtCallback(void)
{
    if (_RwGCFrameQueue[_RwDlFrameCurrent].unk00 != _RwGCXFBDisp) {
        _rwDlBreakNext();
    } else {
        _RwDlFrameWait = 1;
    }
}

static void _rwDlVIPreRetraceCallback(unsigned int arg0)
{
    short swapToken;
    void *nextFramebuffer;

    _RwDlRetraceCount++;
    swapToken = _RwDlFrameSwap[_RwDlFrameTokenCurrent];
    if (_RwDlFrameReadyOnToken != 1) {
        return;
    }
    if (_rwDlTokenQueryDone(swapToken) == 0) {
        return;
    }
    if (_RwDlRetraceCount < _RwDlRetraceMinCount) {
        return;
    }
    _RwDlRetraceCount = 0;
    if (_RwGCXFBDisp == _RwGCXFB1) {
        nextFramebuffer = _RwGCXFB2;
    } else {
        nextFramebuffer = _RwGCXFB1;
    }
    _RwGCXFBDisp = nextFramebuffer;
    VISetNextFrameBuffer(_RwGCXFBDisp);
    if (_RwDlFirstFrame != 0) {
        VISetBlack(0);
        _RwDlFirstFrame = 0;
    }
    VIFlush();
    _RwDlFrameTokenCurrent = (_RwDlFrameTokenCurrent + 1) % _RwDlLatency;
    _RwDlFrameReadyOnToken = 0;
    _RwDlFrameGo = 1;
}

static void _rwDlVIPostRetraceCallback(unsigned int arg0)
{
    if (_RwDlFrameWait && _RwDlFrameGo) {
        _rwDlBreakNext();
        _RwDlFrameWait = 0;
    }
    _RwDlFrameGo = 0;
}

static int _rwDlNullStandard(void *arg0, void *arg1, int arg2)
{
    return 0;
}

static int _rwDlDeviceSystemStandards(RWCBDeviceTableEntry *arg0, int arg1)
{
    RWdldeviceUnk02 standards[] = {
        {1, _rwDlCameraBeginUpdate},
        {0xA, _rwDlCameraEndUpdate},
        {0x15, _rwDlCameraClear},
        {0x14, _rwDlRasterShowRaster},
        {2, _rwDlRGBToPixel},
        {3, _rwDlPixelToRGB},
        {7, _rwDlRasterSetFromImage},
        {6, _rwDlImageGetFromRaster},
        {5, _rwDlRasterDestroy},
        {4, _rwDlRasterCreate},
        {9, _rwDlImageFindRasterFormat},
        {8, _rwDlTextureSetRaster},
        {0xF, _rwDlRasterLock},
        {0x10, _rwDlRasterUnlock},
        {0x17, _rwDlRasterLockPalette},
        {0x18, _rwDlRasterUnlockPalette},
        {0xE, _rwDlRasterClear},
        {0xD, _rwDlRasterClearRect},
        {0x11, _rwDlRasterRender},
        {0x12, _rwDlRasterRenderScaled},
        {0x13, _rwDlRasterRenderFast},
        {0xB, _rwDlSetRasterContext},
        {0xC, _rwDlRasterSubRaster},
        {0x19, (RWCBDeviceTableEntry)_rwDlNativeTextureGetSize},
        {0x1B, _rwDlNativeTextureWrite},
        {0x1A, _rwDlNativeTextureRead},
        {0x1C, (RWCBDeviceTableEntry)_rwDlRasterGetNumMipLevels},
    };
    int slot;
    RWdldeviceUnk02 *entry = standards;
    int i = sizeof(standards) / sizeof(standards[0]);

    for (slot = 0; slot < arg1; slot++) {
        arg0[slot] = _rwDlNullStandard;
    }
    while (i--) {
        if (standards[0].unk00 < arg1 && standards[0].unk00 >= 0) {
            arg0[standards[i].unk00] = standards[i].unk04;
        }
    }
    (void)entry;
    return 1;
}

static void _rwDlRenderModeSelect(RWdldeviceUnk00 *arg0, int arg1)
{
    int format;

    if (arg0 != 0) {
        _RwGameCubeRenderModeObj = *arg0;
        _RwDlRenderMode = &_RwGameCubeRenderModeObj;
        _RwGameCubeVideoMode = 0x2A;
        if (_RwDlRenderMode->unk19 != 0) {
            format = 2;
        } else {
            format = arg1;
        }
        _RwDlPixelFormat = format;
        _RwDlCurPixelFormat = _RwDlPixelFormat;
        _RwDlVideoModes[3].unk00 = _RwDlRenderMode->unk04;
        _RwDlVideoModes[3].unk04 = _RwDlRenderMode->unk06;
        switch (arg1) {
        case 0:
        case 1:
            _RwDlVideoModes[3].unk08 = 0x18;
            break;
        case 2:
            _RwDlVideoModes[3].unk08 = 0x10;
            break;
        default: {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(2, "Invalid pixel format");
            RwErrorSet(&err);
            break;
        }
        }
    } else {
        switch (VIGetTvFormat()) {
        case 0:
            _RwDlRenderMode = (RWdldeviceUnk00 *)&GXNtsc480IntDf;
            _RwGameCubeVideoMode = 0;
            break;
        case 1:
        case 5:
            _RwDlRenderMode = (RWdldeviceUnk00 *)&GXPal528IntDf;
            _RwGameCubeVideoMode = 1;
            break;
        case 2:
            _RwDlRenderMode = (RWdldeviceUnk00 *)&GXMpal480IntDf;
            _RwGameCubeVideoMode = 2;
            break;
        default: {
            RWbaerrUnk01 err;

            err.unk00 = 1;
            err.unk04 = _rwerror(2, "Invalid TV format");
            RwErrorSet(&err);
            break;
        }
        }
    }
}

static void _rwDlRenderModeInit(RWdldeviceUnk00 *arg0, int arg1)
{
    _RwDlFirstFrame = 1;
}

int _rwDeviceRegisterPlugin(void)
{
    _rwDlRasterPluginAttach();
    _rwDlTexturePluginAttach();
    return 1;
}

static int _rwDlSystem(int arg0, void *arg1, void *arg2, int arg3)
{
    static int gxInit = 0;

    switch (arg0) {
    case 7:
        if (arg3 < 1) {
            return 1;
        }
        return 0;
    case 5:
        *(int *)arg1 = 1;
        return 1;
    case 6: {
        RWdldeviceUnk03 *videoMode = arg1;

        if (arg3 < 1) {
            switch (_RwGameCubeVideoMode) {
            case 0:
                *videoMode = _RwDlVideoModes[0];
                break;
            case 1:
            case 5:
                *videoMode = _RwDlVideoModes[1];
                break;
            case 2:
                *videoMode = _RwDlVideoModes[2];
                break;
            case 0x2A:
                *videoMode = _RwDlVideoModes[3];
                break;
            }
            return 1;
        }
        return 0;
    }
    case 10:
        *(int *)arg1 = 0;
        return 1;
    case 8:
        return 1;
    case 4: {
        RWbadeviceUnk07 *device = arg1;

        *device = *_rwDeviceGetHandle();
        dgGGlobals.unk04 = arg2;
        return 1;
    }
    case 0: {
        RWdldeviceUnk04 **openInfo = arg2;
        RWdldeviceUnk04 *info = *openInfo;

        if (info != 0) {
            _rwDlRenderModeSelect(info->unk00, info->unk04);
            _RwDlFifoSize = info->unk08;
        } else {
            _rwDlRenderModeSelect(0, _RwDlPixelFormat);
        }
        if (_RwGCXFBDisp == 0) {
            int xfbSize =
                (unsigned short)((((unsigned short)_RwDlRenderMode->unk04) + 15) & ~15) * _RwDlRenderMode->unk08 * 2;

#if GW_RW_VERSION >= GW_RW_VERSION_3_6_0_3
            _RwDl_FIFO_XFB = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                                 ->unk00.unk00(_RwDlFifoSize + xfbSize * 2 + 0x1F, 0x40411);
#endif
#if GW_RW_VERSION < GW_RW_VERSION_3_6_0_3
            _RwDl_FIFO_XFB = ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])
                                 ->unk00.unk00(_RwDlFifoSize + xfbSize * 2 + 0x1F);
#endif
            _RwDlDefaultFifo = (unsigned char *)(((unsigned int)_RwDl_FIFO_XFB + 0x1F) & ~0x1F);
            DCInvalidateRange(_RwDlDefaultFifo, _RwDlFifoSize);
            _RwGCXFB1 = _RwDlDefaultFifo + _RwDlFifoSize;
            _RwGCXFB2 = _RwGCXFB1 + xfbSize;
            _RwGCXFBDisp = _RwGCXFB1;
            _RwGCXFBCopy = _RwGCXFB2;
        }
        return 1;
    }
    case 1:
        GXFlush();
        ((RWbadeviceUnk00 *)&RwEngineInstance[stkEngineMemory])->unk00.unk04(_RwDl_FIFO_XFB);
        _RwGCXFB1 = 0;
        _RwGCXFB2 = 0;
        _RwGCXFBDisp = 0;
        _RwGCXFBCopy = 0;
        _RwDlDefaultFifo = 0;
        _RwDl_FIFO_XFB = 0;
        return 1;
    case 2:
        if (gxInit == 0) {
            _RwDlDefaultFifoObj = GXInit(_RwDlDefaultFifo, _RwDlFifoSize);
            gxInit = 1;
        } else {
            GXFifoObj fifo;

            GXInitFifoBase(&fifo, _RwDlDefaultFifo, _RwDlFifoSize);
            GXSetCPUFifo(&fifo);
            GXSetGPFifo(&fifo);
            GXInitFifoBase(_RwDlDefaultFifoObj, _RwDlDefaultFifo, _RwDlFifoSize);
            GXSetCPUFifo(_RwDlDefaultFifoObj);
            GXSetGPFifo(_RwDlDefaultFifoObj);
        }
        while (_RwDlTokenLastSeen != GXReadDrawSync()) {
            GXSetDrawSync((unsigned short)_RwDlTokenLastSeen);
        }
        _rwDlRenderModeInit(_RwDlRenderMode, _RwDlPixelFormat);
        (void)(_RwDlRenderMode->unk00 & 1);
        GXSetDispCopyGamma(0);
        _RwDlRetraceCount = _RwDlRetraceMinCount;
        VISetPreRetraceCallback(_rwDlVIPreRetraceCallback);
        VISetPostRetraceCallback(_rwDlVIPostRetraceCallback);
        MWY_GCN_RW_SetGxBreakPtCallback(_rwDlBreakPtCallback);
        OSInitThreadQueue(&_RwDlWaitingDoneRender);
        return 1;
    case 17:
        _rwDlRenderStateOpen();
        return 1;
    case 18:
        _rwDlRenderStateClose();
        return 1;
    case 3:
        while (_RwDlFrameReadyOnToken == 1 || _RwDlFrameTokenNew != _RwDlFrameTokenCurrent) {
        }
        return 1;
    case 9:
        return 1;
    case 11:
        return _rwDlDeviceSystemStandards(arg1, arg3);
    case 19:
        *(int *)arg1 = 0x400;
        return 1;
    case 22:
        *(short *)arg1 = 3;
        return 1;
    default:
        return 0;
    }
}

int _rwDlCameraClear(void *arg0, void *arg1, int arg2)
{
    RWbarasterUnk00 *frame;
    RWbarasterUnk03 rect;

    if (_RwDlCopyClear == 0) {
        frame = ((RWbacameraUnk04 *)arg0)->unk60;
        if (_RwDlFSAA == 0) {
            rect.unk00 = frame->unk1C;
            rect.unk04 = frame->unk1E;
            rect.unk08 = frame->unk0C;
            rect.unk0C = frame->unk10;
        } else {
            rect.unk00 = frame->unk1C;
            rect.unk04 = frame->unk1E * 2;
            rect.unk08 = frame->unk0C;
            rect.unk0C = frame->unk10 * 2;
        }
        _rwDlRasterCamera_ZClearRect(frame, &rect, arg1, arg2);
    } else if (arg2 & 1) {
        GXSetCopyClear(*(GXColor *)arg1, 0xFFFFFF);
    }
    return 1;
}

int _rwDlCameraBeginUpdate(void *arg0, void *arg1, int arg2)
{
    static float projVector[7] = {0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f};
    struct OSThread *thread;
    RWbacameraUnk04 *camera;
    RWbarasterUnk00 *raster;
    RWdlrasterUnk00 *rasterExt;
    RWbavectorUnk03 matrix;
    RWbavectorUnk02 *right;
    RWbavectorUnk02 *up;
    RWbavectorUnk02 *at;
    RWbavectorUnk02 *pos;

    thread = GXSetCurrentGXThread();
    camera = arg1;
    dgGGlobals.unk00 = camera;
    right = &matrix.unk00;
    up = &matrix.unk10;
    at = &matrix.unk20;
    pos = &matrix.unk30;
    matrix.unk0C = 0;
    right->unk00 = 1.0f;
    right->unk04 = 0.0f;
    right->unk08 = 0.0f;
    up->unk00 = 0.0f;
    up->unk04 = 1.0f;
    up->unk08 = 0.0f;
    at->unk00 = -camera->unk78;
    at->unk04 = camera->unk7C;
    at->unk08 = 1.0f;
    pos->unk00 = camera->unk78;
    pos->unk04 = -camera->unk7C;
    pos->unk08 = 0.0f;
    _RwDlInvCamLTM.unk0C = 0x20003;
    RwMatrixInvert(&_RwDlInvCamLTM, RwFrameGetLTM(camera->unk00.unk04));
    RwMatrixTransform(&_RwDlInvCamLTM, &matrix, 2);
    projVector[1] = camera->unk70;
    projVector[3] = camera->unk74;
    if (camera->unk14 == 2) {
        projVector[0] = 1.0f;
        projVector[5] = -1.0f / (camera->unk84 - camera->unk80);
        projVector[6] = camera->unk84 * projVector[5];
    } else {
        projVector[0] = 0.0f;
        projVector[5] = -camera->unk80 / (camera->unk84 - camera->unk80);
        projVector[6] = camera->unk84 * projVector[5];
    }
    GXSetProjectionv(projVector);
    raster = camera->unk60;
    if (raster->unk20 & 5) {
        rasterExt = (RWdlrasterUnk00 *)((char *)raster->unk00 + _RwGameCubeRasterExtOffset);
        if (rasterExt->unk14 & 1) {
            if (_RwDlCurPixelFormat != 1) {
                GXSetPixelFmt(1, 0);
                _RwDlCurPixelFormat = 1;
            }
        } else if (_RwDlCurPixelFormat != 0) {
            GXSetPixelFmt(0, 0);
            _RwDlCurPixelFormat = 0;
        }
        GXSetViewport(raster->unk1C, raster->unk1E, raster->unk0C, raster->unk10, 0.0f, 1.0f);
        GXSetScissor(raster->unk1C, raster->unk1E, raster->unk0C, raster->unk10);
        GXSetScissorBoxOffset(0, 0);
    } else {
        if (_RwDlCurPixelFormat != _RwDlPixelFormat) {
            GXSetPixelFmt(_RwDlPixelFormat, 0);
            _RwDlCurPixelFormat = _RwDlPixelFormat;
        }
        if (_RwDlFSAA == 0) {
            if (_RwDlRenderMode->unk18 != 0) {
                GXSetViewportJitter(raster->unk1C, raster->unk1E, raster->unk0C, raster->unk10, 0.0f, 1.0f,
                                    VIGetNextField() ^ 1);
            } else {
                GXSetViewport(raster->unk1C, raster->unk1E, raster->unk0C, raster->unk10, 0.0f, 1.0f);
            }
            GXSetScissor(raster->unk1C, raster->unk1E, raster->unk0C, raster->unk10);
        } else {
            if (_RwDlRenderMode->unk18 != 0) {
                GXSetViewportJitter(raster->unk1C, raster->unk1E, raster->unk0C, raster->unk10, 0.0f, 1.0f,
                                    VIGetNextField() ^ 1);
            } else {
                GXSetViewport(raster->unk1C, raster->unk1E * 2, raster->unk0C, raster->unk10 * 2, 0.0f, 1.0f);
            }
            if (_RwDlFSAATop != 0) {
                if ((raster->unk1E + raster->unk10) * 2 <= _RwDlHalfHeight + 2) {
                    GXSetScissor(raster->unk1C, raster->unk1E * 2, _RwDlRenderMode->unk04, raster->unk10 * 2);
                } else if (raster->unk1E * 2 > _RwDlHalfHeight + 2) {
                    GXSetScissor(0, 0, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
                } else {
                    GXSetScissor(raster->unk1C, raster->unk1E * 2, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
                }
                GXSetScissorBoxOffset(0, 0);
            } else {
                if (raster->unk1E * 2 >= _RwDlHalfHeight - 2) {
                    GXSetScissor(raster->unk1C, raster->unk1E * 2, _RwDlRenderMode->unk04, raster->unk10 * 2);
                } else if ((raster->unk1E + raster->unk10) * 2 < _RwDlHalfHeight + 2) {
                    GXSetScissor(0, _RwDlHalfHeight - 2, _RwDlRenderMode->unk04, _RwDlHalfHeight + 2);
                } else {
                    GXSetScissor(raster->unk1C, _RwDlHalfHeight - 2, _RwDlRenderMode->unk04, raster->unk10 * 2);
                }
                GXSetScissorBoxOffset(0, _RwDlHalfHeight - 2);
            }
        }
    }
    return 1;
}

int _rwDlCameraEndUpdate(void *arg0, void *arg1, int arg2)
{
    dgGGlobals.unk00 = 0;
    return 1;
}

static inline void fn_frameQueueFull(void *arg0)
{
    *(int *)arg0 = (_RwDlFrameNew - _RwDlFrameCurrent == -1 ||
                    _RwDlLatency - 1 == _RwDlFrameNew - _RwDlFrameCurrent) ? 1 : 0;
}

int _rwDlRasterShowRaster(void *arg0, void *arg1, int arg2)
{
    void *readPtr;
    void *writePtr;
    int mustWait;
    int ints;

    ints = OSDisableInterrupts();
    fn_frameQueueFull(&mustWait);
    if (mustWait == 1) {
        OSSleepThread(&_RwDlWaitingDoneRender);
    }
    OSRestoreInterrupts(ints);
    if (_RwDlFSAA == 0) {
        GXFlush();
        GXGetFifoPtrs(GXGetCPUFifo(), &readPtr, &writePtr);
        ints = OSDisableInterrupts();
        _RwGCFrameQueue[_RwDlFrameNew].unk04 = writePtr;
        _RwGCFrameQueue[_RwDlFrameNew].unk00 = _RwGCXFBCopy;
        _RwDlFrameSwap[_RwDlFrameTokenNew] = (unsigned short)_RwDlTokenCurrent;
        _RwDlFrameNew = (_RwDlFrameNew + 1) % _RwDlLatency;
        _RwDlFrameTokenNew = (_RwDlFrameTokenNew + 1) % _RwDlLatency;
        if (_RwDlBreakPointEnabled == 0) {
            _RwDlBreakPointEnabled = 1;
            MWY_GCN_RW_InsertRwGxBreakPt(writePtr);
        } else {
            MWY_GCN_RW_NoteRwGxBreakPt(writePtr);
        }
        OSRestoreInterrupts(ints);
        GXCopyDisp(_RwGCXFBCopy, _RwDlCopyClear);
        GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
        _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % 0xE000;
        GXFlush();
        _RwGCXFBCopy = (_RwGCXFBCopy == _RwGCXFB1) ? _RwGCXFB2 : _RwGCXFB1;
    } else if (_RwDlFSAATop != 0) {
        GXFlush();
        GXGetFifoPtrs(GXGetCPUFifo(), &readPtr, &writePtr);
        ints = OSDisableInterrupts();
        _RwGCFrameQueue[_RwDlFrameNew].unk04 = writePtr;
        _RwGCFrameQueue[_RwDlFrameNew].unk00 = _RwGCXFBCopy;
        _RwDlFrameNew = (_RwDlFrameNew + 1) % _RwDlLatency;
        if (_RwDlBreakPointEnabled == 0) {
            _RwDlBreakPointEnabled = 1;
            MWY_GCN_RW_InsertRwGxBreakPt(writePtr);
        } else {
            MWY_GCN_RW_NoteRwGxBreakPt(writePtr);
        }
        OSRestoreInterrupts(ints);
        GXCopyDisp(_RwGCXFBCopy, _RwDlCopyClear);
        GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
        _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % 0xE000;
        GXFlush();
        _RwDlFSAATop = 0;
    } else {
        int offset;

        GXFlush();
        GXGetFifoPtrs(GXGetCPUFifo(), &readPtr, &writePtr);
        ints = OSDisableInterrupts();
        _RwGCFrameQueue[_RwDlFrameNew].unk04 = writePtr;
        _RwGCFrameQueue[_RwDlFrameNew].unk00 = _RwGCXFBCopy;
        _RwDlFrameSwap[_RwDlFrameTokenNew] = (unsigned short)_RwDlTokenCurrent;
        _RwDlFrameNew = (_RwDlFrameNew + 1) % _RwDlLatency;
        _RwDlFrameTokenNew = (_RwDlFrameTokenNew + 1) % _RwDlLatency;
        if (_RwDlBreakPointEnabled == 0) {
            _RwDlBreakPointEnabled = 1;
            MWY_GCN_RW_InsertRwGxBreakPt(writePtr);
        } else {
            MWY_GCN_RW_NoteRwGxBreakPt(writePtr);
        }
        OSRestoreInterrupts(ints);
        GXSetCopyClamp(2);
        GXSetDispCopySrc(0, 2, _RwDlRenderMode->unk04, _RwDlRenderMode->unk06 - 2);
        offset = ((((unsigned short)_RwDlRenderMode->unk04 + 15) & ~15) & 0xFFFF) * (_RwDlRenderMode->unk06 - 2) * 2;
        GXCopyDisp(_RwGCXFBCopy + offset, _RwDlCopyClear);
        GXSetDrawSync((unsigned short)_RwDlTokenCurrent);
        _RwDlTokenCurrent = (_RwDlTokenCurrent + 1) % 0xE000;
        GXSetCopyClamp(3);
        GXSetDispCopySrc(0, 0, _RwDlRenderMode->unk04, _RwDlRenderMode->unk06);
        GXFlush();
        _RwGCXFBCopy = (_RwGCXFBCopy == _RwGCXFB1) ? _RwGCXFB2 : _RwGCXFB1;
        _RwDlFSAATop = 1;
    }
    return 1;
}

RWbadeviceUnk07 *_rwDeviceGetHandle(void)
{
    static RWbadeviceUnk07 rwDlDriverDevice = {
        1.0f,
        _rwDlSystem,
        0,
        0.99999994f,
        _rwDlSetRenderState,
        _rwDlGetRenderState,
        _rwDlIm2DRenderLine,
        _rwDlIm2DRenderTriangle,
        _rwDlIm2DRenderPrimitive,
        _rwDlIm2DRenderIndexedPrimitive,
    };

    return &rwDlDriverDevice;
}

void _rwDlTransformSetup(RWbavectorUnk03 *arg0, int arg1)
{
    RWbavectorUnk03 product;
    RWbavectorUnk03 *view;
    Mtx posMtx;

    if (arg0 != 0) {
        product.unk0C = 0x20003;
        RwMatrixMultiply(&product, arg0, &_RwDlInvCamLTM);
        view = &product;
    } else {
        view = &_RwDlInvCamLTM;
    }

    posMtx[0][0] = -view->unk00.unk00;
    posMtx[0][1] = -view->unk10.unk00;
    posMtx[0][2] = -view->unk20.unk00;
    posMtx[0][3] = -view->unk30.unk00;
    posMtx[1][0] = view->unk00.unk04;
    posMtx[1][1] = view->unk10.unk04;
    posMtx[1][2] = view->unk20.unk04;
    posMtx[1][3] = view->unk30.unk04;
    posMtx[2][0] = -view->unk00.unk08;
    posMtx[2][1] = -view->unk10.unk08;
    posMtx[2][2] = -view->unk20.unk08;
    posMtx[2][3] = -view->unk30.unk08;

    GXLoadPosMtxImm(posMtx, 0);
    if (arg1 != 0) {
        GXLoadNrmMtxImm(posMtx, 0);
    }
    GXSetCurrentMtx(0);
}

void RwGameCubeCameraTextureFlush(RWbarasterUnk00 *arg0, int arg1)
{
    RWbarasterUnk00 *parent;
    RWdlrasterUnk00 *ext;
    int offset;

    parent = arg0->unk00;
    ext = (RWdlrasterUnk00 *)((char *)parent + _RwGameCubeRasterExtOffset);
    GXSetCopyFilter(0, 0, 0, 0);
    if (arg1 != 0) {
        GXSetTexCopySrc(arg0->unk1C * 2, arg0->unk1E * 2, arg0->unk0C * 2, arg0->unk10 * 2);
    } else {
        GXSetTexCopySrc(arg0->unk1C, arg0->unk1E, arg0->unk0C, arg0->unk10);
    }
    GXSetTexCopyDst(parent->unk0C, parent->unk10, ext->unk0C, arg1);
    switch (parent->unk14) {
    case 4:
        offset = (arg0->unk1C * 8 + (((parent->unk0C + 7) & ~7) * arg0->unk1E)) >> 1;
        break;
    case 8:
        offset = arg0->unk1C * 4 + ((parent->unk0C + 7) & ~7) * arg0->unk1E;
        break;
    case 16:
        offset = (arg0->unk1C * 4 + ((parent->unk0C + 3) & ~3) * arg0->unk1E) * 2;
        break;
    case 32:
        offset = (arg0->unk1C * 4 + ((parent->unk0C + 3) & ~3) * arg0->unk1E) * 4;
        break;
    case 24:
    default: {
        RWbaerrUnk01 err;

        err.unk00 = 1;
        err.unk04 = _rwerror(0x8000000C);
        RwErrorSet(&err);
        return;
    }
    }
    GXCopyTex(ext->unk1C + offset, _RwDlCopyClear);
    GXPixModeSync();
    GXSetCopyFilter(_RwDlRenderMode->unk19, _RwDlRenderMode->unk1A, 1, _RwDlRenderMode->unk32);
    if (ext->unk2C != 0) {
        GXInvalidateTexRegion(ext->unk2C);
    } else {
        GXInvalidateTexAll();
    }
}

void RwGameCubeGetXFBs(void **arg0, void **arg1)
{
    while (_RwDlFrameReadyOnToken == 1 || _RwDlFrameTokenNew != _RwDlFrameTokenCurrent) {
    }
    *arg0 = _RwGCXFBDisp;
    *arg1 = _RwGCXFBCopy;
}
