



































#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include "GAM/GameEng.h"
#include "MMG/Specif/PC_SNAReloc.h"
#include "AI/Specif/PC_Procedur.h"
#include "MMG/Specif/PC_Init.h"
#include "AI.h"
#include "SPO/HieExt.h"
#include "GAM/Specif/PC_Init.h"
#include "GLI/Specif/PC_Globals.h"
#include "VIG/Specif/PC_Vignette.h"
#include "MMG/Specif/PC_DscFile.h"
#include "GAM/Micros.h"
#include "GAM/GamOpt.h"
#include "GAM/Specif/PC_Session.h"
#include "MGT/Specif/PC_MGT.h"
#include "GAM.h"

#include "GLI/Specif/PC_DevVpt.h"
#include "GAM/ToolCam.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/effect.h"
#include "GAM/TextFrmt.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "GEO/GeoBdVol.h"
#include "ERM/CpaError.h"


#include "GAM/ErrGame.h"
#include "GAM/Specif/PC_WinMain.h"


#if defined(RAYMAN2_LANGUAGE_ONCE)
#endif
#if defined(RAYMAN2_ADVANCED_SETTINGS)
#endif
#if defined(RAYMAN2_DREAMCAST_LEVELS)
#endif
#include "SPO.h"

#include "POS.h"
#include "GAM/PlayAnim.h"
#include "SAI/SAI.h"
#include "GLI/Init_Gli.h"
#include "SHW/ShwFunct.h"
#include "GLI/watrplan.h"
#include "GLI/light.h"
#include "GLI/Camera.h"
#include "FON/fonfont.h"

#include "GAM/Always.h"
#include "GAM/ZeMem.h"
#include "SND/sndtype.h"
#include "SND/sndfile.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "GAM/Family.h"
#include "GAM/ObjType.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MTH/MTH3D.h"
#include "COL/OctreeGO.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "GLI.h"
#include "GAM/Basic.h"
#include "SND/SND.h"
#include "AGO/AGO_pub.h"
#include "GEO/GeoMem.h"
#include "TMP/Tmp_Ext.h"
#include "GAM/Actions/Dynam.h"
#include "MOR/MOR.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/MS_Micro.h"
#include "MGT/MGTProto.h"
#include "GLI/Object.h"



HIE_tdxHandleToSuperObject g_hLoadedSuperObjectRoot = NULL;

#include "GAM/MainChar.h"
#include "cdapfn.h"

CDAPFN_DECLARE_GLOBAL(fn_vInitDeadLoop);
CDAPFN_DEFINE_RECORDS(fn_vInitDeadLoop);


typedef struct _tdstFixInfo_
{
	unsigned long ulNbObject;
	struct tdstEngineObject_ *a20_stObjects[20];
} _tdstFixInfo;
_tdstFixInfo g_stFixInfo;

ACP_tdxBool g_bBeginMapSoundEventFlag=FALSE;

SND_tduRefEvt g_stBeginMapSoundEvent;


























































#include "AI/AI_Proto.h"
#include "GAM/GamSave.h"
#include "GAM/Specif/PC_GamSave.h"





























#include "IPT/IPT_Str.h"
#include "IPT/IPT.h"
#include "GAM/STRUCTUR/Input_s.h"




















#include "FON/FonPub.h"

#include "SND/sound3D.h"
#include "SND/sndldbin.h"





#include "GLI/GLI_Defn.h"


#include "GAM/STRUCTUR/Engmode.h"












#include "GAM/Micros.h"


































#include "IPT/IPT_Str.h"




#include "GAM/Basic.h"
#include "IPT/IPT_Main.h"
#include "SCT/SectExt.h"
#include "SND/sound3D.h"
#include "GAM/Actions/3dData.h"
#include "GLD/GLD_Pub.h"
#include "MOR/MOR.h"



extern POS_tdstCompletePosition *POS_g_p_stIdentityMatrix;














extern void AGO_vInit(void);
extern void GLI_fn_vDoCompleteFadeOut(long lNbFrames);
extern void fn_vDestructAllFatherSonLinks(void);
extern void fn_vKillAllAlways(void);


void CDAPFN0506_X_fn_vInitDeadLoop(void)
{
    CDAPFN_ENDMARK_X(fn_vInitDeadLoop);
}


