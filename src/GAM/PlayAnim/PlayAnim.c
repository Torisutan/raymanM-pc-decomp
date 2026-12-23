














#include "GAM/PlayAnim.h"
#include "SPO/HieExt.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/PlayAnim/Interpol/a3x_intn.h"
#include "GAM/Actions/3dData.h"
#include "TMP/Tmp_Ext.h"
#include "GEO/GeoMem.h"
#include "GEO.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "GAM/GameEng.h"
#include "MOR/MOR.h"










#include "GAM/ZdxStuff.h"
#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/ia_dnm.h"


#include "GAM/PlayAnim/Interpol/a3x_cach.h"
#include "PO/POStruc.h"
#include "GAM/STRUCTUR/Anim_s.h"





tdstMorphData *__cdecl GAM_fn_p_stGetMorphData(tdstAnim3d *_p_stAnim, unsigned long _ulChannelNumber, unsigned short _uwFrameNumber);






extern unsigned int gulSwapAllocationIndex;
extern unsigned int gulVectorAllocationIndex;

extern tdst3dData* gh_st3dData;

extern unsigned int RND_fn_ulGetUnsignedLongRandomValue(unsigned int lIndexNumber, unsigned int ulMin, unsigned int ulMax);


BOOL g_bAnimConstantSpeed=FALSE;









#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/Actions/StdGame.h"

unsigned long g_Randomhandle;
unsigned long PLA_g_ulMaxOccupationOfSupObjHeap;
unsigned long PLA_g_ulMaxOccupationOfChannels;







static unsigned long PLA_g_ulNbAllocInSupObjHeap;
static unsigned long PLA_g_ulCurrentPosInSupObjHeap;
static unsigned short PLA_g_a_wStateOfSupObjHeap[__PLA_NB_MAX_SUPOBJ__];





static POS_tdxHandleToPosition  PLA_g_d_stMatrixHeap;




unsigned short *p_uwLastA3dGENERAL;














#include "RND/RND_Main.h"
static HIE_tdxHandleToSuperObject PLA_g_d_stSupObjHeap;




#define PLA_M_SuperObjectIsolate(hSO)                                               \
    do {                                                                            \
        if ((hSO)->hNextBrotherDyn != NULL)                                         \
            (hSO)->hNextBrotherDyn->hPrevBrotherDyn = (hSO)->hPrevBrotherDyn;       \
        if ((hSO)->hPrevBrotherDyn != NULL)                                         \
            (hSO)->hPrevBrotherDyn->hNextBrotherDyn = (hSO)->hNextBrotherDyn;       \
        if ((hSO)->hFatherDyn != NULL)                                              \
        {                                                                           \
            (hSO)->hFatherDyn->lNumberOfElementsDyn--;                                 \
            if ((hSO)->hFatherDyn->hFirstElementDyn == (hSO))                         \
                (hSO)->hFatherDyn->hFirstElementDyn = (hSO)->hNextBrotherDyn;         \
            if ((hSO)->hFatherDyn->hLastElementDyn == (hSO))                          \
                (hSO)->hFatherDyn->hLastElementDyn = (hSO)->hPrevBrotherDyn;          \
        }                                                                           \
        (hSO)->hNextBrotherDyn = NULL;                                              \
        (hSO)->hPrevBrotherDyn = NULL;                                              \
        (hSO)->hFatherDyn      = NULL;                                              \
    } while (0)





#define PLA_M_vDynamicIsolateSO(hElement)                                                       \
{                                                                                               \
    if ((hElement)->hNextBrotherDyn != NULL)                                                    \
        (hElement)->hNextBrotherDyn->hPrevBrotherDyn = (hElement)->hPrevBrotherDyn;             \
    if ((hElement)->hPrevBrotherDyn != NULL)                                                    \
        (hElement)->hPrevBrotherDyn->hNextBrotherDyn = (hElement)->hNextBrotherDyn;             \
    if ((hElement)->hFatherDyn != NULL)                                                         \
    {                                                                                           \
        (hElement)->hFatherDyn->lNumberOfElementsDyn--;                                            \
        if ((hElement)->hFatherDyn->hFirstElementDyn == (hElement))                               \
            (hElement)->hFatherDyn->hFirstElementDyn = (hElement)->hNextBrotherDyn;               \
        if ((hElement)->hFatherDyn->hLastElementDyn == (hElement))                                \
            (hElement)->hFatherDyn->hLastElementDyn = (hElement)->hPrevBrotherDyn;                \
    }                                                                                           \
    (hElement)->hNextBrotherDyn = NULL;                                                         \
    (hElement)->hPrevBrotherDyn = NULL;                                                         \
    (hElement)->hFatherDyn = NULL;                                                              \
}














