#include "CPA_std.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "GAM/PlayAnim/Interpol/a3x_int.h"
#include "GAM/PlayAnim/Interpol/a3x_cach.h"
#include "HMU.h"
#include "GAM/PlayAnim/a3x_intn.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"

extern void fn_vUpdateFrameForInterAnim(void* _p_stSuperObject, tdstFrame3d* _p_stFrame, tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame);
extern tdstChannel* gp_stChannels;
extern tdstOnlyFrame* gp_stOnlyFrames;
extern void fn_vPushAllocModeAccordingToObject(void* _p_stSuperObject);
extern void GAM_fn_vPopAllocMode(void);
extern MTH3D_tdstVector* gp_a3_xVectors;
extern signed short (*gp_a4_xQuaternions)[4];
extern tdstCouple* gp_stHierarchies;
extern tdstPLA_DeformationLink* gp_stDeformations;
extern MTH3D_tdstVector* fn_p_stGetLinearSpeedVectorForInterAnim(tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame);
extern unsigned short* gp_FramesNumOfNTTO;
extern tdstNTTO* gp_stNTTO;
extern unsigned char g_bNoSpeedForIntermAnim;
extern int fn_lGetFrame(unsigned short uwFrame);
extern tdstKeyFrame* gp_stKeyFrames;
extern int* gp_FramesKFIndex;
extern void fn_vReleaseMergeA3dGeneral(unsigned short _uwIndex);

