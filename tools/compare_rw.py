#!/usr/bin/env python3
import argparse
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

from check_rw import POISONED_INCLUDES, check_macros, fail

RW_VERSIONS = {"GMKE5D": "3.2.0.0", "GQNE5D": "3.6.0.3", "SLUS_208.81": "3.6.0.3"}
SELECTORS = {
    "GMKE5D": ["-DGW_RW_VERSION=0x32000", "-DGW_PLATFORM_GCN"],
    "GQNE5D": ["-DGW_RW_VERSION=0x36003", "-DGW_PLATFORM_GCN"],
    "SLUS_208.81": ["-DGW_RW_VERSION=0x36003", "-DGW_PLATFORM_PS2"],
}
SELECTOR_FLAG = "-DGW_"
CATEGORY = "renderware"
SUBMODULE = "extern/gameware"
SYMBOL_RE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?")
SPLIT_UNIT_RE = re.compile(r"^(\S[^:]*):\s*$")
SPLIT_RANGE_RE = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")
DRIVE_RE = re.compile(r"^[A-Za-z]:/")
RELOC_DIFFS = ["-c", "functionRelocDiffs=name_address"]
STT_SECTION = 3
PS2_BUILDS = {"GQNE5D": "SLUS_208.81"}
PS2_COMPILER = "mwcps2-3.0b52-030722"
PS2_ELF_SHA1 = {"SLUS_208.81": "7657eff03bbfd816c541693812ab6bea076f0cf9"}
PS2_DROP = {"-proc", "-align", "-fp", "-fp_contract", "-common", "-sym", "-maxerrors", "-opt"}
PS2_DROP_PAIRS = {("-inline", "noauto")}
PS2_DROP_BARE = {"-multibyte"}
PS2_PINS = {
    "SLUS_208.81": {
        "ChunkIsComplex": 0x1A7860,
        "_rwStreamReadChunkHeader": 0x1A79C0,
        "RwStreamFindChunk": 0x1A7B10,
        "RwStreamReadReal": 0x1A7C70,
        "RwStreamReadInt32": 0x1A7CD0,
        "_rwColorOpen": 0x1A7D30,
        "_rwColorClose": 0x1A7D50,
        "_rwErrorOpen": 0x1A7D70,
        "_rwErrorClose": 0x1A7DB0,
        "RwErrorSet": 0x1A7DD0,
        "RwErrorGet": 0x1A7E40,
        "_rwerror": 0x1A7E90,
        "RwOsGetFileInterface": 0x1A7ED0,
        "rwfexist": 0x1A7EE0,
        "_rwFileSystemOpen": 0x1A7F30,
        "_rwFileSystemClose": 0x1A7FF0,
        "MatrixMultiply": 0x1A8000,
        "MatrixOrthoNormalize": 0x1A8230,
        "MatrixInvertGeneric": 0x1A87C0,
        "_rwMatrixSetMultFn": 0x1A8A10,
        "_rwMatrixDeterminant": 0x1A8A40,
        "_rwMatrixOrthogonalError": 0x1A8AA0,
        "_rwMatrixNormalError": 0x1A8B10,
        "_rwMatrixClose": 0x1A8B90,
        "_rwMatrixOpen": 0x1A8C00,
        "RwEngineSetMatrixTolerances": 0x1A8CD0,
        "RwMatrixOptimize": 0x1A8D00,
        "RwMatrixUpdate": 0x1A8F10,
        "RwMatrixOrthoNormalize": 0x1A8FB0,
        "RwMatrixRotateOneMinusCosineSine": 0x1A8FC0,
        "RwMatrixRotate": 0x1A91C0,
        "RwMatrixInvert": 0x1A92B0,
        "RwMatrixScale": 0x1A9420,
        "RwMatrixTranslate": 0x1A9670,
        "RwMatrixTransform": 0x1A9830,
        "_rwFreeListEnable": 0x1A9960,
        "FreeListCreate": 0x1A9970,
        "RwFreeListCreate": 0x1A9B50,
        "RwFreeListCreateAndPreallocateSpace": 0x1A9B60,
        "_RwFreeListFree": 0x1A9B70,
        "RwFreeListDestroy": 0x1A9C40,
        "_rwFreeListAllocReal": 0x1A9D30,
        "_rwFreeListFreeReal": 0x1A9F10,
        "RwFreeListPurge": 0x1AA0C0,
        "RwFreeListForAllUsed": 0x1AA240,
        "RwFreeListPurgeAllFreeLists": 0x1AA3F0,
        "HMalloc": 0x1AA460,
        "HRealloc": 0x1AA470,
        "HCalloc": 0x1AA480,
        "_rwMemoryOpen": 0x1AA490,
        "_rwMemoryClose": 0x1AA5B0,
        "ResourcesInit": 0x1AA630,
        "_rwResourcesOpen": 0x1AA740,
        "_rwResourcesClose": 0x1AA7A0,
        "RwResourcesFreeResEntry": 0x1AA820,
        "_rwResourcesPurge": 0x1AA8D0,
        "RwResourcesAllocateResEntry": 0x1AA980,
        "RwResourcesSetArenaSize": 0x1AAC60,
        "RwResourcesEmptyArena": 0x1AAD90,
        "_rwStreamModuleOpen": 0x1AAEF0,
        "_rwStreamModuleClose": 0x1AAF80,
        "StreamFileNameInitialize": 0x1AAFE0,
        "StreamMemoryInitialize": 0x1AB110,
        "_rwStreamInitialize": 0x1AB1D0,
        "RwStreamRead": 0x1AB300,
        "RwStreamSkip": 0x1AB4B0,
        "RwStreamClose": 0x1AB620,
        "RwStreamOpen": 0x1AB750,
        "_rwPluginRegistryAddPluginStream": 0x1AB810,
        "_rwPluginRegistryAddPlgnStrmlwysCB": 0x1AB870,
        "_rwPluginRegistryAddPlgnStrmRightsCB": 0x1AB8C0,
        "_rwPluginRegistryReadDataChunks": 0x1AB910,
        "_rwPluginRegistryInvokeRights": 0x1ABB00,
        "_rwPluginRegistryGetSize": 0x1ABB80,
        "_rwPluginRegistrySkipDataChunks": 0x1ABC10,
        "_rwPluginRegistryOpen": 0x1ABCE0,
        "rwDestroyEntry": 0x1ABD40,
        "_rwPluginRegistryClose": 0x1ABD80,
        "PluginDefaultConstructor": 0x1ABEC0,
        "PluginDefaultDestructor": 0x1ABED0,
        "PluginDefaultCopy": 0x1ABEE0,
        "_rwPluginRegistryGetPluginOffset": 0x1ABEF0,
        "_rwPluginRegistryAddPlugin": 0x1ABF40,
        "_rwPluginRegistryInitObject": 0x1AC250,
        "_rwPluginRegistryDeInitObject": 0x1AC300,
        "VectorMultPoint": 0x1AC370,
        "fn_multPoint": 0x1AC430,
        "VectorMultVector": 0x1AC4D0,
        "fn_multVector": 0x1AC570,
        "_rwVectorSetMultFn": 0x1AC5F0,
        "RwV3dTransformPoint": 0x1AC7D0,
        "RwV3dTransformPoints": 0x1AC810,
        "_rwVectorClose": 0x1AC850,
        "_rwVectorOpen": 0x1AC870,
        "splitBlock": 0x1AC8E0,
        "_rwResHeapInit": 0x1AC970,
        "_rwResHeapClose": 0x1AC9D0,
        "_rwResHeapFree": 0x1AC9E0,
        "_rwResHeapAlloc": 0x1ACAB0,
        "_rwChunkGroupOpen": 0x1ACBB0,
        "_rwChunkGroupClose": 0x1ACC40,
        "StrICmp": 0x1ACCA0,
        "StrUpr": 0x1ACD60,
        "StrLwr": 0x1ACDB0,
        "StrChr": 0x1ACE00,
        "StrRChr": 0x1ACE40,
        "_rwStringOpen": 0x1ACE80,
        "_rwStringClose": 0x1ACFA0,
        "_rwStringStreamGetSize": 0x1ACFB0,
        "StringStreamRead": 0x1ACFF0,
        "UnicodeStringStreamRead": 0x1AD190,
        "_rwStringStreamFindAndRead": 0x1AD370,
        "RwBBoxCalculate": 0x1AD4C0,
        "RwFrameRegisterPluginStream": 0x1AD5B0,
        "_rwFrameListDeinitialize": 0x1AD5E0,
        "_rwFrameListStreamRead": 0x1AD620,
        "RwTextureStreamGetSize": 0x1ADA30,
        "RwTextureStreamRead": 0x1ADAA0,
        "CameraUpdateZShiftScale": 0x1ADD30,
        "CameraBuildPerspClipPlanes": 0x1ADDF0,
        "CameraBuildPerspViewMatrix": 0x1AE720,
        "CameraBuildParallelClipPlanes": 0x1AE8C0,
        "CameraBuildParallelViewMatrix": 0x1AEE20,
        "CameraSync": 0x1AEFB0,
        "CameraEndUpdate": 0x1AF020,
        "CameraBeginUpdate": 0x1AF080,
        "_rwCameraClose": 0x1AF0F0,
        "_rwCameraOpen": 0x1AF160,
        "RwCameraEndUpdate": 0x1AF1F0,
        "RwCameraBeginUpdate": 0x1AF200,
        "RwCameraSetNearClipPlane": 0x1AF210,
        "RwCameraSetFarClipPlane": 0x1AF260,
        "RwCameraFrustumTestSphere": 0x1AF2B0,
        "RwCameraClear": 0x1AF350,
        "RwCameraShowRaster": 0x1AF390,
        "RwCameraSetProjection": 0x1AF3C0,
        "RwCameraSetViewWindow": 0x1AF450,
        "RwCameraRegisterPlugin": 0x1AF4C0,
        "RwCameraDestroy": 0x1AF4F0,
        "RwCameraCreate": 0x1AF550,
        "CorePluginAttach": 0x1AF650,
        "MallocWrapper": 0x1AF840,
        "FreeWrapper": 0x1AF860,
        "_rwDeviceSystemRequest": 0x1AF8A0,
        "_rwGetNumEngineInstances": 0x1AF9C0,
        "RwEngineRegisterPlugin": 0x1AF9D0,
        "RwEngineGetPluginOffset": 0x1AFA00,
        "RwEngineGetVideoModeInfo": 0x1AFA10,
        "RwEngineGetCurrentVideoMode": 0x1AFA60,
        "RwEngineStart": 0x1AFAF0,
        "RwEngineClose": 0x1AFBA0,
        "RwEngineOpen": 0x1AFC00,
        "RwEngineTerm": 0x1AFD40,
        "RwEngineInit": 0x1AFDA0,
        "_rwFrameOpen": 0x1AFF00,
        "_rwFrameClose": 0x1AFFB0,
        "rwSetHierarchyRoot": 0x1B0020,
        "RwFrameDirty": 0x1B00D0,
        "_rwFrameInit": 0x1B00E0,
        "RwFrameCreate": 0x1B01B0,
        "RwFrameDestroy": 0x1B0220,
        "rwFrameDestroyRecurse": 0x1B02F0,
        "RwFrameDestroyHierarchy": 0x1B0440,
        "RwFrameUpdateObjects": 0x1B0500,
        "RwFrameGetLTM": 0x1B0570,
        "RwFrameAddChildNoUpdate": 0x1B05C0,
        "RwFrameAddChild": 0x1B0680,
        "RwFrameRemoveChild": 0x1B07E0,
        "RwFrameForAllChildren": 0x1B0920,
        "RwFrameTranslate": 0x1B09A0,
        "RwFrameScale": 0x1B0A30,
        "RwFrameTransform": 0x1B0AC0,
        "RwFrameRotate": 0x1B0B50,
        "RwFrameSetIdentity": 0x1B0BE0,
        "RwFrameOrthoNormalize": 0x1B0C90,
        "RwFrameForAllObjects": 0x1B0D20,
        "RwFrameRegisterPlugin": 0x1B0DB0,
        "_rwImageOpen": 0x1B0DE0,
        "_rwImageClose": 0x1B1080,
        "RwImageCreate": 0x1B1220,
        "RwImageDestroy": 0x1B12D0,
        "RwImageFreePixels": 0x1B1340,
        "RwImageSetGamma": 0x1B1390,
        "RwRasterSetFromImage": 0x1B14C0,
        "RwRasterUnlock": 0x1B1540,
        "RwRasterUnlockPalette": 0x1B1580,
        "RwRasterDestroy": 0x1B15D0,
        "RwRasterRegisterPlugin": 0x1B1640,
        "RwRasterLockPalette": 0x1B1670,
        "RwRasterGetNumLevels": 0x1B16C0,
        "RwRasterShowRaster": 0x1B1720,
        "RwRasterSubRaster": 0x1B1790,
        "RwRasterCreate": 0x1B1840,
        "RwRasterLock": 0x1B1950,
        "_rwRasterClose": 0x1B19A0,
        "_rwRasterOpen": 0x1B1A10,
        "FrameSyncHierarchyRecurse": 0x1B1B40,
        "FrameSyncHierarchyRecurseNoLTM": 0x1B1C80,
        "FrameSyncHierarchy": 0x1B1D90,
        "_rwFrameSyncDirty": 0x1B1F20,
        "FrameSyncHierarchyLTMRecurse": 0x1B1F90,
        "_rwFrameSyncHierarchyLTM": 0x1B2150,
        "TextureDefaultMipmapName": 0x1B22A0,
        "TextureDefaultRead": 0x1B2360,
        "TextureRasterDefaultBuildMipmaps": 0x1B2370,
        "StringCompare": 0x1B2380,
        "TextureDefaultFind": 0x1B2460,
        "RwTextureSetMipmapping": 0x1B2510,
        "RwTextureGetMipmapping": 0x1B2530,
        "RwTextureSetAutoMipmapping": 0x1B2550,
        "RwTextureGetAutoMipmapping": 0x1B2570,
        "RwTexDictionaryCreate": 0x1B2590,
        "RwTexDictionaryDestroy": 0x1B2670,
        "RwTexDictionaryForAllTextures": 0x1B2720,
        "RwTextureCreate": 0x1B27A0,
        "RwTextureDestroy": 0x1B2860,
        "RwTextureSetName": 0x1B2930,
        "RwTextureSetMaskName": 0x1B29C0,
        "RwTexDictionaryAddTexture": 0x1B2A50,
        "RwTexDictionaryRemoveTexture": 0x1B2AB0,
        "RwTexDictionaryFindNamedTexture": 0x1B2AE0,
        "RwTexDictionarySetCurrent": 0x1B2B50,
        "RwTexDictionaryGetCurrent": 0x1B2B70,
        "RwTextureRead": 0x1B2B90,
        "RwTextureRegisterPlugin": 0x1B2CE0,
        "RwTextureRasterGenerateMipmaps": 0x1B2D10,
        "_rwTextureClose": 0x1B2D50,
        "_rwTextureOpen": 0x1B2F20,
        "_rwObjectHasFrameSetFrame": 0x1B31E0,
        "_rwObjectHasFrameReleaseFrame": 0x1B3250,
        "RwIm3DTransform": 0x1CE510,
        "RwIm3DEnd": 0x1CE5F0,
        "RwIm3DRenderIndexedPrimitive": 0x1CE650,
        "RwIm3DRenderPrimitive": 0x1CE7E0,
        "RwIm3DSetTransformPipeline": 0x1CE980,
        "RwIm3DSetRenderPipeline": 0x1CE9F0,
        "_rwIm3DClose": 0x1CED20,
        "_rwIm3DOpen": 0x1CED80,
        "_rwRenderPipelineOpen": 0x1CEE60,
        "_rwRenderPipelineClose": 0x1CEE90,
        "_rwPipeAttach": 0x1CEEC0,
        "_rwPipeInitForCamera": 0x1CEED0,
        "_rxPacketDestroy": 0x1CEEE0,
        "_rxPipelineClose": 0x1CEF80,
        "_rxPipelineOpen": 0x1CEFE0,
        "PipelineNodeDestroy": 0x1CF0E0,
        "RxHeapGetGlobalHeap": 0x1CF450,
        "RxPipelineExecute": 0x1CF460,
        "RxPipelineCreate": 0x1CF520,
        "_rxPipelineDestroy": 0x1CF5B0,
        "StalacTiteAlloc": 0x1CF680,
        "StalacMiteAlloc": 0x1CF700,
        "PipelineCalcNumUniqueClusters": 0x1CF780,
        "ReallocAndFixupSuperBlock": 0x1CF820,
        "LockPipelineExpandData": 0x1CF9E0,
        "_NodeCreate": 0x1CFC50,
        "PipelineTallyInputs": 0x1CFE40,
        "PipelineTopSort": 0x1CFF30,
        "PipelineUnlockTopSort": 0x1D0360,
        "RxLockedPipeUnlock": 0x1D0570,
        "RxPipelineLock": 0x1D0C50,
        "RxPipelineFindNodeByName": 0x1D0E40,
        "RxLockedPipeAddFragment": 0x1D0F70,
        "RxLockedPipeAddPath": 0x1D1260,
        "_ReqAddEntry": 0x1D1330,
        "_PropDownElimPath": 0x1D13F0,
        "_ScopeTraceMerge": 0x1D1630,
        "_PropagateDependenciesAndKillDeadPaths": 0x1D1710,
        "_ForAllNodeReqsAddOutputClustersAndBuildContinuityBitfields": 0x1D1BA0,
        "_TraceClusterScopes": 0x1D1E80,
        "_AssignClusterSlots": 0x1D2130,
        "_EnumPipelineClusters": 0x1D2220,
        "_WriteHeadNodeRqdsAndOpts2PipelineRequirements": 0x1D22F0,
        "_MyEnumPipelineClustersCallBack": 0x1D23C0,
        "_ForAllNodesWriteClusterAllocations": 0x1D2410,
        "_rxChaseDependencies": 0x1D27B0,
        "HeapFreeBlocksNewEntry": 0x1D2820,
        "HeapSuperBlockReset": 0x1D2930,
        "RxHeapFree": 0x1D2A30,
        "_rxHeapReset": 0x1D2C20,
        "RxHeapDestroy": 0x1D2CF0,
        "RxHeapCreate": 0x1D2D90,
        "RxRenderStateVectorSetDefaultRenderStateVector": 0x1D2ED0,
        "_repartition": 0x1D3070,
        "_insertionsort": 0x1D32B0,
        "_rx_rxRadixExchangeSort": 0x1D3440,
        "_rpSizeWorldRights": 0x1D36F0,
        "_rpSizeSectRights": 0x1D3720,
        "_rpBinaryWorldClose": 0x1D3750,
        "_rpBinaryWorldOpen": 0x1D3770,
        "_rpSectorOpen": 0x1D7330,
        "_rpSectorClose": 0x1D7350,
        "RpWorldSectorRegisterPlugin": 0x1D7370,
        "RpWorldSectorRegisterPluginStream": 0x1D73A0,
        "_rpWorldSectorDestroyRecurse": 0x1D7500,
        "WorldClose": 0x1D7730,
        "WorldOpen": 0x1D77A0,
        "_rpWorldUnregisterWorld": 0x1D7980,
        "RpWorldLock": 0x1D7A20,
        "RpWorldForAllLights": 0x1D8010,
        "RpWorldPluginAttach": 0x1D8120,
        "GeometryAnnihilate": 0x1D48B0,
        "_rpGeometryOpen": 0x1D4940,
        "_rpGeometryClose": 0x1D4960,
        "RpGeometryAddMorphTargets": 0x1D4980,
        "RpGeometryForAllMaterials": 0x1D4C10,
        "RpGeometryLock": 0x1D4CC0,
        "RpGeometryUnlock": 0x1D4D20,
        "RpGeometryCreate": 0x1D4D30,
        "_rpGeometryAddRef": 0x1D5130,
        "RpGeometryDestroy": 0x1D5150,
        "RpGeometryRegisterPlugin": 0x1D5240,
        "RpGeometryRegisterPluginStream": 0x1D5270,
        "RpGeometryStreamRead": 0x1D52A0,
        "LightTidyDestroyLight": 0x1D5B50,
        "LightSync": 0x1D5B60,
        "RpLightSetRadius": 0x1D5B70,
        "RpLightSetColor": 0x1D5BB0,
        "RpLightSetConeAngle": 0x1D5C10,
        "RpLightRegisterPlugin": 0x1D5C80,
        "RpLightDestroy": 0x1D5CB0,
        "RpLightCreate": 0x1D5D10,
        "_rpLightClose": 0x1D5E00,
        "_rpLightOpen": 0x1D5E80,
        "_rpReadMaterialRights": 0x1D5F10,
        "_rpSizeMaterialRights": 0x1D5F90,
        "_rpMaterialSetDefaultSurfaceProperties": 0x1D5FC0,
        "_rpMaterialOpen": 0x1D6010,
        "_rpMaterialClose": 0x1D60A0,
        "RpMaterialDestroy": 0x1D6110,
        "RpMaterialSetTexture": 0x1D61A0,
        "RpMaterialRegisterPlugin": 0x1D6200,
        "RpMaterialRegisterPluginStream": 0x1D6230,
        "RpMaterialStreamRead": 0x1D6280,
        "_rpMaterialListDeinitialize": 0x1D6680,
        "_rpMaterialListInitialize": 0x1D6730,
        "_rpMaterialListGetMaterial": 0x1D6750,
        "_rpMaterialListAppendMaterial": 0x1D6770,
        "_rpMaterialListStreamRead": 0x1D68B0,
        "_rpMeshClose": 0x1D6DD0,
        "_rpMeshOpen": 0x1D6E30,
        "_rpMeshDestroy": 0x1D6F80,
        "_rpMeshRead": 0x1D6FF0,
        "_rpMeshSize": 0x1D72B0,
        "RpWorldSetDefaultSectorPipeline": 0x1D9EA0,
        "RpAtomicSetDefaultPipeline": 0x1D9F00,
        "_rpWorldPipelineClose": 0x1D9FC0,
        "_rpWorldPipelineOpen": 0x1DA000,
        "_rpWorldPipeAttach": 0x1DA0F0,
        "QuatFromXDiagDomMatrix": 0x23A720,
        "QuatFromYDiagDomMatrix": 0x23A7A0,
        "QuatFromZDiagDomMatrix": 0x23A820,
        "RtQuatConvertFromMatrix": 0x23A8A0,
        "_rpSkinSplitDataDestroy": 0x21DB40,
        "_rpSkinSplitDataStreamRead": 0x21DBA0,
        "_rpSkinSplitDataStreamGetSize": 0x21DD70,
        "SkinAtomicAttachBestPipeForAttachedPlugins": 0x21DDA0,
        "SkinFindMaxWeights": 0x21DE30,
        "SkinFindNumUsedBones": 0x21DEB0,
        "SkinCreateSkinData": 0x21DF80,
        "SkinOpen": 0x21E160,
        "SkinClose": 0x21E270,
        "SkinGeometryConstructor": 0x21E300,
        "SkinGeometryDestructor": 0x21E320,
        "SkinGeometryCopy": 0x21E380,
        "SkinAtomicConstructor": 0x21E390,
        "SkinAtomicDestructor": 0x21E3D0,
        "SkinAtomicCopy": 0x21E400,
        "SkinAtomicAlways": 0x21E420,
        "SkinAtomicRights": 0x21E4B0,
        "SkinGeometrySize": 0x21E500,
        "SkinGeometryRead": 0x21E5A0,
        "SkinAtomicRead": 0x21E950,
        "SkinAtomicGetSize": 0x21EBC0,
        "RpSkinPluginAttach": 0x21EBD0,
        "RpSkinAtomicSetHAnimHierarchy": 0x21ECC0,
        "RpSkinGeometryGetSkin": 0x21ECE0,
        "RpSkinGeometrySetSkin": 0x21ED00,
        "RpSkinDestroy": 0x21ED90,
        "RpSkinGetSkinToBoneMatrices": 0x21EE20,
        "RpSkinAtomicSetType": 0x21EE30,
        "_rpSkinGeometryNativeSize": 0x21F1C0,
        "_rpSkinGeometryNativeRead": 0x21F220,
        "_rpSkinPipelinesCreate": 0x21F480,
        "_rpSkinPipelinesDestroy": 0x21F490,
        "_rpSkinPipelinesAttach": 0x21F4A0,
        "RpHAnimKeyFrameStreamRead": 0x21F4B0,
        "RpHAnimKeyFrameStreamGetSize": 0x21F5A0,
        "HAnimOpen": 0x21F5B0,
        "HAnimClose": 0x21F660,
        "HAnimConstructor": 0x21F6A0,
        "HAnimDestructor": 0x21F6C0,
        "HAnimCopy": 0x21F760,
        "HAnimRead": 0x21F860,
        "HAnimSize": 0x21FAE0,
        "RpHAnimPluginAttach": 0x21FB60,
        "RpHAnimHierarchyCreate": 0x21FC10,
        "RpHAnimHierarchyDestroy": 0x21FD80,
        "RpHAnimFrameGetHierarchy": 0x21FE30,
        "SpecularClose": 0x328380,
        "CreatePhongImage": 0x328420,
        "specskin_open_images": 0x328610,
        "SpecularOpen": 0x328810,
        "SpecularGeometryConstructor": 0x328850,
        "SpecularGeometryDestructor": 0x328880,
        "SpecularGeometryCopy": 0x3288D0,
        "SpecularMaterialConstructor": 0x328940,
        "SpecularMaterialDestructor": 0x3289E0,
        "SpecularMaterialCopy": 0x3289F0,
        "SpecularMaterialStreamRead": 0x328A50,
        "SpecularMaterialStreamGetSize": 0x328B00,
        "RpSpecularPluginAttach": 0x328B50,
        "LeafAddPixel": 0x1B33C0,
        "LeafCalcStats": 0x1B3590,
        "StatsAdd": 0x1B3750,
        "StatsSub": 0x1B3870,
        "RepresentativeColor": 0x1B3990,
        "AllocateToLeaf": 0x1B3A90,
        "RwPalQuantAddImage": 0x1B3C60,
        "assignindex": 0x1B4090,
        "addvolume": 0x1B4270,
        "FindBestCut": 0x1B44C0,
        "nCut": 0x1B46C0,
        "CalcNodeWeights": 0x1B4830,
        "CountLeafs": 0x1B4990,
        "ExtractNodes": 0x1B4A70,
        "GetIndex": 0x1B4B70,
        "RwPalQuantResolvePalette": 0x1B4C60,
        "RwPalQuantMatchImage": 0x1B5140,
        "RwPalQuantInit": 0x1B5970,
        "DeleteOctTree": 0x1B5AA0,
        "RwPalQuantTerm": 0x1B5B90,
        "AnimOpen": 0x3B8ED0,
        "AnimClose": 0x3B8F30,
        "RtAnimInitialize": 0x3B8F70,
        "RtAnimRegisterInterpolationScheme": 0x3B8FB0,
        "RtAnimInterpolatorCreate": 0x3B90E0,
        "RtAnimInterpolatorDestroy": 0x3B9180,
    },
}