void fn_vInitDeadLoop(void)
{
    int                  i;
    unsigned char        ucViewport;
    SND_tduRefEvt        uSoundEvent;
    HIE_tdstSuperObject *hMaincharacter;

    g_stEngineStructure.stEngineTimer.ulTrameNumber = 0;
    g_stEngineStructure.bEngineFrozen = 0;
    g_stEngineStructure.cCameraMode = 0;
    fn_vStartEngineClock();
    fn_vReinitTheStaticHierarchie((HIE_tdstSuperObject *)SECT_hFatherSector);
    for (ucViewport = 0; ucViewport < 4; ucViewport++)
        CAM_fn_vActualizeAViewport(ucViewport);
    SECT_fn_vInitActivationSector((HIE_tdstSuperObject *)g_hLoadedSuperObjectRoot);

    if (g_stEngineStructure.eEngineMode != EM_ModeEnterLevel && g_stEngineStructure.eEngineMode != EM_ModeEnterGame)
    {
        hMaincharacter = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
        if (M_GetMSHandle(hMaincharacter, StandardGame)->ucHitPoints > 0)
        {
            SAI_fn_bInitAllWhen(SAI_eInitWhenPlayerDead);
            fn_vInitAllObjectsWhenPlayerDead();
            IPT_fn_vActivateAllEntryElements();
        }
        else
        {
            fn_vReinitTheMap();
            fn_vInitAllObjectsWhenMapJustLoaded();
        }

        if (g_stEngineStructure.bResurection)
        {
            *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(hMaincharacter, 3dData)) = g_stEngineStructure.stMainCharacterPosition;
            if (g_stEngineStructure.h_StdCamCaracter != NULL)
                *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(g_stEngineStructure.h_StdCamCaracter, 3dData)) = g_stEngineStructure.stMainCameraPosition;
        }
        g_stEngineStructure.bResurection = 0;
        for (i = 0; i < 4; i++)
            g_a_hSOCurrentMainSector[i] = NULL;
        GLI_cGlobalFogIsOn = 0;
        GLI_vInitWaterplaneModule();
    }

    fn_vReputCharacterSuperObjectAtTheWorld(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()));

    if (g_stEngineStructure.eEngineMode == EM_ModeDeadLoop && g_bBeginMapSoundEventFlag)
    {
        uSoundEvent.pstPtr = GAM_p_stGetBlockEventSlotMemory(0);
        SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, uSoundEvent, 0, NULL);
    }

    GAM_MultiVP_fn_vInitMultiPlayerMode();
    IPO_fn_vLevelReInitRLI();
    CAM_fn_vAssignCameraToAViewport(4, g_stEngineStructure.h_StdCamCaracter);
    CDAPFN_ENDMARK(fn_vInitDeadLoop);
}


void fn_vDesInitDeadLoop(void)
{
    GLI_fn_vDoCompleteFadeOut(4);
    fn_vDestructAllFatherSonLinks();
    fn_vKillAllAlways();
    AGO_vInit();
}

void FUN_0049B370(void);
short fn_hGetGLDDevice(long lDevice);
void WPG_fn_vReinitAllGraphs(void);
void GLI_fn_vInitInstantFadeIn(unsigned long ulNumberOfFrame);
void fn_vReInitAllDynamicAlwaysActiveState(void);
extern int iNumLoop;
extern unsigned char g_ucDebugCamera;
unsigned char g_bFrozenWhenStart = 0;


void fn_vReinitTheMap(void)
{
    unsigned char uc_ViewPortIndex;
    int           i;

    FUN_0049B370();
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    SND_fn_vKillAllObjectTypeSound(g_lSoundObjectTypeAnim);
    SND_fn_vKillAllObjectTypeSound(g_lSoundObjectTypeVoice);
    fn_vRemoveAllMicros();
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCharacterPosition);
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCameraPosition);
    g_stEngineStructure.bResurection = 0;
    fn_vKillAllAlways();
    fn_vDestructAllFatherSonLinks();
    SAI_fn_bInitAllWhen(0x10);
    fn_vForceReinitAllObjects();
    fn_vReinitTheStaticHierarchie((HIE_tdstSuperObject *)SECT_hFatherSector);
    WPG_fn_vReinitAllGraphs();

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < 4; uc_ViewPortIndex++)
        CAM_fn_vActualizeAViewport(uc_ViewPortIndex);

    GLI_vInitWaterplaneModule();
    if (g_bBeginMapSoundEventFlag)
        GAM_fn_vSaveBlockEventSlotMemory(g_stBeginMapSoundEvent.pstPtr, 0);

    MOR_fn_vRemoveAllMorphedObjects();
    GLI_cGlobalFogIsOn = 0;
    SPO_ReinitSuperimposedArray();
    iNumLoop = 0;
    for (i = 0; i < 4; i++)
        g_a_hSOCurrentMainSector[i] = NULL;

    IPT_fn_vActivateAllEntryElements();
    TFMT_vInitTextAfficheStructure();
    AGO_vInit();

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < 4; uc_ViewPortIndex++)
        GLD_bClearViewportWithChoice(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], 1);

    fn_vStartEngineClock();
    if (g_bFrozenWhenStart)
    {
        fn_vSaveEngineClock();
        g_stEngineStructure.bEngineFrozen = 1;
    }

    SECT_fn_vInitActivationSector((HIE_tdstSuperObject *)g_hLoadedSuperObjectRoot);

    if (g_ucDebugCamera)
    {
        g_ucDebugCamera = 0;
        CAM_fn_vAssignCameraToAViewport(0, g_stEngineStructure.h_DbgCamCharacter);
        CAM_fn_vAssignCameraToAViewport(1, g_stEngineStructure.h_StdCamCaracter);
        g_stEngineStructure.h_StdCamCaracter = g_stEngineStructure.h_DbgCamCharacter;
    }

    fn_vReInitAllDynamicAlwaysActiveState();
    IPO_fn_vLevelReInitRLI();
    GLI_fn_vInitInstantFadeIn(4);
}

