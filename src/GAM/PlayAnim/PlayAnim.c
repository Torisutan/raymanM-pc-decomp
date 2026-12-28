






#include <stdlib.h>
#include "GAM/PlayAnim.h"
#include "SPO/HieExt.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/PlayAnim/a3x_intn.h"
#include "GAM/PlayAnim/Interpol/a3x_intn.h"
#include "GAM/Actions/3dData.h"
#include "TMP/Tmp_Ext.h"
#include "GEO/GeoMem.h"
#include "GEO.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "GAM/GameEng.h"
#include "GAM/CINE.h"
#include "GAM/LipsSync.h"
#include "MOR/MOR.h"


#include "GAM/ZdxStuff.h"
#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/ia_dnm.h"

#include "GAM/PlayAnim/Interpol/a3x_cach.h"
#include "PO/POStruc.h"
#include "GAM/STRUCTUR/Anim_s.h"


tdstMorphData *__cdecl GAM_fn_p_stGetMorphData(tdstAnim3d *_p_stAnim, unsigned long _ulChannelNumber, unsigned short _uwFrameNumber);



static unsigned int gulSwapAllocationIndex = 0;
static unsigned int gulVectorAllocationIndex = 0;

HIE_tdstSuperObject *gp_stActorSO = NULL;
unsigned int gulNumberOfChannels = 0;
tdst3dData *gh_st3dData = NULL;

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
#include "cdapfn.h"

CDAPFN_DECLARE_GLOBAL(PLA_fn_vCreateAndInitHeaps);
CDAPFN_DEFINE_RECORDS(PLA_fn_vCreateAndInitHeaps);
#define PLA_M_pFamilyStateFirstOf3dData(_h3d) \
    LST2_M_StaticGetFirstElement(&(((tdxHandleToFamilyList)((MS_tdxHandleTo3dData)(_h3d))->h_Family)->hForStateArray))




HIE_tdxHandleToSuperObject __cdecl PLA_fn_hFindNextFreeSupObj(void);

void __cdecl PLA_fn_vReleaseSuperObjectInHeap(HIE_tdxHandleToSuperObject _hSupObj);



float FUN_004324a0(HIE_tdstSuperObject *p_stActorSO, HIE_tdstSuperObject *hCam)
{
    MTH3D_tdstVector stVertex1, stVertex2;
    MTH3D_tdstVector *p_stTranslation;

    p_stTranslation = POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(p_stActorSO));
    MTH3D_M_vCopyVector(&stVertex1, p_stTranslation);
    p_stTranslation = POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hCam));
    MTH3D_M_vCopyVector(&stVertex2, p_stTranslation);
    MTH3D_M_vSubVector(&stVertex1, &stVertex1, &stVertex2);
    return (MTH3D_M_xNormVector(&stVertex1));
}


extern float FUN_004324a0(HIE_tdstSuperObject *p_stActorSO, HIE_tdstSuperObject *hCam);
ACP_tdxBool PLA_bCheckDistForMorph(HIE_tdstSuperObject *p_stActorSO)
{
    unsigned char i;
    float xResult, xNorm;
    MS_tdxHandleTo3dData h_Current3dData;

    xResult = MTH_C_InfinitPlus;
    h_Current3dData = M_GetMSHandle(p_stActorSO, 3dData);
    for (i = 0; i < g_stEngineStructure.ucNumberOfPlayersInMultiMode; i++)
    {
        xNorm = FUN_004324a0(p_stActorSO, CAM_fn_hGetActiveCamera(i));
        if (xNorm < xResult)
            xResult = xNorm;
    }
    return (h_Current3dData->xDistNoMorphing > xResult);
}


extern float FUN_004324a0(HIE_tdstSuperObject *p_stActorSO, HIE_tdstSuperObject *hCam);
unsigned char PLA_bCheckDistForDEnv(HIE_tdstSuperObject *p_stActorSO)
{
    unsigned char i;
    float xResult, xNorm;
    MS_tdxHandleTo3dData h_Current3dData;

    xResult = MTH_C_InfinitPlus;
    h_Current3dData = M_GetMSHandle(p_stActorSO, 3dData);
    for (i = 0; i < g_stEngineStructure.ucNumberOfPlayersInMultiMode; i++)
    {
        xNorm = FUN_004324a0(p_stActorSO, CAM_fn_hGetActiveCamera(i));
        if (xNorm < xResult)
            xResult = xNorm;
    }
    return (h_Current3dData->xDistNoDEnv > xResult);
}


extern float FUN_004324a0(HIE_tdstSuperObject *p_stActorSO, HIE_tdstSuperObject *hCam);
ACP_tdxBool PLA_bCheckDistForInterpol(HIE_tdstSuperObject *p_stActorSO)
{
    unsigned char i;
    float xResult, xNorm;
    MS_tdxHandleTo3dData h_Current3dData;

    xResult = MTH_C_InfinitPlus;
    h_Current3dData = M_GetMSHandle(p_stActorSO, 3dData);
    for (i = 0; i < g_stEngineStructure.ucNumberOfPlayersInMultiMode; i++)
    {
        xNorm = FUN_004324a0(p_stActorSO, CAM_fn_hGetActiveCamera(i));
        if (xNorm < xResult)
            xResult = xNorm;
    }
    return (h_Current3dData->xDistNoInterpol > xResult);
}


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

extern tdstA3dGENERAL_ForTransitions *fn_p_GetA3dGENERALForTransitions(unsigned short uwIndex);


tdstMorphData *FUN_00432740(tdstAnim3d *p_stAnim, int uwChannel, unsigned short uwFrame)
{
    tdstMorphData stKey;
    tdstA3dGENERAL_ForTransitions *p_stA3d;
    int i;
    tdstA3dGENERAL *p_stGENERAL;

    if (!p_stAnim->ucFlagMergeAnim)
    {
        stKey.uwFrameNumber = uwFrame;
        stKey.uwChannelNumber = (unsigned short)uwChannel;
        p_stGENERAL = fn_p_GetA3dGENERAL(p_stAnim->uwNumOfA3dGENERAL, uwFrame);
        return (tdstMorphData *)bsearch(&stKey, p_stAnim->d_stMorphDataArray, p_stGENERAL->uwNumberOfMorphData, sizeof(tdstMorphData), (int (__cdecl *)(const void *, const void *))fn_iCompareMorphData);
    }
    p_stA3d = fn_p_GetA3dGENERALForTransitions(p_stAnim->uwNumOfA3dGENERAL);
    for (i = 0; i < p_stA3d->uwNumberOfMorphData; i++)
    {
        if (p_stAnim->d_stMorphDataArray[i].uwChannelNumber == uwChannel && p_stAnim->d_stMorphDataArray[i].uwFrameNumber == uwFrame)
            return &p_stAnim->d_stMorphDataArray[i];
    }
    return NULL;
}

/* 0x00432800 */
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

extern tdstFrame3d* PLA_fn_p_stGetFrame3d(tdst3dData* h_3dData);
extern void fn_vUpdateFrameForSubAnim(void* _p_stSuperObject, tdstFrame3d* _p_stFrame, tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame, unsigned char _ucAnimLevel);
extern tdstAChannel* PLA_fn_p_stGetChannel(tdst3dData* h_3dData, unsigned char ucChannel);
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation* p_stMatrix);
extern void MAT_fn_vSetScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScale);
extern void PLA_fn_vReleaseSupObjInHeap(HIE_tdstSuperObject* p_stSO);
extern tdstMorphData* PLA_fn_p_stGetMorphData(tdstAnim3d* p_stAnim, int uwChannel, unsigned short uwFrame);
extern void fn_vChangeStorageBank(unsigned char ucStorageBank);
extern float PLA_fn_xGetFrame(float _xFrame);
extern void fn_vPlayLastSubEventsBeforeRestart(HIE_tdstSuperObject* _hCharacter, tdstSubAnimInUse* hNewSubAnimInUse);
extern unsigned char fn_bIsInFix(tdstEngineObject* p_stObject);
extern unsigned short fn_uwGetFrameInNextAnimForIntermAnim(tdstAnim3d* p_stTempoAnim);
extern void fn_vDeleteIntermediateAnimation(tdstAnim3d* p_stTempoAnim);
extern void fn_h_TmpStateFree(tdstState* h_State);
extern void MOR_fn_vRemoveMorph2(HIE_tdstSuperObject* hSuperObject);
extern float g_fGlobalAccelerationFactorForAnims;
extern unsigned char GAM_fn_bIsEngineInTransitionMode(void);
extern void GAM_fn_vSetEngineInTransitionMode(void);
extern float fn_xRModulus(float xValue, float xModulus);
extern void fn_vPlaySubEventsSinceLastOneNoLoop(HIE_tdstSuperObject* _hCharacter, tdstSubAnimInUse* hNewSubAnimInUse);
extern void PLA_fn_vSuperObjectAddTail(HIE_tdstSuperObject* _hNewFather, HIE_tdstSuperObject* _hSprObj);
extern void fn_vRemoveAllSubAnimations(HIE_tdstSuperObject* _hCharacter);
extern tdstCouple* fn_p_stGetHierarchy(tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame, unsigned int* p_ulNewNbCouples);
extern int fn_bTestSamePosition(tdstAnim3d* p_stPreviousAnim, tdstAnim3d* p_stNextAnim, unsigned short uwPreviousFrame);
extern tdstAnim3d* fn_p_stCreateIntermediateAnimation(tdstAnim3d* p_stPreviousAnim, tdstAnim3d* p_stNextAnim, unsigned short uwPreviousFrame, unsigned short uwNextFrame, unsigned int ulNumberOfFramesForIntermAnim, float xNLParameter);
extern tdstState* fn_h_TmpStateAlloc(void);


unsigned char PLA_fn_bSkipCurrentFrame(HIE_tdstSuperObject* p_stSuperObject)
{
    int lValue;
    tdst3dData* h_Current3dData;
    tdstAnim3d* p_stCurrentAnim;
    tdstState* p_stState;
    unsigned short uwFrame;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    p_stState = h_Current3dData->h_CurrentState;
    if (p_stState == NULL)
    {
        return 1;
    }
    p_stCurrentAnim = p_stState->p_stAnim;
    if (p_stCurrentAnim == NULL)
    {
        return 0;
    }
    if (h_Current3dData->ucFrameRate == 0)
    {
        return 1;
    }
    h_Current3dData->ucUserEventFlags = 0;
    if (h_Current3dData->lLastComputeFrame == 0)
    {
        lValue = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - g_stEngineStructure.stEngineTimer.ulPauseTime; lValue = lValue + h_Current3dData->ulStartTime;
        if (lValue < 0)
        {
            lValue = 1;
        }
        h_Current3dData->ulStartTime = lValue;
        h_Current3dData->ulTimePreviousFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    }
    h_Current3dData->lLastComputeFrame = HIE_gs_lCurrentFrame;
    uwFrame = h_Current3dData->uwNbEngineFrameSinceLastMechEvent;
    if (uwFrame != 0xFFFF)
    {
        h_Current3dData->uwNbEngineFrameSinceLastMechEvent = uwFrame + 1;
    }
    if (h_Current3dData->bSkipCurrentFrame != 0)
    {
        if (h_Current3dData->bDiscreetSpeed == 0)
        {
            if (fn_p_stGetLinearSpeedVector(p_stCurrentAnim, (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame)) != NULL)
            {
                fn_vTransferSpeedInformationPLA_DNM(p_stSuperObject, h_Current3dData->sLastFrame);
            }
        }
        h_Current3dData->bSkipCurrentFrame = 0;
        return 1;
    }
    return 0;
}