class Host:
    def __init__(self, root: Path, version: str):
        self.root = root
        self.version = version
        objdiff = root / "objdiff.json"
        if not objdiff.is_file():
            fail(f"{root}: no objdiff.json; run configure.py in the host first")
        self.units = {}
        for unit in json.loads(objdiff.read_text())["units"]:
            if CATEGORY not in unit.get("metadata", {}).get("progress_categories", []):
                continue
            key = unit["name"].rsplit("/", 1)[-1]
            if key in self.units:
                fail(f"{root}: two RenderWare units named {key}")
            self.units[key] = unit
        self.symbols = self.read_symbols()
        self.splits = self.read_splits()

    def path(self, relative: str) -> Path:
        return self.root / relative

    def tool(self, name: str) -> str:
        return str(self.path(f"build/tools/{name}"))

    def read_symbols(self) -> dict:
        symbols = {}
        path = self.path(f"config/{self.version}/symbols.txt")
        for line in path.read_text().splitlines():
            match = SYMBOL_RE.match(line)
            if match:
                name, section, address, kind, size = match.groups()
                symbols.setdefault(name, []).append((section, int(address, 16), kind, int(size or "0", 16)))
        return symbols

    def read_splits(self) -> list:
        ranges = []
        unit = None
        for line in self.path(f"config/{self.version}/splits.txt").read_text().splitlines():
            head = SPLIT_UNIT_RE.match(line)
            if head:
                unit = head.group(1)
                continue
            span = SPLIT_RANGE_RE.match(line)
            if span and unit and unit != "Sections":
                ranges.append((unit, span.group(1), int(span.group(2), 16), int(span.group(3), 16)))
        return ranges

    def locate(self, name: str) -> str:
        found = []
        for section, address, _, _ in self.symbols.get(name, []):
            owner = next(
                (unit for unit, sec, start, end in self.splits if sec == section and start <= address < end),
                "unsplit",
            )
            found.append(f"{owner} @ 0x{address:08X}")
        return ", ".join(found) if found else "absent from symbols.txt"

    def command(self, unit: dict) -> list:
        lines = subprocess.run(
            ["ninja", "-t", "commands", unit["base_path"]],
            cwd=self.root, capture_output=True, text=True, check=True,
        ).stdout.strip().splitlines()
        if not lines:
            fail(f"{self.root}: no build command for {unit['base_path']}")
        return shlex.split(lines[-1].split(" && ")[0])

    def template(self) -> tuple:
        for unit in self.units.values():
            if unit.get("base_path"):
                return unit, self.command(unit)
        fail(f"{self.root}: no RenderWare unit with a build command")