#include "SPO/HieMacro.h"











#include "GAM/Actions/3dData.h"














#include "GAM/Family.h"
#define PLA_M_pFamilyStateFirstOf3dData(_h3d) \
    LST2_M_StaticGetFirstElement(&(((tdxHandleToFamilyList)((MS_tdxHandleTo3dData)(_h3d))->h_Family)->hForStateArray))




HIE_tdxHandleToSuperObject __cdecl PLA_fn_hFindNextFreeSupObj(void);

void __cdecl PLA_fn_vReleaseSuperObjectInHeap(HIE_tdxHandleToSuperObject _hSupObj);



int fn_iCompareMorphData(const tdstMorphData *p_stFirstElement, const tdstMorphData *p_stSecondElement)
{
    if (p_stFirstElement->uwChannelNumber < p_stSecondElement->uwChannelNumber)
        return -1;
    if (p_stFirstElement->uwChannelNumber > p_stSecondElement->uwChannelNumber)
        return 1;
    if (p_stFirstElement->uwFrameNumber < p_stSecondElement->uwFrameNumber)
        return -1;
    return p_stFirstElement->uwFrameNumber > p_stSecondElement->uwFrameNumber;
}


void PLA_fn_vStopCurrentMorphAnim(HIE_tdstSuperObject* p_stSuperObject)
{
    tdst3dData* h_Current3dData;
    tdstAnim3d* p_stCurrentAnim;
    int i;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    p_stCurrentAnim = h_Current3dData->h_CurrentState->p_stAnim;

    if (p_stCurrentAnim && p_stCurrentAnim->d_stMorphDataArray && h_Current3dData->stFrame3d.p_stArrayOfElts3d)
    {
        for (i = 0; i < p_stCurrentAnim->ucMaxNumberOfElements; i++)
        {
            MOR_fn_xStopMorph(p_stSuperObject, h_Current3dData->stFrame3d.p_stArrayOfElts3d[i].ucChannelNumber);
        }
    }
}

/* 0x00434060 */
void __cdecl PLA_fn_vInitMatrixHeap(void)
{
	unsigned long i;


#ifdef _DEBUG
	for(i=0; i<__PLA_LIM_SUPOBJ_ALLOC__ + 1; i++)
	{
		POS_fn_vSetIdentityMatrix(&PLA_g_d_stMatrixHeap[i]);
	}

#else
	for(i=0; i<__PLA_NB_MAX_SUPOBJ__ + 1; i++)
	{
		POS_fn_vSetIdentityMatrix(&PLA_g_d_stMatrixHeap[i]);
	}
#endif
}


/* 0x004340B0 */
void __cdecl PLA_fn_vInitSupObjHeap(void)
{
	GEO_tdxHandleToMatrix		p_stMatrix;
	HIE_tdxHandleToSuperObject	p_stSO, p_stSOStop;




	p_stMatrix = PLA_g_d_stMatrixHeap;
	p_stSO = PLA_g_d_stSupObjHeap;
	p_stSOStop = p_stSO + __PLA_LIM_SUPOBJ_ALLOC__ +1;

#ifdef _DEBUG
	memset(PLA_g_a_wStateOfSupObjHeap, 0, sizeof(short) * __PLA_LIM_SUPOBJ_ALLOC__);

	p_stSOStop = p_stSO + __PLA_LIM_SUPOBJ_ALLOC__ +1;
	while (p_stSO != p_stSOStop)
	{
		p_stSO->hLocalMatrix = p_stMatrix;
		p_stMatrix++;
		p_stSO++;
	}
#else
	memset(PLA_g_a_wStateOfSupObjHeap, 0, sizeof(short) * __PLA_NB_MAX_SUPOBJ__);

	p_stSOStop = p_stSO + __PLA_NB_MAX_SUPOBJ__ +1;
	while (p_stSO != p_stSOStop)
	{
		p_stSO->hLocalMatrix = p_stMatrix;
		p_stMatrix++;
		p_stSO++;
	}
#endif

	PLA_g_ulCurrentPosInSupObjHeap = 0L;
	PLA_g_ulNbAllocInSupObjHeap = 0L;
}



















/* 0x00434100 */
void __cdecl PLA_fn_vCreateSupObjHeap(void)
{

    PLA_g_d_stSupObjHeap = HIE_fn_p_stCreateSuperObjectTab(__PLA_NB_MAX_SUPOBJ__ + 1);
    g_Randomhandle = 0;
}



