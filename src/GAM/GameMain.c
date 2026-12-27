#define D_GameGlobals

#include "ERM/CpaError.h"
#include "GAM.h"
#include "GAM/ObjType.h"
#include "GAM/STRUCTUR/Input_s.h"
#include "GAM/GameEng.h"
#include "GAM/Actions/3dData.h"
#include "GAM/ErrGame.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/Brain.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Always.h"
#include "GAM/Specif/PC/DspFix.h"

#undef D_GameGlobals

extern unsigned long FUN_00443990(void);
extern void FUN_004439a0(struct tdstEngineObject_ *p_stObject);
extern void FUN_004439f0(struct tdstEngineObject_ *p_stObject);
extern void FUN_00443a30(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit);
extern void FUN_00443ad0(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit);
extern void FUN_00443b00(struct tdstEngineObject_ *p_stObjectDest, struct tdstEngineObject_ *p_stObjectSrc);

tdstStructureHandleFunction g_a_stStructureHandleFunction[]
=
{

 {fn_v3dDataCopyClone,fn_ul3dDataSizeOf,fn_v3dDataAlloc,fn_v3dDataFree,fn_v3dDataInit,fn_v3dDataDesinit},

 {fn_vStdGameCopyClone,fn_ulStdGameSizeOf,fn_vStdGameAlloc,fn_vStdGameFree,fn_vStdGameInit,fn_vStdGameDesinit},

 {fn_vDynamCopyClone,fn_ulDynamSizeOf,fn_vDynamAlloc,fn_vDynamFree,fn_vDynamInit,fn_vDynamDesinit},

 {fn_vBrainCopyClone,fn_ulBrainSizeOf,fn_vBrainAlloc,fn_vBrainFree,fn_vBrainInit,fn_vBrainDesinit},

 {CAM_fn_vCineinfoCopyClone,CAM_fn_ulCineinfoSizeOf,CAM_fn_vCineinfoAlloc,CAM_fn_vCineinfoFree,CAM_fn_vCineinfoInit,CAM_fn_vCineinfoDesinit},

 {fn_vCollSetCopyClone,fn_ulCollSetSizeOf,fn_vCollSetAlloc,fn_vCollSetFree,fn_vCollSetInit,fn_vCollSetDesinit},

 {fn_vMSWayCopyClone,fn_ulMSWaySizeOf,fn_vMSWayAlloc,fn_vMSWayFree,fn_vMSWayInit,fn_vMSWayDesinit},

 {fn_vLightCopyClone,fn_ulLightSizeOf,fn_vLightAlloc,fn_vLightFree,fn_vLightInit,fn_vLightDesinit},

 {fn_vSectInfoCopyClone,fn_ulSectInfoSizeOf,fn_vSectInfoAlloc,fn_vSectInfoFree,fn_vSectInfoInit,fn_vSectInfoDesinit},

 {fn_vMicroCopyClone,fn_ulMicroSizeOf,fn_vMicroAlloc,fn_vMicroFree,fn_vMicroInit,fn_vMicroDesinit},

 {fn_vMSSoundCopyClone,fn_ulMSSoundSizeOf,fn_vMSSoundAlloc,fn_vMSSoundFree,fn_vMSSoundInit,fn_vMSSoundDesinit},

 {FUN_00443b00,FUN_00443990,FUN_004439a0,FUN_004439f0,FUN_00443a30,FUN_00443ad0},

 {(tdfn_vCopyCloneMSFunction*)0x00000001,(tdfn_ulSizeofHandleFunction *)0x00000002,(tdfn_vAllocHandleFunction *)0x00000003,(tdfn_vAllocHandleFunction *)0x00000004,(tdfn_vInitHandleFunction *)0x00000005,(tdfn_vInitHandleFunction *)0x00000006}
};

unsigned char g_ucGameModuleId
= C_ucModuleNotInitialized;

unsigned long g_SCR_a9MemTable[9]
={0,0,0,0,0,0,0,0,0}
;

tdstAlways g_stAlways
	= {  0L, NULL, NULL, 0L, NULL, NULL, NULL}
;

tdstDisplayVignetteDuringPlaying g_stDisplayVignetteDuringPlaying;