def host_flags(command: list) -> tuple:
    kept = []
    i = 0
    while i < len(command):
        arg = command[i]
        if arg in ("-c", "-o"):
            i += 2
            continue
        if arg == "-i" and command[i + 1].startswith(SUBMODULE):
            i += 2
            continue
        if arg != "-MMD" and not arg.startswith(SELECTOR_FLAG):
            kept.append(arg)
        i += 1
    last_include = max((i for i, arg in enumerate(kept) if arg == "-i"), default=len(kept) - 1)
    return kept[: last_include + 2], kept[last_include + 2 :]


def compiler_args(command: list, include: Path, version: str, extra: list) -> list:
    head, tail = host_flags(command)
    return [*head, "-i", str(include), *tail, *SELECTORS[version], *extra]


def read_deps(d_file: Path, host: Path) -> list:
    text = d_file.read_text().replace("\\\n", " ")
    _, _, rest = text.partition(": ")
    paths = []
    for raw in rest.split():
        path = raw.replace("\\", "/")
        if DRIVE_RE.match(path):
            path = path[2:]
        paths.append((host / path).resolve())
    return paths


def poisoned(deps: list, host: Path, version: str) -> list:
    roots = [(host / p).resolve() for p in POISONED_INCLUDES[version]]
    return [str(dep) for dep in deps if any(dep.is_relative_to(root) for root in roots)]


