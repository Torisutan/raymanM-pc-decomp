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
