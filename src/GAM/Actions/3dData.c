#include "GAM.h"
#include "GAM/PlayAnim.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Family.h"
#include "SAI/SAI.h"
#include "ERM/CpaError.h"
#include "RND/RND.h"

#ifdef ACP_PC_RETAIL_LAYOUT
typedef char GAM_PC_ct_3dData_lDrawMask[(offsetof(tdst3dData, lDrawMask) == 0xF0) ? 1 : -1];
typedef char GAM_PC_ct_3dData_xSHWHeight[(offsetof(tdst3dData, xSHWHeight) == 0x130) ? 1 : -1];
typedef char GAM_PC_ct_3dData_sizeof[(sizeof(tdst3dData) == 0x158) ? 1 : -1];
#endif
#include <string.h>
#include "TMP/Tmp_Ext.h"
#include "GAM/InitEnum.h"

#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"
#include "HIE/HieSpObj.h"

#define C3D_M_h3dData(p) ((MS_tdxHandleTo3dData)(p)->h_3dData)

#include "GAM/ChanList.h"
#include "GAM/PlayAnim/PlayAnim.h"

/* 0x00435D70 */
void __cdecl fn_v3dDataAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_3dData = fn_h_3dDataRealAlloc();
    fn_v3dDataInitValueSAI(p_stObject->h_3dData);
}

/* 0x00436690 */
void __cdecl fn_v3dDataFactorFrameRate(MS_tdxHandleTo3dData _h3dData, unsigned long _ulFactor100)
{
    unsigned long ulNbFrames;
    unsigned char ucFrameRate =
        (unsigned char)(fn_scGetSpeedInState(fn_h3dDataGetCurrentState(_h3dData)) * _ulFactor100 / 100L);

    if (ucFrameRate > 1)
    {
        ulNbFrames = (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - _h3dData->ulStartTime) * _h3dData->ucFrameRate;
        _h3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - ulNbFrames / ucFrameRate;
        _h3dData->ucFrameRate = ucFrameRate;
    }
}

/* 0x004367A0 */
void __cdecl fn_v3dDataSetLightComputationFrequency(MS_tdxHandleTo3dData h_3dData, unsigned char _ucFrequency)
{
    h_3dData->ucLightComputationFrequency = _ucFrequency;
    if (h_3dData->cLightCounter >= h_3dData->ucLightComputationFrequency)
        h_3dData->cLightCounter = 0;
}

/* 0x004367D0 */
void fn_v3dDataUpdateLightCounter(HIE_tdxHandleToSuperObject hSprObj)
{
    MS_tdxHandleTo3dData h_3dData;

    if (hSprObj != NULL) {
        h_3dData = M_GetMSHandle(hSprObj, 3dData);
        if (h_3dData != NULL) {
            if (++h_3dData->cLightCounter == h_3dData->ucLightComputationFrequency) {
                h_3dData->cLightCounter = 0;
            }
        }
    }
}

/* 0x00436810 */
BOOL fn_b3dDataGetUserEventFlag(MS_tdxHandleTo3dData h_3dData, unsigned char _ucFlagIndex, MTH3D_tdstVector *_p_stPosition  )
{
    unsigned char ucMask = (unsigned char) (1 << _ucFlagIndex);
    if ( _p_stPosition )
        *_p_stPosition = h_3dData->stLastEventGlobalPosition;
    return (h_3dData->ucUserEventFlags & ucMask);
}

/* 0x00436860 */
void fn_v3dDataSetUserEventFlag( MS_tdxHandleTo3dData h_3dData,unsigned char _ucFlagIndex, BOOL _bSet, MTH3D_tdstVector *_p_stPosition )
{
    unsigned char ucMask = (unsigned char) (1 << _ucFlagIndex);
    if (_bSet)
        h_3dData->ucUserEventFlags |= ucMask;
    else
        h_3dData->ucUserEventFlags &= ~ucMask;
    if ( _p_stPosition )
        h_3dData->stLastEventGlobalPosition = *_p_stPosition;
}

/* 0x004368B0 */
void fn_vAllocArrayOfElts3d(MS_tdxHandleTo3dData h_3dData, unsigned short _wNumberOfElts3d)
{
    unsigned short wCurrentSize = fn_w3dDataGetSizeOfArrayOfElts3d(h_3dData);

    if (_wNumberOfElts3d > wCurrentSize)
    {
        if (fn_p_st3dDataGetCurrentFrame(h_3dData)->p_stArrayOfElts3d)
        {
            TMP_M_Free(fn_p_st3dDataGetCurrentFrame(h_3dData)->p_stArrayOfElts3d);
        }
        fn_p_st3dDataGetCurrentFrame(h_3dData)->p_stArrayOfElts3d =
            (struct tdstElement3d_ *)TMP_M_p_Malloc(sizeof(struct tdstElement3d_) * _wNumberOfElts3d);
        fn_v3dDataSetSizeOfArrayOfElts3d(h_3dData, _wNumberOfElts3d);
    }
}

void fn_vFreeArrayOfElts3d(struct tdst3dData_* h_3dData)
{
    struct tdstElement3d_* p_stElts3d;

    p_stElts3d = h_3dData->stFrame3d.p_stArrayOfElts3d;
    if (p_stElts3d)
    {
        HMU_fn_vFree((void**)&p_stElts3d, 1);
    }
    h_3dData->stFrame3d.p_stArrayOfElts3d = NULL;
    h_3dData->wSizeOfArrayOfElts3d = 0;
}
