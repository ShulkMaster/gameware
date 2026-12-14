#ifndef GAMEWARE_IMPORTS_H
#define GAMEWARE_IMPORTS_H

#ifdef GW_IMPORTS_HEADER
#include GW_IMPORTS_HEADER
#endif

#ifndef GW_IMPORTS_HEADER
#include "gameware/version.h"
#include "gameware/baerr.h"
#include "gameware/bamateri.h"
#include "gameware/batextur.h"

void *memset(void *arg0, int arg1, unsigned int arg2);
void *memcpy(void *arg0, const void *arg1, unsigned int arg2);
void *malloc(unsigned int arg0);
void free(void *arg0);
void *realloc(void *arg0, unsigned int arg1);
void *calloc(unsigned int arg0, unsigned int arg1);
void qsort(void *arg0, unsigned int arg1, unsigned int arg2, int (*arg3)(const void *, const void *));

int sprintf(char *arg0, const char *arg1, ...);
int vsprintf(char *arg0, const char *arg1, void *arg2);
int sscanf(const char *arg0, const char *arg1, ...);
char *strcpy(char *arg0, const char *arg1);
char *strncpy(char *arg0, const char *arg1, unsigned int arg2);
char *strcat(char *arg0, const char *arg1);
char *strncat(char *arg0, const char *arg1, unsigned int arg2);
char *strstr(const char *arg0, const char *arg1);
int strcmp(const char *arg0, const char *arg1);
int strncmp(const char *arg0, const char *arg1, unsigned int arg2);
unsigned int strlen(const char *arg0);
char *strtok(char *arg0, const char *arg1);

float sqrtf(float arg0);
float sinf(float arg0);
float cosf(float arg0);
float powf(float arg0, float arg1);
float fmodf(float arg0, float arg1);
double sin(double arg0);
double cos(double arg0);

void *__va_arg(RWbaerrUnk02 *arg0, int arg1);

#ifdef GW_PLATFORM_GCN
extern unsigned char *ImagePixels;
#endif

#ifdef GW_PLATFORM_PS2
extern unsigned char ImagePixels[];
#endif

int OSDisableInterrupts(void);
int OSRestoreInterrupts(int arg0);
void DCFlushRange(void *arg0, unsigned int arg1);
void DCInvalidateRange(void *arg0, unsigned int arg1);

typedef struct OSThreadQueue {
    struct OSThread *head;
    struct OSThread *tail;
} OSThreadQueue;

void OSInitThreadQueue(OSThreadQueue *arg0);
void OSSleepThread(OSThreadQueue *arg0);
void OSWakeupThread(OSThreadQueue *arg0);

typedef void (*VIRetraceCallback)(unsigned int arg0);

unsigned int VIGetTvFormat(void);
void VISetNextFrameBuffer(void *arg0);
void VISetBlack(int arg0);
void VIFlush(void);
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback arg0);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback arg0);

typedef struct GXRenderModeObj GXRenderModeObj;

extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXMpal480IntDf;

void SetupAtomicSpecularity(void *arg0);
void ProcessSpecularity(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1, RWbatexturUnk00 *arg2, int arg3);
void CleanupSpecularity(RWbamateriUnk00 *arg0, RWbatexturUnk00 *arg1, RWbatexturUnk00 *arg2);

typedef float Mtx[3][4];

typedef unsigned char GXBool;

typedef struct GXColor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} GXColor;

typedef struct GXLightObj {
    unsigned char data[0x40];
} GXLightObj;

typedef struct GXFifoObj {
    unsigned char pad[0x80];
} GXFifoObj;

typedef struct GXTexObj {
    unsigned char data[0x20];
} GXTexObj;

typedef struct GXTlutObj {
    unsigned char data[0xC];
} GXTlutObj;

typedef struct GXTexRegion GXTexRegion;

typedef int GXTexMapID;

typedef enum GXSpotFn {
    GX_SP_OFF = 0,
    GX_SP_FLAT,
    GX_SP_COS,
    GX_SP_COS2,
    GX_SP_SHARP,
    GX_SP_RING1,
    GX_SP_RING2
} GXSpotFn;

typedef enum GXDistAttnFn {
    GX_DA_OFF = 0,
    GX_DA_GENTLE,
    GX_DA_MEDIUM,
    GX_DA_STEEP
} GXDistAttnFn;

typedef int GXVtxFmt;

