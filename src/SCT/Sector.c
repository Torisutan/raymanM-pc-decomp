#include "SCT/Sector.h"
#include "GAM/GameEng.h"
#include "GLI/watrplan.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "GAM.h"
#include "HIE/HieSpObj.h"
#include "GEO/GeoMem.h"

#include "GLI/GLI_Defn.h"

#include "SCT/SectExt.h"

extern int SECT_fn_bIsSectorNewlyActive(HIE_tdstSuperObject* _hSectorObject);
extern int SECT_fn_bIsSectorNewlyInactive(HIE_tdstSuperObject* _hSectorObject);

/* 0x0053C3D0 */
void SECT_fn_vGetMinPointInBorder (SECT_tdxHandleOfSectorObject  _hSector,
								   MTH3D_tdstVector				*_p_stMinPoint)
{
    MTH3D_M_vCopyVector(_p_stMinPoint, &_hSector->stMinMaxPoints[0]);
}

/* 0x0053C3F0 */
void SECT_fn_vGetMaxPointInBorder (SECT_tdxHandleOfSectorObject	 _hSector,
								   MTH3D_tdstVector				*_p_stMaxPoint)
{
    MTH3D_M_vCopyVector(_p_stMaxPoint, &_hSector->stMinMaxPoints[1]);
}

/* 0x0053C410 */
void SECT_fn_vGetCenterOfBorder (SECT_tdxHandleOfSectorObject _hSector,
								 MTH3D_tdstVector			 *_p_stCenter)
{
    MTH3D_M_vAddVector(_p_stCenter, &_hSector->stMinMaxPoints[0], &_hSector->stMinMaxPoints[1]);
    MTH3D_M_vDivScalarVector(_p_stCenter, _p_stCenter, MTH_C_2);
}

/* 0x0053C480 */
struct SECT_tdstListOfDNMLights_* SECT_fn_hCreateElementLstDNMLights(void)
{
    struct SECT_tdstListOfDNMLights_* hDNMLightsElement;

    hDNMLightsElement = (struct SECT_tdstListOfDNMLights_ *)HMU_fn_p_vMalloc(0x10, 0);
    hDNMLightsElement->hNextBrotherDyn = NULL;
    hDNMLightsElement->hPrevBrotherDyn = NULL;
    hDNMLightsElement->hFatherDyn = NULL;
    return hDNMLightsElement;
}

/* 0x0053C4B0 */
BOOL SECT_fn_bIsInBorderBox (MTH3D_tdstVector *_p_stPosition, SECT_tdxHandleOfSectorObject _hSector)
{
    MTH3D_tdstVector stMin, stMax;

    SECT_fn_vGetMinPointInBorder(_hSector, &stMin);
    SECT_fn_vGetMaxPointInBorder(_hSector, &stMax);

    if ((_p_stPosition->xX < stMin.xX) || (_p_stPosition->xX > stMax.xX))
        return FALSE;

    if ((_p_stPosition->xY < stMin.xY) || (_p_stPosition->xY > stMax.xY))
        return FALSE;

    if ((_p_stPosition->xZ < stMin.xZ) || (_p_stPosition->xZ > stMax.xZ))
        return FALSE;

    return TRUE;
}