HIE_tdstSuperObject* PLA_fn_hFindNextFreeSupObj(void)
{
    HIE_tdstSuperObject* p_stSO_Child;

    PLA_g_ulNbAllocInSupObjHeap++;

    if (PLA_g_ulNbAllocInSupObjHeap >= 1024L)
    {
        p_stSO_Child = (HIE_tdstSuperObject*)PLA_g_d_stSupObjHeap + 1024;
    }
    else
    {
        while (PLA_g_a_wStateOfSupObjHeap[PLA_g_ulCurrentPosInSupObjHeap] != 0)
        {
            PLA_g_ulCurrentPosInSupObjHeap++;
            if (PLA_g_ulCurrentPosInSupObjHeap == 1024L)
                PLA_g_ulCurrentPosInSupObjHeap = 0;
        }
        PLA_g_a_wStateOfSupObjHeap[PLA_g_ulCurrentPosInSupObjHeap] = 1;
        p_stSO_Child = (HIE_tdstSuperObject*)PLA_g_d_stSupObjHeap; p_stSO_Child += PLA_g_ulCurrentPosInSupObjHeap;
    }

    p_stSO_Child->lDrawModeMask = -1;
    p_stSO_Child->ulFlags = 0;

    if (PLA_g_ulMaxOccupationOfSupObjHeap < PLA_g_ulNbAllocInSupObjHeap)
        PLA_g_ulMaxOccupationOfSupObjHeap++;

    if (p_stSO_Child->hNextBrotherDyn) p_stSO_Child->hNextBrotherDyn->hPrevBrotherDyn = p_stSO_Child->hPrevBrotherDyn; if (p_stSO_Child->hPrevBrotherDyn) p_stSO_Child->hPrevBrotherDyn->hNextBrotherDyn = p_stSO_Child->hNextBrotherDyn; if (p_stSO_Child->hFatherDyn) { p_stSO_Child->hFatherDyn->lNumberOfElementsDyn--; if (p_stSO_Child->hFatherDyn->hFirstElementDyn == p_stSO_Child) p_stSO_Child->hFatherDyn->hFirstElementDyn = p_stSO_Child->hNextBrotherDyn; if (p_stSO_Child->hFatherDyn->hLastElementDyn == p_stSO_Child) p_stSO_Child->hFatherDyn->hLastElementDyn = p_stSO_Child->hPrevBrotherDyn; } p_stSO_Child->hNextBrotherDyn = NULL; p_stSO_Child->hPrevBrotherDyn = NULL; p_stSO_Child->hFatherDyn = NULL;
    p_stSO_Child->ulTypeOfLinkedObject = 1; p_stSO_Child->hLinkedObject.p_stSuperObject = NULL;

    return p_stSO_Child;
}

/* 0x00434270 */
void __cdecl PLA_fn_vReleaseSuperObjectInHeap(HIE_tdxHandleToSuperObject _hSupObj)
{
	long lPos;


#ifdef _DEBUG


	if (_hSupObj != HIE_fn_hGetElementFromSuperObjectTab(PLA_g_d_stSupObjHeap,__PLA_LIM_SUPOBJ_ALLOC__))
	{
		lPos = HIE_fn_hGetIndexFromSuperObjectTabAndElement(PLA_g_d_stSupObjHeap, _hSupObj);
		assert(lPos >= 0 && lPos < __PLA_LIM_SUPOBJ_ALLOC__ && PLA_g_a_wStateOfSupObjHeap[lPos] != 0) ;
		PLA_g_a_wStateOfSupObjHeap[lPos] = 0;
	}


#else

	if (_hSupObj != HIE_fn_hGetElementFromSuperObjectTab(PLA_g_d_stSupObjHeap,__PLA_NB_MAX_SUPOBJ__))
	{
		lPos = HIE_fn_hGetIndexFromSuperObjectTabAndElement(PLA_g_d_stSupObjHeap, _hSupObj);


		PLA_g_a_wStateOfSupObjHeap[lPos] = 0;
	}

#endif


	PLA_g_ulNbAllocInSupObjHeap--;

}


