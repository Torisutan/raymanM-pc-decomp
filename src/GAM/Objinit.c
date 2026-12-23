














#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"
#include "GAM/InitEnum.h"
#include "GAM/Family.h"
#include "GAM/Micros.h"
#include "GAM/PlayAnim.h"
#include "SND/SND.h"
#include "ERM/CpaError.h"
#include "GLI/matstack.h"
#include "SAI/SAI.h"
#include <string.h>
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/Actions/StdGame.h"

#include "GAM/Always.h"
#include "GAM/ZeMem.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/MainChar.h"
#include "MTH/MTH3D.h"
#include "POS/PosPubSt.h"
#include "GAM/STRUCTUR/Anim_s.h"


extern unsigned char fn_ucFindFamilyIdOfFamilyType(int otObjectFamilyType);
struct stListOfFamiliesToLoad_
{
    unsigned char a_ucId[16];
    unsigned int  u32NbElements;
};
extern void GAM_vAddIdToLoad(struct stListOfFamiliesToLoad_* pList, unsigned char ucId);
extern struct stListOfFamiliesToLoad_ GAM_g_stTheListOfFamiliesToLoad;
extern unsigned char fn_ucFindPersonalIdOfPersonalType(int otObjectPersonalType);
extern struct stListOfFamiliesToLoad_ GAM_g_stTheListOfActorsToLoad;






#include "GAM/ToolCam.h"











#define HIE_C_ulMaskSuperObjOrNoAction  0x101






#include "SPO/HieExt.h"
#include "MEC.h"











#include "SPO/HieMtStk.h"
#include "HIE/HieSpObj.h"



































#include "SCT/Sector.h"






#pragma intrinsic(memcpy)
















#include "SCT/SectExt.h"


ACP_tdxBool __cdecl fn_bIsInFix(struct tdstEngineObject_ *p_stObject);





















#include "GAM/Actions/3dData.h"





void __cdecl fn_vDestroyAllHierarchy(HIE_tdstSuperObject *p_stSuperObject)
{
    HIE_tdstSuperObject *p_stChild;
    HIE_tdstSuperObject *p_stNextChild;

    p_stChild     = HIE_M_hFirstChild(p_stSuperObject);
    p_stNextChild = HIE_fn_hForceGetSuperObjectNextBrother(p_stChild);
    while (p_stChild != NULL)
    {
        fn_vDestroyAllHierarchy(p_stChild);
        p_stChild     = p_stNextChild;
        p_stNextChild = HIE_fn_hForceGetSuperObjectNextBrother(p_stNextChild);
    }

    HIE_fn_vIsolate(p_stSuperObject);


	switch (HIE_fn_ulGetSuperObjectType(p_stSuperObject))
	{
	case HIE_C_ulActor:
		if (!fn_ucIsAnAlwaysObject(M_GetEngineObject(p_stSuperObject)))
		{

			if (fn_bIsInFix(M_GetEngineObject(p_stSuperObject)))
				fn_vDesinitOneObject(M_GetEngineObject(p_stSuperObject),OTI_MapLoaded);
			else
				fn_p_stFreeEngineSuperObject(p_stSuperObject);
		}
		break;
	}
}


void __cdecl fn_vInitOneObject(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjIniType)
{
	long i;

	if (p_stObject->h_3dData==NULL||p_stObject->h_StandardGame==NULL)
		M_GameFatalError(E_uwGameInitDesinitOneObjectNullPointer);

	if (M_ObjectGetFamilyType(p_stObject)==C_InvalidObjectType)
		M_GameInformationError(E_uwGameInitOneObjectInvalidObject);

	M_ForAllMiniStructureExceptNULL(p_stObject,i)
	{
		g_a_stStructureHandleFunction[i].p_fn_vInitFunction(p_stObject,eObjIniType);
	}
	if (eObjIniType==OTI_MapLoaded)
		fn_vAllSecondPassAreDone(p_stObject->h_StandardGame);

}


void __cdecl fn_vDesinitOneObject(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjIniType)
{
	long i;

	if (p_stObject->h_3dData==NULL||p_stObject->h_StandardGame==NULL)
		M_GameFatalError(E_uwGameInitDesinitOneObjectNullPointer);

	if (M_ObjectGetFamilyType(p_stObject)==C_InvalidObjectType)
		M_GameInformationError(E_uwGameInitOneObjectInvalidObject);

	M_ForAllMiniStructureExceptNULL(p_stObject,i)
	{
		g_a_stStructureHandleFunction[i].p_fn_vDesinitFunction(p_stObject,eObjIniType);
	}
}