/* 0x0053C540 */
HIE_tdstSuperObject *__cdecl SECT_fn_hResearchInWhatSectorIAm(HIE_tdstSuperObject *SECT_hFatherSector,
                                                              MTH3D_tdstVector *p_stAbsolutePosition)
{
    SECT_tdxHandleOfSectorObject hSectorObject;
    HIE_tdstSuperObject *hSectorWhereIAm;
    HIE_tdstSuperObject *hVirtualSectorWhereIAm;
    HIE_tdstSuperObject *hCurrentSector;
    HIE_tdstSuperObject *hLastSector = NULL;
    MTH3D_tdstVector stDistance;
    ACP_tdxIndex xInd;
    MTH_tdxReal xNearDistance;
    MTH_tdxReal xCurrentDistance;
    MTH_tdxReal xVirtualDistance;
    char cCurrentPriority;
    char cVirtualPriority;

    cCurrentPriority = C_SectorMinPriority;
    cVirtualPriority = C_SectorMinPriority;
    xCurrentDistance = MTH_C_InfinitPlus;
    xVirtualDistance = MTH_C_InfinitPlus;
    xNearDistance = MTH_C_InfinitPlus;
    hSectorWhereIAm = NULL;
    hVirtualSectorWhereIAm = NULL;

    HIE_M_ForEachChildOf(SECT_hFatherSector,hCurrentSector,xInd)
    {

        hSectorObject = (SECT_tdxHandleOfSectorObject) HIE_fn_hGetSuperObjectObject(hCurrentSector);

        hLastSector = hCurrentSector;

        if (SECT_fn_bIsInBorderBox(p_stAbsolutePosition, hSectorObject))
        {
            SECT_fn_vGetCenterOfBorder(hSectorObject, &stDistance);
            MTH3D_M_vSubVector(&stDistance, &stDistance, p_stAbsolutePosition);
            xNearDistance = MTH3D_M_xNormVector(&stDistance);
            if (!hSectorObject->xVirtual)
            {
                if (hSectorObject->cPriority > cCurrentPriority)
                {
                    hSectorWhereIAm = hCurrentSector;
                    xCurrentDistance = xNearDistance;
                    cCurrentPriority = hSectorObject->cPriority;
                }
                else if ((hSectorObject->cPriority == cCurrentPriority) && (xNearDistance < xCurrentDistance))
                {
                    hSectorWhereIAm = hCurrentSector;
                    xCurrentDistance = xNearDistance;
                }
            }
            else
            {
                if (hSectorObject->cPriority > cVirtualPriority)
                {
                    hVirtualSectorWhereIAm = hCurrentSector;
                    xVirtualDistance = xNearDistance;
                    cVirtualPriority = hSectorObject->cPriority;
                }
                else if ((hSectorObject->cPriority == cVirtualPriority) && (xNearDistance < xVirtualDistance))
                {
                    hVirtualSectorWhereIAm = hCurrentSector;
                    xVirtualDistance = xNearDistance;
                }
            }
        }
    }

    if (hSectorWhereIAm == NULL)
        hSectorWhereIAm = hVirtualSectorWhereIAm;

    if (hSectorWhereIAm == NULL)
        hSectorWhereIAm = hLastSector;

    return hSectorWhereIAm;
}

/* 0x0053C690 */
void SCT_fn_vTestChangeSectorWithHistory (MTH3D_tdstVector			 *_p_stBeforeAbsolutePosition,
                                          MTH3D_tdstVector			 *_p_stAfterAbsolutePosition,
                                          HIE_tdstSuperObject		**_p_hSectorSOWhereIWas)
{
	SECT_tdxHandleOfElementLstCollisionInteraction	hCollisionNode;
	SECT_tdxHandleOfSectorObject					hSectorObject;
	SECT_tdxHandleOfSectorObject					hCurrentSectorObject;
	HIE_tdstSuperObject								*hCurrentSector, *hCollideSector;
	long											iInd;

    hCurrentSector = *_p_hSectorSOWhereIWas;
	hCurrentSectorObject = (SECT_tdxHandleOfSectorObject) HIE_fn_hGetSuperObjectObject(hCurrentSector);

	if (SECT_fn_bIsInBorderBox(_p_stAfterAbsolutePosition, hCurrentSectorObject) && !hCurrentSectorObject->xVirtual)
	{

		SECT_M_ForEachCollisionNodeInCollisionInteractionList(hCurrentSector, hCollisionNode, iInd)
		{

			hCollideSector = SECT_GetSectorInCollisionList(hCollisionNode);
			hSectorObject = (SECT_tdxHandleOfSectorObject) HIE_fn_hGetSuperObjectObject(hCollideSector);

			if (hSectorObject->cPriority <= hCurrentSectorObject->cPriority)
				return;

			else if( !hSectorObject->xVirtual && SECT_fn_bIsInBorderBox(_p_stAfterAbsolutePosition,hSectorObject) )

			{
				*_p_hSectorSOWhereIWas = hCollideSector;
				return;
			}
		}

		return;
	}

	SECT_M_ForEachCollisionNodeInCollisionInteractionList(hCurrentSector, hCollisionNode, iInd)
	{

		hCollideSector = SECT_GetSectorInCollisionList(hCollisionNode);
		hSectorObject = (SECT_tdxHandleOfSectorObject) HIE_fn_hGetSuperObjectObject(hCollideSector);

		if( !hSectorObject->xVirtual && SECT_fn_bIsInBorderBox(_p_stAfterAbsolutePosition,hSectorObject) )

		{
			*_p_hSectorSOWhereIWas = hCollideSector;
			return;
		}
	}

	*_p_hSectorSOWhereIWas = SECT_fn_hResearchInWhatSectorIAm(HIE_fn_hGetSuperObjectFather(hCurrentSector), _p_stAfterAbsolutePosition);

}

