#include "GAM.h"
#include "SPO/HieExt.h"
#include "GAM/Actions/StdGame.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "ERM/CpaError.h"
#include "SND/SND.h"
#include "MGT/MGT.h"
#include "GAM/PlayAnim.h"
#include "GAM/ChanList.h"
#include "GLI/Material.h"
#include "GLI/Texture.h"
#include "GLI.h"
#include "GLI/send.h"
#include "GLI/Specif/PC_DevVpt.h"
#include "GLI/watrplan.h"
#include "GLI/GLD.h"
#include "GEO/Culling.h"
#include "GLI/light.h"
#include "AGO/AGO.h"
#include "MOR/MOR.h"
#include "GAM/Micros.h"
#include "SCT/SectExt.h"
#include "GAM/AlwAct.h"
#include "MEC.h"
#include "GAM/ToolCam.h"
#include "GAM/ZdxStuff.h"
#include "PRF.h"

#include "GAM/STRUCTUR/Engmode.h"

#include "MEC/dnmcame.h"

#include "GAM/PlayAnim/PlayAnim.h"

#include "GAM/effect.h"
#include "GAM/Actions/MSPrtSrc.h"

#include "GAM/Actions/SectInfo.h"

#include "GAM/Actions/cineinfo.h"

char gc_EraseBackground=1;
#include <windows.h>
#include "GAM/Specif/PC_DrawLock.h"

#include "SHW/ShwFunct.h"

#include "GAM/Specif/PC_WinMain.h"

#include "GLI/Object.h"

#include "GAM/ErrGame.h"

#include "GAM/Macros.h"

#include "GAM/DspFix.h"
#include "GLI/Specif/PC_UDraw.h"

GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);

void fn_vUpdateDynamicHierarchy(void);

void __cdecl GEO_fn_vMorphAddInMainLoop(void);

extern ACP_tdxBool g_bInGameMenu;

#include "GAM/CINE.h"
#include "GAM/MainChar.h"

extern unsigned short g_DEMO_KeybTest;
extern HIE_tdstSuperObject *g_a_hSOCurrentMainSector[4];
void fn_vTreatCharactersInSector(HIE_tdstSuperObject *hCharacter);
void GAM_fn_vUpdateTooFarFlag(HIE_tdstSuperObject *_hSO);
extern void GAM_fn_vInitTableOfMovedOnes(void);
void FUN_0043E660(HIE_tdstSuperObject* hSectorSO);
void FUN_0043E6A0(HIE_tdstSuperObject* hSectorSO);
void FUN_0043E6E0(void);
void FUN_0043E700(unsigned char _bIsAnInit);
extern void CINE_CheckEndCineActor(CINE_tdstCineActor *hActor);
extern void PLA_fn_vRefreshFrameNumber(HIE_tdstSuperObject *p_stSuperObject);
extern void DEMO_fn_vGetACompleteCharacterPosition(HIE_tdstSuperObject *hSO);
extern unsigned char DEMO_fn_bUpdateDynamicHierarchy(void);

void GAM_fn_vUpdateDynamicHierarchy_New(void);
extern void fn_vTreatDynamicHierarchyOfPlatForms(HIE_tdstSuperObject *hSuperObj);
static __inline HIE_tdstSuperObject *fn_hGetFixedCamera(void)
{
    return g_stEngineStructure.stCineManager != NULL ? g_stEngineStructure.stCineManager->gp_stSPOHandleCamera : NULL;
}

