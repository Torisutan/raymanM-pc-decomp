








#define D_SectInfo_StructureDefine
#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"
#include "HIE/HieSpObj.h"
#include "SCT/Sector.h"
#include "MTH/MTH3D.h"
#include "POS.h"
#include "GAM/Always.h"
#include "GAM/InitEnum.h"
#include "ERM/CpaError.h"
#include "GAM/Actions/MSlight.h"

#include "GAM/Actions/SectInfo.h"


HIE_tdstSuperObject *g_hCharacterLauchingSoundEvents;

#include "GAM/Specif/PC_Init.h"

GAM_PC_tdstMapLinkPos *gs_hFirstSubMapPosition;



#include "GAM/GameEng.h"
#include "SPO/HieExt.h"
ACP_tdxBool __cdecl fn_bIsInFix(struct tdstEngineObject_ *p_stObject);










#define C_xCorrectionVector MTH_C_Inv5

#include "GAM/Actions/StdGame.h"
#include "GAM/AlwAct.h"
#include "SCT/SectExt.h"





#include "GAM/PlayAnim.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

#include "GAM/Actions/3dData.h"
#include "GAM/ZeMem.h"
#include "GAM/Actions/Specif/PC_SectInfo.h"
#include "GAM/Objinit.h"
#include "MMG/Specif/PC_SNAReloc.h"

void __cdecl fn_vInsertLightInSectorList(HIE_tdstSuperObject *hSector, HIE_tdstSuperObject *hCharacter);


void fn_vSectInfoCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc)
{


}


unsigned long fn_ulSectInfoSizeOf(void)
{
	return(sizeof(tdstSectInfo));
}