/* 0x0053C770 */
void __cdecl SECT_fn_vIsolateCharListNode(void *_hNode)
{

    LST2_M_DynamicIsolate((SECT_tdxHandleOfElementLstCharacter)_hNode);
}

/* 0x0053C7D0 */
void __cdecl SECT_fn_vAddTailCharListNode(HIE_tdstSuperObject *hSector,
                                          SECT_tdxHandleOfElementLstCharacter hNode)
{
    LST2_M_DynamicAddTail(&((SECT_tdstSector *)HIE_fn_hGetSuperObjectObject(hSector))->stListOfCharacters, hNode);
}

/* 0x0053C870 */
void __cdecl SECT_fn_vAddHeadCharListNode(HIE_tdstSuperObject *hSector,
                                          SECT_tdxHandleOfElementLstCharacter hNode)
{
    LST2_M_DynamicAddHead(&((SECT_tdstSector *)HIE_fn_hGetSuperObjectObject(hSector))->stListOfCharacters, hNode);
}

/* 0x0053C910 */
void __cdecl SECT_fn_vAddTailDNMLightsListNode(HIE_tdstSuperObject *hSector,
                                               SECT_tdxHandleOfElementLstDNMLights hNode)
{
    LST2_M_DynamicAddTail(&((SECT_tdstSector *)HIE_fn_hGetSuperObjectObject(hSector))->stListOfDNMLights, hNode);
}

/* 0x0053C9B0 */
ACP_tdxBool SECT_fn_bIsThisSectorVirtual(HIE_tdstSuperObject *_hSprObjSector)
{
    return ((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector))->xVirtual;
}

/* 0x0053C9C0 */
char fn_cGetSectorCameraType(HIE_tdstSuperObject *_hSector)
{
    return ((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSector))->cCameraType;
}

/* 0x0053C9D0 */
int SECT_fn_cSetWantedActivity(HIE_tdstSuperObject* _hSectorObject, char _cWantedActivity)
{
    SECT_tdstSector* hSector;

    hSector = _hSectorObject->hLinkedObject.p_stSector;
    if (_cWantedActivity == -1)
        return 0;
    if (hSector->cWantedActivity == _cWantedActivity)
        return 0;
    switch (hSector->cWantedActivity)
    {
    case -1:
        hSector->cWantedActivity = _cWantedActivity;
        break;
    case 0:
        if (_cWantedActivity == 1)
        {
            hSector->cWantedActivity = _cWantedActivity;
        }
        break;
    }
    if (_cWantedActivity == 1 && !hSector->ucInList)
    {
        SECT_fn_vAddSectorInList(_hSectorObject);
    }
    return 1;
}

/* 0x0053CA30 */
int SECT_fn_bIsSectorNewlyActive(HIE_tdstSuperObject* _hSectorObject)
{
    SECT_tdstSector* p_stSectorTemp = _hSectorObject->hLinkedObject.p_stSector;
    return (p_stSectorTemp->cWantedActivity == 1) && (p_stSectorTemp->cCurrentActivity != p_stSectorTemp->cWantedActivity);
}

/* 0x0053CA60 */
int SECT_fn_bIsSectorNewlyInactive(HIE_tdstSuperObject* _hSectorObject)
{
    SECT_tdstSector* p_stSectorTemp = _hSectorObject->hLinkedObject.p_stSector;
    return (p_stSectorTemp->cWantedActivity == 0) && (p_stSectorTemp->cCurrentActivity != p_stSectorTemp->cWantedActivity);
}