void fn_vTreatCharactersInSector(HIE_tdstSuperObject *hCharacter)
{
    ACP_tdxBool bSectorChange = TRUE;
    MS_tdxHandleTo3dData h_Current3dData;
    unsigned long ulCurrentBits;
    ACP_tdxBool bNoDisplay;
    struct tdstAnim3d_ *p_stCurrentAnim;
    struct tdstState_ *p_stCurrentState;
    ACP_tdxBool bSkip;
    struct DNM_stDynamics *p_stDynamic;
    MS_tdxHandleToDynam h_Dynam;

    M_GetMSHandle(hCharacter, StandardGame)->ulLastTrame = g_stEngineStructure.stEngineTimer.ulTrameNumber;

    if (MC_fn_ucIsCharacterInMainCharacterList(hCharacter) && g_ucIsEdInGhostMode)
        return;

    if (g_DEMO_KeybTest != 2)
    {
        h_Current3dData = M_GetMSHandle(hCharacter, 3dData);
        if (h_Current3dData != NULL)
        {
            ulCurrentBits = M_GetMSHandle(hCharacter, StandardGame)->ulCustomBits;
            p_stCurrentState = h_Current3dData->h_CurrentState;
            p_stCurrentAnim = p_stCurrentState ? fn_p_stGetAnimInState(p_stCurrentState) : NULL;
            bNoDisplay = (ACP_tdxBool)((p_stCurrentAnim == NULL)
                || ((ulCurrentBits & 0x2000) && (hCharacter->lNumberOfElementsDyn > 0))
                || ((ulCurrentBits & 0x800) && (ulCurrentBits & 0x1001))
                || ((ulCurrentBits & 0x40000) && fn_bStandardGameIsTooFar(M_GetMSHandle(hCharacter, StandardGame))));
            if (h_Current3dData->h_CurrentCineActor != NULL)
                bNoDisplay = FALSE;

            if (!bNoDisplay || (ulCurrentBits & 0x800000))
            {
                bSkip = PLA_fn_bSkipCurrentFrame(hCharacter);
                bSkip &= !h_Current3dData->bAnimMatrixChanged;
                bSkip |= h_Current3dData->ucFlagEndState;
                if (h_Current3dData->h_CurrentCineActor != NULL && h_Current3dData->h_CurrentCineActor->bPlayingAnim)
                    CINE_CheckEndCineActor(h_Current3dData->h_CurrentCineActor);
                bSkip &= !fn_bSubAnimRunning(hCharacter);
                if (!bSkip && h_Current3dData->ucFlagEndState)
                    h_Current3dData->xCurrentFrame = (unsigned short)(h_Current3dData->h_CurrentState->p_stAnim->uwNumberOfFrames - 1);
                if (!bSkip)
                    PLA_fn_bDoAnimPlayerForCharacter(hCharacter, bNoDisplay, FALSE);
                else
                    PLA_fn_vRefreshFrameNumber(hCharacter);
            }
            else
                bSkip = TRUE;
            fn_vMakeCharacterReact(hCharacter);
            if (M_GetMSHandle(hCharacter, StandardGame) == NULL)
                return;
        }
    }
    else
        DEMO_fn_vGetACompleteCharacterPosition(hCharacter);

    fn_vUpdateLight(hCharacter);

    if (g_ucIsEdInGhostMode && CAM_fn_bSuperObjectIsACamera(hCharacter))
    {
        fn_vSectInfoSetCurrentSector(M_GetMSHandle(hCharacter, SectInfo), fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo)));
        fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter, SectInfo)), hCharacter);
    }
    else if (!((hCharacter->ulFlags & HIE_C_Flag_ulSuperimposed)
        || (CAM_fn_bSuperObjectIsACamera(hCharacter) && g_stEngineStructure.cCameraMode == C_CamModeLook
            && (M_GetMSHandle(hCharacter, Cineinfo)->hWork->uwDNMFlags & DNM_CAM_C_NoObstacle))))
    {
        h_Dynam = M_GetMSHandle(hCharacter, Dynam);
        if (h_Dynam != NULL)
        {
            p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
            if (p_stDynamic != NULL)
            {
                if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic) && DNM_M_bDynamicsIsCollide(p_stDynamic))
                    bSectorChange = (ACP_tdxBool)(DNM_M_cDynamicsGetCollideCounter(p_stDynamic) == 0);
                else
                    bSectorChange = TRUE;
            }
        }
        if (bSectorChange)
            GAM_fn_vSectInfoTestChangeSectorForCharacter(hCharacter);
    }
}

void fn_vTreatDynamicHierarchy(HIE_tdstSuperObject* hSuperObj, HIE_tdstSuperObject* hMainChar, MTH3D_tdstVector* p_stMainCharTranslation)
{
    struct tdstStandardGame_* hStdGame;
    tdstEngineObject* p_stObj;
    HIE_tdstSuperObject* hPrevChild;
    HIE_tdstSuperObject* hNextChild;
    HIE_tdstSuperObject* hChild;

    if (hSuperObj->ulTypeOfLinkedObject == 2)
    {
        p_stObj = hSuperObj->hLinkedObject.p_stCharacter;
        hStdGame = hSuperObj->hLinkedObject.p_stCharacter->h_StandardGame;
        if (hStdGame == NULL
            || (!hSuperObj->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType
                && ((p_stObj->h_StandardGame->ucMiscFlags & 4) != 4
                    || p_stObj->h_StandardGame->ulLastTrame == g_stEngineStructure.stEngineTimer.ulTrameNumber)))
        {
            return;
        }
        HIE_fn_vPushMatrix(hSuperObj);
        if (!hStdGame->ucPlatFormType)
        {
            if (!g_stEngineStructure.bEngineFrozen || (hStdGame->ulCustomBits & 0x100000))
            {
                if (hSuperObj == hMainChar)
                    hStdGame->ucMiscFlags &= ~0x80;
                else if (hStdGame->ulCustomBits & 0x4C0000)
                    GAM_fn_vUpdateTooFarFlag(hSuperObj);
                fn_vTreatCharactersInSector(hSuperObj);
            }
            HIE_fn_bPopMatrix();
            HIE_fn_vPushMatrix(hSuperObj);
            if (hSuperObj == MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()))
            {
                for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
                {
                    if (hChild->ulTypeOfLinkedObject == 2)
                    {
                        if (!CAM_fn_bSuperObjectIsACamera(hChild))
                            fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
                    }
                }
            }
        }
        else
        {
            for (hChild = hSuperObj->hLastElementDyn, hPrevChild = HIE_fn_hForceGetSuperObjectPrevBrother(hChild); hChild != NULL; hChild = hPrevChild, hPrevChild = HIE_fn_hForceGetSuperObjectPrevBrother(hPrevChild))
            {
                if (hChild->ulTypeOfLinkedObject == 2)
                {
                    if (!CAM_fn_bSuperObjectIsACamera(hSuperObj))
                        fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
                }
            }
        }
    }
    else
    {
        HIE_fn_vPushMatrix(hSuperObj);
        for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
        {
            if (hChild->ulTypeOfLinkedObject == 2)
            {
                if (!CAM_fn_bSuperObjectIsACamera(hChild))
                    fn_vTreatDynamicHierarchy(hChild, hMainChar, p_stMainCharTranslation);
            }
        }
    }
    HIE_fn_bPopMatrix();
}