def compile_error(output: str) -> str:
    lines = [line.strip("# \r") for line in output.splitlines()]
    for i, line in enumerate(lines):
        if line.startswith("Error:") and i + 1 < len(lines):
            origin = next((x for x in reversed(lines[:i]) if x.startswith("In:")), "In: ?")
            where = next((x for x in reversed(lines[:i]) if x[:1].isdigit()), "")
            return f"{Path(origin[3:].strip().replace(chr(92), '/')).name}:{where}: {lines[i + 1]}"
    return " / ".join(line for line in lines if line)[-300:]


def source_units(tree: Path, wanted: list) -> list:
    units = sorted(p.stem for p in (tree / "src").glob("*.c"))
    if not wanted:
        return units
    missing = [u for u in wanted if u not in units]
    if missing:
        fail(f"{tree.name}/src has no {', '.join(missing)}")
    return wanted


def source_names(tree: Path, args) -> list:
    if not args.source:
        return source_units(tree, args.units)
    if len(args.units) != 1:
        fail("--source needs exactly one unit")
    return args.units


def objdiff_json(objdiff: str, args: list) -> dict:
    result = subprocess.run([objdiff, *args], capture_output=True, text=True)
    if result.returncode != 0:
        fail(f"objdiff-cli {' '.join(args)}:\n{result.stderr}")
    return json.loads(result.stdout)