/* 0x0053CA90 */
HIE_tdstSuperObject* SECT_fn_hResolveSectorNextActivity(HIE_tdstSuperObject* _hSectorObject)
{
    SECT_tdstSector* hSector;
    HIE_tdstSuperObject* hNextSector;

    hSector = _hSectorObject->hLinkedObject.p_stSector;
    if (!hSector->ucInList)
        return NULL;
    hNextSector = hSector->h_NextSectorInList;
    if (SECT_fn_bIsSectorNewlyActive(_hSectorObject))
        SECT_fn_vActivateSector(_hSectorObject);
    else if (SECT_fn_bIsSectorNewlyInactive(_hSectorObject))
    {
        SECT_fn_vDesactivateSector(_hSectorObject);
        SECT_fn_vRemoveSectorFromList(_hSectorObject);
    }
    hSector->cWantedActivity = -1;
    return hNextSector;
}

/* 0x0053CB00 */
void SECT_fn_vInitActivationSector(HIE_tdstSuperObject* hSectorRoot)
{
    HIE_tdstSuperObject* hCurrentSector;
    SECT_tdstSector* p_stSectorTemp;

    hCurrentSector = hSectorRoot->hFirstElementDyn;
    if (hCurrentSector)
    {
        do
        {
            p_stSectorTemp = hCurrentSector->hLinkedObject.p_stSector;
            p_stSectorTemp->cCurrentActivity = -1;
            p_stSectorTemp->ucInList = 0;
            p_stSectorTemp->h_PreviousSectorInList = 0;
            p_stSectorTemp->h_NextSectorInList = 0;
            hCurrentSector = hCurrentSector->hNextBrotherDyn;
        } while (hCurrentSector);
    }
    SECT_fnvInitGlobalsForActivity();
}

/* 0x0053CB40 */
float fn_xGetSectorZFar(HIE_tdstSuperObject* _hSprObjSector)
{
    return ((SECT_tdstSector *)_hSprObjSector->hLinkedObject.p_stSector)->xZFar;
}

/* 0x0053CB50 */
MTH3D_tdstVector* SECT_fn_p_stGetMinPointInBorder(SECT_tdstSector* _hSector)
{
    return &_hSector->stMinMaxPoints[0];
}

/* 0x0053CB60 */
MTH3D_tdstVector* SECT_fn_p_stGetMaxPointInBorder(SECT_tdstSector* _hSector)
{
    return &_hSector->stMinMaxPoints[1];
}

unsigned char g_ucSCTModuleId = 0xFF;
extern unsigned char Erm_fn_ucInitErrMsg(void);

void FUN_0053CB70(void)
{
    if (g_ucSCTModuleId == 0xFF)
        g_ucSCTModuleId = Erm_fn_ucInitErrMsg();
}

void SECT_fn_vSetCharacterPointerInCharacterList(SECT_tdxHandleOfElementLstCharacter hCharacterElement, HIE_tdxHandleToSuperObject hSectorSuperObject)
{
    hCharacterElement->hPointerOfCharacter = hSectorSuperObject;
}

void SECT_fn_vSetHandleOfLightsInDNMLightsList(SECT_tdxHandleOfElementLstDNMLights hDNMLightsElement, struct GLI_tdstLight_ *hDNMLights)
{
    hDNMLightsElement->hDNMLights = hDNMLights;
}

SECT_tdxHandleOfElementLstCharacter SECT_fn_hCreateElementLstCharacter(void)
{
    SECT_tdxHandleOfElementLstCharacter hCharacterElement;

    GEO_M_CPAMalloc(hCharacterElement, SECT_tdxHandleOfElementLstCharacter, sizeof(struct SECT_tdstListOfSOCharacters_), E_uwGEONotEnoughtMemory);
    LST2_M_DynamicInitElement(hCharacterElement);
    return hCharacterElement;
}

void SECT_fn_vIsolateDNMLightsListNode(SECT_tdxHandleOfElementLstDNMLights hNode)
{
    LST2_M_DynamicIsolate(hNode);
}
