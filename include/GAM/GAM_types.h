#pragma once

#include <stddef.h>
#include "HIE/HIE_types.h"
#include "MTH/MTH_types.h"
#include "GAM/GAMLst.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "FIL/FIL_Pub.h"

#include "acp_base.h"
#include "GAM/Macros.h"
#include "GAM/STRUCTUR/StdObjSt.h"

#include "GAM/Actions/StdGame.h"

#include "GAM/STRUCTUR/Objects.h"

#include "GAM/Objinit.h"

void __cdecl CAM_fn_vInitCameras(void);

void __cdecl CAM_fn_vCameraManagement(void);
ACP_tdxBool __cdecl CAM_fn_bSuperObjectIsACamera(HIE_tdstSuperObject *hSuperObj);

void *__cdecl CAM_fn_p_stGetViewPortManagement(long _lViewportNumber);

HIE_tdstSuperObject *__cdecl CAM_fn_hGetActiveCamera(long _lViewportNumber);

void __cdecl CAM_fn_vActualizeAViewport(long _lViewport);

#include "GAM/GameEng.h"

void __cdecl fn_vUpdateLight(struct HIE_tdstSuperObject_ *hSupObject);

void __cdecl fn_vTreatCharactersInSector(struct HIE_tdstSuperObject_ *hCharacter);

#include "GAM/Always.h"

extern HIE_tdstSuperObject *gp_stDynamicWorld;
extern HIE_tdstSuperObject *gp_stInactiveDynamicWorld;

extern void *GAM_PC_g_hEngineThread;

typedef unsigned char GAM_tdeEngineMode;
enum GAM_tdeEngineMode_
{
    E_EM_ModeInvalid = 0,
    E_EM_ModeStartingProgram,
    E_EM_ModeStoppingProgram,
    E_EM_ModeEnterGame,
    E_EM_ModeQuitGame,
    E_EM_ModeEnterLevel,
    E_EM_ModeChangeLevel,
    E_EM_ModeDeadLoop,
    E_EM_ModePlayerDead,
    E_EM_ModePlaying,
    E_EM_NbTotalEngineMode
};

#define GAM_C_MAX_NAME_LEVEL  30
#define GAM_C_NumberOfCounter 16

typedef unsigned char GAM_tdeInputMode;
typedef unsigned char GAM_tdeDisplayFixMode;

typedef struct GAM_tdstEngineTimerStructure_
{
    unsigned long ulTrameNumber;
    short         sTimerHandle;

    unsigned long ulCurrentTimerCount;
    unsigned long ulDeltaTimerCount;
    unsigned long a_ulCounter[GAM_C_NumberOfCounter];
    unsigned long ulUsefulDeltaTime;
    unsigned long ulPauseTime;
    MTH_tdxReal   xFrameLength;
    unsigned long ulRealTimeCountLow;
    unsigned long ulRealTimeCountHigh;
    unsigned long ulPauseRealTimeLow;
    unsigned long ulPauseRealTimeHigh;
    unsigned long ulTickPerMS;
} GAM_tdstEngineTimerStructure;