def measure(value: dict, total: str, percent: str) -> float:
    if not int(value.get(total, 0)):
        return 100.0
    return float(value.get(percent, 0.0))


def resolve_tree(gameware: Path, name: str) -> Path:
    tree = (gameware / name).resolve() if name else gameware
    if not (tree / "src").is_dir() or not (tree / "include").is_dir():
        fail(f"{tree} has no src/ and include/")
    return tree


def compare(args) -> None:
    gameware = args.gameware.resolve()
    host_root = args.host.resolve()
    errors = check_macros(gameware)
    if errors:
        fail("macro ban:\n  " + "\n  ".join(errors))
    tree = resolve_tree(gameware, args.tree)
    host = Host(host_root, args.version)
    out = gameware / "build" / "compare" / args.version
    out.mkdir(parents=True, exist_ok=True)
    extra = shlex.split(args.cflags)
    if args.platform == "ps2":
        write_json(args, compare_ps2(args, gameware, host, tree, extra))
        return

    rows = []
    details = []
    project_units = []
    results = {}
    for name in source_names(tree, args):
        unit = host.units.get(name)
        target = host.path(unit["target_path"]) if unit and unit.get("target_path") else None
        if unit and unit.get("base_path"):
            flags_from, command = name, host.command(unit)
        else:
            template, command = host.template()
            flags_from = template["name"].rsplit("/", 1)[-1]
        source = args.source.resolve() if args.source else tree / "src" / f"{name}.c"
        cmd = [*compiler_args(command, tree / "include", args.version, extra), "-MMD", "-c", str(source), "-o", str(out)]
        obj = out / f"{source.stem}.o"
        obj.unlink(missing_ok=True)
        build = subprocess.run(cmd, cwd=host_root, capture_output=True, text=True)
        if build.returncode != 0:
            results[name] = {"status": "compile error", "exact": False, "functions": {}}
            rows.append((name, unit["name"] if unit else "-", "compile error", []))
            details.append(f"{name}: compile error ({flags_from} flags): {compile_error(build.stdout + build.stderr)}")
            continue
        bad = poisoned(read_deps(out / f"{source.stem}.d", host_root), host_root, args.version)
        if bad:
            fail(f"{name}: includes poisoned header {', '.join(bad)}")
        if target is None or not target.is_file():
            right = objdiff_json(host.tool("objdiff-cli"), ["diff", "-2", str(obj), "-o", "-", "--format", "json"])
            results[name] = {"status": "no retail object", "exact": False, "functions": {}}
            rows.append((name, "-", "no retail object", []))
            for symbol in right["right"]["symbols"]:
                if "instructions" in symbol:
                    details.append(f"{name}: {symbol['name']}: {host.locate(symbol['name'])}")
            continue
        project_units.append({
            "name": unit["name"],
            "target_path": str(target),
            "base_path": obj.name,
            "metadata": {"source_path": str(source)},
        })
        diff = objdiff_json(
            host.tool("objdiff-cli"),
            ["diff", "-1", str(target), "-2", str(obj), "-o", "-", "--format", "json", *RELOC_DIFFS],
        )
        extras = [
            s["name"] for s in diff["right"]["symbols"]
            if "instructions" in s and "target_symbol" not in s
        ]
        functions = {}
        for symbol in diff["left"]["symbols"]:
            if "instructions" not in symbol:
                continue
            percent = symbol.get("match_percent", 0.0) if "target_symbol" in symbol else None
            functions[symbol["name"]] = percent
            if percent != 100.0:
                shown = "missing in source" if percent is None else f"{percent:.2f}%"
                details.append(f"{name}: {symbol['name']} (0x{int(symbol.get('size', 0)):X}) {shown}")
        for symbol in extras:
            details.append(f"{name}: {symbol} not in retail unit; {host.locate(symbol)}")
        results[name] = {"status": None, "functions": functions, "extras": extras}
        rows.append((name, unit["name"], None, extras))

    (out / "objdiff.json").write_text(json.dumps({"min_version": "2.0.0", "units": project_units}, indent=2))
    report = {}
    if project_units:
        subprocess.run(
            [host.tool("objdiff-cli"), "report", "generate", "-p", str(out), "-o", str(out / "report.json"), *RELOC_DIFFS],
            check=True, capture_output=True,
        )
        report = {u["name"]: u for u in json.loads((out / "report.json").read_text())["units"]}

    print(f"## {args.version} RW {RW_VERSIONS[args.version]} ({host_root.name}) vs {tree.name}\n")
    print("| Unit | Retail unit | Code % | Data % | Functions | Exact |")
    print("| --- | --- | ---: | ---: | ---: | --- |")
    for name, retail, status, extras in rows:
        if status:
            print(f"| `{name}` | {retail} | {status} | | | no |")
            continue
        measures = report.get(retail, {}).get("measures", {})
        code = measure(measures, "total_code", "matched_code_percent")
        data = measure(measures, "total_data", "matched_data_percent")
        functions = f"{measures.get('matched_functions', 0)}/{measures.get('total_functions', 0)}"
        exact = "yes" if code == 100.0 and data == 100.0 and not extras else "no"
        results[name].update({"exact": exact == "yes", "code": code, "data": data})
        print(f"| `{name}` | {retail} | {code:.2f} | {data:.2f} | {functions} | {exact} |")
    if details:
        print("\n" + "\n".join(f"- {line}" for line in details))
    print(f"\nObjects and objdiff project: {out}")
    write_json(args, {"build": args.version, "units": results})