/* 0x00438430 */
void __cdecl fn_vDesactiveAnObject(struct tdstEngineObject_ *p_stObject)
{
    PLA_fn_vDesInitAllChildOfCharacter(M_GetSuperObject(p_stObject), p_stObject);
    SND_fn_vKillObjectSound2((long)M_GetSuperObject(p_stObject), g_lSoundObjectTypeAnim);

    if (!fn_bf1StandardGameGetIsDesactivateAtAll(p_stObject->h_StandardGame) && M_ObjectIsActivable(p_stObject))
    {
        fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 0);
        fn_vStandardGameSetIsDesactivateAtAll(p_stObject->h_StandardGame, 0);
        M_UnactivateObject(p_stObject);
    }
}

/* 0x004384A0 */
void __cdecl fn_vKillEngineObjectNotAlways(struct tdstEngineObject_ *p_stObject)
{
    PLA_fn_vDesInitAllChildOfCharacter(M_GetSuperObject(p_stObject), p_stObject);

    if (!fn_bf1StandardGameGetIsDesactivateAtAll(p_stObject->h_StandardGame))
    {

        fn_vStandardGameSetIsDesactivateAtAll(p_stObject->h_StandardGame, 1);

        if (fn_eStandardGameGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == OI_NeverBackWhenTaken)
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 0);
        else
            fn_vStandardGameSetIsActivable(p_stObject->h_StandardGame, 1);

        if (fn_eStandardGameGetInitFlagWhenDeadOrTaken(p_stObject->h_StandardGame) == OI_Always)
            fn_vInitOneObject(p_stObject,OTI_Always);
        else
            M_UnactivateObject(p_stObject);
    }


    SND_fn_vKillObjectSound2((long)M_GetSuperObject(p_stObject), g_lSoundObjectTypeAnim);
}

/* 0x00438520 */
void fn_vKillEngineObjectOrAlwaysByPointer(struct tdstEngineObject_ *p_stEngObj)
{
    MS_tdxHandleToStandardGame hStdGame = p_stEngObj->h_StandardGame;

    if (hStdGame->otObjectFamilyType != C_InvalidObjectType)
    {
        if (hStdGame->otObjectPersonalType >= C_AlwaysObjectType)
            fn_vKillAlwaysByPersonalType(hStdGame->otObjectPersonalType);
        else
            fn_vKillEngineObjectNotAlways(p_stEngObj);
    }
    else
    {
        Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0x38, -1, 0xff, 0xff, NULL);
    }
}

/* 0x00438570 */
void __cdecl fn_vInitAllObjectsWhenMapJustLoaded(void)
{
    HIE_fn_vInitMatrixStack();
    fn_vInitAllObjectTree(OTI_MapLoaded, gp_stDynamicWorld);
    fn_vInitAlwaysModel(OTI_MapLoaded);
}

/* 0x00438590 */
void fn_vInitAllObjectsWorld(int eObjIniType)
{
    fn_vInitAllObjectTree(eObjIniType, gp_stDynamicWorld);
    fn_vInitAllObjectTree(eObjIniType, gp_stInactiveDynamicWorld);
}


/* 0x00438640 */
void __cdecl fn_vInitObjectsWhenPlayerChangeSector(HIE_tdstSuperObject *hCharacter,
                                           HIE_tdstSuperObject *hCurrentSector,
                                           HIE_tdstSuperObject *hPreviousSector)
{
	long i,j;
	HIE_tdstSuperObject *hListInActiveSector;
	HIE_tdstSuperObject *hListInPreviousSector;
	SECT_tdxHandleOfElementLstActivityInteraction hActivityListInActiveSector;
	SECT_tdxHandleOfElementLstActivityInteraction hActivityListInPreviousSector;
	unsigned char bSectorWasAndIsActive;




	SECT_M_ForEachActivityNodeInActivityInteractionList(hCurrentSector,hActivityListInActiveSector,i)
	{
		bSectorWasAndIsActive = FALSE;
		hListInActiveSector = SECT_GetSectorInActivityList(hActivityListInActiveSector);
		if (hListInActiveSector==hPreviousSector)
			bSectorWasAndIsActive = TRUE;
		else
		{
			SECT_M_ForEachActivityNodeInActivityInteractionList(hPreviousSector,hActivityListInPreviousSector,j)
			{
				hListInPreviousSector = SECT_GetSectorInActivityList(hActivityListInPreviousSector);
				if (hListInPreviousSector==hListInActiveSector)
					bSectorWasAndIsActive = TRUE;
			}
		}
		if (bSectorWasAndIsActive == FALSE)
		{
			fn_vReInitActorsWhenSectorBecomesActive(hListInActiveSector);
		}
	}


	bSectorWasAndIsActive = FALSE;
	SECT_M_ForEachActivityNodeInActivityInteractionList(hPreviousSector,hActivityListInPreviousSector,j)
	{
		hListInPreviousSector = SECT_GetSectorInActivityList(hActivityListInPreviousSector);
		if (hListInPreviousSector==hCurrentSector)
			bSectorWasAndIsActive = TRUE;
	}
	if (bSectorWasAndIsActive == FALSE)
	{
		fn_vReInitActorsWhenSectorBecomesActive(hCurrentSector);
	}
}
/* 0x004386C0 */
void __cdecl fn_vForceReinitAllObjects(void)
{
    HIE_fn_vInitMatrixStack();
    fn_vInitAllObjectsWorld(OTI_ReinitTheMap);
    fn_vInitAlwaysModel(OTI_ReinitTheMap);
    CAM_fn_vReInitCameras();
}