extern int g_bAnimConstantSpeed;
void PLA_fn_vRefreshFrameNumber(HIE_tdstSuperObject *p_stSuperObject)
{
    tdst3dData *h_Current3dData;
    tdstAnim3d *p_stCurrentAnim;
    tdstState *h_CurrentState;
    float xNbFrames;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    h_CurrentState = h_Current3dData->h_CurrentState;
    if (h_CurrentState == NULL)
        return;
    p_stCurrentAnim = h_CurrentState->p_stAnim;
    if (p_stCurrentAnim == NULL)
        return;
    if (h_Current3dData->ucFrameRate == 0)
        return;
    if (g_bAnimConstantSpeed)
        xNbFrames = h_Current3dData->xCurrentFrame + 1.0f;
    else
    {
        xNbFrames = (float)(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_Current3dData->ulStartTime);
        xNbFrames = xNbFrames * (float)h_Current3dData->ucFrameRate * 0.001f;
    }
    h_Current3dData->uwCurrentSynchroFrame += (unsigned short)MTH_M_xRealToLong(xNbFrames) - (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame);
    if (xNbFrames > (float)p_stCurrentAnim->uwNumberOfFrames)
    {
        h_Current3dData->ulTimeDelay = MTH_M_xRealToLong((float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - (float)p_stCurrentAnim->uwNumberOfFrames / (float)h_Current3dData->ucFrameRate * 1000.0f - (float)h_Current3dData->ulStartTime);
        xNbFrames = (float)p_stCurrentAnim->uwNumberOfFrames;
    }
    else
        h_Current3dData->ulTimeDelay = 0;
    if (p_stCurrentAnim->uwNumberOfFrames == 1 && !h_Current3dData->bStateJustModified && fn_hGetNextStateInState(h_CurrentState) == h_CurrentState)
    {
        h_Current3dData->bSkipCurrentFrame = 1;
        h_Current3dData->xCurrentFrame = 0.0f;
    }
    else
        h_Current3dData->xCurrentFrame = xNbFrames;
    if ((unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame) == p_stCurrentAnim->uwNumberOfFrames)
        h_Current3dData->ucFlagEndOfAnim = 1;
    if (!h_Current3dData->ucRepeatAnimation && (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame) == p_stCurrentAnim->uwNumberOfFrames && fn_hGetNextStateInState(h_CurrentState) == NULL)
        h_Current3dData->ucFlagEndState = 1;
}

extern void PLA_fn_vComputeNextFrame(HIE_tdstSuperObject *p_stSuperObject);
extern void fn_vUpdateFrameMatrixForSubAnim(void *_p_stSuperObject, tdstFrame3d *_p_stFrame, tdstAnim3d *_p_stAnim3d, float _xFrame, tdstAChannel *d_stChannelArray, unsigned char _ucAnimLevel);
extern void FUN_0053AD50(ACP_tdxIndex _xIndex);

/* 0x00432860 */
void PLA_fn_vDoFrame(tdstAnim3d *p_stCurrentAnim, float xCurrentFrame, HIE_tdstSuperObject *p_stSuperObject)
{
    tdstElement3d *p_stElt3d;
    tdstElement3d *p_stElt3dStop;
    tdst3dData *h_Current3dData;
    HIE_tdstSuperObject *p_stTargetSO;
    tdstObjectsTableElement *d_stCurrentObjectsTable;
    tdstObjectsTableElement *p_stCurrentObjectsTableElement;
    short wElement;
    PO_tdstPhysicalObject *hPhysicalObject;
    int i;
    tdstSubAnimInUse *hSubAnimInUse;
    tdstAnim3d *p_stActualAnim;
    unsigned short uwActualFrame;
    int iCameraChannel = -1;
    float xCurrentFrameForMorph = xCurrentFrame;
    HIE_tdstSuperObject *p_stSO_Child;
    ACP_tdxIndex xMorphTaskIndex;
    tdstMorphData *p_stMorphDataKF1;
    tdstMorphData *p_stMorphDataKF2;
    CINE_tdstChannelLink *hElement;
    HIE_tdstSuperObject *hChild;
    tdstAChannel *p_stChannel;
    float f_Transparence;
    tdstFrame3d *p_stFrame3d;

    if (!p_stCurrentAnim->uwNumberOfFrames)
        return;

    h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    f_Transparence = HIE_fn_fGetSuperObjectTransparenceLevel(p_stSuperObject);
    d_stCurrentObjectsTable = fn_h3dDataGetCurrentObjectsTable(h_Current3dData)->d_stObjectsTable;
    p_stFrame3d = fn_p_st3dDataGetCurrentFrame(h_Current3dData);
    fn_vUpdateFrame(p_stSuperObject, p_stFrame3d, p_stCurrentAnim, (unsigned short)MTH_M_xRealToLong(xCurrentFrame));

    for (i = 0, hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn; hSubAnimInUse; hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn, i++)
        fn_vUpdateFrameForSubAnim(p_stSuperObject, p_stFrame3d, hSubAnimInUse->p_stTheSubAnim->p_stSubAnim, (unsigned short)MTH_M_xRealToLong(hSubAnimInUse->xFrameNumber), (unsigned char)(i + 1));

    p_stElt3d = p_stFrame3d->p_stArrayOfElts3d;
    p_stElt3dStop = p_stElt3d + p_stCurrentAnim->ucMaxNumberOfElements;

    while (p_stElt3d != p_stElt3dStop)
    {
        if (p_stElt3d->ucChannelNumber == C_ucUnknownChannel)
        {
            p_stElt3d++;
            continue;
        }

        if (p_stElt3d->ucAnimLevel != 0)
        {
            for (i = 0, hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn; i < p_stElt3d->ucAnimLevel - 1; i++, hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn);
            if (!hSubAnimInUse)
            {
                p_stElt3d->ucAnimLevel = 0;
                p_stActualAnim = p_stCurrentAnim;
                uwActualFrame = (unsigned short)MTH_M_xRealToLong(xCurrentFrame);
            }
            else
            {
                p_stActualAnim = hSubAnimInUse->p_stTheSubAnim->p_stSubAnim;
                uwActualFrame = (unsigned short)MTH_M_xRealToLong(hSubAnimInUse->xFrameNumber);
                xCurrentFrameForMorph = hSubAnimInUse->xFrameNumber;
            }
        }
        else
        {
            p_stActualAnim = p_stCurrentAnim;
            uwActualFrame = (unsigned short)MTH_M_xRealToLong(xCurrentFrame);
        }

        p_stChannel = fn_hGetCSOForChannel(h_Current3dData->hArrayOfChannels, p_stElt3d->ucChannelNumber);
        p_stTargetSO = p_stChannel->hSupObject;

        if (p_stElt3d->eTypeOfElement == TE_GraphicObject && p_stElt3d->bf1ActiveStatus)
        {
            wElement = fn_vGetLipsSynchObject(p_stSuperObject, p_stElt3d->ucChannelNumber);
            if (wElement == -1000)
                wElement = p_stElt3d->wElement;
            p_stCurrentObjectsTableElement = d_stCurrentObjectsTable + wElement;
            if (p_stCurrentObjectsTableElement->wTypeOfTarget != C_wTdO_Undefined)
            {
                if (p_stCurrentObjectsTableElement->p_stCustomZoom)
                {
                    if (p_stChannel->hZoomSupObject == NULL)
                    {
                        HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, NULL, HIE_C_ulSuperObject);
                        p_stSO_Child = PLA_fn_hFindNextFreeSupObj();
                        HIE_fn_vSuperObjectAddTail(p_stTargetSO, p_stSO_Child);
                        p_stChannel->hZoomSupObject = p_stSO_Child;
                    }
                    else
                        p_stSO_Child = p_stChannel->hZoomSupObject;
                    MAT_fn_vSetIdentity(p_stSO_Child->hLocalMatrix);
                    MAT_fn_vSetScale(p_stSO_Child->hLocalMatrix, p_stCurrentObjectsTableElement->p_stCustomZoom);
                    if (MTH_M_bLessZero(MTH_M_xMul(p_stCurrentObjectsTableElement->p_stCustomZoom->xX, MTH_M_xMul(p_stCurrentObjectsTableElement->p_stCustomZoom->xY, p_stCurrentObjectsTableElement->p_stCustomZoom->xZ))))
                        HIE_fn_vSetSuperObjectDrawMask(p_stSO_Child, HIE_fn_lGetSuperObjectDrawMask(p_stSO_Child) & ~0x80000);
                    p_stTargetSO = p_stSO_Child;
                }
                else if (p_stChannel->hZoomSupObject != NULL)
                {
                    LST2_M_DynamicIsolate(p_stChannel->hZoomSupObject);
                    PLA_fn_vReleaseSuperObjectInHeap(p_stChannel->hZoomSupObject);
                    p_stChannel->hZoomSupObject = NULL;
                }

                if (p_stActualAnim->d_stMorphDataArray == NULL)
                {
                    if (p_stElt3d->ucAnimLevel)
                        MOR_fn_xStopMorph(p_stSuperObject, p_stElt3d->ucChannelNumber);
                    if (p_stCurrentObjectsTableElement->wTypeOfTarget == C_wTdO_PhysicalObject)
                    {
                        hPhysicalObject = fn_hGetMorphedObjectInChannel(fn_h3dDataGetMorphList(h_Current3dData), p_stElt3d->ucChannelNumber);
                        if (!hPhysicalObject)
                            hPhysicalObject = p_stCurrentObjectsTableElement->h_Target;
                        HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, hPhysicalObject, HIE_C_ulPO);
                    }
                    else if (p_stCurrentObjectsTableElement->wTypeOfTarget == C_wTdO_Mirror)
                    {
                        HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, p_stCurrentObjectsTableElement->h_Target, HIE_C_ulPO_Mirror);
                    }
                }
                else
                {
                    if (p_stCurrentObjectsTableElement->wTypeOfTarget == C_wTdO_PhysicalObject)
                    {
                        p_stMorphDataKF1 = FUN_00432740(p_stActualAnim, p_stElt3d->ucChannelNumber, uwActualFrame);
                        if (uwActualFrame + 1 < p_stActualAnim->uwNumberOfFrames)
                            p_stMorphDataKF2 = FUN_00432740(p_stActualAnim, p_stElt3d->ucChannelNumber, (unsigned short)(uwActualFrame + 1));
                        else
                            p_stMorphDataKF2 = FUN_00432740(p_stActualAnim, p_stElt3d->ucChannelNumber, uwActualFrame);

                        if (!p_stMorphDataKF1 || !PLA_bCheckDistForMorph(p_stSuperObject))
                        {
                            MOR_fn_xStopMorph(p_stSuperObject, p_stElt3d->ucChannelNumber);
                            HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, p_stCurrentObjectsTableElement->h_Target, HIE_C_ulPO);
                        }
                        else if (((PO_tdstPhysicalObject *)d_stCurrentObjectsTable[p_stMorphDataKF1->a_xIndexTargetMT[0]].h_Target)->_hVisualSet->xType == 0)
                        {
                            if ((p_stMorphDataKF1 && p_stMorphDataKF1->a_ucMorphingAmountMT[0] < 100) || (p_stMorphDataKF2 && p_stMorphDataKF2->a_ucMorphingAmountMT[0] < 100) || p_stMorphDataKF1->ucNbTarget > 1)
                            {
                                unsigned char uc;
                                float axRatio[10];
                                float xMorphingInterpolationRatio;
                                unsigned char ucAmount1;
                                unsigned char ucAmount2;
                                unsigned char uc2;
                                BOOL bFound;

                                xMorphingInterpolationRatio = xCurrentFrameForMorph - (float)(unsigned short)uwActualFrame;
                                for (uc = 0; uc < p_stMorphDataKF1->ucNbTarget; uc++)
                                {
                                    bFound = FALSE;
                                    for (uc2 = 0; p_stMorphDataKF2 && uc2 < p_stMorphDataKF2->ucNbTarget; uc2++)
                                    {
                                        if (p_stMorphDataKF1->a_xIndexTargetMT[uc] == p_stMorphDataKF2->a_xIndexTargetMT[uc2])
                                        {
                                            bFound = TRUE;
                                            break;
                                        }
                                    }
                                    ucAmount1 = p_stMorphDataKF1 ? p_stMorphDataKF1->a_ucMorphingAmountMT[uc] : 0;
                                    if (bFound && p_stMorphDataKF2)
                                        ucAmount2 = p_stMorphDataKF2->a_ucMorphingAmountMT[uc2];
                                    else
                                        ucAmount2 = 0;
                                    axRatio[uc] = ((float)ucAmount1 / 100.0f) * (1.0f - xMorphingInterpolationRatio);
                                    axRatio[uc] += ((float)ucAmount2 / 100.0f) * xMorphingInterpolationRatio;
                                }
                                xMorphTaskIndex = MOR_fn_xMorphing(p_stSuperObject, wElement, p_stMorphDataKF1->a_xIndexTargetMT, p_stMorphDataKF1->ucNbTarget, axRatio, p_stElt3d->ucChannelNumber, 4);
                                if (xMorphTaskIndex != -1)
                                {
                                    MOR_fn_vDoMorph(xMorphTaskIndex);
                                    hPhysicalObject = MOR_fn_hGetMorphedObject(xMorphTaskIndex);
                                    HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, hPhysicalObject, HIE_C_ulPO);
                                }
                                else
                                {
                                    HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, d_stCurrentObjectsTable[wElement].h_Target, HIE_C_ulPO);
                                }
                            }
                            else
                            {
                                MOR_fn_xStopMorph(p_stSuperObject, p_stElt3d->ucChannelNumber);
                                hPhysicalObject = d_stCurrentObjectsTable[p_stMorphDataKF1->a_xIndexTargetMT[0]].h_Target;
                                HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, hPhysicalObject, HIE_C_ulPO);
                            }
                        }
                        else
                        {
                            unsigned char uc;
                            float axRatio[10];
                            float xMorphingInterpolationRatio;
                            unsigned char ucAmount1;
                            unsigned char ucAmount2;
                            unsigned char uc2;
                            BOOL bFound;

                            xMorphingInterpolationRatio = xCurrentFrameForMorph - (float)(unsigned short)uwActualFrame;
                            for (uc = 0; uc < p_stMorphDataKF1->ucNbTarget; uc++)
                            {
                                bFound = FALSE;
                                for (uc2 = 0; p_stMorphDataKF2 && uc2 < p_stMorphDataKF2->ucNbTarget; uc2++)
                                {
                                    if (p_stMorphDataKF1->a_xIndexTargetMT[uc] == p_stMorphDataKF2->a_xIndexTargetMT[uc2])
                                    {
                                        bFound = TRUE;
                                        break;
                                    }
                                }
                                ucAmount1 = p_stMorphDataKF1 ? p_stMorphDataKF1->a_ucMorphingAmountMT[uc] : 0;
                                if (bFound && p_stMorphDataKF2)
                                    ucAmount2 = p_stMorphDataKF2->a_ucMorphingAmountMT[uc2];
                                else
                                    ucAmount2 = 0;
                                axRatio[uc] = ((float)ucAmount1 * 0.01f) * (1.0f - xMorphingInterpolationRatio);
                                axRatio[uc] += ((float)ucAmount2 * 0.01f) * xMorphingInterpolationRatio;
                            }
                            xMorphTaskIndex = MOR_fn_xMorphing2(p_stSuperObject, wElement, p_stMorphDataKF1->a_xIndexTargetMT, p_stMorphDataKF1->ucNbTarget, axRatio, p_stElt3d->ucChannelNumber, 4);
                            if (xMorphTaskIndex != -1)
                            {
                                FUN_0053AD50(xMorphTaskIndex);
                                hPhysicalObject = MOR_fn_hGetMorphedObject(xMorphTaskIndex);
                                HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, hPhysicalObject, HIE_C_ulPO);
                            }
                            else
                            {
                                HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, d_stCurrentObjectsTable[wElement].h_Target, HIE_C_ulPO);
                            }
                        }
                    }
                    else if (p_stCurrentObjectsTableElement->wTypeOfTarget == C_wTdO_Mirror)
                    {
                        HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, p_stCurrentObjectsTableElement->h_Target, HIE_C_ulPO_Mirror);
                    }
                }
                p_stTargetSO->hVisualBoundingVolume = NULL;
                p_stTargetSO->hCollideBoundingVolume = NULL;
            }
            else
            {
                HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, NULL, HIE_C_ulSuperObject);
            }
        }
        else if (p_stElt3d->eTypeOfElement == 6)
        {
            HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, NULL, HIE_C_ulSuperObject);
            iCameraChannel = p_stElt3d->ucChannelNumber;
        }

        if (p_stElt3d->eTypeOfElement == 2 || p_stElt3d->eTypeOfElement == 3 || p_stElt3d->eTypeOfElement == 5 || !p_stElt3d->bf1ActiveStatus)
        {
            if (p_stChannel->hZoomSupObject)
            {
                LST2_M_DynamicIsolate(p_stChannel->hZoomSupObject);
                PLA_fn_vReleaseSuperObjectInHeap(p_stChannel->hZoomSupObject);
                p_stChannel->hZoomSupObject = NULL;
            }
            HIE_fn_vSetSuperObjectObjectAndType(p_stTargetSO, NULL, HIE_C_ulSuperObject);
        }

        if ((p_stTargetSO->ulFlags & 0x10000) != 0x10000)
        {
            if ((HIE_fn_lGetSuperObjectDrawMask(p_stSuperObject) & 8) == 8)
            {
                if (p_stElt3d->ucTransparency == 0xFF)
                {
                    p_stTargetSO->fTransparenceLevel = f_Transparence;
                    HIE_fn_vSetSuperObjectDrawMask(p_stTargetSO, HIE_fn_lGetSuperObjectDrawMask(p_stTargetSO) | 8);
                }
                else
                {
                    p_stTargetSO->fTransparenceLevel = (float)p_stElt3d->ucTransparency;
                    HIE_fn_vSetSuperObjectDrawMask(p_stTargetSO, HIE_fn_lGetSuperObjectDrawMask(p_stTargetSO) & ~8);
                }
            }
            else
                p_stTargetSO->fTransparenceLevel = f_Transparence;
        }

        fn_vUpdateSPOFlagsOfChannelForActivation(p_stChannel->hZoomSupObject ? p_stChannel->hZoomSupObject : p_stChannel->hSupObject, p_stChannel->bActiveChannel);
        p_stElt3d++;
    }

    if (xCurrentFrame >= (float)p_stCurrentAnim->uwNumberOfFrames)
        xCurrentFrame = (float)p_stCurrentAnim->uwNumberOfFrames - 0.00001f;

    fn_vUpdateFrameMatrix(p_stSuperObject, fn_p_st3dDataGetCurrentFrame(h_Current3dData), p_stCurrentAnim, xCurrentFrame, (unsigned char)fn_b3dDataHasAnimMatrixChanged(h_Current3dData), h_Current3dData->hArrayOfChannels);

    for (i = 0, hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn; hSubAnimInUse; hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn, i++)
        fn_vUpdateFrameMatrixForSubAnim(p_stSuperObject, p_stFrame3d, hSubAnimInUse->p_stTheSubAnim->p_stSubAnim, hSubAnimInUse->xFrameNumber, h_Current3dData->hArrayOfChannels, (unsigned char)(i + 1));

    h_Current3dData->bAnimMatrixChanged = FALSE;

    if (h_Current3dData->h_CurrentCineActor)
    {
        p_stElt3d = p_stFrame3d->p_stArrayOfElts3d;
        p_stElt3dStop = p_stElt3d + p_stCurrentAnim->ucMaxNumberOfElements;
        while (p_stElt3d != p_stElt3dStop)
        {
            hElement = h_Current3dData->h_CurrentCineActor->hChannelLink.hFirstElementDyn;
            while (hElement)
            {
                if (hElement->lIndexOfChannel == p_stElt3d->ucChannelNumber && hElement->hSPOLinked)
                {
                    hChild = h_Current3dData->hArrayOfChannels[p_stElt3d->ucChannelNumber].hSupObject;
                    HIE_fn_vUpdateGlobalMatrix(hElement->hSPOLinked);
                    HIE_fn_vUpdateGlobalMatrix(hChild);
                    *hElement->hSPOLinked->hGlobalMatrix = *hChild->hGlobalMatrix;
                    HIE_fn_vComputeNewRelativeMatrix(hElement->hSPOLinked);
                }
                hElement = hElement->hNextBrotherDyn;
            }
            p_stElt3d++;
        }
    }

    if (iCameraChannel >= 0)
    {
        for (hChild = p_stSuperObject->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
            PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix = *fn_hGetCSOForChannel(h_Current3dData->hArrayOfChannels, (unsigned short)iCameraChannel)->hSupObject->hGlobalMatrix;
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stTransformMatrix.stCol_0.xX /= g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stTransformMatrix.stCol_0.xY /= g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stTransformMatrix.stCol_0.xZ /= g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.eType = MAT_eTransform_Rotation;
        g_stEngineStructure.stCineManager->gp_stSPOHandleCamera = p_stSuperObject;
    }
    else
        PLA_fn_vRefreshGlobalMatrixUnderCharacter(p_stSuperObject);
}