def write_json(args, result: dict) -> None:
    if args.json:
        args.json.write_text(json.dumps(result, indent=2, sort_keys=True) + "\n")


def ps2_flags(command: list, include: Path, ps2_build: str, extra: list) -> list:
    head, tail = host_flags(command)
    flags = [*head, "-i", str(include), *tail]
    out = ["-i", f"config/{ps2_build}/include"]
    i = next(k for k, arg in enumerate(flags) if arg.startswith("-"))
    while i < len(flags):
        arg = flags[i]
        if arg in PS2_DROP or tuple(flags[i : i + 2]) in PS2_DROP_PAIRS:
            i += 2
            continue
        i += 1
        if arg in PS2_DROP_BARE:
            continue
        if arg.startswith("-DVERSION_"):
            arg = "-DVERSION_" + ps2_build.replace(".", "_")
        out.append(arg)
    return [*out, *SELECTORS[ps2_build], *extra]


def ps2_tools(args, host: Host) -> tuple:
    compilers = args.ps2_compilers or host.path("build/ps2_compilers")
    mwcc = compilers / "PS2" / args.ps2_compiler / "mwccps2.exe"
    wibo = host.path("build/tools/wibo")
    if not wibo.is_file():
        wibo = Path(shutil.which("wibo") or wibo)
    missing = [str(p) for p in (mwcc, wibo) if not p.is_file()]
    if missing:
        fail("missing PS2 tools: " + ", ".join(missing))
    return wibo, mwcc