extern void HIE_vChangeFatherAsFirstChild(HIE_tdstSuperObject* hFatherSupObj, HIE_tdstSuperObject* hSupObj);
extern void HIE_vChangeFatherAsLastChild(HIE_tdstSuperObject* hFatherSupObj, HIE_tdstSuperObject* hSupObj);
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector* VectDest, MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* VectA);
extern tdstFrame3d* fn_p_stGetFrame3d(tdst3dData* h_3dData);
extern unsigned short g_DEMO_KeybTest;
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation* _hTransform);
extern int HIE_g_a_hMatrixStack[50];
extern unsigned char fn_ucGetInitFlagWhenDeadOrTaken(struct tdstStandardGame_* h_StdGame);



void fn_vSnifThePlayerIsDead(void)
{
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCharacterPosition);
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCameraPosition);
    g_stEngineStructure.bResurection = 0;
    SND_fn_vKillAllObjectSound();
    fn_vChangeEngineMode(8);
}

/* 0x00438840 */
void __cdecl fn_vInitAllObjectsWhenPlayerDead(void)
{
    HIE_fn_vInitMatrixStack();
    fn_vInitAllObjectsWorld(OTI_PlayerDead);
    fn_vInitAlwaysModel(OTI_PlayerDead);
}







#include "TEX.H"
#include "MMG/CpaMmg.h"
#include "GEO/GeoMem.h"
#include "AI/AI_Proto.h"





void FUN_00438A10(struct stListOfFamiliesToLoad_* pList)
{
    pList->u32NbElements = 0;
}


void GAM_vAddIdToLoad(struct stListOfFamiliesToLoad_* pList, unsigned char ucId)
{
    unsigned int i;

    for (i = 0; i < pList->u32NbElements; i++)
    {
        if (pList->a_ucId[i] == ucId)
            return;
    }
    pList->a_ucId[pList->u32NbElements++] = ucId;
}


void GAM_fn_vInitFamiliesToLoad(void)
{
    FUN_00438A10(&GAM_g_stTheListOfFamiliesToLoad);
}


unsigned char GAM_bIsIdToLoad(struct stListOfFamiliesToLoad_* pList, unsigned char ucId)
{
    unsigned char bFound = 0;
    unsigned int i = 0;

    for (; !bFound && i < pList->u32NbElements; i++)
        bFound = pList->a_ucId[i] == ucId;
    return bFound;
}


void GAM_fn_vSetFamilyToLoad(tdstFamily* h_Family)
{
    unsigned char ucFamilyPermanentId;

    ucFamilyPermanentId = fn_ucFindFamilyIdOfFamilyType(h_Family->otObjectFamilyType);

    GAM_vAddIdToLoad(&GAM_g_stTheListOfFamiliesToLoad, ucFamilyPermanentId);
}




unsigned char GAM_fn_bIsFamilyToLoad(unsigned char ucFamilyId)
{
    return GAM_bIsIdToLoad(&GAM_g_stTheListOfFamiliesToLoad, ucFamilyId);
}


void GAM_fn_vInitActorsToLoad(void)
{
    FUN_00438A10(&GAM_g_stTheListOfActorsToLoad);
}


void GAM_fn_vSetActorToLoad(tdstEngineObject* p_stEngineObject)
{
    unsigned char ucActorPermanentId;

    ucActorPermanentId = fn_ucFindPersonalIdOfPersonalType(p_stEngineObject->h_StandardGame->otObjectPersonalType);

    GAM_vAddIdToLoad(&GAM_g_stTheListOfActorsToLoad, ucActorPermanentId);
}


unsigned char GAM_fn_bIsActorToLoad(unsigned char ucActorId)
{
    return GAM_bIsIdToLoad(&GAM_g_stTheListOfActorsToLoad, ucActorId);
}