/* 0x0043D9B0 */
void GAM_fn_vUpdateTooFarFlag(HIE_tdstSuperObject *_hSO)
{
	MS_tdxHandleToStandardGame hStdGame;
	MC_tdxHandleToMainCharacterNode hMCN;
	HIE_tdstSuperObject *hMainActor;
	MTH3D_tdstVector stDiff;

	hStdGame = M_GetMSHandle(_hSO, StandardGame);
	if (hStdGame != NULL)
	{
		fn_vStandardGameSetTooFar(hStdGame, TRUE);
		hMCN = MC_fn_hGetFirstMainCharNode();
		while (hMCN != NULL)
		{
			hMainActor = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
			if (fn_bf1StandardGameGetIsDesactivateAtAll(M_GetMSHandle(hMainActor, StandardGame)))
			{
				hMCN = MC_fn_hGetNextMainCharNode(hMCN);
				continue;
			}
			{
				if (_hSO == hMainActor)
				{
					fn_vStandardGameSetTooFar(hStdGame, FALSE);
					return;
				}
				MTH3D_M_vSubVector(&stDiff, POS_fn_p_stGetTranslationVector(_hSO->hGlobalMatrix), POS_fn_p_stGetTranslationVector(hMainActor->hGlobalMatrix));
				if (MTH_M_xAbs(stDiff.xX) + MTH_M_xAbs(stDiff.xY) + MTH_M_xAbs(stDiff.xZ) < (float)hStdGame->ucTooFarLimit)
				{
					fn_vStandardGameSetTooFar(hStdGame, FALSE);
					return;
				}
			}
			hMCN = MC_fn_hGetNextMainCharNode(hMCN);
		}
	}
}

void fn_vTreatDynamicHierarchyOfPlatForms(HIE_tdstSuperObject *hSuperObj)
{
    HIE_tdstSuperObject *hSprObjCamera;
    HIE_tdstSuperObject *hNextChild;
    HIE_tdstSuperObject *hMainChar;
    tdstEngineObject *p_stObj;
    struct tdstStandardGame_ *hStdGame;
    HIE_tdstSuperObject *hChild;

    hMainChar = NULL;
    hSprObjCamera = CAM_fn_hGetActiveCamera(0);
    if (hSprObjCamera != NULL)
        hMainChar = CAM_fn_hCineInfoGetSuperObjectTargeted(M_GetMSHandle(hSprObjCamera, Cineinfo)->hCurrent);
    HIE_fn_vPushMatrix(hSuperObj);
    for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hNextChild))
    {
        if (hChild->ulTypeOfLinkedObject == 2)
        {
            p_stObj = hChild->hLinkedObject.p_stCharacter;
            hStdGame = M_GetMSHandle(hChild, StandardGame);
            if (hStdGame != NULL
                && (p_stObj->h_StandardGame->ucMiscFlags & 4) == 4
                && (!g_stEngineStructure.bEngineFrozen || !(hStdGame->ulCustomBits ^ 0x100000)))
            {
                if (!hStdGame->ucPlatFormType)
                    break;
                if (p_stObj->h_StandardGame->ulLastTrame != g_stEngineStructure.stEngineTimer.ulTrameNumber)
                {
                    if (hChild == hMainChar)
                        hStdGame->ucMiscFlags &= ~0x80;
                    else if (hStdGame->ulCustomBits & 0x4C0000)
                        GAM_fn_vUpdateTooFarFlag(hChild);
                    HIE_fn_vPushMatrix(hChild);
                    fn_vTreatCharactersInSector(hChild);
                    HIE_fn_bPopMatrix();
                }
            }
        }
    }
    HIE_fn_bPopMatrix();
}