/* 0x00433640 */
ACP_tdxBool PLA_fn_bDoAnimPlayerForCharacter(HIE_tdstSuperObject *p_stSuperObject, ACP_tdxBool bNoDisplay, ACP_tdxBool _bHandleSkippedEventsIfRelevant)
{
    MS_tdxHandleTo3dData h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    struct tdstState_ *p_stCurrentState = fn_h3dDataGetCurrentState(h_Current3dData);
    struct tdstState_ *p_stTmpState;
    struct tdstAnim3d_ *p_stCurrentAnim;
    tdstA3dGENERAL *p_stCurrentA3dGENERAL;
    ACP_tdxBool bDidChangeState;
    float xAddFrames;
    unsigned long ulAddFrames;
    unsigned long ulAnimLength;
    long lValue;
    float xCurrentFrame;
    tdxHandleToSubAnimInUse hSubAnimInUse;
    tdxHandleToSubAnimInUse hNextSubAnim;
    unsigned char ucStateSpeed;

    if (p_stCurrentState == NULL)
        return FALSE;

    fn_vChangeStorageBank(h_Current3dData->h_Family->ucStorageBank);

    p_stCurrentAnim = p_stCurrentState->p_stAnim;
    if (p_stCurrentAnim == NULL)
    {
        PLA_fn_vComputeNextFrame(p_stSuperObject);
        p_stCurrentState = fn_h3dDataGetWantedState(h_Current3dData);
        if (h_Current3dData->h_CurrentState != p_stCurrentState)
        {
            h_Current3dData->h_CurrentState = p_stCurrentState;
            fn_vUpdateCurrentActivationForCharacter(p_stSuperObject);
        }
        return TRUE;
    }

    if (p_stCurrentAnim->ucFlagMergeAnim == 0)
    {
        p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(p_stCurrentAnim->uwNumOfA3dGENERAL, 0);
        if (p_stCurrentA3dGENERAL->uwNumberOfMorphData > 0)
            p_stCurrentAnim->d_stMorphDataArray = gp_stMorphData + p_stCurrentA3dGENERAL->uwNumOfFirstMorphData;
        else
            p_stCurrentAnim->d_stMorphDataArray = NULL;
    }

    if ((unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame) == p_stCurrentAnim->uwNumberOfFrames || fn_uc3dDataGetFlagModifState(h_Current3dData) == TRUE)
    {
        if (fn_uc3dDataGetFlagModifState(h_Current3dData) == FALSE)
            fn_vPlayLastEventsBeforeRestart(p_stSuperObject);
        else
            fn_vDesInitAllEvents(p_stSuperObject, fn_h3dDataGetWantedState(h_Current3dData), TRUE);

        if (fn_uc3dDataGetRepeatAnimation(h_Current3dData) > 0 && fn_uc3dDataGetFlagModifState(h_Current3dData) == FALSE)
        {
            if (g_bAnimConstantSpeed)
                xAddFrames = h_Current3dData->xCurrentFrame + 1.0f;
            else
                xAddFrames = (float)(fn_uc3dDataGetFrameRate(h_Current3dData) * fn_ul3dDataGetTimeDelay(h_Current3dData)) * 0.001f;
            h_Current3dData->uwCurrentSynchroFrame += (unsigned short)MTH_M_xRealToLong(xAddFrames) - (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame);
            ulAddFrames = (unsigned long)MTH_M_xRealToLong(xAddFrames);
            xAddFrames += (float)(ulAddFrames % p_stCurrentAnim->uwNumberOfFrames);
            xAddFrames -= (float)ulAddFrames;
            lValue = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - MTH_M_xRealToLong(1000.0f * xAddFrames / (float)h_Current3dData->ucFrameRate);
            if (lValue < 0)
                lValue = 0;
            fn_v3dDataSetStartTime(h_Current3dData, lValue);
            h_Current3dData->xCurrentFrame = xAddFrames;
            h_Current3dData->sLastFrame = -1;
            h_Current3dData->ucRepeatAnimation--;
        }
        else
        {
            if (fn_uc3dDataGetFlagModifState(h_Current3dData) == FALSE)
                fn_v3dDataSetWantedState(h_Current3dData, fn_hGetNextStateInState(fn_h3dDataGetCurrentState(h_Current3dData)));

            p_stTmpState = fn_h3dDataGetWantedState(h_Current3dData);
            if (fn_h3dDataGetCurrentState(h_Current3dData) != p_stTmpState && fn_uc3dDataGetFlagModifState(h_Current3dData) == FALSE)
                fn_vDesInitAllEvents(p_stSuperObject, NULL, FALSE);

            if (fn_uc3dDataGetFlagModifState(h_Current3dData))
            {
                for (hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn, hNextSubAnim = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL; hSubAnimInUse != NULL; hSubAnimInUse = hNextSubAnim, hNextSubAnim = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL)
                {
                    if (hSubAnimInUse->bStop)
                    {
                        fn_vPlayLastSubEventsBeforeRestart(p_stSuperObject, hSubAnimInUse);
                        LST2_M_DynamicIsolate(hSubAnimInUse);
                        HMU_fn_vFree((void **)&hSubAnimInUse, 1);
                    }
                }
            }

            bDidChangeState = (ACP_tdxBool)(p_stCurrentState != p_stTmpState || fn_uc3dDataGetFlagModifState(h_Current3dData) == TRUE);
            if (bDidChangeState)
            {
                if (p_stCurrentAnim->ucMaxNumberOfElements != p_stTmpState->p_stAnim->ucMaxNumberOfElements
                    || h_Current3dData->stFrame3d.p_stArrayOfElts3d == NULL
                    || h_Current3dData->wSizeOfArrayOfElts3d != p_stTmpState->p_stAnim->ucMaxNumberOfElements)
                    fn_vAllocArrayOfElts3d(h_Current3dData, p_stTmpState->p_stAnim->ucMaxNumberOfElements);

                h_Current3dData->stFrame3d.p_stAnim = NULL;

                if (p_stCurrentState->p_stAnim->ucFlagMergeAnim == 1 && p_stTmpState != p_stCurrentState)
                {
                    fn_vDeleteIntermediateAnimation(p_stCurrentState->p_stAnim);
                    fn_h_TmpStateFree(p_stCurrentState);
                }

                fn_v3dDataSetCurrentState(h_Current3dData, p_stTmpState);
                fn_vUpdateCurrentActivationForCharacter(p_stSuperObject);
                p_stCurrentState = fn_h3dDataGetCurrentState(h_Current3dData);
                p_stCurrentAnim = p_stCurrentState->p_stAnim;
                ucStateSpeed = fn_scGetSpeedInState(fn_h3dDataGetCurrentState(h_Current3dData));

                if (_bHandleSkippedEventsIfRelevant)
                {
                    tdstEvent *p_stEvent;
                    int i;
                    unsigned char ucEventCount;

                    fn_vInitAllEvents(p_stSuperObject, 0);
                    p_stEvent = fn_p_GetEventsAddress(p_stCurrentAnim, 0, fn_h3dDataGetCurrentObjectsTable(h_Current3dData));
                    if (p_stEvent)
                        for (i = 0; (i < p_stCurrentAnim->ucNumberOfEvents) && (p_stEvent->uwFrameNumber <= fn_uw3dDataGetForcedFrame(h_Current3dData)); i++, p_stEvent++)
                            if (GAM_fn_ucGetTypeOfEvent(p_stEvent) == 0)
                            {
                                ucEventCount = GAM_fn_ucGetFirstCallOfEvent(p_stEvent);
                                fn_v3dDataSetEventActivationByIndex(h_Current3dData, i, (unsigned char)(ucEventCount ? ucEventCount : (unsigned char)1));
                            }
                }
                else
                    fn_vInitAllEvents(p_stSuperObject, fn_uw3dDataGetForcedFrame(h_Current3dData));
                fn_v3dDataSetFrameRate(h_Current3dData, ucStateSpeed);
            }
            else
                ucStateSpeed = fn_uc3dDataGetFrameRate(h_Current3dData);

            if (g_bAnimConstantSpeed)
                xAddFrames = h_Current3dData->xCurrentFrame + 1.0f;
            else
                xAddFrames = (float)(ucStateSpeed * h_Current3dData->ulTimeDelay) * 0.001f;

            if (p_stCurrentState->h_NextState != NULL)
            {
                ulAddFrames = (unsigned long)MTH_M_xRealToLong(xAddFrames);
                xAddFrames += (float)(ulAddFrames % p_stCurrentAnim->uwNumberOfFrames);
                xAddFrames -= (float)ulAddFrames;
            }
            else if (xAddFrames > (float)p_stCurrentAnim->uwNumberOfFrames)
                xAddFrames = (float)(p_stCurrentAnim->uwNumberOfFrames - 1);

            if (bDidChangeState)
                h_Current3dData->bStateJustModified = TRUE;

            if (h_Current3dData->uwForcedFrame != 0)
            {
                h_Current3dData->xCurrentFrame = (float)h_Current3dData->uwForcedFrame;
                h_Current3dData->uwForcedFrame = 0;
            }
            else
            {
                lValue = h_Current3dData->ulTimePreviousFrame - h_Current3dData->ulTimeDelay;
                if (lValue <= 0)
                    lValue = 0;
                fn_v3dDataSetStartTime(h_Current3dData, lValue);
                h_Current3dData->xCurrentFrame = xAddFrames;
                h_Current3dData->sLastFrame = -1;
            }
            h_Current3dData->ucRepeatAnimation = p_stCurrentState->ucRepeatAnimation;
            h_Current3dData->ucFlagEndState = FALSE;
            h_Current3dData->ucFlagModifState = FALSE;
            h_Current3dData->h_WantedState = p_stCurrentState;
        }
    }

    for (hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn, hNextSubAnim = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL; hSubAnimInUse != NULL; hSubAnimInUse = hNextSubAnim, hNextSubAnim = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL)
    {
        hSubAnimInUse->xFrameNumber = ((float)(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - hSubAnimInUse->ulStartFrame) * 0.001f) * ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucFrameRate * g_fGlobalAccelerationFactorForAnims);
        if (hSubAnimInUse->xFrameNumber >= (float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames)
        {
            if (hSubAnimInUse->ulLoop)
            {
                hSubAnimInUse->ulLoop--;
                fn_vPlayLastSubEventsBeforeRestart(p_stSuperObject, hSubAnimInUse);
                if (hSubAnimInUse->ulLoop == 0)
                {
                    LST2_M_DynamicIsolate(hSubAnimInUse);
                    HMU_fn_vFree((void **)&hSubAnimInUse, 1);
                }
                else
                {
                    hSubAnimInUse->xFrameNumber = fn_xRModulus(hSubAnimInUse->xFrameNumber, (float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames);
                    ulAnimLength = (unsigned long)MTH_M_xRealToLong((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames / ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucFrameRate * g_fGlobalAccelerationFactorForAnims) * 1000.0f);
                    while (hSubAnimInUse->ulStartFrame + ulAnimLength <= g_stEngineStructure.stEngineTimer.ulCurrentTimerCount)
                        hSubAnimInUse->ulStartFrame += ulAnimLength;
                }
            }
            else
            {
                    hSubAnimInUse->xFrameNumber = fn_xRModulus(hSubAnimInUse->xFrameNumber, (float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames);
                    ulAnimLength = (unsigned long)MTH_M_xRealToLong((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames / ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucFrameRate * g_fGlobalAccelerationFactorForAnims) * 1000.0f);
                    while (hSubAnimInUse->ulStartFrame + ulAnimLength <= g_stEngineStructure.stEngineTimer.ulCurrentTimerCount)
                        hSubAnimInUse->ulStartFrame += ulAnimLength;
            }
        }
    }

    if (!bNoDisplay)
    {
        PLA_fn_vInitAllChildInHeapNewAnim(p_stSuperObject, p_stCurrentAnim, (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame));
        xCurrentFrame = h_Current3dData->xCurrentFrame;
        PLA_fn_vDoFrame(p_stCurrentAnim, xCurrentFrame, p_stSuperObject);
    }

    if (!_bHandleSkippedEventsIfRelevant)
        fn_vPlayEventsSinceLastOneNoLoop(p_stSuperObject);

    for (hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn; hSubAnimInUse != NULL; hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn)
        fn_vPlaySubEventsSinceLastOneNoLoop(p_stSuperObject, hSubAnimInUse);

    fn_vTransferSpeedInformationPLA_DNM(p_stSuperObject, h_Current3dData->sLastFrame);
    PLA_fn_vComputeNextFrame(p_stSuperObject);
    return TRUE;
}


void PLA_fn_vComputeNextFrame(HIE_tdstSuperObject *p_stSuperObject)
{
    tdst3dData *h_Current3dData;
    tdstAnim3d *p_stCurrentAnim;
    tdstState *h_CurrentState;
    float xNextFrameNumber;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    h_CurrentState = h_Current3dData->h_CurrentState;
    if (h_CurrentState == NULL)
        return;
    p_stCurrentAnim = h_CurrentState->p_stAnim;
    if (p_stCurrentAnim == NULL)
        return;
    h_Current3dData->sLastFrame = (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame);
    if (g_bAnimConstantSpeed)
        xNextFrameNumber = h_Current3dData->xCurrentFrame + 1.0f;
    else
        xNextFrameNumber = (float)(h_Current3dData->ucFrameRate * (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_Current3dData->ulStartTime)) * 0.001f;
    h_Current3dData->uwCurrentSynchroFrame += (unsigned short)MTH_M_xRealToLong(xNextFrameNumber) - h_Current3dData->sLastFrame;
    if (xNextFrameNumber >= (float)p_stCurrentAnim->uwNumberOfFrames)
    {
        if (!h_Current3dData->ucFlagEndOfAnim)
        {
            h_Current3dData->ulTimeDelay = MTH_M_xRealToLong((float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - (float)h_Current3dData->ulStartTime - (float)p_stCurrentAnim->uwNumberOfFrames * 1000.0f / (float)h_Current3dData->ucFrameRate);
            xNextFrameNumber = (float)p_stCurrentAnim->uwNumberOfFrames;
        }
        else
        {
            h_Current3dData->ulTimeDelay = 0;
            h_Current3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        }
    }
    else
        h_Current3dData->ulTimeDelay = 0;
    if (p_stCurrentAnim->uwNumberOfFrames == 1 && !h_Current3dData->bStateJustModified && fn_hGetNextStateInState(h_CurrentState) == h_CurrentState)
    {
        h_Current3dData->bSkipCurrentFrame = 1;
        h_Current3dData->xCurrentFrame = 0.0f;
    }
    else
        h_Current3dData->xCurrentFrame = xNextFrameNumber;
    h_Current3dData->ucFlagEndOfAnim = (unsigned char)(xNextFrameNumber >= (float)p_stCurrentAnim->uwNumberOfFrames);
    if (!h_Current3dData->ucRepeatAnimation && (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame) == p_stCurrentAnim->uwNumberOfFrames && fn_hGetNextStateInState(h_CurrentState) == NULL)
        h_Current3dData->ucFlagEndState = 1;
    h_Current3dData->bStateJustModified = 0;
    h_Current3dData->ulTimePreviousFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

/* 0x00434060 */
void __cdecl PLA_fn_vInitMatrixHeap(void)
{
	unsigned long i;


#ifdef _DEBUG
	for(i=0; i<__PLA_LIM_SUPOBJ_ALLOC__ + 1; i++)
	{
		MAT_fn_vSetIdentity(&PLA_g_d_stMatrixHeap[i]);
	}

#else
	for(i=0; i<__PLA_NB_MAX_SUPOBJ__ + 1; i++)
	{
		MAT_fn_vSetIdentity(&PLA_g_d_stMatrixHeap[i]);
	}
#endif
}



void PLA_fn_vCreateMatrixHeap(void)
{
    PLA_g_d_stMatrixHeap = (POS_tdxHandleToPosition)HMU_fn_p_vMalloc(1025 * sizeof(MAT_tdstTransformation), 0);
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



void PLA_fn_vInitHeaps(void)
{
    PLA_fn_vInitMatrixHeap();
    PLA_fn_vInitSupObjHeap();
}


void CDAPFN0506_X_PLA_fn_vCreateAndInitHeaps(void)
{
    CDAPFN_ENDMARK_X(PLA_fn_vCreateAndInitHeaps);
}


void __cdecl PLA_fn_vCreateAndInitHeaps(void)
{

    PLA_fn_vCreateMatrixHeap();
    PLA_fn_vCreateSupObjHeap();
    PLA_fn_vInitMatrixHeap();
    PLA_fn_vInitSupObjHeap();
    PLA_g_ulMaxOccupationOfSupObjHeap = 0L;
    PLA_g_ulMaxOccupationOfChannels = 0L;
    CDAPFN_ENDMARK(PLA_fn_vCreateAndInitHeaps);
}

/* 0x00434190 */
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
























static __inline void PLA_fn_vSuperObjectAddTailInlined(HIE_tdstSuperObject* _hNewFather, HIE_tdstSuperObject* _hSprObj)
{
    PLA_M_vDynamicIsolateSO(_hSprObj);
    HIE_M_vAddTail(_hNewFather, _hSprObj);
}


void __cdecl PLA_fn_vInitAllChildInHeapNewAnim(HIE_tdstSuperObject *p_stSuperObject,
                                               tdstAnim3d *p_stCurrentAnim,
                                               unsigned short _uwFrameNumber)
{
    MS_tdxHandleTo3dData         h_Current3dData;
    tdstFrame3d                 *p_stCurrentFrame3d;
    tdstElement3d               *p_stElt3d;
    tdstElement3d               *p_stStopElt3d;
    tdstAChannel       *p_stNewChannel;
    unsigned long                ulNextChannelNumber;
    tdstCouple                  *p_stNewCouples, *p_stOldCouples;

    CHN_tdxHandleToChannelArray  hChannelArray;
    tdstAChannel       *p_stLastFrameChannel;
    tdstAChannel       *p_stLastFrameChannelForLink;
    BOOL                         bHieChanged;

    if (p_stCurrentAnim->uwNumberOfFrames == 0)
        return;

    h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    hChannelArray = fn_h3dDataGetChannelSOList(h_Current3dData);
    p_stCurrentFrame3d = fn_p_st3dDataGetCurrentFrame(h_Current3dData);


    p_stOldCouples = fn_p_st3dDataGetCurrentHieCouples(h_Current3dData);

    fn_vUpdateFrame(p_stSuperObject, p_stCurrentFrame3d, p_stCurrentAnim, _uwFrameNumber);

    p_stElt3d = p_stCurrentFrame3d->p_stArrayOfElts3d;
    p_stNewCouples = p_stCurrentFrame3d->stHierarchy.d_stCouples;

    if (hChannelArray == NULL)
    {

        fn_vInitCSOList(&hChannelArray, fn_ul3dDataGetNumberOfChannels(h_Current3dData));
        fn_v3dDataSetChannelSOList(h_Current3dData, hChannelArray);

        fn_v3dDataSetFirstActiveChannel(h_Current3dData, NULL);
    }



    if (p_stOldCouples != p_stNewCouples)
    {
        unsigned long  i;




        bHieChanged = TRUE;

        if (p_stOldCouples)
        {

            i = fn_ul3dDataGetCurrentHieNbCouples(h_Current3dData);
            while (i--)
            {

                hChannelArray[p_stOldCouples->wChild].p_stFatherChannel = NULL;

                p_stOldCouples++;
            }
        }


        i = p_stCurrentFrame3d->stHierarchy.ulNbOfCouples;

        fn_v3dDataSetCurrentHieCouples(h_Current3dData, p_stNewCouples);
        fn_v3dDataSetCurrentHieNbCouples(h_Current3dData, i);
        while (i--)
        {

            hChannelArray[p_stNewCouples->wChild].p_stFatherChannel = hChannelArray + p_stNewCouples->wFather;

            p_stNewCouples++;
        }

    }
    else
    {
        bHieChanged = FALSE;
    }


    p_stStopElt3d = p_stElt3d + p_stCurrentAnim->ucMaxNumberOfElements;

    if (p_stElt3d == p_stStopElt3d)
    {

        p_stNewChannel = NULL;
    }
    else
    {
        ulNextChannelNumber = p_stElt3d->ucChannelNumber;
        p_stNewChannel = (ulNextChannelNumber == C_ucUnknownChannel) ? NULL : hChannelArray + ulNextChannelNumber;
    }


    p_stLastFrameChannel = fn_h3dDataGetFirstActiveChannel(h_Current3dData);
    p_stLastFrameChannelForLink = NULL;



    while (p_stNewChannel || p_stLastFrameChannel)
    {
        if (p_stNewChannel == p_stLastFrameChannel)
        {




            if (bHieChanged)
            {



                if (p_stLastFrameChannel->p_stFatherChannel)
                {

                    if (p_stLastFrameChannel->p_stFatherChannel->hSupObject == NULL)
                    {

                        p_stLastFrameChannel->p_stFatherChannel->hSupObject = PLA_fn_hFindNextFreeSupObj();
                    }
                    PLA_fn_vSuperObjectAddTailInlined(p_stLastFrameChannel->p_stFatherChannel->hSupObject, p_stLastFrameChannel->hSupObject);
                }
                else
                {
                    PLA_fn_vSuperObjectAddTailInlined(p_stSuperObject, p_stLastFrameChannel->hSupObject);
                }
            }

            p_stLastFrameChannelForLink = p_stLastFrameChannel;
            p_stLastFrameChannel = p_stLastFrameChannel->p_stNextActiveChannel;
            p_stElt3d++;
            if (p_stElt3d == p_stStopElt3d)
            {
                p_stNewChannel = NULL;
            }
            else
            {
                ulNextChannelNumber = p_stElt3d->ucChannelNumber;
                p_stNewChannel = (ulNextChannelNumber == C_ucUnknownChannel) ? NULL : hChannelArray + ulNextChannelNumber;
            }
        }
        else if (p_stLastFrameChannel == NULL || (p_stNewChannel != NULL && p_stLastFrameChannel > p_stNewChannel))
        {


            if (p_stNewChannel->hSupObject == NULL)
            {
                p_stNewChannel->hSupObject = PLA_fn_hFindNextFreeSupObj();
            }

            if (p_stNewChannel->p_stFatherChannel)
            {
                if (p_stNewChannel->p_stFatherChannel->hSupObject == NULL)
                {

                    p_stNewChannel->p_stFatherChannel->hSupObject = PLA_fn_hFindNextFreeSupObj();
                }
                PLA_fn_vSuperObjectAddTailInlined(p_stNewChannel->p_stFatherChannel->hSupObject, p_stNewChannel->hSupObject);
            }
            else
            {
                PLA_fn_vSuperObjectAddTailInlined(p_stSuperObject, p_stNewChannel->hSupObject);
            }

            if (p_stLastFrameChannelForLink)
            {

                p_stNewChannel->p_stNextActiveChannel = p_stLastFrameChannelForLink->p_stNextActiveChannel;
                p_stLastFrameChannelForLink->p_stNextActiveChannel = p_stNewChannel;
            }
            else
            {

                p_stNewChannel->p_stNextActiveChannel = fn_h3dDataGetFirstActiveChannel(h_Current3dData);
                fn_v3dDataSetFirstActiveChannel(h_Current3dData, p_stNewChannel);
            }

            p_stLastFrameChannelForLink = p_stNewChannel;

            p_stElt3d++;
            if (p_stElt3d == p_stStopElt3d)
            {
                p_stNewChannel = NULL;
            }
            else
            {
                ulNextChannelNumber = p_stElt3d->ucChannelNumber;
                p_stNewChannel = (ulNextChannelNumber == C_ucUnknownChannel) ? NULL : hChannelArray + ulNextChannelNumber;
            }
        }
        else if (p_stNewChannel == NULL || p_stLastFrameChannel < p_stNewChannel)
        {


            if (p_stLastFrameChannel->hZoomSupObject)
            {

                PLA_M_SuperObjectIsolate(p_stLastFrameChannel->hZoomSupObject);
                PLA_fn_vReleaseSuperObjectInHeap(p_stLastFrameChannel->hZoomSupObject);
                p_stLastFrameChannel->hZoomSupObject = NULL;
            }

            PLA_M_SuperObjectIsolate(p_stLastFrameChannel->hSupObject);
            PLA_fn_vReleaseSuperObjectInHeap(p_stLastFrameChannel->hSupObject);
            p_stLastFrameChannel->hSupObject = NULL;

            if (p_stLastFrameChannelForLink)
            {
                p_stLastFrameChannelForLink->p_stNextActiveChannel = p_stLastFrameChannel->p_stNextActiveChannel;
            }
            else
            {

                fn_v3dDataSetFirstActiveChannel(h_Current3dData, p_stLastFrameChannel->p_stNextActiveChannel);
            }

            p_stLastFrameChannel = p_stLastFrameChannel->p_stNextActiveChannel;
        }
    }


    p_stElt3d = p_stCurrentFrame3d->p_stArrayOfElts3d;
    p_stStopElt3d = p_stElt3d + p_stCurrentAnim->ucMaxNumberOfElements;
    for (; p_stElt3d != p_stStopElt3d; p_stElt3d++)
    {
        p_stElt3d->ucAnimLevel = 0;
    }
}


void __cdecl PLA_fn_vDesInitAllChildOfCharacter(HIE_tdstSuperObject *p_stSuperObject,
                                                struct tdstEngineObject_ *p_stObject)
{
    MS_tdxHandleTo3dData         h_Current3dData;
    tdstAnim3d                  *p_stCurrentAnim = NULL;
    CHN_tdxHandleToChannelArray  hArray;
    CHN_tdxHandleToChannel       p_stChannel;

    if (p_stObject == NULL)
        return;

    h_Current3dData = (MS_tdxHandleTo3dData)p_stObject->h_3dData;

    if (fn_h3dDataGetCurrentState(h_Current3dData) != NULL)
        p_stCurrentAnim = fn_h3dDataGetCurrentState(h_Current3dData)->p_stAnim;

    p_stChannel = fn_h3dDataGetFirstActiveChannel(h_Current3dData);
    hArray      = fn_h3dDataGetChannelSOList(h_Current3dData);
    if (hArray != NULL)
    {
        while (p_stChannel != NULL)
        {

            if (p_stSuperObject != NULL && p_stCurrentAnim != NULL
                && p_stCurrentAnim->d_stMorphDataArray != NULL)
                MOR_fn_xStopMorph(p_stSuperObject, (unsigned short)(p_stChannel - hArray));


            if (p_stChannel->hZoomSupObject != NULL)
            {
                PLA_M_vDynamicIsolateSO(p_stChannel->hZoomSupObject);
                PLA_fn_vReleaseSuperObjectInHeap(p_stChannel->hZoomSupObject);
                p_stChannel->hZoomSupObject = NULL;
            }

            if (p_stChannel->hSupObject != NULL)
            {
                PLA_M_vDynamicIsolateSO(p_stChannel->hSupObject);
                PLA_fn_vReleaseSuperObjectInHeap(p_stChannel->hSupObject);
                p_stChannel->hSupObject = NULL;
            }
            p_stChannel = p_stChannel->p_stNextActiveChannel;
        }
    }

    fn_v3dDataSetSkipCurrentFrame(h_Current3dData, FALSE);


    if (p_stSuperObject != NULL)
        fn_vDesInitAllEvents(p_stSuperObject, NULL, TRUE);


    fn_vFreeCSOList(&hArray);
    fn_v3dDataSetChannelSOList(h_Current3dData, NULL);
    fn_v3dDataSetFirstActiveChannel(h_Current3dData, NULL);

    fn_vFreeArrayOfElts3d(h_Current3dData);

    fn_p_st3dDataGetCurrentFrame(h_Current3dData)->p_stAnim = NULL;



    if (fn_p_st3dDataGetCurrentFrame(h_Current3dData)->p_stAngularSpeedMatrix != NULL)
    {
        TMP_M_Free(fn_p_st3dDataGetCurrentFrame(h_Current3dData)->p_stAngularSpeedMatrix);
        fn_p_st3dDataGetCurrentFrame(h_Current3dData)->p_stAngularSpeedMatrix = NULL;
    }

    fn_v3dDataSetCurrentHieCouples(h_Current3dData, NULL);
    fn_v3dDataSetCurrentHieNbCouples(h_Current3dData, 0);
    fn_v3dDataSetFlagModifState(h_Current3dData, TRUE);
    fn_v3dDataSetSkipCurrentFrame(h_Current3dData, FALSE);
}

/* 0x00434A50 */
void __cdecl PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(HIE_tdstSuperObject *_hSprObj)
{
    register long lType;
    HIE_tdstSuperObject *hChild;

    lType = _hSprObj->ulTypeOfLinkedObject;

    if (lType & (HIE_C_ulSuperObject | HIE_C_ulPO | HIE_C_ulPO_Mirror))
    {
        MAT_fn_vCompose(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), HIE_fn_hGetSuperObjectGlobalMatrix(HIE_fn_hGetSuperObjectFather(_hSprObj)), HIE_fn_hGetSuperObjectMatrix(_hSprObj));
    }
    else return;

    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
}


extern unsigned char FUN_00435540(HIE_tdxHandleToSuperObject _hSprObj);


void __cdecl PLA_fn_vRefreshGlobalMatrixUnderCharacter(HIE_tdxHandleToSuperObject _hSprObj)
{
	long i;
	HIE_tdxHandleToSuperObject hChild;


	if((fn_ulStandardGameGetCustomBitsSO(_hSprObj) & GAM_C_CustBitNeedModuleMatrices) || FUN_00435540(_hSprObj))
	{
		HIE_M_ForEachChildOf(_hSprObj, hChild, i)
			PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
	}

}

extern tdxHandleToState fn_hMergeAnimForInterpolation(tdstAnim3d *p_stAnim, unsigned short uwFrame, tdxHandleToState h_WantedState, HIE_tdstSuperObject *p_stSuperObject, unsigned long ulNbFrame, MTH_tdxReal xNLParameter);
/* 0x00434AD0 */
ACP_tdxBool PLA_fn_bSetNewState(HIE_tdstSuperObject *p_stSuperObject, tdxHandleToState h_WantedState, ACP_tdxBool _bForce, ACP_tdxBool _bHandleSkippedEventsIfRelevant, ACP_tdxBool _bIgnoreTransitions, unsigned long ulNbFrameForIntermAnim, MTH_tdxReal xNLParameter)
{
    tdxHandleToState h_CurrentState;
    MS_tdxHandleTo3dData h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    tdxHandleToState h_ResultState;
    tdxHandleToTransition h_Transition;
    unsigned long ulForcedFrame;
    long lNewStartTime;

    if ((h_WantedState == fn_h3dDataGetFirstStateOfAction(h_Current3dData)) && !_bForce)
        return TRUE;

    if (!_bIgnoreTransitions)
    {
        h_Transition = fn_hIfExistTransitionalWithTargetState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState);
        if (h_Transition == NULL)
        {
            h_CurrentState = fn_h3dDataGetCurrentState(h_Current3dData);
            if (ulNbFrameForIntermAnim > 0 && h_CurrentState != h_WantedState && PLA_bCheckDistForInterpol(p_stSuperObject) && !h_CurrentState->p_stAnim->ucFlagMergeAnim)
            {
                if (fn_hIfExistProhibitedState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState)) return FALSE;
                if (fn_h3dDataGetWantedState(h_Current3dData)->ucTransitionStatusFlag == C_ucProhibitedState) return FALSE;
                h_ResultState = fn_hMergeAnimForInterpolation(h_CurrentState->p_stAnim, fn_uw3dDataGetCurrentFrame(h_Current3dData), h_WantedState, p_stSuperObject, ulNbFrameForIntermAnim, xNLParameter);
                if (h_ResultState == NULL)
                    h_ResultState = h_WantedState;
            }
            else
            {
                if (fn_hIfExistProhibitedState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState)) return FALSE;
                if (fn_h3dDataGetWantedState(h_Current3dData)->ucTransitionStatusFlag == C_ucProhibitedState) return FALSE;
                h_ResultState = h_WantedState;
            }
        }
        else
            h_ResultState = fn_hGetStateToGoInTransition(h_Transition);
    }
    else
    {
        h_ResultState = h_WantedState;
        h_Transition = NULL;
    }

    PLA_fn_vStopCurrentMorphAnim(p_stSuperObject);

    if (h_Transition && (fn_ucGetLinkingTypeInTransition(h_Transition) == C_ucProportionalLink))
    {
        ulForcedFrame = fn_uw3dDataGetCurrentFrame(h_Current3dData);
        ulForcedFrame *= h_ResultState->p_stAnim->uwNumberOfFrames;
        ulForcedFrame /= fn_h3dDataGetCurrentState(h_Current3dData)->p_stAnim->uwNumberOfFrames;
        if (ulForcedFrame >= h_ResultState->p_stAnim->uwNumberOfFrames)
            ulForcedFrame = h_ResultState->p_stAnim->uwNumberOfFrames - 1;

        lNewStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - fn_ul3dDataGetStartTime(h_Current3dData);
        lNewStartTime *= h_ResultState->p_stAnim->uwNumberOfFrames;
        lNewStartTime /= fn_h3dDataGetCurrentState(h_Current3dData)->p_stAnim->uwNumberOfFrames;
        lNewStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - lNewStartTime;
        if (lNewStartTime < 0)
            lNewStartTime = 0;
        fn_v3dDataSetStartTime(h_Current3dData, lNewStartTime);
        fn_v3dDataSetForcedFrame(h_Current3dData, (unsigned short)ulForcedFrame);
        fn_v3dDataSetLastFrame(h_Current3dData, (unsigned short)ulForcedFrame);
        fn_v3dDataSetTimePreviousFrame(h_Current3dData, fn_ul3dDataGetStartTime(h_Current3dData) + ulForcedFrame * 1000 / fn_scGetSpeedInState(h_ResultState));
    }
    else
    {
        fn_v3dDataSetTimeDelay(h_Current3dData, 0);
        h_Current3dData->xCurrentFrame = 0.0f;
        fn_v3dDataSetTimePreviousFrame(h_Current3dData, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    }

    fn_v3dDataSetSkipCurrentFrame(h_Current3dData, FALSE);
    fn_v3dDataSetNbEngineFrameSinceLastMechEvent(h_Current3dData, LME_INVALID);
    fn_v3dDataSetStateInLastFrame(h_Current3dData, fn_h3dDataGetCurrentState(h_Current3dData));
    fn_v3dDataSetWantedState(h_Current3dData, h_ResultState);
    fn_v3dDataSetFirstStateOfAction(h_Current3dData, h_WantedState);
    fn_v3dDataSetFlagModifState(h_Current3dData, TRUE);

    if (h_ResultState->p_stAnim)
        fn_v3dDataSetFlagEndOfAnim(h_Current3dData, (unsigned char)(fn_uw3dDataGetForcedFrame(h_Current3dData) == h_ResultState->p_stAnim->uwNumberOfFrames));

    PLA_fn_bDoAnimPlayerForCharacter(p_stSuperObject, FALSE, _bHandleSkippedEventsIfRelevant);
    return TRUE;
}


ACP_tdxBool __cdecl PLA_fn_bSetNewStateWithRandom(HIE_tdstSuperObject *p_stSuperObject,
                                                  tdxHandleToState h_WantedState)
{
    MS_tdxHandleTo3dData  h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    tdxHandleToState      h_ResultState = NULL;
    tdstAnim3d           *p_stNextAnim;
    unsigned short        uwFrameNumber;
    tdxHandleToTransition h_Transition;

    if (h_WantedState == fn_h3dDataGetFirstStateOfAction(h_Current3dData)) return (TRUE);

    h_Transition = fn_hIfExistTransitionalWithTargetState(
        fn_h3dDataGetWantedState(h_Current3dData), h_WantedState);

    if (h_ResultState == NULL)
    {
        if (fn_hIfExistProhibitedState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState)) return (FALSE);
        if (fn_h3dDataGetWantedState(h_Current3dData)->ucTransitionStatusFlag == C_ucProhibitedState) return (FALSE);
        else h_ResultState = h_WantedState;
    }
    else h_ResultState = fn_hGetStateToGoInTransition(h_Transition);


    fn_v3dDataSetNbEngineFrameSinceLastMechEvent(h_Current3dData, LME_INVALID);

    fn_v3dDataSetStartTime(h_Current3dData, 0);

    fn_v3dDataSetStateInLastFrame(h_Current3dData, fn_h3dDataGetCurrentState(h_Current3dData));
    h_ResultState->p_stAnim->ucFlagMergeAnim = 0;
    fn_v3dDataSetWantedState(h_Current3dData, h_ResultState);
    fn_v3dDataSetFirstStateOfAction(h_Current3dData, h_WantedState);
    fn_v3dDataSetFlagModifState(h_Current3dData, TRUE);

    p_stNextAnim = fn_h3dDataGetWantedState(h_Current3dData)->p_stAnim;
    uwFrameNumber = (unsigned char)RND_fn_lGetLongRandomValue((long)g_Randomhandle, 0,
                                                              p_stNextAnim->uwNumberOfFrames - 1);
    fn_v3dDataSetForcedFrame(h_Current3dData, uwFrameNumber);
    fn_v3dDataSetLastFrame(h_Current3dData, (short)(uwFrameNumber - 1));
    fn_v3dDataSetTimeDelay(h_Current3dData, 0);
    fn_v3dDataSetTimePreviousFrame(h_Current3dData, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);

    PLA_fn_bDoAnimPlayerForCharacter(p_stSuperObject, FALSE, FALSE);

    return (TRUE);
}

/* 0x00434E10 */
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



long PLA_fn_vInitNewState(HIE_tdxHandleToSuperObject p_stSuperObject, tdxHandleToState h_State)
{
    MS_tdxHandleTo3dData h_Current3dData;

    h_Current3dData = M_GetMSHandle(p_stSuperObject,3dData);
    if (LST2_M_StaticGetFirstElement(&h_Current3dData->h_Family->hForStateArray) == NULL)
        return 0;
    h_Current3dData->ucFlagEndState = 0;
    h_Current3dData->ucFlagModifState = 1;
    h_Current3dData->xCurrentFrame = 0.0f;
    h_Current3dData->sLastFrame = -1;
    h_Current3dData->h_WantedState = h_State;
    if (h_State->p_stAnim != NULL)
        fn_vAllocArrayOfElts3d(h_Current3dData, h_State->p_stAnim->ucMaxNumberOfElements);
    else
        fn_vFreeArrayOfElts3d(h_Current3dData);
    h_Current3dData->h_CurrentState = h_State;
    fn_vUpdateCurrentActivationForCharacter(p_stSuperObject);
    h_Current3dData->h_FirstStateOfAction = h_State;
    fn_v3dDataSetFrameRate(h_Current3dData, fn_scGetSpeedInState(h_State));
    if (h_State->p_stAnim != NULL)
        fn_vInitAllEvents(p_stSuperObject, 0);
    return 1;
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















MTH3D_tdstVector *__cdecl PLA_fn_stGetLinearSpeedVector(HIE_tdstSuperObject *p_stSuperObject, short sLastFrame)
{
    MS_tdxHandleTo3dData h_Current3dData;
    struct tdstState_ *p_stCurrentState;
    tdstAnim3d *p_stCurrentAnim;
    static MTH3D_tdstVector stSpeedVector;
    int i;

    h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    p_stCurrentState = fn_h3dDataGetCurrentState(h_Current3dData);
    p_stCurrentAnim = p_stCurrentState->p_stAnim;

    if (p_stCurrentAnim != NULL)
    {
        MTH3D_tdstVector *p_stVector;
        int iFramePassed;
        MTH_tdxReal xInvFramePassed;

        if (h_Current3dData->bDiscreetSpeed)
        {
            MTH3D_M_vFillVector(&stSpeedVector, 0);
            for (i = sLastFrame + 1; i <= fn_uw3dDataGetCurrentFrame(h_Current3dData); i++)
            {
                p_stVector = fn_p_stGetLinearSpeedVector(p_stCurrentAnim, (unsigned short)i);
                if (p_stVector)
                {
                    MTH3D_M_vAddVector(&stSpeedVector, &stSpeedVector, p_stVector);
                }
            }
            xInvFramePassed = MTH_M_xInv(MTH_M_xMul(MTH_M_xLongToReal(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime), 0.001f));
            MTH3D_M_vMulScalarVector(&stSpeedVector, xInvFramePassed, &stSpeedVector);
        }
        else
        {
        iFramePassed = 1;

        p_stVector = fn_p_stGetLinearSpeedVector(p_stCurrentAnim, fn_uw3dDataGetCurrentFrame(h_Current3dData));
        if (p_stVector)
        {
            MTH3D_M_vCopyVector(&stSpeedVector, p_stVector);
        }
        else
        {
            MTH3D_M_vFillVector(&stSpeedVector, 0);
        }


        for (i = sLastFrame + 1; i < fn_uw3dDataGetCurrentFrame(h_Current3dData); i++, iFramePassed++)
        {
            p_stVector = fn_p_stGetLinearSpeedVector(p_stCurrentAnim, (unsigned short)i);
            if (p_stVector)
            {
                MTH3D_M_vAddVector(&stSpeedVector, &stSpeedVector, p_stVector);
            }
        }
        xInvFramePassed = MTH_M_xInv(MTH_M_xLongToReal(iFramePassed));

        MTH3D_M_vMulScalarVector(&stSpeedVector, xInvFramePassed, &stSpeedVector);

        MTH3D_M_vMulScalarVector(&stSpeedVector, MTH_M_xLongToReal(fn_uc3dDataGetFrameRate(h_Current3dData)), &stSpeedVector);
        }
        return &stSpeedVector;
    }
    else
        return NULL;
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










/* 0x00435500 */
int PLA_fn_bTestIfEndOfAnim(HIE_tdstSuperObject* p_stSuperObject)
{
    return p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->ucFlagEndOfAnim != 0;
}

/* 0x00435520 */
int PLA_fn_bTestIfActorIsInSmoothAnim(HIE_tdstSuperObject* p_stSuperObject)
{
    tdstState* pState;
    pState = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentState;
    if (pState == 0)
        return 0;
    return pState->p_stAnim->ucFlagMergeAnim;
}


unsigned char FUN_00435540(HIE_tdxHandleToSuperObject p_stSuperObject)
{
    if (p_stSuperObject->ulTypeOfLinkedObject == HIE_C_ulActor)
        {
        unsigned char bMorph = M_GetMSHandle(p_stSuperObject,3dData)->stFrame3d.stDeformation.ulNbOfDeformationLinks != 0;
        return bMorph;
    }
    return 0;
}


void FUN_00435560(stSwapInfo* p_stSwapInfo, PO_tdstPhysicalObject** pp_stPhysicalObject, HIE_tdxHandleToSuperObject p_stSuperObject)
{
    p_stSwapInfo->pp_stPhysicalObject = pp_stPhysicalObject;
    p_stSwapInfo->p_stPhysicalObject = *pp_stPhysicalObject;
    p_stSwapInfo->p_stSuperObject = p_stSuperObject;
    p_stSwapInfo->stPhysicalObject = **pp_stPhysicalObject;
    p_stSwapInfo->stPhysicalObject._hVisualSet = &p_stSwapInfo->stVisualSet;
    p_stSwapInfo->stVisualSet = *(*pp_stPhysicalObject)->_hVisualSet;
    p_stSwapInfo->stVisualSet.xNbLodDefinitions = 1;
    p_stSwapInfo->ax_pstGeoObjTemp[0] = &p_stSwapInfo->stGeoObjTemp;
    p_stSwapInfo->ax_pstGeoObjTemp[1] = &p_stSwapInfo->stGeoObjTempSHW;
    p_stSwapInfo->stVisualSet.d_p_stLodDefinitions = p_stSwapInfo->ax_pstGeoObjTemp;
    p_stSwapInfo->stGeoObjTemp = *(*pp_stPhysicalObject)->_hVisualSet->d_p_stLodDefinitions[0];
    *pp_stPhysicalObject = &p_stSwapInfo->stPhysicalObject;
}


void FUN_004355F0(stSwapInfo* p_stSwapInfo, long lNbPoints)
{
    memcpy(p_stSwapInfo->stGeoObjTemp.d_stListOfPoints, p_stSwapInfo->p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0]->d_stListOfPoints, lNbPoints * sizeof(MTH3D_tdstVector));
    p_stSwapInfo->stGeoObjTemp.d_stListOfPointsNormals = p_stSwapInfo->p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0]->d_stListOfPointsNormals;
}



MTH3D_tdstVector DAT_0085AF00[10000];
void FUN_00435640(long lNbVectors, MTH3D_tdstVector** pp_stVector, MTH3D_tdstVector** pp_stNormal)
{
    *pp_stVector = &DAT_0085AF00[gulVectorAllocationIndex];
    gulVectorAllocationIndex += lNbVectors;
}


static stSwapInfo gax_stSwapInfo[256] = {0};
stSwapInfo* FUN_00435670(void)
{
    return &gax_stSwapInfo[gulSwapAllocationIndex++];
}


void FUN_00435690(stSwapInfo* p_stSwapInfo, PO_tdstPhysicalObject** pp_stPhysicalObject)
{
    *pp_stPhysicalObject = &p_stSwapInfo->stPhysicalObject;
}


void fn_vPutBackOldGeometricObjectsBeforeAnimPlayer(void)
{
    unsigned long ulCount;

    for (ulCount = 0; ulCount < gulSwapAllocationIndex; ulCount++)
    {
        gax_stSwapInfo[ulCount].p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0]->d_stListOfEdgesDI = gax_stSwapInfo[ulCount].stVisualSet.d_p_stLodDefinitions[0]->d_stListOfEdgesDI;
        gax_stSwapInfo[ulCount].p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0]->xNbEdgesDI = gax_stSwapInfo[ulCount].stVisualSet.d_p_stLodDefinitions[0]->xNbEdgesDI;
        gax_stSwapInfo[ulCount].p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0]->bIsStatic = gax_stSwapInfo[ulCount].stVisualSet.d_p_stLodDefinitions[0]->bIsStatic;
        *gax_stSwapInfo[ulCount].pp_stPhysicalObject = gax_stSwapInfo[ulCount].p_stPhysicalObject;
    }
}