/* 0x004342A0 */
void __cdecl PLA_fn_vUpdateTransparencyForModules(HIE_tdstSuperObject *p_stSuperObject)
{
    MS_tdxHandleTo3dData  h_Current3dData;
    tdstAChannel         *p_stChannel;
    HIE_tdstSuperObject  *p_stTargetSO;
    MTH_tdxReal           fTransparence = HIE_fn_fGetSuperObjectTransparenceLevel(p_stSuperObject);
    register ACP_tdxBool  bPersoTransparencyActive = (ACP_tdxBool)((HIE_fn_lGetSuperObjectDrawMask(p_stSuperObject) & GLI_C_lIsNotGrided) == GLI_C_lIsNotGrided);

    h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    p_stChannel = fn_h3dDataGetFirstActiveChannel(h_Current3dData);
    while (p_stChannel)
    {

        p_stTargetSO = p_stChannel->hSupObject;


        if ((HIE_fn_SO_ulGetFlags(p_stTargetSO) & HIE_C_Flag_ModuleTransparency) != HIE_C_Flag_ModuleTransparency)
        {
            HIE_fn_vSetSuperObjectTransparenceLevel(p_stTargetSO, fTransparence);

            if (bPersoTransparencyActive)
            {

                HIE_fn_vSetSuperObjectDrawMask(p_stTargetSO, HIE_fn_lGetSuperObjectDrawMask(p_stTargetSO) | GLI_C_lIsNotGrided);
            }
        }
        p_stChannel = p_stChannel->p_stNextActiveChannel;
    }
}


























/* 0x00434A50 */
void __cdecl PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(HIE_tdstSuperObject *_hSprObj)
{
    register long lType;
    HIE_tdstSuperObject *hChild;

    lType = _hSprObj->ulTypeOfLinkedObject;

    if (lType & (HIE_C_ulSuperObject | HIE_C_ulPO | HIE_C_ulPO_Mirror))
    {
        POS_fn_vMulMatrixMatrix(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), HIE_fn_hGetSuperObjectGlobalMatrix(HIE_fn_hGetSuperObjectFather(_hSprObj)), HIE_fn_hGetSuperObjectMatrix(_hSprObj));
    }
    else return;

    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
}



void PLA_fn_vSetCurrFrame(HIE_tdstSuperObject* p_stSuperObject, short _wFrame)
{
    int lValue;
    unsigned short uwMaxFrame;
    tdst3dData* h_Current3dData;
    unsigned char ucFrameRate;
    unsigned char ucFrameRate2;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    uwMaxFrame = h_Current3dData->h_CurrentState->p_stAnim->uwNumberOfFrames;
    ucFrameRate2 = h_Current3dData->ucFrameRate;
    ucFrameRate = ucFrameRate2;

    if (_wFrame == -32768)
    {
        _wFrame = (short)RND_fn_ulGetUnsignedLongRandomValue(g_Randomhandle, 0, uwMaxFrame - 1);
    }
    else if (_wFrame < 0)
    {
        _wFrame = 0;
    }
    else if (_wFrame >= uwMaxFrame)
    {
        _wFrame = uwMaxFrame - 1;
    }

    h_Current3dData->uwForcedFrame = (float)_wFrame;
    h_Current3dData->sLastFrame = (float)(_wFrame - 1);
    h_Current3dData->ucFlagModifState = 1;
    h_Current3dData->h_WantedState = h_Current3dData->h_CurrentState;
    h_Current3dData->ucFlagEndOfAnim = 0;
    h_Current3dData->ucFlagEndState = 0;

    if (!ucFrameRate2)
    {
        ucFrameRate = (unsigned char)fn_scGetSpeedInState(h_Current3dData->h_CurrentState);
        fn_v3dDataSetFrameRate(h_Current3dData, ucFrameRate);
    }

    lValue = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - (_wFrame * 1000) / ucFrameRate;
    if (lValue < 0)
        lValue = 0;
    h_Current3dData->ulStartTime = lValue;
    h_Current3dData->ulTimePreviousFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - 1000 / ucFrameRate;

    PLA_fn_bDoAnimPlayerForCharacter(p_stSuperObject, 0, 0);

    fn_v3dDataSetFrameRate(h_Current3dData, ucFrameRate2);
}

/* 0x00434F30 */
unsigned short __cdecl PLA_fn_uwGetNbFrameInCurrAnim(HIE_tdstSuperObject *p_stSuperObject)
{
    MS_tdxHandleTo3dData h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);

    return fn_h3dDataGetCurrentState(h_Current3dData)->p_stAnim->uwNumberOfFrames;
}



BOOL PLA_fn_bTestNewState(HIE_tdstSuperObject *p_stSuperObject,
                                  tdxHandleToState h_WantedState)
{
    MS_tdxHandleTo3dData  h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    tdxHandleToTransition h_Transition;

    if (h_WantedState == fn_h3dDataGetFirstStateOfAction(h_Current3dData))
        return TRUE;

    h_Transition = fn_hIfExistTransitionalWithTargetState(
                       fn_h3dDataGetWantedState(h_Current3dData), h_WantedState);

    if (h_Transition == NULL)
    {
        if (fn_hIfExistProhibitedState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState))
            return FALSE;
        if (fn_h3dDataGetWantedState(h_Current3dData)->ucTransitionStatusFlag == C_ucProhibitedState)
            return FALSE;
    }

    return TRUE;
}