typedef int GXAttr;
enum {
    GX_VA_PNMTXIDX,
    GX_VA_TEX0MTXIDX,
    GX_VA_TEX1MTXIDX,
    GX_VA_TEX2MTXIDX,
    GX_VA_TEX3MTXIDX,
    GX_VA_TEX4MTXIDX,
    GX_VA_TEX5MTXIDX,
    GX_VA_TEX6MTXIDX,
    GX_VA_TEX7MTXIDX,
    GX_VA_POS,
    GX_VA_NRM,
    GX_VA_CLR0,
    GX_VA_CLR1,
    GX_VA_TEX0,
    GX_VA_TEX1,
    GX_VA_TEX2,
    GX_VA_TEX3,
    GX_VA_TEX4,
    GX_VA_TEX5,
    GX_VA_TEX6,
    GX_VA_TEX7,
    GX_POS_MTX_ARRAY,
    GX_NRM_MTX_ARRAY,
    GX_TEX_MTX_ARRAY,
    GX_LIGHT_ARRAY,
    GX_VA_NBT,
    GX_VA_MAX_ATTR,
    GX_VA_NULL = 0xFF
};

typedef int GXAttrType;
enum {
    GX_NONE,
    GX_DIRECT,
    GX_INDEX8,
    GX_INDEX16
};

typedef int GXCompCnt;
typedef int GXCompType;
typedef int GXTexCoordID;
typedef int GXTexGenType;
typedef int GXTexGenSrc;

typedef void (*GXBreakPtCallback)(void);
typedef void (*GXDrawDoneCallback)(void);

void GXSetNumTexGens(unsigned char arg0);
void GXSetDrawSync(unsigned short arg0);
unsigned short GXReadDrawSync(void);
void GXSetTexCoordGen2(GXTexCoordID arg0, GXTexGenType arg1, GXTexGenSrc arg2, unsigned int arg3, GXBool arg4,
                       unsigned int arg5);
void GXSetNumTevStages(unsigned char arg0);
void GXSetTevOrder(int arg0, int arg1, int arg2, int arg3);
void GXSetTevSwapModeTable(int arg0, int arg1, int arg2, int arg3, int arg4);
void GXSetTevSwapMode(int arg0, int arg1, int arg2);
void GXSetTevColorIn(int arg0, int arg1, int arg2, int arg3, int arg4);
void GXSetTevColorOp(int arg0, int arg1, int arg2, int arg3, GXBool arg4, int arg5);
void GXSetTevAlphaIn(int arg0, int arg1, int arg2, int arg3, int arg4);
void GXSetTevAlphaOp(int arg0, int arg1, int arg2, int arg3, GXBool arg4, int arg5);
void GXSetTevColor(int arg0, GXColor arg1);
void GXSetTevKColor(int arg0, GXColor arg1);
void GXSetTevKColorSel(int arg0, int arg1);
void GXLoadTexMtxImm(const float arg0[][4], unsigned int arg1, int arg2);
void GXSetTevOp(int arg0, int arg1);
void (*DPObjectRenderSetup(int arg0, unsigned int arg1, int arg2, int arg3))(float *, unsigned char *, float);
void GXSetNumChans(unsigned char arg0);
void GXInitLightAttn(GXLightObj *arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6);
void GXInitLightAttnA(GXLightObj *arg0, float arg1, float arg2, float arg3);
void GXInitLightDistAttn(GXLightObj *arg0, float arg1, float arg2, GXDistAttnFn arg3);
void GXInitLightPos(GXLightObj *arg0, float arg1, float arg2, float arg3);
void GXInitLightDir(GXLightObj *arg0, float arg1, float arg2, float arg3);
void GXInitLightSpot(GXLightObj *arg0, float arg1, GXSpotFn arg2);
void GXInitLightColor(GXLightObj *arg0, GXColor arg1);
void GXLoadLightObjImm(const GXLightObj *arg0, unsigned int arg1);
void GXSetChanCtrl(int arg0, GXBool arg1, int arg2, int arg3, unsigned int arg4, int arg5, int arg6);
void GXSetChanMatColor(int arg0, GXColor arg1);
void GXSetChanAmbColor(int arg0, GXColor arg1);
void GXClearVtxDesc(void);
void GXSetVtxDesc(GXAttr arg0, GXAttrType arg1);
void GXSetVtxAttrFmt(GXVtxFmt arg0, GXAttr arg1, GXCompCnt arg2, GXCompType arg3, unsigned char arg4);
void GXSetArray(GXAttr arg0, void *arg1, unsigned char arg2);
void GXInvalidateVtxCache(void);
void GXLoadPosMtxImm(const Mtx arg0, unsigned int arg1);
void GXLoadNrmMtxImm(const Mtx arg0, unsigned int arg1);
void GXSetCurrentMtx(unsigned int arg0);
void GXSetViewport(float arg0, float arg1, float arg2, float arg3, float arg4, float arg5);
void GXSetViewportJitter(float arg0, float arg1, float arg2, float arg3, float arg4, float arg5, unsigned int arg6);
void GXSetScissor(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3);
void GXSetScissorBoxOffset(int arg0, int arg1);
void GXGetProjectionv(float *arg0);
void GXSetProjectionv(const float *arg0);
unsigned int VIGetNextField(void);
void GXSetPixelFmt(int arg0, int arg1);
void GXSetZMode(GXBool arg0, int arg1, GXBool arg2);
void GXSetColorUpdate(GXBool arg0);
void GXSetBlendMode(int arg0, int arg1, int arg2, int arg3);
void GXSetCullMode(int arg0);
void GXSetZCompLoc(GXBool arg0);
void GXSetAlphaCompare(int arg0, unsigned char arg1, int arg2, int arg3, unsigned char arg4);
void GXSetAlphaUpdate(GXBool arg0);
void GXSetFog(int arg0, float arg1, float arg2, float arg3, float arg4, GXColor arg5);
void GXBegin(int arg0, int arg1, unsigned short arg2);
void GXCallDisplayList(void *arg0, unsigned int arg1);
void GXSetDrawDone(void);
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback arg0);
void GXGetFifoPtrs(GXFifoObj *arg0, void **arg1, void **arg2);
GXFifoObj *GXGetCPUFifo(void);
GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback arg0);
void GXEnableBreakPt(void *arg0);
void GXDisableBreakPt(void);

