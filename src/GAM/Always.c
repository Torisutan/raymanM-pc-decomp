







#include "GAM/Always.h"
#include "GAM/GameEng.h"
#include "GAM/MainChar.h"
#include "GAM/STRUCTUR/Objects.h"


extern int g_bMinimalLoading;
extern int g_swAlwaysNumber;






#include "GAM/Macros.h"























#include "GAM/InitEnum.h"
#include "MMG/Specif/PC_Init.h"
#include "GAM/PlayAnim.h"
#include "GAM/TextFrmt.h"
#include "GAM/Specif/PC_Session.h"
#include "GLI.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include <stddef.h>


#include "SPO/HieDef.h"

#include "GAM/Actions/3dData.h"




#include "AI.h"





#include "GAM/Family.h"

#include "SND/SND.h"
#include "MGT/MGT.h"
#include "GAM/PlayAnim.h"
#include "GAM/ChanList.h"
#include "ERM/CpaError.h"
#include "GAM/Micros.h"
#include "MEC.h"








#include "GAM.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/Actions/StdGame.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieExt.h"
#include "GAM/Actions/MSMag.h"

#include "GAM/Actions/SectInfo.h"
#include "SCT/SectExt.h"

#include "GAM/Always.h"
#include "GAM/Actions/MSUnk2C.h"
ACP_tdxBool __cdecl fn_bIsInFix(struct tdstEngineObject_ *p_stObject);

/* 0x0043EA10 */
void fn_vLastDesinitAlwaysStructure(void)
{
    fn_vKillAllAlways();

    if (g_stAlways.ulMaxNumberOfAlways)
    {
        g_stAlways.d_stAlwaysEngineObjectInit = NULL;
        g_stAlways.d_stAlwaysSuperObject      = NULL;
        g_stAlways.d_hAlwaysGenerator         = NULL;
    }
}


/* 0x0043EA40 */
void fn_vKillAllAlwaysModel(void)
{
    tdstAlwaysModelList* h_AlwaysModelChild;
    tdstAlwaysModelList* h_AlwaysModelNextChild;

    h_AlwaysModelChild = g_stAlways.ALW_h_LstAlwaysModel.hFirstElementDyn;
    h_AlwaysModelNextChild = (h_AlwaysModelChild != NULL) ? h_AlwaysModelChild->hNextBrotherDyn : NULL;
    while (h_AlwaysModelChild != NULL)
    {
        if (g_bMinimalLoading == 0 && fn_bIsInFix(h_AlwaysModelChild->p_stAlwaysObject))
        {
            fn_vDesinitOneObject(h_AlwaysModelChild->p_stAlwaysObject, 1);
        }
        h_AlwaysModelChild = h_AlwaysModelNextChild;
        h_AlwaysModelNextChild = (h_AlwaysModelChild != NULL) ? h_AlwaysModelChild->hNextBrotherDyn : NULL;
    }
}

/* 0x0043EA90 */
void __cdecl fn_vInitAlwaysModel(enum tdeObjectTreeInit_ eObjIniType)
{
    unsigned long i;
    ALW_tdxHandleToModelList h_AlwaysModelChild;

    LST2_M_DynamicForEachElementOf(&(g_stAlways.ALW_h_LstAlwaysModel), h_AlwaysModelChild, i)
    {
        fn_vInitOneObject(h_AlwaysModelChild->p_stAlwaysObject, eObjIniType);
    }
}

/* 0x0043EAC0 */
unsigned char __cdecl fn_ucIsAnAlwaysObject(struct tdstEngineObject_ *p_stEngineObject)
{


	return (unsigned char)(p_stEngineObject->h_StandardGame->ucMiscFlags & GAM_C_Always ? TRUE : FALSE);
}

/* 0x0043EAE0 */
unsigned char __cdecl fn_ucIsAnAlwaysModel(struct tdstEngineObject_ *p_stEngineObject)
{

	unsigned long				i;
	ALW_tdxHandleToModelList	h_AlwaysModelChild;


	if (M_ObjectGetPersonalType(p_stEngineObject) >= C_AlwaysObjectType)
		return TRUE;

	LST2_M_DynamicForEachElementOf(&(g_stAlways.ALW_h_LstAlwaysModel),h_AlwaysModelChild,i)
	{
		if (M_ObjectGetPersonalType(p_stEngineObject)==M_ObjectGetPersonalType(h_AlwaysModelChild->p_stAlwaysObject))
			return TRUE;
	}

	return( FALSE );
}





