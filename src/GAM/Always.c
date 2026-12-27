







#include "GAM/Always.h"
#include "GAM/GameEng.h"
#include "GAM/MainChar.h"
#include "GAM/STRUCTUR/Objects.h"


extern int g_bMinimalLoading;
static int g_swAlwaysNumber = -1;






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

/* 0x0043EB50 */
HIE_tdxHandleToSuperObject __cdecl fn_p_stAllocateAlways(
    tdObjectType                otObjectModelType,
    HIE_tdxHandleToSuperObject  p_stFatherSuperObject,
    HIE_tdxHandleToSuperObject  _hGenerator,
    unsigned short              uwAction,
    POS_tdstCompletePosition   *p_stMatrix)
{
    HIE_tdxHandleToSuperObject  h_stSuperObject = NULL;
    HIE_tdxHandleToSuperObject  h_SOSector;
    unsigned long               i, j;
    ALW_tdxHandleToModelList    h_AlwaysModelChild;
    struct tdstEngineObject_   *p_stEngineObject = NULL;
    MTH3D_tdstVector           *p_stTempVector;

    (void)uwAction;

    LST2_M_DynamicForEachElementOf(&(g_stAlways.ALW_h_LstAlwaysModel), h_AlwaysModelChild, i)
    {

        if (h_AlwaysModelChild->otObjectModelType == otObjectModelType)
        {

            if (g_swAlwaysNumber < 0)
            {
                h_stSuperObject = g_stAlways.d_stAlwaysSuperObject;

                for ( i = 0;
                      ( i < g_stAlways.ulMaxNumberOfAlways )
                      && ( g_stAlways.d_hAlwaysGenerator[i] != NULL
                           || HIE_M_hNextChild(h_stSuperObject) != NULL );
                      i++, h_stSuperObject++ )
                {
                }

                if (i >= g_stAlways.ulMaxNumberOfAlways)
                {
                    return NULL;
                }
            }
            else
            {
                i = g_swAlwaysNumber;
                g_swAlwaysNumber = -1;
                h_stSuperObject = &g_stAlways.d_stAlwaysSuperObject[i];
            }

            g_stAlways.d_hAlwaysGenerator[i] = _hGenerator;

            p_stEngineObject = (tdstEngineObject *)HIE_fn_hGetSuperObjectObject(h_stSuperObject);

            HIE_fn_SO_vSetFlags(h_stSuperObject,0);
            HIE_fn_vSetSuperObjectDrawMask(h_stSuperObject, GLI_C_lAllIsEnable);

            M_ForAllMiniStructureExceptNULL(h_AlwaysModelChild->p_stAlwaysObject,j)
            {

                if (M_VoidMiniStructurePointer (& g_stAlways.d_stAlwaysEngineObjectInit [i] , j) == NULL)
                    g_a_stStructureHandleFunction [j] . p_fn_vAllocFunction (& g_stAlways . d_stAlwaysEngineObjectInit [i]);

                M_CopyMSPointer(p_stEngineObject,&(g_stAlways.d_stAlwaysEngineObjectInit[i]),j);
                g_a_stStructureHandleFunction[j].p_fn_vCopyCloneMSFunction( p_stEngineObject,h_AlwaysModelChild->p_stAlwaysObject );
            }

            M_ObjectSetPersonalType(p_stEngineObject,C_AlwaysObjectType+i);
            M_SetSuperObject(p_stEngineObject,h_stSuperObject);

            if( p_stEngineObject->h_3dData )
            {
                fn_v3dDataSetMatrix(p_stEngineObject->h_3dData,p_stMatrix);
            }

            POS_fn_vMulMatrixMatrix( HIE_fn_hGetSuperObjectGlobalMatrix(h_stSuperObject) , HIE_fn_hGetSuperObjectGlobalMatrix(p_stFatherSuperObject) , HIE_fn_hGetSuperObjectMatrix(h_stSuperObject) );
            HIE_fn_vValidateGlobalMatrix(h_stSuperObject);

            p_stTempVector = POS_fn_p_stGetTranslationVector (HIE_fn_hGetSuperObjectGlobalMatrix(h_stSuperObject));
            h_SOSector = GAM_fn_hGetCurrentSector( _hGenerator );
            if( ! SECT_fn_bIsInBorderBox( p_stTempVector, (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(h_SOSector) ) )
            {
                h_SOSector = SECT_fn_hResearchInWhatSectorIAm(SECT_hFatherSector, p_stTempVector);
            }
            if ( !h_SOSector )
            {
                g_stAlways.d_hAlwaysGenerator[i] = NULL;
                return NULL;
            }

            fn_vSectInfoSetCurrentSector(p_stEngineObject->h_SectInfo, h_SOSector);

            M_ForAllMiniStructureExceptNULL(p_stEngineObject, j)
            {
                g_a_stStructureHandleFunction[j].p_fn_vInitFunction(p_stEngineObject, OTI_AlwaysCreated);
            }

            if ( fn_ucStandardGameGetPlatFormType(M_GetMSHandle(h_stSuperObject, StandardGame)) )
            {
                HIE_fn_vSuperObjectAddHead(p_stFatherSuperObject, h_stSuperObject);
            }
            else
            {
                HIE_fn_vSuperObjectAddTail(p_stFatherSuperObject, h_stSuperObject);
            }

            fn_vStandardGameSetIsActivable(p_stEngineObject->h_StandardGame, 1);

            h_stSuperObject->hVisualBoundingVolume =
                fn_vGetBoundingVolumeOfFamily(fn_h3dDataGetFamily(p_stEngineObject->h_3dData));
            h_stSuperObject->hCollideBoundingVolume =
                fn_vGetBoundingVolumeOfFamily(fn_h3dDataGetFamily(p_stEngineObject->h_3dData));

            M_ActivateObject(p_stEngineObject);
            {
                fn_v3dDataSetStartTime(p_stEngineObject->h_3dData, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
                fn_v3dDataSetTimePreviousFrame(p_stEngineObject->h_3dData, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
            }

            if (fn_p_st3dDataGetCurrentFrame(p_stEngineObject->h_3dData)->p_stArrayOfElts3d == NULL)
            {
                tdstAnim3d        *p_stCurrentAnim;
                tdxHandleToState   hState;

                if (fn_h3dDataGetCurrentState(p_stEngineObject->h_3dData))
                {
                    hState = fn_h3dDataGetCurrentState(p_stEngineObject->h_3dData);
                    p_stCurrentAnim = fn_p_stGetAnimInState(hState);
                    if (p_stCurrentAnim)
                    {
                        fn_vAllocArrayOfElts3d(p_stEngineObject->h_3dData, p_stCurrentAnim->ucMaxNumberOfElements);
                        fn_p_st3dDataGetCurrentFrame(p_stEngineObject->h_3dData)->p_stAnim = NULL;
                    }
                }

                fn_p_st3dDataGetCurrentFrame(p_stEngineObject->h_3dData)->p_stAnim = NULL;
            }

            return(h_stSuperObject);
        }
    }

	M_GameWarningError(E_uwGameAllocateAlwaysUnknownModel);
	Erm_M_ClearLastError(C_ucErmDefaultChannel);
	return(NULL);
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


HIE_tdstSuperObject *fn_hGetAlwaysGenerator(HIE_tdstSuperObject *_hAlways)
{
    if (_hAlways != NULL && M_GetMSHandle(_hAlways, StandardGame) != NULL)
    {
        tdstEngineObject *p = (tdstEngineObject *)HIE_fn_hGetSuperObjectObject(_hAlways);
        if (p != NULL)
            return g_stAlways.d_hAlwaysGenerator[fn_otStandardGameGetPersonalType(p->h_StandardGame) - C_AlwaysObjectType];
    }
    return NULL;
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
