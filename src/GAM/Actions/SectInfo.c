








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



void fn_vSectInfoFree(tdstEngineObject* p_stObject)
{
    p_stObject->h_SectInfo = NULL;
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