typedef struct GAM_tdstEngineStructure_
{
    GAM_tdeEngineMode eEngineMode;
    char              szLevelName[GAM_C_MAX_NAME_LEVEL];
    char              szNextLevelName[GAM_C_MAX_NAME_LEVEL];
    char              szFirstLevelName[GAM_C_MAX_NAME_LEVEL];
    GAM_tdeInputMode      eInputMode;
    GAM_tdeDisplayFixMode eDisplayFixMode;

    unsigned long     ulDisplayMode;
    GAM_tdstEngineTimerStructure stEngineTimer;

    GLD_tdhDevice     hGLDDevice;
    GLD_tdhViewport   hGLDViewport;
    GLD_tdstViewportAttributes stViewportAttr;
    struct GLI_tdstCamera_ *p_stGameViewportCamera;
    void              *hDrawSem;
    GLD_tdhViewport   hGLDFixViewport;
    GLD_tdstViewportAttributes stFixViewportAttr;

    GLI_tdstSpecificAttributesFor3D stFixAttributes3D;
    struct GLI_tdstCamera_ *p_stFixCamera;

    void              *a_hViewportArray;
    LST2_M_DynamicAnchorDeclaration(tdxHandleToNodeCamera) hCameraList;
    LST2_M_DynamicAnchorDeclaration(tdxHandleToFamilyList) hFamilyList;
    LST2_M_DynamicAnchorDeclaration(tdxHandleToAlwaysActiveCharacterNode) hAlwaysActiveCharactersList;
    HIE_tdstSuperObject *g_hMainActor;
    HIE_tdstSuperObject *g_hNextMainActor;
    HIE_tdstSuperObject *h_StdCamCaracter;
    void              *p_stLanguageTable;
    FIL_tdxHandleToFileNameList hLevelNameList;
    POS_tdstCompletePosition stMainCharacterPosition;
    POS_tdstCompletePosition stMainCameraPosition;

    long              lSubMapNumber;
    unsigned char     bEngineIsInPaused;
    unsigned char     bEngineHasInPaused;
    char              a_szLevelName[80][GAM_C_MAX_NAME_LEVEL];
    unsigned char     ucNumberOfLevels;
    unsigned char     ucCurrentLevel;
    unsigned char     ucPreviousLevel;
    unsigned char     ucExitIdToQuitPrevLevel;
    unsigned char     ucLevelGlobalCounter;
    ACP_tdxBool       xDemoMode;
    unsigned char     ucCurrentLanguage;
    unsigned char     ucNbLanguages;
    ACP_tdxBool       bEngineFrozen;
    ACP_tdxBool       bResurection;
    char              cCameraMode;
} GAM_tdstEngineStructure;

#ifdef ACP_PC_RETAIL_LAYOUT
#define GAM_M_AssertEngineOffset(field, off) \
    typedef char GAM_ct_assert_eng_##field[(offsetof(GAM_tdstEngineStructure, field) == (off)) ? 1 : -1]
GAM_M_AssertEngineOffset(eEngineMode,        0x000);
GAM_M_AssertEngineOffset(eInputMode,         0x05b);
GAM_M_AssertEngineOffset(eDisplayFixMode,    0x05c);
GAM_M_AssertEngineOffset(ulDisplayMode,      0x060);
GAM_M_AssertEngineOffset(stEngineTimer,      0x064);
GAM_M_AssertEngineOffset(hGLDDevice,         0x0d4);
GAM_M_AssertEngineOffset(hGLDViewport,       0x0d6);
GAM_M_AssertEngineOffset(stViewportAttr,     0x0d8);
GAM_M_AssertEngineOffset(hGLDFixViewport,    0x150);
GAM_M_AssertEngineOffset(stFixViewportAttr,  0x154);
GAM_M_AssertEngineOffset(stFixAttributes3D,  0x1c4);
GAM_M_AssertEngineOffset(p_stFixCamera,      0x1cc);
GAM_M_AssertEngineOffset(lSubMapNumber,      0x2b4);
GAM_M_AssertEngineOffset(bEngineIsInPaused,  0x2b8);
GAM_M_AssertEngineOffset(a_szLevelName,      0x2ba);
GAM_M_AssertEngineOffset(ucNumberOfLevels,   0xc1a);
GAM_M_AssertEngineOffset(ucCurrentLanguage,  0xc20);
GAM_M_AssertEngineOffset(cCameraMode,        0xc24);
typedef char GAM_ct_assert_eng_sizeof[(sizeof(GAM_tdstEngineStructure) == 0xc28) ? 1 : -1];

typedef char GAM_ct_assert_timer_delta[(offsetof(GAM_tdstEngineTimerStructure, ulDeltaTimerCount) == 0x0c) ? 1 : -1];
typedef char GAM_ct_assert_timer_useful[(offsetof(GAM_tdstEngineTimerStructure, ulUsefulDeltaTime) == 0x50) ? 1 : -1];
typedef char GAM_ct_assert_timer_tick[(offsetof(GAM_tdstEngineTimerStructure, ulTickPerMS) == 0x6c) ? 1 : -1];
typedef char GAM_ct_assert_timer_sizeof[(sizeof(GAM_tdstEngineTimerStructure) == 0x70) ? 1 : -1];
#endif

extern GAM_tdstEngineStructure g_stEngineStructure;