/* 0x0043EB20 */
HIE_tdstSuperObject* fn_p_stDemoAllocateAlways(int otObjectModelType, HIE_tdstSuperObject* p_stFatherSuperObject, HIE_tdstSuperObject* _hGenerator, unsigned short uwAction, MAT_tdstTransformation* p_stMatrix, short wAlwaysNumber)
{
    g_swAlwaysNumber = wAlwaysNumber;
    return fn_p_stAllocateAlways(otObjectModelType, p_stFatherSuperObject, _hGenerator, uwAction, p_stMatrix);
}


void __cdecl fn_vKillAlwaysByPersonalType(tdObjectType otPersonalType)
{

    HIE_tdstSuperObject         *h_SuperObject;
    HIE_tdstSuperObject         *h_Child,*h_NextChild;
    tdstEngineObject            *p_stEngineObject;
    unsigned long                ulRank;
    unsigned long                i;


    ulRank = otPersonalType - C_AlwaysObjectType;
    h_SuperObject = HIE_fn_hGetElementFromSuperObjectTab(g_stAlways.d_stAlwaysSuperObject,ulRank);


    TFMT_ucClearNumberOfCurrentTextAffiche(h_SuperObject);


    SND_fn_vKillObjectSound2((long)h_SuperObject,g_lSoundObjectTypeAnim);

    p_stEngineObject = (tdstEngineObject *)HIE_fn_hGetSuperObjectObject(h_SuperObject);



    if (p_stEngineObject->h_StandardGame->otObjectModelType == C_InvalidObjectType) {
        Erm_M_UpdateLastError(Game, C_ucErmDefaultChannel, E_uwGameKillAlwaysByRankInvalidObject, C_lErmNoDebugData, C_ucErmNoOpenInfoWindow, C_ucNeverStopForDebug, NULL);
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }




    if (p_stEngineObject->h_Unknown_2C && p_stEngineObject->h_Unknown_2C->hUnknown14)
        FUN_00443b30(p_stEngineObject, ulRank);
    else
        g_stAlways.d_hAlwaysGenerator[ ulRank ] = NULL;



    fn_vRemoveObjectInSectorList(h_SuperObject);
    M_ObjectSetFamilyType(p_stEngineObject,C_InvalidObjectType);

    M_ObjectSetModelType(p_stEngineObject,C_InvalidObjectType);
    M_ObjectSetPersonalType(p_stEngineObject,C_AlwaysObjectType);







    PLA_fn_vDesInitAllChildOfCharacter(h_SuperObject,(struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(h_SuperObject));
    fn_vFreeMorphList((CHN_tdxHandleToMorphList *)&(p_stEngineObject->h_3dData->hMorphChannelList));


    if( p_stEngineObject->h_Dynam )
        fn_v_DynamicFree( p_stEngineObject->h_Dynam );


    HIE_fn_vIsolate(h_SuperObject);


    if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(h_SuperObject,StandardGame)))
    {
        HIE_M_ForEachMovingChildOf(h_SuperObject,h_Child,h_NextChild,i)
        {

            if (HIE_fn_ulGetSuperObjectType(h_Child)==HIE_C_ulActor)
                fn_vReputCharacterSuperObjectAtTheWorld(h_Child);
        }
    }

    if (HIE_fn_SO_bIsSuperimposed (h_SuperObject))
    {
        HIE_fn_SO_vClearSuperimposedFlag (h_SuperObject);
    }

    memset(p_stEngineObject,0,sizeof(struct tdstEngineObject_));
}


void fn_vKillAllAlways()
{

	unsigned long				i;
	tdstEngineObject			*p_stEngineObject;
	HIE_tdxHandleToSuperObject	hSO;


	for (i=0;i<g_stAlways.ulMaxNumberOfAlways;i++)
	{
		hSO = HIE_fn_hGetElementFromSuperObjectTab(g_stAlways.d_stAlwaysSuperObject,i);
		if ( HIE_fn_SO_bIsSuperimposed( hSO ) )
    {
			HIE_fn_SO_vClearSuperimposedFlag( hSO );

		  fn_vSectInfoSetCurrentSector(
			  M_GetMSHandle(hSO,SectInfo),
			  fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode( MC_fn_hGetFirstMainCharNode()),SectInfo))
      );
		  fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hSO,SectInfo)),hSO);
    }

		p_stEngineObject=(tdstEngineObject *)HIE_fn_hGetSuperObjectObject( hSO );

		if (p_stEngineObject->h_StandardGame!=NULL)
			fn_vKillAlwaysByPersonalType(M_ObjectGetPersonalType(p_stEngineObject));
	}
}