/* 0x0042BFC0 */
unsigned char EngineIsFrozen(void)
{
    return g_stEngineStructure.bEngineFrozen;
}


































































/* 0x0042B880 */
void fn_vInitGameLoop(void)
{
    unsigned char ucEngineMode;

    ucEngineMode = g_stEngineStructure.eEngineMode;

    GAM_fn_vSetEngineInLevelMode();

    fn_vReinitEngineClock();
    HIE_fn_vInitGlobalMatrixFrameCounter(0);

    if (fn_bIsNextLevelNameValid())
    {
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vFreeNextLevelName();
    }
    else
    {
        fn_vSetLevelName(fn_p_szGetFirstLevelName());
    }

    fn_vInitAllObjectsWhenNewGameStart();
    SAI_fn_bInitAllWhen(1);

    fn_vChangeEngineMode(5);

    fn_vInitLevelLoop();
    fn_vChangeEngineMode(ucEngineMode);

    fn_vTestUnusedComport();
    TFMT_vInitTextAfficheStructure();
    GAM_MultiVP_fn_vInitMultiPlayerMode();
}

void fn_vReinitTheStaticHierarchie(HIE_tdstSuperObject *hSuperObject);





















extern int iNumLoop;




void fn_vInitSoundStruct(unsigned long *p_aContext);


void *fn_hGetDrawSemaphore(void);

GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);

GLD_tdhViewport fn_hGetGLDViewport(unsigned long _ulValue);
/* 0x0042BF30 */
void fn_vReinitTheStaticHierarchie(HIE_tdstSuperObject *hSuperObject)
{
    HIE_tdstSuperObject *hChild;

    HIE_fn_vSetSuperObjectDrawMask(hSuperObject, HIE_fn_lGetSuperObjectDrawMask(hSuperObject) | ~GLI_C_lHasNoMirror);
    for (hChild = hSuperObject->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        fn_vReinitTheStaticHierarchie(hChild);
    }
}


/* 0x0042BF60 */
void fn_vVerifySomeProgramVariables()
{

	if (  (g_a_stStructureHandleFunction[(long)(sizeof(tdstEngineObject)/sizeof(void*))].p_fn_vCopyCloneMSFunction!=(tdfn_vCopyCloneMSFunction *)0x00000001)
		||(g_a_stStructureHandleFunction[(long)(sizeof(tdstEngineObject)/sizeof(void*))].p_fn_ulSizeOfFunction!=(tdfn_ulSizeofHandleFunction *)0x00000002)
		||(g_a_stStructureHandleFunction[(long)(sizeof(tdstEngineObject)/sizeof(void*))].p_fn_vAllocFunction!=(tdfn_vAllocHandleFunction *)0x00000003)
		||(g_a_stStructureHandleFunction[(long)(sizeof(tdstEngineObject)/sizeof(void*))].p_fn_vFreeFunction!=(tdfn_vAllocHandleFunction *)0x00000004)
		||(g_a_stStructureHandleFunction[(long)(sizeof(tdstEngineObject)/sizeof(void*))].p_fn_vInitFunction!=(tdfn_vInitHandleFunction *)0x00000005)
		||(g_a_stStructureHandleFunction[(long)(sizeof(tdstEngineObject)/sizeof(void*))].p_fn_vDesinitFunction!=(tdfn_vInitHandleFunction *)0x00000006)
		)
	{
		M_GameFatalError(E_uwGameVerifySomeProgramVariableHandleFunction);
	}
}