void fn_vUpdateFrame(void * _p_stSuperObject,tdstFrame3d * _p_stFrame,tdstAnim3d * _p_stAnim3d,unsigned short _uwFrame)
{
    tdstA3dGENERAL  *p_stCurrentA3dGENERAL;
    tdstOnlyFrame   *p_stCurrentOnlyFrame;
    tdstChannel  *p_stCurrentChannel;
    tdstElement3d   *p_stCurrentElement3d;
    unsigned short   uwT_NTTO;
    unsigned short   uwCnt1;
    unsigned short   uwCorrectedFrame;

    unsigned short   uwNumOfA3dGENERAL;

    (void)_p_stSuperObject;
    if (_p_stAnim3d->ucFlagMergeAnim)
    {
        fn_vUpdateFrameForInterAnim(_p_stSuperObject, _p_stFrame, _p_stAnim3d, _uwFrame);
        return;
    }

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return;

    if (_p_stFrame->p_stAnim == _p_stAnim3d && _p_stFrame->uwFrameNumber == _uwFrame)
        return;

    _p_stFrame->p_stAnim = _p_stAnim3d;
    _p_stFrame->uwFrameNumber = _uwFrame;
    _p_stFrame->ucMatrixUpdated = FALSE;

    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, _uwFrame);
    uwCorrectedFrame = (unsigned short)(_uwFrame - p_stCurrentA3dGENERAL->uwStartFrame);

    p_stCurrentChannel = &p_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    p_stCurrentOnlyFrame = &p_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwCorrectedFrame];
    uwT_NTTO = p_stCurrentOnlyFrame->uwNumOfSavedFrame;

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == SEB_Invalid)
    {
        if (_p_stFrame->p_stAngularSpeedMatrix != NULL)
            HMU_fn_vFree((void **)&_p_stFrame->p_stAngularSpeedMatrix, 1);
        _p_stFrame->p_stAngularSpeedMatrix = NULL;
    }
    else
    {
        float a4_xQuat[4];
        if (_p_stFrame->p_stAngularSpeedMatrix == NULL)
            _p_stFrame->p_stAngularSpeedMatrix = HMU_fn_p_vMalloc(sizeof(MTH3D_tdstMatrix), 1);
        fn_v_ExpandQuat(a4_xQuat,
            p_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);
        fn_v_QuatToMatrix((float (*)[3])_p_stFrame->p_stAngularSpeedMatrix, a4_xQuat);
    }

    if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == SEB_Invalid)
        _p_stFrame->p_stLinearSpeedVector = NULL;
    else
        _p_stFrame->p_stLinearSpeedVector = (MTH3D_tdstVector *) &p_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];

    if (p_stCurrentOnlyFrame->uwHierarchyNbCouples)
        _p_stFrame->stHierarchy.d_stCouples = (tdstCouple *)&p_stHierarchies[p_stCurrentOnlyFrame->uwNumOfFirstHierarchyCouple];
    else
        _p_stFrame->stHierarchy.d_stCouples = NULL;
    _p_stFrame->stHierarchy.ulNbOfCouples = p_stCurrentOnlyFrame->uwHierarchyNbCouples;

    _p_stFrame->stDeformation.ulNbOfDeformationLinks = p_stCurrentOnlyFrame->uwDeformationNb;
    if (p_stCurrentOnlyFrame->uwDeformationNb)
        _p_stFrame->stDeformation.d_stDeformationLinks = &gp_stDeformations[p_stCurrentOnlyFrame->uwNumOfFirstDeformation];
    else
        _p_stFrame->stDeformation.d_stDeformationLinks = NULL;

    p_stCurrentElement3d = _p_stFrame->p_stArrayOfElts3d;
    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; uwCnt1++)
    {
        tdstFrame *p_stCurrentFrame = &p_stFrames[p_stCurrentChannel->uwNumOfFirstFrame + uwT_NTTO];

        if (p_stCurrentFrame->uwNumOfNTTO != (unsigned short)0xFFFF)
        {

            p_stCurrentElement3d->wElement = p_stNTTO[p_stCurrentFrame->uwNumOfNTTO].ucNumberInTable;
            p_stCurrentElement3d->ucChannelNumber = (unsigned char)(p_stCurrentChannel->uwChannelNumber);
            p_stCurrentElement3d->bf1ActiveStatus = TRUE;
            p_stCurrentElement3d->eTypeOfElement = (tdeTypeOfElement)(p_stNTTO[p_stCurrentFrame->uwNumOfNTTO].uwTypeOfObject & 0x00FF);
            p_stCurrentElement3d->ucTransparency = p_stNTTO[p_stCurrentFrame->uwNumOfNTTO].ucTransparency;
            p_stCurrentElement3d->ucAnimLevel = 0;
        }
        else
        {

            p_stCurrentElement3d->wElement = 0x7FFF;
            p_stCurrentElement3d->ucChannelNumber = (unsigned char)p_stCurrentChannel->uwChannelNumber;
            p_stCurrentElement3d->bf1ActiveStatus = TRUE;
            p_stCurrentElement3d->eTypeOfElement = TE_EmptyObject;
            p_stCurrentElement3d->ucTransparency = 0;
            p_stCurrentElement3d->ucAnimLevel = 0xFF;
        }

        p_stCurrentChannel++;
        p_stCurrentElement3d++;
    }
}

/* 0x00446540 */
MTH3D_tdstVector* fn_p_stGetLinearSpeedVector(tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame)
{
    tdstA3dGENERAL* p_stCurrentA3dGENERAL;

    if (_p_stAnim3d->ucFlagMergeAnim)
        return fn_p_stGetLinearSpeedVectorForInterAnim(_p_stAnim3d, _uwFrame);
    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return NULL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(_p_stAnim3d->uwNumOfA3dGENERAL, _uwFrame);
    _uwFrame -= p_stCurrentA3dGENERAL->uwStartFrame;
    {
        tdstOnlyFrame* p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];
        if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == 0xFFFF)
            return NULL;
        return &gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];
    }
}

MTH3D_tdstMatrix *__cdecl fn_p_stGetAngularSpeedMatrix(tdstAnim3d *_p_stAnim3d, unsigned short _uwFrame,
                                                       MTH3D_tdstMatrix *p_stMatrix)
{
    unsigned short uwNumOfA3dGENERAL;
    tdstA3dGENERAL *p_stCurrentA3dGENERAL;
    tdstOnlyFrame *p_stCurrentOnlyFrame;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return NULL;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, _uwFrame);

    _uwFrame -= p_stCurrentA3dGENERAL->uwStartFrame;

    p_stCurrentOnlyFrame = &p_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == SEB_Invalid)
    {
        return NULL;
    }
    else
    {
        float a4_xQuatOri[4];

        fn_v_ExpandQuat(a4_xQuatOri,p_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);

        fn_v_QuatToMatrix((float (*)[3])(p_stMatrix), a4_xQuatOri);

        return p_stMatrix;
    }
}