/* 0x00435050 */
BOOL PLA_fn_bTestCurrentAction(HIE_tdxHandleToSuperObject p_stSuperObject,tdxHandleToState  h_FirstStateOfAction)
{
    MS_tdxHandleTo3dData h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);

    if (h_FirstStateOfAction == fn_h3dDataGetFirstStateOfAction(h_Current3dData))
        return TRUE;

    return FALSE;
}













/* 0x00435290 */
MTH3D_tdstMatrix *__cdecl PLA_fn_stGetAngularSpeedMatrix(HIE_tdstSuperObject *p_stSuperObject, short sLastFrame)
{
    MS_tdxHandleTo3dData h_Current3dData;
    struct tdstState_ *p_stCurrentState;
    tdstAnim3d *p_stCurrentAnim;
    static MTH3D_tdstMatrix stSpeedMatrix;
    int i;
    ACP_tdxBool bSpeedMatrix = FALSE;

    h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    p_stCurrentState = fn_h3dDataGetCurrentState(h_Current3dData);
    p_stCurrentAnim = p_stCurrentState->p_stAnim;

    if (p_stCurrentAnim != NULL)
    {
        MTH3D_tdstMatrix stMatrix;

        MTH3D_M_vSetIdentityMatrix(&stSpeedMatrix);
        for (i = sLastFrame + 1; i <= fn_uw3dDataGetCurrentFrame(h_Current3dData); i++)
        {
            if (fn_p_stGetAngularSpeedMatrix(p_stCurrentAnim, (unsigned short)i, &stMatrix))
            {
                MTH3D_M_vMulMatrixMatrix(&stSpeedMatrix, &stSpeedMatrix, &stMatrix);
                bSpeedMatrix = TRUE;
            }
        }
    }
    return bSpeedMatrix ? &stSpeedMatrix : NULL;
}












/* 0x004354D0 */
BOOL PLA_fn_bTestIfEndOfAction(HIE_tdstSuperObject *hSuperObj)
{
	MS_tdxHandleTo3dData h_Current3dData = M_GetMSHandle(hSuperObj,3dData);

	if(    fn_uc3dDataGetFlagEndState(h_Current3dData)
		&& fn_h3dDataGetCurrentState(h_Current3dData)==fn_h3dDataGetWantedState(h_Current3dData) )
	{
		return(TRUE);
	}
	return(FALSE);
}














int PLA_fn_bTestIfEndOfAnim(HIE_tdstSuperObject* p_stSuperObject)
{
    return p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->ucFlagEndOfAnim != 0;
}


int PLA_fn_bTestIfActorIsInSmoothAnim(HIE_tdstSuperObject* p_stSuperObject)
{
    tdstState* pState;
    pState = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentState;
    if (pState == 0)
        return 0;
    return pState->p_stAnim->ucFlagMergeAnim;
}


void fn_vClearPlayanimTempGeometricObjects(void)
{
    gulSwapAllocationIndex = 0;
    gulVectorAllocationIndex = 0;
}


void fn_vGetDeformationInfoForChannel(unsigned int ulChannelNumber, tdstPLA_Deformation * p_stDeformation)
{
    unsigned int ulIndex;
    tdstPLA_DeformationLink * p_stLink;

    p_stDeformation->d_stDeformationLinks = NULL;
    p_stDeformation->ulNbOfDeformationLinks = 0;
    for (ulIndex = 0; ulIndex < gh_st3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks; ulIndex++)
    {
        p_stLink = &gh_st3dData->stFrame3d.stDeformation.d_stDeformationLinks[ulIndex];
        if (ulChannelNumber == p_stLink->wChannel1)
        {
            p_stDeformation->d_stDeformationLinks = p_stLink;
            for (; ulIndex < gh_st3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks; ulIndex++)
            {
                if (gh_st3dData->stFrame3d.stDeformation.d_stDeformationLinks[ulIndex].wChannel1 == ulChannelNumber)
                {
                    p_stDeformation->ulNbOfDeformationLinks++;
                }
                else
                {
                    return;
                }
            }
            continue;
        }
        if (p_stLink->wChannel1 > ulChannelNumber)
        {
            return;
        }
    }
}