#define GAM_PC_g_hMainCharacterSO (g_stEngineStructure.g_hMainActor)

#define GAM_AA_engine_D4   OFFSET g_stEngineStructure + 0xD4
#define GAM_AA_engine_D6   OFFSET g_stEngineStructure + 0xD6
#define GAM_AA_engine_14C  OFFSET g_stEngineStructure + 0x14C
#define GAM_AA_engine_150  OFFSET g_stEngineStructure + 0x150

extern unsigned long GAM_g_ulQuitFlag;

#define GAM_g_bEngineIsInPaused      (g_stEngineStructure.bEngineIsInPaused)
#define GAM_g_lSubMapNumber          (g_stEngineStructure.lSubMapNumber)

#define GAM_g_bEngineFrozen          (g_stEngineStructure.bEngineFrozen)
#define GAM_g_ucCurrentLanguage      (g_stEngineStructure.ucCurrentLanguage)
#define GAM_g_ucLevelGlobalCounter   (g_stEngineStructure.ucLevelGlobalCounter)

#define GAM_g_ulDeltaTimerCount      (g_stEngineStructure.stEngineTimer.ulDeltaTimerCount)
#define GAM_g_xFrameLength           (g_stEngineStructure.stEngineTimer.xFrameLength)
#define GAM_g_sTimerHandle           (g_stEngineStructure.stEngineTimer.sTimerHandle)
#define GAM_g_ulAccumulatedTime      (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount)
#define GAM_g_a_ulCounter            (g_stEngineStructure.stEngineTimer.a_ulCounter)
#define GAM_g_ulUsefulDeltaTime      (g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime)
#define GAM_g_ulCurrentTimerCountLow (g_stEngineStructure.stEngineTimer.ulRealTimeCountLow)
#define GAM_g_ulCurrentTimerCountHigh (g_stEngineStructure.stEngineTimer.ulRealTimeCountHigh)
#define GAM_g_ulTimerScale           (g_stEngineStructure.stEngineTimer.ulTickPerMS)

#define GAM_g_ulPauseTimeAccumulated (g_stEngineStructure.stEngineTimer.ulPauseTime)
#define GAM_g_ulPauseTimeLow         (g_stEngineStructure.stEngineTimer.ulPauseRealTimeLow)
#define GAM_g_ulPauseTimeHigh        (g_stEngineStructure.stEngineTimer.ulPauseRealTimeHigh)

extern long GAM_g_lCurrentFrameSave;

extern unsigned long GAM_PC_g_ulActualizeClockHookGate;

extern unsigned char g_ucGameModuleId;

#define GAM_g_ulEngineTrameNumber   (g_stEngineStructure.stEngineTimer.ulTrameNumber)

tdxHandleToAlwaysActiveCharacterNode fn_hGetFirstAlwaysActiveCharNode(void);
HIE_tdstSuperObject *fn_hGetCharacterInAlwaysActiveCharacterNode(tdxHandleToAlwaysActiveCharacterNode hCharNode);
tdxHandleToAlwaysActiveCharacterNode fn_hGetNextAlwaysActiveCharNode(tdxHandleToAlwaysActiveCharacterNode hCharNode);

static __inline ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(
    HIE_tdstSuperObject *hCharacter)
{
    return (ACP_tdxBool)fn_bStandardGameIsAlwaysActive(
        M_GetMSHandle(hCharacter, StandardGame));
}

void                fn_vChangeEngineMode(GAM_tdeEngineMode ucMode);
GAM_tdeEngineMode   GAM_fn_ucGetEngineMode(void);

unsigned char       GAM_fn_bIsStoppingProgram(void);
unsigned char       GAM_fn_bIsDesInitMode(void);

#include "GAM/Basic.h"
unsigned long       fn_ulDetermineUsefulDT(void);
#include "GAM/Clock.h"
#include "GAM/Initeng.h"

void                fn_vChooseTheGoodInit(void);
void                fn_vChooseTheGoodDesInit(void);

void                fn_lInitSoundForAnim(void);
void                fn_vInitMicrosFunction(void);
void                fn_vFirstTimeInitCollisionGeometricObject(void);
unsigned char       fn_bPlayerSaveGameAll(void);
unsigned char       fn_bLevelSaveGameAll(void);
unsigned char       fn_bLoadPlayerSaveGameAfterLoadLevel(void);