/* 0x00435720 */
void fn_vClearPlayanimTempGeometricObjects(void)
{
    gulSwapAllocationIndex = 0;
    gulVectorAllocationIndex = 0;
}


void *FUN_00435730(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        if (hObject->d_xListOfElementsTypes[xElement] == 13)
            return hObject->d_stListOfElements[xElement];
    }
    return NULL;
}

/* 0x00435770 */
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


typedef struct GEO_tdstDeformationInfluence_
{
    unsigned short uwInfluence;
    unsigned char ucLinkNumber;
    unsigned char Align;
} GEO_tdstDeformationInfluence;

typedef struct GEO_tdstDeformationVertex_
{
    GEO_tdstDeformationInfluence *p_stInfluenceTable;
    short xVertexIndex;
    unsigned char ucNumberOfInfluences;
    unsigned char Align;
} GEO_tdstDeformationVertex;

typedef struct GEO_tdstDeformationBorder_
{
    MTH3D_tdstVector stLinkNeutralPosition;
    MTH3D_tdstMatrix stLinkNeutralOrientation;
    int p_xVertexTable;
    unsigned short uwNumberOfVertices;
    unsigned char ucLinkIndex;
    unsigned char Align;
} GEO_tdstDeformationBorder;

typedef struct GEO_tdstElementDeformationSetInfo_
{
    GEO_tdstDeformationVertex *p_stDeformationVertexTable;
    GEO_tdstDeformationBorder *p_stBorderTable;
    short xNumberOfDeformationVertex;
    unsigned char ucNumberOfLinks;
    unsigned char Align;
} GEO_tdstElementDeformationSetInfo;