def ps2_calls(obj: Path) -> dict:
    from ps2_place import R_MIPS_26, SPECIAL_SHNDX, STT_FUNC, read_object

    sections, symbols = read_object(obj)
    functions = [s for s in symbols if s.kind == STT_FUNC and s.shndx not in SPECIAL_SHNDX and s.size > 0]
    calls = {}
    for function in functions:
        section = sections[function.shndx]
        found = []
        for r_offset, r_type, r_symbol in section.relocs:
            if r_type != R_MIPS_26 or not function.value <= r_offset < function.value + function.size:
                continue
            word = int.from_bytes(section.data[r_offset:r_offset + 4], "little")
            target = symbols[r_symbol]
            callee, addend = target.name, (word & 0x03FFFFFF) << 2
            if target.kind == STT_SECTION or not callee:
                offset = target.value + addend
                owner = next(
                    (f for f in functions if f.shndx == target.shndx and f.value <= offset < f.value + f.size), None
                )
                callee, addend = (owner.name, offset - owner.value) if owner else (f"section {target.shndx}", offset)
            found.append(((r_offset - function.value) // 4, word >> 26, callee, addend))
        calls[function.name] = sorted(found)
    return calls


def ps2_call_check(placements: list, calls: dict, image, pins: dict) -> dict:
    from ps2_place import call_target

    known = {**pins, **{p.function.name: p.address for p in placements if p.address is not None}}
    owners = {}
    for callee, address in known.items():
        owners.setdefault(address, set()).add(callee)
    problems = {}
    landed = {}
    for p in placements:
        if p.address is None or not image.matches(p.function, p.address):
            continue
        name = p.function.name
        found = problems.setdefault(name, {})
        retail = image.words(p.address, len(p.function.words))
        ours = {index: (kind, callee, addend) for index, kind, callee, addend in calls.get(name, [])}
        for index, word in enumerate(retail):
            if word >> 26 in (2, 3) and index not in ours:
                found.setdefault(index, []).append(f"retail call at +0x{index * 4:X} has no call in source")
        for index, (kind, callee, addend) in sorted(ours.items()):
            word = retail[index]
            shown = callee if not addend else f"{callee}+0x{addend:X}"
            if word >> 26 != kind:
                found.setdefault(index, []).append(f"call to {shown} at +0x{index * 4:X} is not the same jump kind in retail")
                continue
            target = call_target(word, p.address + index * 4) - addend
            if callee in known:
                if target != known[callee]:
                    found.setdefault(index, []).append(
                        f"call to {shown} at +0x{index * 4:X} lands 0x{target:08X}, {callee} is at 0x{known[callee]:08X}"
                    )
                continue
            landed.setdefault(callee, []).append((name, index, target, shown))
    unpinned = {}
    for callee, sites in landed.items():
        for site in sites:
            unpinned.setdefault(site[2], set()).add(callee)
    for callee, sites in landed.items():
        targets = sorted({site[2] for site in sites})
        for name, index, target, shown in sites:
            if len(targets) > 1:
                other = ", ".join(f"0x{t:08X}" for t in targets if t != target)
                problems[name].setdefault(index, []).append(
                    f"call to {shown} at +0x{index * 4:X} lands 0x{target:08X}, other calls to it land {other}"
                )
            clash = sorted((owners.get(target, set()) | unpinned[target]) - {callee})
            if clash:
                problems[name].setdefault(index, []).append(
                    f"call to {shown} at +0x{index * 4:X} lands 0x{target:08X}, the target of {', '.join(clash)}"
                )
    return {name: found for name, found in problems.items() if found}


def ps2_apply_calls(placements: list, problems: dict) -> list:
    from ps2_place import Placement

    checked = []
    for p in placements:
        found = problems.get(p.function.name)
        if not found:
            checked.append(p)
            continue
        words = len(p.function.words)
        score = min(99.99, 100.0 * (words - len(found)) / words)
        note = "wrong calls: " + "; ".join(text for index in sorted(found) for text in found[index])
        checked.append(Placement(p.function, p.address, False, score, note))
    return checked


def compare_ps2(args, gameware: Path, host: Host, tree: Path, extra: list) -> dict:
    from ps2_place import RetailImage, object_functions, place_unit

    ps2_build = PS2_BUILDS.get(args.version)
    if ps2_build is None:
        fail(f"no PS2 retail build known for {args.version}")
    wibo, mwcc = ps2_tools(args, host)
    image = RetailImage(host.path(f"orig/{ps2_build}/{ps2_build}"), PS2_ELF_SHA1[ps2_build])
    obj_dir = gameware / "build" / "compare" / ps2_build / "obj"
    obj_dir.mkdir(parents=True, exist_ok=True)
    pins = dict(PS2_PINS.get(ps2_build, {}))
    for pin in args.ps2_pin:
        name, _, address = pin.partition("=")
        pins[name] = int(address, 16)

    print(f"## {ps2_build} RW {RW_VERSIONS[ps2_build]} ({host.root.name}, {args.ps2_compiler}) vs {tree.name}\n")
    print("| Unit | PS2 range | Code % | Functions | Exact |")
    print("| --- | --- | ---: | ---: | --- |")
    details = []
    results = {}
    for name in source_names(tree, args):
        unit = host.units.get(name)
        if not unit or not unit.get("base_path"):
            unit = host.template()[0]
            details.append(f"{name}: flags from {unit['name'].rsplit('/', 1)[-1]} (no {args.version} rule for {name})")
        source = args.source.resolve() if args.source else tree / "src" / f"{name}.c"
        flags = ps2_flags(host.command(unit), tree / "include", ps2_build, extra)
        obj = obj_dir / f"{source.stem}.o"
        deps = obj_dir / f"{source.stem}.d"
        stray = source.with_suffix(".d")
        had_stray = stray.exists()
        obj.unlink(missing_ok=True)
        deps.unlink(missing_ok=True)
        build = subprocess.run(
            [str(wibo), str(mwcc), *flags, "-MMD", "-c", str(source), "-o", str(obj_dir)],
            cwd=host.root, capture_output=True, text=True,
        )
        if not had_stray and stray.exists():
            stray.replace(deps)
        if build.returncode != 0 or not obj.is_file():
            results[name] = {"status": "compile error", "exact": False, "functions": {}}
            print(f"| `{name}` | - | compile error | | no |")
            details.append(f"{name}: compile error: {compile_error(build.stdout + build.stderr)}")
            continue
        bad = poisoned(read_deps(deps, host.root), host.root, args.version)
        if bad:
            fail(f"{name}: includes poisoned header {', '.join(bad)}")
        placements = place_unit(object_functions(obj), image, pins)
        problems = ps2_call_check(placements, ps2_calls(obj), image, pins)
        placements = ps2_apply_calls(placements, problems)
        located = [p for p in placements if p.address is not None]
        if not located:
            results[name] = {"status": "not located", "exact": False, "functions": {p.function.name: None for p in placements}}
            print(f"| `{name}` | - | not located | | no |")
            details.extend(f"{name}: {p.function.name} (0x{p.function.size:X}) not located" for p in placements)
            continue
        total = sum(p.function.size for p in placements)
        code = sum(p.score * p.function.size for p in placements) / total if total else 100.0
        matched = sum(p.exact for p in placements)
        exact = matched == len(placements)
        low = min(p.address for p in located)
        high = max(p.address + p.function.size for p in located)
        print(f"| `{name}` | 0x{low:08X}-0x{high:08X} | {code:.2f} | {matched}/{len(placements)} | {'yes' if exact else 'no'} |")
        for p in placements:
            if p.exact:
                continue
            where = f" at 0x{p.address:08X}" if p.address is not None else ""
            shown = p.note or f"{p.score:.2f}%"
            details.append(f"{name}: {p.function.name} (0x{p.function.size:X}){where} {shown}")
        results[name] = {
            "status": None,
            "exact": exact,
            "code": round(code, 2),
            "functions": {p.function.name: (100.0 if p.exact else None if p.address is None else round(p.score, 2)) for p in placements},
            "calls": {
                function: [text for index in sorted(found) for text in found[index]]
                for function, found in sorted(problems.items())
            },
        }
    if details:
        print("\n" + "\n".join(f"- {line}" for line in details))
    print(f"\nObjects: {obj_dir}")
    return {"build": ps2_build, "units": results}


def m2c(args) -> None:
    gameware = args.gameware.resolve()
    host_root = args.host.resolve()
    host = Host(host_root, args.version)
    unit = host.units.get(args.unit)
    if not unit or not unit.get("target_path"):
        fail(f"{host_root.name} has no retail object for {args.unit}")
    asm = host.path(re.sub(r"/obj/(.*)\.o$", r"/asm/\1.s", unit["target_path"]))
    if not asm.is_file():
        fail(f"{asm}: no split assembly; build the host first")
    m2c_path = args.m2c or os.environ.get("M2C")
    if not m2c_path:
        fail("pass --m2c PATH/m2c.py or set M2C")
    cmd = [sys.executable, m2c_path, "--target", "ppc-mwcc-c"]
    if not args.no_context:
        tree = resolve_tree(gameware, args.tree)
        source = tree / "src" / f"{args.unit}.c"
        if source.is_file():
            out = gameware / "build" / "compare" / args.version
            out.mkdir(parents=True, exist_ok=True)
            template = unit if unit.get("base_path") else host.template()[0]
            pre = [*compiler_args(host.command(template), tree / "include", args.version, []), "-EP", str(source)]
            result = subprocess.run(pre, cwd=host_root, capture_output=True, text=True)
            if result.returncode != 0:
                fail(f"preprocess {source.name}:\n{result.stdout}{result.stderr}")
            context = out / f"{args.unit}.ctx.c"
            context.write_text(result.stdout)
            cmd += ["--context", str(context)]
            print(f"context: {context}", file=sys.stderr)
    for function in args.function:
        cmd += ["-f", function]
    sys.exit(subprocess.run([*cmd, str(asm)]).returncode)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Build gameware units with a host decomp's compiler and flags and compare them with that host's retail objects."
    )
    parser.add_argument("--gameware", type=Path, default=Path(__file__).resolve().parent.parent)
    sub = parser.add_subparsers(dest="command", required=True)

    diff = sub.add_parser("diff", help="compile units and diff them against the host's retail objects")
    diff.add_argument("version", choices=sorted(POISONED_INCLUDES))
    diff.add_argument("host", type=Path, help="host decomp checkout that splits this version")
    diff.add_argument("units", nargs="*", help="unit names (default: every unit in src/)")
    diff.add_argument("--tree", help="other tree root with src/ and include/ (default: this checkout)")
    diff.add_argument("--cflags", default="", help="flags appended after the host's flags")
    diff.add_argument("--source", type=Path, help="build this file instead of the tree's unit source")
    diff.add_argument("--platform", choices=["gc", "ps2"], default="gc",
                      help="ps2: compile with the PS2 compiler and place the functions in the game's PS2 ELF")
    diff.add_argument("--ps2-compiler", default=PS2_COMPILER)
    diff.add_argument("--ps2-compilers", type=Path, help="PS2: compilers root holding PS2/<id>/mwccps2.exe (default: <host>/build/ps2_compilers)")
    diff.add_argument("--ps2-pin", action="append", default=[], metavar="FUNC=0xADDR",
                      help="PS2: known start address of a function (repeatable)")
    diff.add_argument("--json", type=Path, help="also write per-unit and per-function results as JSON")
    diff.set_defaults(run=compare)

    decompile = sub.add_parser("m2c", help="run m2c on the host's retail assembly of one unit")
    decompile.add_argument("version", choices=sorted(POISONED_INCLUDES))
    decompile.add_argument("host", type=Path)
    decompile.add_argument("unit")
    decompile.add_argument("-f", "--function", action="append", default=[])
    decompile.add_argument("--tree", help="other tree root used as type context (default: this checkout)")
    decompile.add_argument("--no-context", action="store_true")
    decompile.add_argument("--m2c", help="path to m2c.py (default: $M2C)")
    decompile.set_defaults(run=m2c)

    args = parser.parse_args()
    args.run(args)


if __name__ == "__main__":
    main()