void fn_vTreatCameraHierarchy(HIE_tdstSuperObject* hSuperObj, unsigned char bForcedActivity)
{
    HIE_tdstSuperObject* hSprObjCamera;
    struct tdstStandardGame_* hStdGame;
    unsigned char bTmp;
    tdstEngineObject* p_stObj;
    HIE_tdstSuperObject* hChild;

    bTmp = 0;
    HIE_fn_vPushMatrix(hSuperObj);
    if (hSuperObj->ulTypeOfLinkedObject == 2
        && (!g_stEngineStructure.bEngineFrozen || (hSuperObj->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits & 0x100000)))
    {
        p_stObj = hSuperObj->hLinkedObject.p_stCharacter;
        if (bForcedActivity)
            bTmp = 1;
        if ((p_stObj->h_StandardGame->ucMiscFlags & 2) == 2
            && p_stObj->h_StandardGame->ulLastTrame != g_stEngineStructure.stEngineTimer.ulTrameNumber)
        {
            hSprObjCamera = CAM_fn_hGetActiveCamera(0);
            if (hSprObjCamera != NULL)
                CAM_fn_hCineInfoGetSuperObjectTargeted(hSprObjCamera->hLinkedObject.p_stCharacter->h_Cineinfo->hCurrent);
            hStdGame = hSuperObj->hLinkedObject.p_stCharacter->h_StandardGame;
            if (hStdGame != NULL && (hStdGame->ulCustomBits & 0x4C0000))
                GAM_fn_vUpdateTooFarFlag(hSuperObj);
            fn_vTreatCharactersInSector(hSuperObj);
            bTmp = 1;
        }
        HIE_fn_bPopMatrix();
        HIE_fn_vPushMatrix(hSuperObj);
    }
    for (hChild = hSuperObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        fn_vTreatCameraHierarchy(hChild, bTmp);
    HIE_fn_bPopMatrix();
}

void fn_vEngine(void)
{
    ACP_tdxBool bSectorChange = TRUE;
    MTH_tdxReal xScale;
    MS_tdxHandleToCineinfo hCineInfo;
    HIE_tdstSuperObject *hSprObjCamera;
    HIE_tdstSuperObject *hMainChar;
    struct DNM_stDynamics *p_stDynamic;
    MS_tdxHandleToDynam h_Dynam;

    GAM_fn_vInitTableOfMovedOnes();
    SND_fn_vSynchroSound();
    if (!fn_bIsEngineInPause())
    {
        HIE_fn_vInvalidateAllGlobalMatrices();
        if (MC_fn_hGetNewMainCharacter(MC_fn_hGetFirstMainCharNode()) != NULL)
        {
            MC_fn_vSetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode(), MC_fn_hGetNewMainCharacter(MC_fn_hGetFirstMainCharNode()));
            MC_fn_vSetNewMainCharacter(MC_fn_hGetFirstMainCharNode(), NULL);
        }
        GAM_fn_vUpdateDynamicHierarchy_New();
        if (g_DEMO_KeybTest != 2)
            fn_vKillAllAlwaysInNonActiveSectors();
        else
            fn_vClearUnusedAlwaysInDemoMode();
        HIE_fn_vInitMatrixStack();
        if (g_DEMO_KeybTest == 2)
        {
            if (!DEMO_fn_bUpdateDynamicHierarchy())
                return;
        }
        else
        {
            hSprObjCamera = CAM_fn_hGetActiveCamera(0);
            hMainChar = CAM_fn_hCineInfoGetSuperObjectTargeted(M_GetMSHandle(hSprObjCamera, Cineinfo)->hCurrent);
            fn_vTreatDynamicHierarchyOfPlatForms(gp_stDynamicWorld);
            fn_vTreatDynamicHierarchy(gp_stDynamicWorld, hMainChar, (MTH3D_tdstVector *)&hMainChar->hGlobalMatrix->stTransformMatrix.stCol_3);
            if (fn_hGetFixedCamera() != NULL)
            {
                MAT_tdstTransformation stTransform = { MAT_eTransform_Rotation, { { -1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 0.0f } };

                hCineInfo = M_GetMSHandle(hSprObjCamera, Cineinfo);
                if (g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX < 0.0f)
                {
                    xScale = -g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
                    hCineInfo->hCurrent->xFocal = xScale;
                    hCineInfo->hWork->xFocal = hCineInfo->hCurrent->xFocal;
                    g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX = 1.0f;
                }
                MAT_fn_vCompose(hSprObjCamera->hGlobalMatrix, &g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix, &stTransform);
                if (g_ucIsEdInGhostMode && CAM_fn_bSuperObjectIsACamera(hSprObjCamera))
                {
                    fn_vSectInfoSetCurrentSector(M_GetMSHandle(hSprObjCamera, SectInfo), fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo)));
                    fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hSprObjCamera, SectInfo)), hSprObjCamera);
                }
                else if (!((hSprObjCamera->ulFlags & HIE_C_Flag_ulSuperimposed)
                    || (CAM_fn_bSuperObjectIsACamera(hSprObjCamera) && g_stEngineStructure.cCameraMode == C_CamModeLook
                        && (M_GetMSHandle(hSprObjCamera, Cineinfo)->hWork->uwDNMFlags & DNM_CAM_C_NoObstacle))))
                {
                    h_Dynam = M_GetMSHandle(hSprObjCamera, Dynam);
                    if (h_Dynam != NULL)
                    {
                        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
                        if (p_stDynamic != NULL)
                        {
                            if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic) && DNM_M_bDynamicsIsCollide(p_stDynamic))
                                bSectorChange = (ACP_tdxBool)(DNM_M_cDynamicsGetCollideCounter(p_stDynamic) == 0);
                            else
                                bSectorChange = TRUE;
                        }
                    }
                    if (bSectorChange)
                        GAM_fn_vSectInfoTestChangeSectorForCharacter(hSprObjCamera);
                }
            }
        }
        if (fn_hGetFixedCamera() == NULL)
            CAM_fn_vCameraManagement();
        GLI_vRefreshAllCyclingTextures((MTH_tdxReal)g_stEngineStructure.stEngineTimer.ulDeltaTimerCount);
    }
}