typedef struct
{
    unsigned char bValid;
    MAT_tdstTransformation stDeformation;
    MAT_tdstTransformation stInverse;
    MAT_tdstTransformation stLocal;
} tdstDeformationMatrices;
tdstDeformationMatrices DAT_00615698[32] = {0};
extern void FUN_00526b10(MAT_tdstTransformation* _hTransform, MTH3D_tdstMatrix* _p_stMatrix, MTH3D_tdstVector* _p_stTranslation);

void FUN_004357f0(GEO_tdstGeometricObject *p_stGeoObj, unsigned long ulNbVertices, unsigned int ulChannelNumber, tdstPLA_Deformation *p_stDeformation, GEO_tdstElementDeformationSetInfo *p_stDeformationSetInfo)
{
    MAT_tdstTransformation stInverse;
    MAT_tdstTransformation stBorderMatrix;
    MTH3D_tdstVector stVector;
    MTH3D_tdstVector stResult;
    MTH3D_tdstVector *p_stVector = &stVector;
    MTH3D_tdstVector *p_stResult = &stResult;
    MTH3D_tdstVector *p_stVectorInObject;
    unsigned long ulIndex;
    unsigned long ulIndex2;
    MAT_tdstTransformation *p_stGlobalMatrix;
    tdstAChannel *p_stChannel;
    GEO_tdstDeformationVertex *p_stDeformationVertex;
    GEO_tdstDeformationInfluence *p_stDeformationInfluence;
    long lInfluence;
    unsigned long ulLink;
    MTH_tdxReal xInfluence;

    p_stChannel = &gh_st3dData->hArrayOfChannels[(unsigned short)ulChannelNumber];
    if (p_stChannel->hZoomSupObject != NULL)
        p_stGlobalMatrix = p_stChannel->hZoomSupObject->hGlobalMatrix;
    else
        p_stGlobalMatrix = p_stChannel->hSupObject->hGlobalMatrix;
    MAT_fn_vFastInvert(&stInverse, p_stGlobalMatrix);

    ulIndex2 = 0;
    for (ulIndex = 0; ulIndex < p_stDeformationSetInfo->ucNumberOfLinks; ulIndex++)
    {
        MAT_fn_vSetIdentity(&DAT_00615698[ulIndex].stDeformation);
        if (p_stDeformation->d_stDeformationLinks[p_stDeformation->ulNbOfDeformationLinks - 1].wBorder1 < ulIndex)
        {
            DAT_00615698[ulIndex].bValid = 0;
        }
        else if (p_stDeformation->d_stDeformationLinks[ulIndex2].wBorder1 != ulIndex)
        {
            DAT_00615698[ulIndex].bValid = 0;
        }
        else
        {
            p_stChannel = &gh_st3dData->hArrayOfChannels[p_stDeformation->d_stDeformationLinks[ulIndex2].wChannel2];
            if (p_stChannel->hZoomSupObject != NULL)
                p_stGlobalMatrix = p_stChannel->hZoomSupObject->hGlobalMatrix;
            else
                p_stGlobalMatrix = p_stChannel->hSupObject->hGlobalMatrix;
            MAT_fn_vCompose(&DAT_00615698[ulIndex].stLocal, &stInverse, p_stGlobalMatrix);
            if (p_stDeformationSetInfo->p_stBorderTable[ulIndex].uwNumberOfVertices > 0)
                MAT_fn_vFastInvert(&DAT_00615698[ulIndex].stInverse, &DAT_00615698[ulIndex].stLocal);
            FUN_00526b10(&stBorderMatrix, &p_stDeformationSetInfo->p_stBorderTable[ulIndex].stLinkNeutralOrientation, &p_stDeformationSetInfo->p_stBorderTable[ulIndex].stLinkNeutralPosition);
            MAT_fn_vCompose(&DAT_00615698[ulIndex].stDeformation, &DAT_00615698[ulIndex].stLocal, &stBorderMatrix);
            DAT_00615698[ulIndex].bValid = 1;
            ulIndex2++;
        }
    }

    for (ulIndex = 0; ulIndex < p_stDeformationSetInfo->xNumberOfDeformationVertex; ulIndex++)
    {
        p_stDeformationVertex = &p_stDeformationSetInfo->p_stDeformationVertexTable[ulIndex];
        if (p_stDeformationVertex->xVertexIndex >= ulNbVertices)
            break;
        p_stVectorInObject = &p_stGeoObj->d_stListOfPoints[p_stDeformationVertex->xVertexIndex];
        MTH3D_M_vNullVector(&stResult);
        lInfluence = 0xffff;
        for (ulIndex2 = 0; ulIndex2 < p_stDeformationVertex->ucNumberOfInfluences; ulIndex2++)
        {
            p_stDeformationInfluence = &p_stDeformationVertex->p_stInfluenceTable[ulIndex2];
            ulLink = p_stDeformationInfluence->ucLinkNumber - 1;
            if (DAT_00615698[ulLink].bValid)
            {
                lInfluence -= p_stDeformationInfluence->uwInfluence;
                MAT_fn_vApplyOnVertex(&stVector, &DAT_00615698[ulLink].stDeformation, p_stVectorInObject);
                xInfluence = p_stDeformationInfluence->uwInfluence * (1.0f / 65535.0f);
                MTH3D_M_vMulAddVector(p_stResult, xInfluence, p_stVector, p_stResult);
            }
        }
        xInfluence = lInfluence * (1.0f / 65535.0f);
        MTH3D_M_vMulAddVector(p_stVectorInObject, xInfluence, p_stVectorInObject, p_stResult);
    }
}