/* 0x00436EA0 */
void __cdecl fn_vSectInfoAlloc(struct tdstEngineObject_ *p_stObject)
{
	if (p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (p_stObject->h_SectInfo!=NULL)
		M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

	p_stObject->h_SectInfo = fn_h_SectInfoRealAlloc();
}


/* 0x00436F10 */
MS_tdxHandleToSectInfo __cdecl fn_h_SectInfoRealAlloc(void)
{
	MS_tdxHandleToSectInfo h_SectInfo;

	h_SectInfo = (MS_tdxHandleToSectInfo)M_p_GameMallocInHLM(fn_ulSectInfoSizeOf());
	h_SectInfo->hNodeInSector = SECT_fn_hCreateElementLstCharacter();
	return(h_SectInfo);
}


/* 0x00436F30 */
void fn_vSectInfoFree(tdstEngineObject* p_stObject)
{
    p_stObject->h_SectInfo = NULL;
}



typedef struct _tdstFixInfo_
{
	unsigned long ulNbObject;
	struct tdstEngineObject_ *a20_stObjects[20];
} _tdstFixInfo;
extern _tdstFixInfo g_stFixInfo;
ACP_tdxBool __cdecl fn_bIsInFix(struct tdstEngineObject_ *p_stObject)
{
	unsigned long ulI;

	for (ulI = 0; ulI < g_stFixInfo.ulNbObject; ulI++)
	{
		if (g_stFixInfo.a20_stObjects[ulI] == p_stObject)
			return TRUE;
	}
	return FALSE;
}


void SECT_fn_vSetCharacterPointerInCharacterList(SECT_tdxHandleOfElementLstCharacter hNode, HIE_tdstSuperObject *hCharacter);
void SECT_fn_vSetHandleOfLightsInDNMLightsList(SECT_tdxHandleOfElementLstDNMLights hNode, struct GLI_tdstLight_ *p_stLight);
void __cdecl fn_vSectInfoInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
	MTH3D_tdstVector *p_stV;
	HIE_tdstSuperObject *h_SO;
	MS_tdxHandleToMSLight hLight;

	if (p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (p_stObject->h_SectInfo==NULL)
		M_GameFatalError(E_uwGameMiniStructNull);

		switch(eObjectInit)
		{
		case OTI_MapLoaded:
			p_stObject->h_SectInfo->hCurrentSector = NULL;
		case OTI_LoadSavedGame:
		case OTI_ReinitTheMap:
		case OTI_PlayerDead:
			if (M_GetSuperObject(p_stObject)!=NULL)
			{
				p_stObject->h_SectInfo->hSectorSynchroCharacter = NULL;
				p_stV = POS_fn_p_stGetTranslationVector(fn_p_st3dDataGetMatrix(p_stObject->h_3dData));
				fn_vSectInfoInitForSingleCharacter(M_GetSuperObject(p_stObject),p_stV);
				MTH3D_M_vCopyVector(&p_stObject->h_SectInfo->stPreviousPosition,p_stV);
			}
			break;

		case OTI_AlwaysCreated:
			if (M_GetSuperObject(p_stObject)!=NULL)
			{
				p_stObject->h_SectInfo->hSectorSynchroCharacter = NULL;
				h_SO  = M_GetSuperObject(p_stObject);
				p_stV = POS_fn_p_stGetTranslationVector (HIE_fn_hGetSuperObjectGlobalMatrix(h_SO));
				fn_vInsertObjectInSectorList(p_stObject->h_SectInfo->hCurrentSector,h_SO);
				SECT_fn_vSetCharacterPointerInCharacterList(p_stObject->h_SectInfo->hNodeInSector, h_SO);
				MTH3D_M_vCopyVector(&p_stObject->h_SectInfo->stPreviousPosition,p_stV);
				if( (hLight = M_GetMSHandle(h_SO,MSLight)) != 0 )
				{
					SECT_fn_vSetHandleOfLightsInDNMLightsList(
						fn_hMSLightGetLightNodeInSector(hLight),
						fn_p_stMSLightGetLight(hLight)
					);
				}
			}
			break;

		default:
			break;
		}
}

/* 0x004370F0 */
void fn_vSectInfoDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit)
{
	if (p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (p_stObject->h_SectInfo==NULL)
		M_GameFatalError(E_uwGameMiniStructNull);

    switch (eObjectInit)
    {
    case OTI_MapLoaded:
    case OTI_ReinitTheMap:
    case OTI_LoadSavedGame:
    case OTI_AlwaysCreated:
    case OTI_PlayerDead:
        if (M_GetSuperObject(p_stObject))
        {
            fn_vRemoveObjectInSectorList(M_GetSuperObject(p_stObject));
        }
        break;
    default:
        break;
    }
}



static __inline long HIE_fn_lGetNumberOfChildren(HIE_tdxHandleToSuperObject _hSprObj)
{
	return HIE_M_lGetNumberOfChildren(_hSprObj);
}


void fn_vSectInfoInitForSingleCharacter(HIE_tdxHandleToSuperObject hCharacter,struct MTH3D_tdstVector_ *hPosition)
{
	HIE_tdxHandleToSuperObject testSO;
	MS_tdxHandleToSectInfo hSectInfo;
	MS_tdxHandleToMSLight hLight;

	hSectInfo = M_GetMSHandle(hCharacter,SectInfo);

	testSO = (HIE_tdxHandleToSuperObject)SECT_fn_hResearchInWhatSectorIAm(SECT_hFatherSector,hPosition);


	hSectInfo->hCurrentSector = testSO ? testSO : HIE_fn_hGetChildNumber(SECT_hFatherSector,HIE_fn_lGetNumberOfChildren(SECT_hFatherSector)-1);

	SECT_fn_vSetCharacterPointerInCharacterList(hSectInfo->hNodeInSector, hCharacter);

	if( (hLight = M_GetMSHandle(hCharacter,MSLight)) != 0 )
	{
		SECT_fn_vSetHandleOfLightsInDNMLightsList(
			fn_hMSLightGetLightNodeInSector(hLight),
			fn_p_stMSLightGetLight(hLight)
			);
	}


	fn_vInsertObjectInSectorList(hSectInfo->hCurrentSector,hCharacter);
}

/* 0x00437210 */
void __cdecl fn_vInsertObjectInSectorList(HIE_tdstSuperObject *hSector, HIE_tdstSuperObject *hCharacter)
{


    tdstSectInfo * p_stSectInfo;

    p_stSectInfo = M_GetMSHandle(hCharacter,SectInfo);
    SECT_fn_vIsolateCharListNode(p_stSectInfo->hNodeInSector);

    if( fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hCharacter,StandardGame))!=0 )
        SECT_fn_vAddHeadCharListNode(hSector,p_stSectInfo->hNodeInSector);
    else
        SECT_fn_vAddTailCharListNode(hSector,p_stSectInfo->hNodeInSector);

    if( M_GetMSHandle(hCharacter,MSLight) )
        fn_vInsertLightInSectorList(hSector,hCharacter);
}