/* 0x0043DF90 */
void __cdecl fn_vReputCharacterSuperObjectAtTheWorld(struct HIE_tdstSuperObject_ *h_SupObject)
{
    HIE_fn_vChangeFather(
        h_SupObject,
        gp_stDynamicWorld,
        fn_ucStandardGameGetPlatFormType(M_GetMSHandle(h_SupObject, StandardGame)));
}

/* 0x0043DFB0 */
void fn_vRecurseDestructChildLink(HIE_tdstSuperObject *_hSuperObjRoot)
{
    HIE_tdstSuperObject *hChild, *hNextChild, *hPlatformChild, *hPlatformNextChild;

    for (hChild = _hSuperObjRoot->hFirstElementDyn,
         hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild);
         hChild != (HIE_tdstSuperObject *)0;
         hChild = hNextChild,
         hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild))
    {
        if (hChild->ulTypeOfLinkedObject == 2  )
        {
            if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hChild, StandardGame)) == 0)
                break;

            for (hPlatformChild = hChild->hFirstElementDyn,
                 hPlatformNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hPlatformChild);
                 hPlatformChild != (HIE_tdstSuperObject *)0;
                 hPlatformChild = hPlatformNextChild,
                 hPlatformNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hPlatformChild))
            {
                if (hPlatformChild->ulTypeOfLinkedObject == 2  )
                    HIE_fn_vChangeFather(hPlatformChild, _hSuperObjRoot, 0  );
            }
        }
    }
}

void fn_vDestructAllFatherSonLinks(void)
{
	HIE_tdxHandleToSuperObject hChild,hNextChild,hMainCharacter;
	long xI;

	hMainCharacter = MC_fn_hGetCharacterInMainCharacterNode( MC_fn_hGetFirstMainCharNode());
	HIE_M_ForEachMovingChildOf(hMainCharacter,hChild,hNextChild,xI)
	{
		if( HIE_fn_ulGetSuperObjectType(hChild)==HIE_C_ulActor )
		{
			HIE_fn_vChangeFather(hChild,gp_stDynamicWorld, fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hChild,StandardGame)));
		}
	}

	fn_vRecurseDestructChildLink(gp_stDynamicWorld);

	fn_vRecurseDestructChildLink(gp_stInactiveDynamicWorld);
}

/* 0x0043E0A0 */
long GAM_fn_lGetNbPersoActivableInSector(HIE_tdstSuperObject *hSector)
{
	long lNbPerso=0;
	SECT_tdxHandleOfElementLstCharacter hCharacterList;
	int i;

	SECT_M_ForEachCharListInSector(hSector,hCharacterList,i) {
		if( M_ObjectIsActivable((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(SECT_GetCharacterInList(hCharacterList))) )
			lNbPerso++;
	}

	return lNbPerso;
}

/* 0x0043E0D0 */
long GAM_fn_lGetNbPersoActive()
{
    HIE_tdstSuperObject *hActiveSector;
    SECT_tdxHandleOfElementLstActivityInteraction hActivityList;
    long lNbPerso;
    int i;

    hActiveSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo));
    lNbPerso = GAM_fn_lGetNbPersoActivableInSector(hActiveSector);
    for (i = hActiveSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk, hActivityList = hActiveSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk; i > 0; i--, hActivityList = hActivityList->hNextBrotherSLk)
    {
        lNbPerso += GAM_fn_lGetNbPersoActivableInSector(hActivityList->hPointerOfSectorSO);
    }
    return lNbPerso;
}

/* 0x0043E120 */
unsigned char __cdecl GAM_fn_bIsCharacterActive(HIE_tdstSuperObject *hSuperObj)
{
    return (unsigned char)
           ( ((HIE_fn_hGetSuperObjectFather(hSuperObj)==gp_stDynamicWorld) ||
              (HIE_fn_hGetSuperObjectFather(HIE_fn_hGetSuperObjectFather(hSuperObj))==gp_stDynamicWorld))
             && (fn_bf1StandardGameGetIsActive(M_GetEngineObject(hSuperObj)->h_StandardGame)==1)
           );
}

