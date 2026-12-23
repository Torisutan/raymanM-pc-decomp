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
void GAM_fn_vUpdateDynamicHierarchy_New(unsigned char _bIsAnInit)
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