/* 0x00437270 */
void __cdecl fn_vInsertLightInSectorList(HIE_tdstSuperObject *hSector, HIE_tdstSuperObject *hCharacter)
{
    MS_tdxHandleToMSLight hMSLight;

    hMSLight = M_GetMSHandle(hCharacter,MSLight);

    if (fn_bMSLightGetLocalLight(hMSLight))
    {

        if (fn_bMSLightGetOnlyLocalLight(hMSLight))
            hCharacter->ulFlags |= HIE_C_Flag_ExcluLight;
        else
            hCharacter->ulFlags &= ~HIE_C_Flag_ExcluLight;
        return;
    }
    SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(hMSLight));
    SECT_fn_vAddTailDNMLightsListNode(hSector, fn_hMSLightGetLightNodeInSector(hMSLight));
}


/* 0x004372D0 */
void __cdecl fn_vRemoveObjectInSectorList(HIE_tdstSuperObject *hCharacter)
{
    SECT_fn_vIsolateCharListNode(M_GetMSHandle(hCharacter,SectInfo)->hNodeInSector);
    if( M_GetMSHandle(hCharacter,MSLight) )
    {
        SECT_fn_vIsolateCharListNode(fn_hMSLightGetLightNodeInSector(M_GetMSHandle(hCharacter,MSLight)));
    }
}

#include "SND/SND.h"
#include "SND/sound3D.h"
#include "GAM/Micros.h"
#include "HIE/HieSpObj.h"



HIE_tdstSuperObject *__cdecl fn_h_SectInfoGetCurrentSector(MS_tdxHandleToSectInfo h_SectInfo)
{
	return(h_SectInfo->hCurrentSector);
}