/* 0x0043E160 */
void fn_vClearDynamicHierarchy(HIE_tdstSuperObject *_hSOCurrentSector)
{
    HIE_tdstSuperObject *hCharacter;
    HIE_tdstSuperObject *hNextCharacter;
    HIE_tdstSuperObject *hChildSector;
    SECT_tdxHandleOfElementLstActivityInteraction hActivityList;
    long                 i;
    char                 cCounter;

    for (hCharacter = gp_stDynamicWorld->hFirstElementDyn,
         hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter);
         hCharacter != (HIE_tdstSuperObject *)0;
         hCharacter = hNextCharacter,
         hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter))
    {
        if (( HIE_fn_ulGetSuperObjectType(hCharacter)==HIE_C_ulActor ) &&
            !CAM_fn_bSuperObjectIsACamera(hCharacter))
        {
            HIE_fn_vIsolate(hCharacter);
            if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hCharacter, StandardGame)) != 0)
            {
                HIE_fn_vSuperObjectAddHead(gp_stInactiveDynamicWorld, hCharacter);
            }
            else
            {
                HIE_fn_vSuperObjectAddTail(gp_stInactiveDynamicWorld, hCharacter);
            }
        }
    }

    if (_hSOCurrentSector)
    {
        cCounter = (char)g_stEngineStructure.stEngineTimer.ulTrameNumber;

        ((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->cCounter = cCounter;

        for (i = LST2_M_StaticGetNumberOfElements(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->stListOfSectorsInActivityInteraction),
             hActivityList = LST2_M_StaticGetFirstElement(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->stListOfSectorsInActivityInteraction);
             i > 0;
             i--, hActivityList = LST2_M_StaticGetNextElement(hActivityList))
        {
            hChildSector = SECT_GetSectorInActivityList(hActivityList);
            ((SECT_tdxHandleOfSectorObject)hChildSector->hLinkedObject.p_Void)->cCounter = cCounter;
        }
    }
}

/* 0x0043E2E0 */
void fn_vDesinitInactivePerso()
{
	HIE_tdxHandleToSuperObject hCharacter,hChild;

	for (hCharacter = gp_stInactiveDynamicWorld->hFirstElementDyn; hCharacter != NULL; hCharacter = hCharacter->hNextBrotherDyn)
	{
		if (M_ObjectIsActive((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter)))
		{
			if( fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hCharacter,StandardGame))!=0 )
			{
				for (hChild = hCharacter->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
				{
					if (HIE_fn_ulGetSuperObjectType(hChild) == HIE_C_ulActor)
					{
						PLA_fn_vDesInitAllChildOfCharacter(hChild,(struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hChild));
						M_UnactivateObject((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hChild));
						SND_fn_vKillObjectSound2((long)hChild,g_lSoundObjectTypeAnim);
					}
				}
			}
			PLA_fn_vDesInitAllChildOfCharacter(hCharacter,(struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter));
			M_UnactivateObject((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter));
			SND_fn_vKillObjectSound2((long)hCharacter,g_lSoundObjectTypeAnim);
		}
	}
}