extern void FUN_00413000(ACP_tdxHandleOfObject hObject, void *p_v);
/* 0x00435AF0 */
void fn_vComputeGeometricJobs(HIE_tdstSuperObject *p_stActorSO)
{
    GEO_tdstElementDeformationSetInfo *p_stDeformationSetInfo;
    HIE_tdstSuperObject *p_stWorkSO;
    PO_tdstPhysicalObject **pp_stPhysicalObject;
    long lNbVertices;
    unsigned short uwCurrentChannel;
    unsigned int index;
    unsigned int Found;
    tdstPLA_Deformation stDeformation;
    stSwapInfo *p_stSwapInfo;
    GEO_tdstGeometricObject **d_p_stLodDefinitions;

    gp_stActorSO = p_stActorSO;
    gh_st3dData = M_GetMSHandle(p_stActorSO, 3dData);
    gulNumberOfChannels = gh_st3dData->ulNumberOfChannels;
    uwCurrentChannel = 0;
    if (gh_st3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks && PLA_bCheckDistForDEnv(p_stActorSO))
    {
        while (1)
        {
            if (uwCurrentChannel >= gulNumberOfChannels)
                break;
            if (gh_st3dData->hArrayOfChannels[uwCurrentChannel].hZoomSupObject)
                p_stWorkSO = gh_st3dData->hArrayOfChannels[uwCurrentChannel].hZoomSupObject;
            else if (gh_st3dData->hArrayOfChannels[uwCurrentChannel].hSupObject)
                p_stWorkSO = gh_st3dData->hArrayOfChannels[uwCurrentChannel].hSupObject;
            else
            {
                uwCurrentChannel++;
                continue;
            }
            if (p_stWorkSO->ulTypeOfLinkedObject != 8)
            {
                uwCurrentChannel++;
                continue;
            }
            pp_stPhysicalObject = &p_stWorkSO->hLinkedObject.p_stPhysicalObject;
            Found = 0;
            index = 0;
            while (!Found && index < gulSwapAllocationIndex)
            {
                if (gax_stSwapInfo[index].p_stSuperObject == p_stActorSO && gax_stSwapInfo[index].pp_stPhysicalObject == pp_stPhysicalObject)
                    Found++;
                else
                    index++;
            }
            if (Found)
            {
                p_stSwapInfo = &gax_stSwapInfo[index];
                FUN_00435690(p_stSwapInfo, pp_stPhysicalObject);
                FUN_00413000(&p_stSwapInfo->stGeoObjTemp, 0);
                uwCurrentChannel++;
                continue;
            }
            d_p_stLodDefinitions = (*pp_stPhysicalObject)->_hVisualSet->d_p_stLodDefinitions;
            lNbVertices = d_p_stLodDefinitions[0]->xNbPoints;
            p_stDeformationSetInfo = FUN_00435730(d_p_stLodDefinitions[0]);
            if (p_stDeformationSetInfo)
            {
                fn_vGetDeformationInfoForChannel(uwCurrentChannel, &stDeformation);
                if (stDeformation.ulNbOfDeformationLinks)
                {
                    p_stSwapInfo = FUN_00435670();
                    FUN_00435560(p_stSwapInfo, pp_stPhysicalObject, p_stActorSO);
                    FUN_00435640(lNbVertices, &p_stSwapInfo->stGeoObjTemp.d_stListOfPoints, &p_stSwapInfo->stGeoObjTemp.d_stListOfPointsNormals);
                    FUN_004355F0(p_stSwapInfo, lNbVertices);
                    FUN_004357f0(&p_stSwapInfo->stGeoObjTemp, lNbVertices, uwCurrentChannel, &stDeformation, p_stDeformationSetInfo);
                    FUN_00413000(&p_stSwapInfo->stGeoObjTemp, 0);
                }
            }
            uwCurrentChannel++;
        }
    }
}

