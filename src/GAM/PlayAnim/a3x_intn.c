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

void fn_vDeleteIntermediateAnimation(tdstAnim3d* p_stTempoAnim)
{
    fn_vReleaseMergeA3dGeneral(p_stTempoAnim->uwNumOfA3dGENERAL);
    if (p_stTempoAnim->d_stMorphDataArray != NULL)
        HMU_fn_vFree(&p_stTempoAnim->d_stMorphDataArray, 1);
    HMU_fn_vFree(&p_stTempoAnim, 1);
}