void GAM_vActivateActor(HIE_tdstSuperObject* hActor, unsigned char _bIsAnInit)
{
    tdstEngineObject* p_stCharacter;
    struct tdstStandardGame_* p_stStandardGame;

    p_stCharacter = hActor->hLinkedObject.p_stCharacter;
    p_stStandardGame = p_stCharacter->h_StandardGame;
    if ((p_stStandardGame->ucMiscFlags & 2) == 2
        && p_stStandardGame->ucImportance <= g_stEngineStructure.ucCurrentImportance
        && !((!_bIsAnInit || (((unsigned char)((p_stStandardGame->ucMiscFlags & 1) ? 1 : 0)) && p_stStandardGame->eInitFlagWhenDeadOrTaken >= 2)) && ((unsigned char)((p_stStandardGame->ucMiscFlags & 1) ? 1 : 0)))
        && hActor->hFatherDyn == gp_stInactiveDynamicWorld)
    {
        if (hActor->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
        {
            HIE_tdstSuperObject* hWorld = gp_stDynamicWorld;
            HIE_M_vIsolate(hActor);
            HIE_M_vAddHead(hWorld, hActor);
        }
        else
        {
            HIE_tdstSuperObject* hWorld = gp_stDynamicWorld;
            HIE_M_vIsolate(hActor);
            HIE_M_vAddTail(hWorld, hActor);
        }
        p_stCharacter->h_StandardGame->ucMiscFlags |= 4;
    }
}

void GAM_fn_vUpdateDynamicHierarchy_New(void)
{
    unsigned char bIsAnInit;
    unsigned char ucIndex;
    unsigned char bMustRebuildSectorList;
    MC_tdxHandleToMainCharacterNode hMCN;
    HIE_tdstSuperObject *hMainActor;
    HIE_tdstSuperObject *hCurrentSector;

    bMustRebuildSectorList = FALSE;
    bIsAnInit = FALSE;
    hMCN = MC_fn_hGetFirstMainCharNode();
    for (ucIndex = 0; hMCN != NULL; ucIndex++)
    {
        hMainActor = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
        hCurrentSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hMainActor, SectInfo));
        if (hCurrentSector != g_a_hSOCurrentMainSector[ucIndex])
            bMustRebuildSectorList = TRUE;
        if (g_a_hSOCurrentMainSector[ucIndex] == NULL)
            bIsAnInit = TRUE;
        hMCN = MC_fn_hGetNextMainCharNode(hMCN);
    }
    if (bIsAnInit)
        fn_vClearDynamicHierarchy(NULL);
    if (bIsAnInit || bMustRebuildSectorList)
    {
        hMCN = MC_fn_hGetFirstMainCharNode();
        for (ucIndex = 0; hMCN != NULL; ucIndex++)
        {
            hMainActor = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
            hCurrentSector = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hMainActor, SectInfo));
            if (hCurrentSector != g_a_hSOCurrentMainSector[ucIndex])
            {
                if (g_a_hSOCurrentMainSector[ucIndex] != NULL)
                    FUN_0043E660(g_a_hSOCurrentMainSector[ucIndex]);
                g_a_hSOCurrentMainSector[ucIndex] = hCurrentSector;
            }
            hMCN = MC_fn_hGetNextMainCharNode(hMCN);
        }
        hMCN = MC_fn_hGetFirstMainCharNode();
        for (ucIndex = 0; hMCN != NULL; )
        {
            hMainActor = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
            if (M_GetMSHandle(hMainActor, StandardGame)->ucMiscFlags & 1)
            {
                hMCN = MC_fn_hGetNextMainCharNode(hMCN);
                ucIndex++;
                continue;
            }
            FUN_0043E6A0(g_a_hSOCurrentMainSector[ucIndex]);
            hMCN = MC_fn_hGetNextMainCharNode(hMCN);
            ucIndex++;
        }
        FUN_0043E700(bIsAnInit);
        FUN_0043E6E0();
    }
}

void FUN_0043E660(HIE_tdstSuperObject* hSectorSO)
{
    SECT_tdxHandleOfElementLstActivityInteraction hNode;
    long i;

    SECT_fn_cSetWantedActivity(hSectorSO, 0);
    SECT_M_ForEachActivityNodeInActivityInteractionList(hSectorSO, hNode, i)
        SECT_fn_cSetWantedActivity(hNode->hPointerOfSectorSO, 0);
}

void FUN_0043E6A0(HIE_tdstSuperObject* hSectorSO)
{
    SECT_tdxHandleOfElementLstActivityInteraction hNode;
    long i;

    SECT_fn_cSetWantedActivity(hSectorSO, 1);
    SECT_M_ForEachActivityNodeInActivityInteractionList(hSectorSO, hNode, i)
        SECT_fn_cSetWantedActivity(hNode->hPointerOfSectorSO, 1);
}

void GAM_fn_vRemoveActorsFromNewlyInactiveSectors(void);
void GAM_fn_vAddActorsFromNewlyActiveSectors(void);
void GAM_fn_vAddAlwaysActiveActors(unsigned char _bIsAnInit);
void fn_vDesinitInactivePerso(void);
void FUN_0043E700(unsigned char _bIsAnInit)
{
    GAM_fn_vRemoveActorsFromNewlyInactiveSectors();
    GAM_fn_vAddActorsFromNewlyActiveSectors();
    GAM_fn_vAddAlwaysActiveActors(_bIsAnInit);
    fn_vDesinitInactivePerso();
}

extern HIE_tdstSuperObject* SECT_fn_hGetActiveSectorListHead(void);
extern HIE_tdstSuperObject* SECT_fn_hResolveSectorNextActivity(HIE_tdstSuperObject* _hSectorObject);
void FUN_0043E6E0(void)
{
    HIE_tdstSuperObject *p_stNode;

    for (p_stNode = SECT_fn_hGetActiveSectorListHead(); p_stNode; p_stNode = SECT_fn_hResolveSectorNextActivity(p_stNode))
        ;
}

void GAM_vActivateActor(HIE_tdstSuperObject* hActor, unsigned char _bIsAnInit);
void GAM_fn_vAddActorsFromNewlyActiveSectors(void)
{
    struct SECT_tdstListOfSOCharacters_* hCharacterList;
    HIE_tdstSuperObject* hSectorSO;

    for (hSectorSO = SECT_fn_hGetActiveSectorListHead(); hSectorSO != NULL; hSectorSO = SECT_fn_hGetActiveSectorListNext(hSectorSO))
    {
        if (SECT_fn_bIsSectorNewlyActive(hSectorSO))
        {
            for (hCharacterList = hSectorSO->hLinkedObject.p_stSector->stListOfCharacters.hFirstElementDyn; hCharacterList != NULL; hCharacterList = hCharacterList->hNextBrotherDyn)
                GAM_vActivateActor(hCharacterList->hPointerOfCharacter, 1);
        }
    }
}