extern tdxHandleToState fn_h_TmpStateAlloc(void);
extern tdstAnim3d *fn_p_stCreateIntermediateAnimation(tdstAnim3d *p_stPreviousAnim, tdstAnim3d *p_stNextAnim, unsigned short uwPreviousFrame, unsigned long ulNumberOfFramesForIntermAnim, float xNLParameter);
/* 0x00435C80 */
tdxHandleToState fn_hMergeAnimForInterpolation(tdstAnim3d *p_stPreviousAnim, unsigned short uwPreviousFrame, tdxHandleToState h_WantedState, HIE_tdstSuperObject *p_stSuperObject, unsigned long ulNbFramesForIntermAnim, MTH_tdxReal xNLParameter)
{
    tdxHandleToState h_Result;
    tdstAnim3d *p_stNextAnim;
    tdstAnim3d *p_stIntermediateAnim;
    unsigned int ulNewNbCouples;
    MS_tdxHandleTo3dData h_Current3dData;
    tdstCouple *p_stNewCouples;
    tdstCouple *p_stCurrentCouples;

    p_stNextAnim = h_WantedState->p_stAnim;
    if (p_stPreviousAnim->ucMaxNumberOfElements != p_stNextAnim->ucMaxNumberOfElements || p_stNextAnim->ucMaxNumberOfElements < 2)
        return NULL;

    h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    p_stCurrentCouples = h_Current3dData->p_stCurrentHieCouples;
    p_stNewCouples = fn_p_stGetHierarchy(p_stNextAnim, 0, &ulNewNbCouples);

    if (p_stCurrentCouples && !p_stNewCouples)
        return NULL;
    if (!p_stCurrentCouples && p_stNewCouples)
        return NULL;
    if (ulNewNbCouples != h_Current3dData->wCurrentHieNbCouples)
        return NULL;
    if (p_stCurrentCouples && p_stNewCouples)
        if (memcmp(p_stCurrentCouples, p_stNewCouples, h_Current3dData->wCurrentHieNbCouples * sizeof(tdstCouple)))
            return NULL;

    if (uwPreviousFrame >= p_stPreviousAnim->uwNumberOfFrames)
        uwPreviousFrame = p_stPreviousAnim->uwNumberOfFrames - 1;
    if (fn_bTestSamePosition(p_stPreviousAnim, p_stNextAnim, uwPreviousFrame))
        return NULL;

    p_stIntermediateAnim = fn_p_stCreateIntermediateAnimation(p_stPreviousAnim, p_stNextAnim, uwPreviousFrame, ulNbFramesForIntermAnim, xNLParameter);
    if (!p_stIntermediateAnim)
        return NULL;
    h_Result = fn_h_TmpStateAlloc();
    if (!h_Result)
    {
        fn_vDeleteIntermediateAnimation(p_stIntermediateAnim);
        return NULL;
    }

    h_Result->p_stAnim = p_stIntermediateAnim;
    h_Result->h_NextState = h_WantedState;
    h_Result->scSpeedAnim = h_Result->p_stAnim->ucFrameRate;
    h_Result->h_LinkedMechanicsIdCard = h_WantedState->h_LinkedMechanicsIdCard;
    h_Result->p_stAnim->ucFlagMergeAnim = 1;
    return h_Result;
}