void GXInitTexObj(GXTexObj *arg0, void *arg1, unsigned short arg2, unsigned short arg3, int arg4, int arg5, int arg6,
                  GXBool arg7);
void GXInitTexObjCI(GXTexObj *arg0, void *arg1, unsigned short arg2, unsigned short arg3, int arg4, int arg5, int arg6,
                    GXBool arg7, unsigned int arg8);
void GXInitTexObjLOD(GXTexObj *arg0, int arg1, int arg2, float arg3, float arg4, float arg5, GXBool arg6, GXBool arg7,
                     int arg8);
float GXGetTexObjLODBias(const GXTexObj *arg0);
GXBool GXGetTexObjBiasClamp(const GXTexObj *arg0);
GXBool GXGetTexObjEdgeLOD(const GXTexObj *arg0);
int GXGetTexObjMaxAniso(const GXTexObj *arg0);
unsigned int GXGetTexObjTlut(const GXTexObj *arg0);
void GXInitTlutObj(GXTlutObj *arg0, void *arg1, int arg2, unsigned short arg3);
void GXLoadTlut(GXTlutObj *arg0, unsigned int arg1);
void GXLoadTexObj(GXTexObj *arg0, GXTexMapID arg1);
void GXLoadTexObjPreLoaded(GXTexObj *arg0, GXTexRegion *arg1, GXTexMapID arg2);
void GXInvalidateTexAll(void);
void GXInvalidateTexRegion(GXTexRegion *arg0);

struct OSThread *GXSetCurrentGXThread(void);
void GXFlush(void);
GXFifoObj *GXInit(void *arg0, unsigned int arg1);
void GXInitFifoBase(GXFifoObj *arg0, void *arg1, unsigned int arg2);
void GXSetCPUFifo(GXFifoObj *arg0);
void GXSetGPFifo(GXFifoObj *arg0);
void GXSetDispCopyGamma(int arg0);
void GXSetCopyClear(GXColor arg0, unsigned int arg1);
void GXCopyDisp(void *arg0, GXBool arg1);
void GXSetCopyClamp(int arg0);
void GXSetDispCopySrc(unsigned short arg0, unsigned short arg1, unsigned short arg2, unsigned short arg3);
void GXSetCopyFilter(GXBool arg0, const unsigned char arg1[12][2], GXBool arg2, const unsigned char arg3[7]);
void GXSetTexCopySrc(unsigned short arg0, unsigned short arg1, unsigned short arg2, unsigned short arg3);
void GXSetTexCopyDst(unsigned short arg0, unsigned short arg1, int arg2, GXBool arg3);
void GXCopyTex(void *arg0, GXBool arg1);
void GXPixModeSync(void);

static inline void GXSetTexCoordGen(GXTexCoordID arg0, GXTexGenType arg1, GXTexGenSrc arg2, unsigned int arg3)
{
    GXSetTexCoordGen2(arg0, arg1, arg2, arg3, 0, 125);
}

static inline void GXEnd(void)
{
}

#include "gameware/imports_gxvert.h"
#endif

#endif