unsigned char       SNA_PC_fn_ucGetLoadType(void);
void                GAM_PC_fn_vRewindEngineClock(void);
void                GAM_PC_fn_vInitEngineModules(void);
void                fn_v_InitInterpol(void);
void                SHW_fn_vInitShadow(GLD_tdhDevice _hGLDDevice);

void               *CS_fn_hGetZdxList(unsigned char ucZoneType, void *hSuperObject);
void               *CS_fn_hGetActivationList(unsigned char ucZoneType, void *hSuperObject);
void               *CS_fn_hGetActivationListInCollSet(unsigned char ucZoneType, void *hCollSet);
void               *fn_hGetCurrentZoneSetOfType(unsigned char ucZoneType, void *hCollSet);
void                fn_vSetCurrentZoneSetOfType(unsigned char ucZoneType, void *hCollSet, void *hCurrentZoneSet);
unsigned long       CS_fn_ulGetPrivilegedActivationZoneInCollSet(unsigned char ucZoneType, void *hCollSet);
void                CS_fn_vSetPrivilegedActivationZoneInCollSet(unsigned char ucZoneType, void *hCollSet, unsigned long ulFB);
void                CS_fn_vSetPrivilegedActivationZone(unsigned char ucZoneType, void *hCollSet, short wIndex, unsigned char ePrivilege);
unsigned char       CS_fn_eGetPrivilegedActivationZone(unsigned char ucZoneType, void *hCollSet, short wIndex);

long                fn_lGetZdxListNumberOfElements(unsigned char ucZoneType, void *hSuperObj);

unsigned char       fn_eGetPrivilegedActivationZoneOfCharacter(unsigned char ucZoneType, void *hCharacter, short xIndex);

ACP_tdxBool         fn_bIsAllDefaultPrivilegedActivationZoneOfCharacter(unsigned char ucZoneType, void *hCharacter);

void               *fn_p_stGetCurrentZoneSetOfType2(unsigned char ucZoneType, void *hSuperObj);

ACP_tdxHandleOfObject fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType, unsigned short uwIndex, void *hSuperObj);

ACP_tdxHandleOfObject fn_hMakeOneObjectFromManyOthers(unsigned char ucZoneType, void *hCharacter, ACP_tdxHandleOfObject hTargetObject);

ACP_tdxHandleOfObject fn_hStaticMakeOneObjectFromManyZdx(unsigned char ucZoneType, void *hCharacter);
void                fn_vCollSetInitValueSAI(void *hCollSet);
void                fn_vCollSetFreeInitValueSAI(void *hCollSet);
struct tdstCollSet_ *fn_h_CollSetRealAlloc(void);
void                fn_vCollSetFree(struct tdstEngineObject_ *p_stObject);
void                fn_vCollSetDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
void                fn_vCorrectAllActivationLists(struct tdstEngineObject_ *p_stObject);
void                fn_vCollSetInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);

unsigned long       GAM_PC_fn_ulGetQuitFlag(void);

void *GAM_fn_hGetWindowHandle(void);

void fn_vInsertActorInDynamicHierarchy(HIE_tdstSuperObject *_hCharacter, ACP_tdxBool _bNewInsert);

extern HIE_tdstSuperObject *g_hSOCurrentMainSector;
extern HIE_tdstSuperObject *g_hSOPreviousMainSector;

void fn_vFillDynamicHierarchy(HIE_tdstSuperObject *_hSOCurrentSector, ACP_tdxBool _bInit);

void fn_vUpdateDynamicHierarchy(void);

void fn_vTreatDynamicHierarchy(HIE_tdstSuperObject *hSuperObj,
                                   HIE_tdstSuperObject *hMainChar,
                                   MTH3D_tdstVector *p_stMainCharTranslation);
void fn_vTreatDynamicHierarchyOfPlatForms(HIE_tdstSuperObject *hSuperObj);

void fn_vDisplayFix(void);

#include "GAM/ia_dnm.h"

void __cdecl TFMT_ucClearNumberOfCurrentTextAffiche(HIE_tdstSuperObject *p_SuperObjPersoTreated);