/* 0x0043F100 */
unsigned long __cdecl fn_ulGetNumberOfAlwaysBelongingToMe(HIE_tdstSuperObject *_hGenerator)
{

	unsigned long i;
	unsigned long ulReturn = 0;
	tdstEngineObject *hAlwaysObject;


	for (i = 0 ; i < g_stAlways.ulMaxNumberOfAlways ; i ++)
	{
		hAlwaysObject = HIE_fn_hGetSuperObjectObject(HIE_fn_hGetElementFromSuperObjectTab(g_stAlways.d_stAlwaysSuperObject,i));
		if
			(
			(hAlwaysObject != NULL)
			&& (hAlwaysObject->h_3dData != NULL)
			&& (g_stAlways.d_hAlwaysGenerator[i] == _hGenerator)
			)
		{
			ulReturn ++;
		}
	}
	return ulReturn;
}


/* 0x0043F150 */
void fn_vKillAllAlwaysInNonActiveSectors(void)
{
    struct tdstEngineObject_ *p_stAlwaysEngObj;
    HIE_tdxHandleToSuperObject *p_hGenerator, *p_hLastGenerator;
    HIE_tdxHandleToSuperObject  hAlwaysSuperObject;

    hAlwaysSuperObject = g_stAlways.d_stAlwaysSuperObject;
    p_hGenerator       = g_stAlways.d_hAlwaysGenerator;
    p_hLastGenerator   = p_hGenerator + g_stAlways.ulMaxNumberOfAlways;

    for (; p_hGenerator < p_hLastGenerator; hAlwaysSuperObject++, p_hGenerator++)
    {
        p_stAlwaysEngObj =
            (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(hAlwaysSuperObject);

        if (p_stAlwaysEngObj->h_StandardGame
            &&
            (
              (fn_eStandardGameGetInitFlagWhenOutOfZone(p_stAlwaysEngObj->h_StandardGame)
                   == OI_WhenGeneratorIsDesactivated
               && !M_ObjectIsActive(
                       (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(*p_hGenerator)))
              ||
              ((fn_ulStandardGameGetCustomBits(p_stAlwaysEngObj->h_StandardGame)
                    & GAM_C_CustBitDestroyWhenAnimEnded)
               && PLA_fn_bTestIfEndOfAction(hAlwaysSuperObject))
            ))
        {
            fn_vKillEngineObjectOrAlwaysByPointer(p_stAlwaysEngObj);
        }
        if (*p_hGenerator == NULL)
            hAlwaysSuperObject->hNextBrotherDyn = NULL;
    }
}

extern void GLI_fnv_CleanAlwaysSO(HIE_tdstSuperObject* h_SuperObject);
extern void PLA_fn_vCleanMorphTargets(tdstEngineObject* p_stEngineObject);
extern void MAT_fn_vCompose(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hA, MAT_tdstTransformation* _hB);
extern HIE_tdstSuperObject *fn_hGetAlwaysGenerator(HIE_tdstSuperObject *_hAlways);


unsigned char fn_ucIsAlwaysGeneratedByMe(HIE_tdstSuperObject * _hAlways, HIE_tdstSuperObject * _hGenerator)
{
    if (_hGenerator == NULL)
        return 0;
    return (unsigned char)(fn_hGetAlwaysGenerator(_hAlways) == _hGenerator);
}

/* 0x0043F230 */
void fn_vClearUnusedAlwaysInDemoMode(void)
{
    HIE_tdstSuperObject** p_hSuperObject;
    HIE_tdstSuperObject** p_hLastGenerator;
    HIE_tdstSuperObject* hAlwaysSuperObject;

    hAlwaysSuperObject = g_stAlways.d_stAlwaysSuperObject;
    p_hSuperObject = g_stAlways.d_hAlwaysGenerator;
    p_hLastGenerator = p_hSuperObject + g_stAlways.ulMaxNumberOfAlways;
    while (p_hSuperObject < p_hLastGenerator)
    {
        if (*p_hSuperObject == NULL)
        {
            hAlwaysSuperObject->hNextBrotherDyn = NULL;
        }
        p_hSuperObject++; hAlwaysSuperObject++; }
}