void GAM_fn_vRemoveActorsFromNewlyInactiveSectors(void)
{
    HIE_tdstSuperObject* hNextCharacter;
    HIE_tdstSuperObject* hCharacter;

    for (hCharacter = gp_stDynamicWorld->hFirstElementDyn, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter); hCharacter != NULL; hCharacter = hNextCharacter, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hNextCharacter))
    {
        if (hCharacter->ulTypeOfLinkedObject == 2 && !CAM_fn_bSuperObjectIsACamera(hCharacter))
        {
            if (SECT_fn_bIsSectorNewlyInactive(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter,SectInfo))))
            {
                HIE_fn_vIsolate(hCharacter);
                if (hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
                {
                    HIE_tdstSuperObject* hWorld = gp_stInactiveDynamicWorld;
                    HIE_M_vIsolate(hCharacter);
                    HIE_M_vAddHead(hWorld, hCharacter);
                }
                else
                {
                    HIE_tdstSuperObject* hWorld = gp_stInactiveDynamicWorld;
                    HIE_M_vIsolate(hCharacter);
                    HIE_M_vAddTail(hWorld, hCharacter);
                }
                hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~4;
            }
        }
    }
}

void GAM_fn_vAddAlwaysActiveActors(unsigned char _bIsAnInit)
{
    HIE_tdstSuperObject* hFixSPO;
    char cCounter;
    unsigned char bNewSector;
    short xIndex;
    short xFixIndex;
    tdxHandleToAlwaysActiveCharacterNode hCharAlwaysActiveNode;
    HIE_tdstSuperObject** p_hGenerator;
    HIE_tdstSuperObject** p_hLastGenerator;
    HIE_tdstSuperObject* hCharacter;

    cCounter = (char)g_stEngineStructure.stEngineTimer.ulTrameNumber;
    for (hCharAlwaysActiveNode = fn_hGetFirstAlwaysActiveCharNode(); hCharAlwaysActiveNode != NULL; hCharAlwaysActiveNode = fn_hGetNextAlwaysActiveCharNode(hCharAlwaysActiveNode, 1))
    {
        hCharacter = fn_hGetCharacterInAlwaysActiveCharacterNode(hCharAlwaysActiveNode);
        GAM_vActivateActor(hCharacter, _bIsAnInit);
    }
    hCharacter = g_stAlways.d_stAlwaysSuperObject;
    p_hGenerator = g_stAlways.d_hAlwaysGenerator;
    p_hLastGenerator = p_hGenerator + g_stAlways.ulMaxNumberOfAlways;
    for (; p_hGenerator < p_hLastGenerator; p_hGenerator++, hCharacter++)
    {
        if (M_GetMSHandle(hCharacter, StandardGame) != NULL)
        {
            bNewSector = _bIsAnInit
                || (M_GetMSHandle(hCharacter, SectInfo) != NULL
                    && fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter, SectInfo)) != NULL
                    && fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hCharacter, SectInfo))->hLinkedObject.p_stSector->cCounter != cCounter);
            GAM_vActivateActor(hCharacter, bNewSector);
        }
    }
    xFixIndex = g_xFixIndex;
    for (xIndex = 0; xIndex < xFixIndex; xIndex++)
    {
        hFixSPO = HIE_fn_hGetElementFormFixViewport(xIndex);
        GAM_vActivateActor(hFixSPO, _bIsAnInit);
    }
}

void __cdecl fn_vSendBackGroundColor(HIE_tdstSuperObject *_hSprObjSector)
{
	ACP_tdxIndex							xI;
	SECT_tdxHandleOfSectorObject			hSectorObject;
	SECT_tdxHandleOfElementLstStaticLights	hStaticLightsElement;

	hSectorObject=(SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

	LST2_M_StaticForEachElementOf
		(
		&(hSectorObject->stListOfStaticLights),
		hStaticLightsElement,
		xI
		)
	{
		if ((ACP_tdxIndex)GLI_lGetLightType(hStaticLightsElement->hStaticLights) == GLI_C_lFogLight)
		{
			struct GEO_tdstColor_	stColor;
			GLI_xGetLightBackgroundColor(hStaticLightsElement->hStaticLights, &stColor);
			GLD_bSetBackgroundColorForDevice(
				fn_hGetGLDDevice(0),
				RGB(
				(char)(MTH_M_xRealToLong(MTH_M_xMul(stColor.xR, MTH_M_xLongToReal(255)))),
				(char)(MTH_M_xRealToLong(MTH_M_xMul(stColor.xG, MTH_M_xLongToReal(255)))),
				(char)(MTH_M_xRealToLong(MTH_M_xMul(stColor.xB, MTH_M_xLongToReal(255))))));
			break;
		}
	}
}