#include "CMP/Specif/PC_Codec.h"








static unsigned char GAM_PC_g_ucFirstLevelLoadDone = 0;









static unsigned long GAM_PC_g_ulBeforeFirstInitLevelLoop = 1;


extern tdstEngineObject *g_AlphabetCharacterPointer;
#include "GAM/Objinit.h"
#include "GAM/Macros.h"
#include "GAM/Initeng.h"
#include "SCT/SectExt.h"
#include "GAM/Actions/SectInfo.h"
#include "SHW/ShwConst.h"

extern ACP_tdxHandleOfMaterial     g_hShadowPolygonVisualMaterial;
extern GMT_tdxHandleToGameMaterial g_hShadowPolygonGameMaterialInit;
extern GLI_tdstTexture             *g_p_stTextureOfTextureShadow;

extern ACP_tdxHandleOfElement      g_p_hHandleOfElementForShadow[SHW_C_xNbMaxOfShadows];
extern ACP_tdxHandleOfObject       g_p_hHandleOfGeometricShadowObject[SHW_C_xNbMaxOfShadows];
#include "SND/sndldbin.h"
#include "GLI/Specif/PC_Texture.h"
void __cdecl GAM_PC_fn_vReseedLoadTables(void);
#include "GAM/GamSave.h"

extern ACP_tdxBool g_bInGameMenu;





void  fn_vLastDeinitMorphTaskList();







#include "acp_base.h"
#include <stddef.h>
#ifdef ACP_PC_RETAIL_LAYOUT
#define GAM_M_AssertEngineOffset(field, off) \
    typedef char GAM_ct_assert_eng_##field[(offsetof(tdstEngineStructure, field) == (off)) ? 1 : -1]
GAM_M_AssertEngineOffset(eEngineMode,        0x000);
GAM_M_AssertEngineOffset(eInputMode,         0x05b);
GAM_M_AssertEngineOffset(eDisplayFixMode,    0x05c);
GAM_M_AssertEngineOffset(ulDisplayMode,      0x060);
GAM_M_AssertEngineOffset(stEngineTimer,      0x064);
GAM_M_AssertEngineOffset(ucNumberOfPlayersInMultiMode, 0x0d4);
GAM_M_AssertEngineOffset(hGLDDevice, 0x0e8);
GAM_M_AssertEngineOffset(a_hGLDViewport, 0x0ea);
GAM_M_AssertEngineOffset(a_stViewportAttr, 0x0f4);
GAM_M_AssertEngineOffset(a_hGLDFixViewport, 0x338);
GAM_M_AssertEngineOffset(a_stFixViewportAttr, 0x344);
GAM_M_AssertEngineOffset(a_stFixAttributes3D, 0x574);
GAM_M_AssertEngineOffset(hCameraList, 0x5dc);
GAM_M_AssertEngineOffset(hDrawSem, 0x5e8);
GAM_M_AssertEngineOffset(hFamilyList, 0x5ec);
GAM_M_AssertEngineOffset(hMainCharacterList, 0x604);
GAM_M_AssertEngineOffset(lSubMapNumber, 0x6c8);
GAM_M_AssertEngineOffset(bEngineIsInPaused, 0x6cc);
GAM_M_AssertEngineOffset(a_szLevelName, 0x6cf);
GAM_M_AssertEngineOffset(ucNumberOfLevels, 0x1300);
GAM_M_AssertEngineOffset(ucCurrentLanguage, 0x1306);
GAM_M_AssertEngineOffset(cCameraMode, 0x130a);
GAM_M_AssertEngineOffset(ulNumberOfSOLLoaded, 0x1310);
typedef char GAM_ct_assert_eng_sizeof[(sizeof(tdstEngineStructure) == 0x1324) ? 1 : -1];
typedef char GAM_ct_assert_timer_delta[(offsetof(tdstEngineTimerStructure, ulDeltaTimerCount) == 0x0c) ? 1 : -1];
typedef char GAM_ct_assert_timer_useful[(offsetof(tdstEngineTimerStructure, ulUsefulDeltaTime) == 0x50) ? 1 : -1];
typedef char GAM_ct_assert_timer_tick[(offsetof(tdstEngineTimerStructure, ulTickPerMS) == 0x6c) ? 1 : -1];
typedef char GAM_ct_assert_timer_sizeof[(sizeof(tdstEngineTimerStructure) == 0x70) ? 1 : -1];
#undef GAM_M_AssertEngineOffset
#endif