HIE_tdstSuperObject *__cdecl GAM_fn_hGetCurrentSector(HIE_tdstSuperObject *_hCharacter)
{
    if (HIE_fn_ulGetSuperObjectType(_hCharacter) != HIE_C_ulActor)
        return NULL;
    if (!((struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(_hCharacter))->h_SectInfo)
        return NULL;
    return fn_h_SectInfoGetCurrentSector(((struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(_hCharacter))->h_SectInfo);
}


void GAM_fn_vSetObjectSectorSynchro(HIE_tdstSuperObject *hCharacter, HIE_tdstSuperObject *hSynchroCharacter)
{
	MTH3D_tdstVector *p_stPosition;

	M_GetMSHandle(hCharacter,SectInfo)->hSectorSynchroCharacter = hSynchroCharacter;
	if (hSynchroCharacter == NULL)
	{
		p_stPosition = (MTH3D_tdstVector *)&hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix.stTransformMatrix.stCol_3;
		fn_vSectInfoInitForSingleCharacter(hCharacter, p_stPosition);
		MTH3D_M_vCopyVector(&M_GetMSHandle(hCharacter,SectInfo)->stPreviousPosition, p_stPosition);
	}
}


void fn_vSectInfoLaunchEventsFromS1ToS2(HIE_tdxHandleToSuperObject _hSector1,HIE_tdxHandleToSuperObject _hSector2)
{
	unsigned long  ulI;
	SCT_tdxHandleOfLstSoundEvent hSoundEventList;
	SND_tduRefEvt stEvent;

	SCT_M_ForEachSoundEventNodeInSoundEventList(_hSector2,hSoundEventList,ulI)
	{
		if( SCT_fn_hGetSectorInSoundEventList(hSoundEventList) == _hSector1 ||
			SCT_fn_hGetSectorInSoundEventList(hSoundEventList) == NULL)
		{


			stEvent.pstPtr = SCT_fn_uGetSoundEventInSoundEventList(hSoundEventList);
			SND_fn_s32SendRequestSound(-1,-1,g_lSoundObjectTypeMusic,stEvent,0,NULL);
		}
	}
}

extern ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(HIE_tdxHandleToSuperObject hCharacter);
extern unsigned char MC_fn_ucIsCharacterInMainCharacterList(HIE_tdstSuperObject *hCharacter);

/* 0x00437380 */
void GAM_fn_vSectInfoTestChangeSectorForCharacter(HIE_tdstSuperObject * _hCharacter)
{
    tdstSectInfo * p_stSectInfo;
    MTH3D_tdstVector stCurrentPosition;
    HIE_tdstSuperObject * hSector;
    HIE_tdstSuperObject * hPreviousSector;
    MTH3D_tdstVector stCurrentRaisedPosition;
    MTH3D_tdstVector stPreviousRaisedPosition;
    MTH3D_tdstVector stAdding;
    MTH3D_tdstVector a2_stColons[2];

    p_stSectInfo = _hCharacter->hLinkedObject.p_stCharacter->h_SectInfo;

    if (p_stSectInfo->hSectorSynchroCharacter)
    {
        hSector = p_stSectInfo->hSectorSynchroCharacter->hLinkedObject.p_stCharacter->h_SectInfo->hCurrentSector;
        hPreviousSector = p_stSectInfo->hCurrentSector;
        POS_fn_vGetTranslationVector(_hCharacter->hGlobalMatrix, &stCurrentPosition);
    }
    else
    {
        MAT_fn_vGetRotationVectors(_hCharacter->hGlobalMatrix, a2_stColons, a2_stColons + 1, &stAdding);
        MTH3D_M_vMulScalarVector(&stAdding, 0.2f, &stAdding);

        POS_fn_vGetTranslationVector(_hCharacter->hGlobalMatrix, &stCurrentPosition);
        hSector = p_stSectInfo->hCurrentSector;
        hPreviousSector = p_stSectInfo->hCurrentSector;
        MTH3D_M_vCopyVector(&stCurrentRaisedPosition, &stCurrentPosition);
        MTH3D_M_vCopyVector(&stPreviousRaisedPosition, &p_stSectInfo->stPreviousPosition);
        MTH3D_M_vAddVector(&stCurrentRaisedPosition, &stCurrentRaisedPosition, &stAdding);
        MTH3D_M_vAddVector(&stPreviousRaisedPosition, &stPreviousRaisedPosition, &stAdding);
        SCT_fn_vTestChangeSectorWithHistory(&stPreviousRaisedPosition, &stCurrentRaisedPosition, &hSector);
    }

    if (hSector != p_stSectInfo->hCurrentSector)
    {
        if (_hCharacter == g_hCharacterLauchingSoundEvents)
            fn_vSectInfoLaunchEventsFromS1ToS2(p_stSectInfo->hCurrentSector, hSector);
        p_stSectInfo->hCurrentSector = hSector;

        if (!fn_ucIsAnAlwaysObject((tdstEngineObject *)HIE_fn_hGetSuperObjectObject(_hCharacter)) &&
            !fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(_hCharacter) &&
            p_stSectInfo->hCurrentSector->hLinkedObject.p_stSector->cCurrentActivity != 1)
        {
            HIE_fn_vIsolate(_hCharacter);
            if (_hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucPlatFormType)
            {
                HIE_fn_vSuperObjectAddHead(gp_stInactiveDynamicWorld, _hCharacter);
            }
            else
            {
                HIE_fn_vSuperObjectAddTail(gp_stInactiveDynamicWorld, _hCharacter);
            }
            _hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags &= ~0x4;
        }

        fn_vInsertObjectInSectorList(p_stSectInfo->hCurrentSector, _hCharacter);
        if (MC_fn_ucIsCharacterInMainCharacterList(_hCharacter))
            fn_vInitObjectsWhenPlayerChangeSector(_hCharacter, p_stSectInfo->hCurrentSector, hPreviousSector);
    }
    MTH3D_M_vCopyVector(&p_stSectInfo->stPreviousPosition, &stCurrentPosition);
}

/* 0x0043B530 */
POS_tdstCompletePosition *__cdecl GAM_fn_hGetSubMapPosition(long lSubMap, long lEntry)
{
    long lSubMapNumber;
    GAM_PC_tdstMapLinkPos *p_stLink;

    lSubMapNumber = GAM_M_MakeSubMapNumber(lSubMap, lEntry);
    for (p_stLink = gs_hFirstSubMapPosition; p_stLink != NULL; p_stLink = p_stLink->p_stNext)
    {
        if (p_stLink->lSubMapNumber == lSubMapNumber)
            return p_stLink->p_stPosition;
    }
    return NULL;
}


void __cdecl fn_vSectInfoSetCurrentSector(MS_tdxHandleToSectInfo h_SectInfo, HIE_tdstSuperObject *hCurrentSector)
{
    h_SectInfo->hCurrentSector = hCurrentSector;
}