/* 0x00446CD0 */
tdstCouple* fn_p_stGetHierarchy(tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame, unsigned int* p_ulNewNbCouples)
{
    tdstOnlyFrame* p_stCurrentOnlyFrame;
    tdstA3dGENERAL* p_stCurrentA3dGENERAL;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        _uwFrame = _p_stAnim3d->uwNumberOfFrames - 1;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(_p_stAnim3d->uwNumOfA3dGENERAL, _uwFrame);
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];
    *p_ulNewNbCouples = p_stCurrentOnlyFrame->uwHierarchyNbCouples;
    if (p_stCurrentOnlyFrame->uwHierarchyNbCouples)
        return &gp_stHierarchies[p_stCurrentOnlyFrame->uwNumOfFirstHierarchyCouple];
    return NULL;
}

void fn_vDeleteIntermediateAnimation(tdstAnim3d* p_stTempoAnim)
{
    fn_vReleaseMergeA3dGeneral(p_stTempoAnim->uwNumOfA3dGENERAL);
    if (p_stTempoAnim->d_stMorphDataArray != NULL)
        HMU_fn_vFree(&p_stTempoAnim->d_stMorphDataArray, 1);
    HMU_fn_vFree(&p_stTempoAnim, 1);
}

void fn_vUpdateFrameForSubAnim(void* _p_stSuperObject, tdstFrame3d* _p_stFrame, tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame, unsigned char _ucAnimLevel)
{
    tdstA3dGENERAL* p_stCurrentA3dGENERAL;
    tdstChannel* p_stCurrentChannel;
    unsigned short uwT_NTTO;
    unsigned short uwCnt1;
    unsigned short uwCnt2;
    tdstElement3d* p_stCurrentElement3d;
    unsigned short* p_CurrentFrameNumOfNTTO;

    uwCnt1 = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwCnt1, _uwFrame);
    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwT_NTTO = *(unsigned short*)((int)gp_stOnlyFrames + (p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame) * sizeof(tdstOnlyFrame) + 0xc);

    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; p_stCurrentChannel++, uwCnt1++)
    {
        p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_NTTO];
        p_stCurrentElement3d = _p_stFrame->p_stArrayOfElts3d;
        for (uwCnt2 = 0; uwCnt2 < _p_stFrame->p_stAnim->ucMaxNumberOfElements; uwCnt2++)
        {
            if (p_stCurrentElement3d[uwCnt2].ucChannelNumber == p_stCurrentChannel->uwChannelNumber)
            {
                if (*p_CurrentFrameNumOfNTTO != 0xFFFF)
                {
                    p_stCurrentElement3d = (p_stCurrentElement3d[uwCnt2].wElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable, &p_stCurrentElement3d[uwCnt2]);
                    p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
                    p_stCurrentElement3d->bf1ActiveStatus = 1;
                    p_stCurrentElement3d->eTypeOfElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject;
                    p_stCurrentElement3d->ucTransparency = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucTransparency;
                    p_stCurrentElement3d->ucAnimLevel = _ucAnimLevel;
                }
                else
                {
                    p_stCurrentElement3d = &p_stCurrentElement3d[uwCnt2];
                    p_stCurrentElement3d->wElement = 0xFFFF;
                    p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
                    p_stCurrentElement3d->bf1ActiveStatus = 1;
                    p_stCurrentElement3d->eTypeOfElement = 2;
                    p_stCurrentElement3d->ucTransparency = 0;
                    p_stCurrentElement3d->ucAnimLevel = 0xFF;
                }
                break;
            }
        }
    }
}
