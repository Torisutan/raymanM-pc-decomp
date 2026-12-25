#include <stddef.h>

#include "MTH/MTH3D.h"
#include "SPO.h"
#include "POS.h"
#include "AI.h"
#include "AI/ProtFunc.h"
#include "AI/CAM_Base.h"
#include "GAM.h"
#include "GAM/ToolCam.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/TYPECAM.H"
#include "GAM/Actions/SectInfo.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "MEC/ParsData.h"

struct tdstCineinfo_;

#include "SCT/SectExt.h"
#include "MEC.h"

#include "AI/CAM_Tool.h"
#include "AI/CAM_Vis.h"
#include "GAM/Macros.h"
#include "GLI/Vpt3D.h"
#include "GLI/Camera.h"
#include "GLI/Specif/PC_BigGlobals.h"

extern char cRefAxisIsAlreadyComputed;

/* 0x00500C60 */
MTH_tdxReal __cdecl CAM_fn_xGetARealParameter
(
    struct tdstCineinfo_       *_hCineInfo,
    MTH_tdxReal                *_p_xInitialValue,
    MTH_tdxReal                *_p_xCurrentValue,
    MTH_tdxReal                *_p_xWorkValue,
    MTH_tdxReal                *_p_xVisValue,
    long                        _lCurrentValue
)
{
    MTH_tdxReal         xValue = MTH_C_ZERO;

    if (_lCurrentValue == 1)
    {
        if (_hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
            xValue = *_p_xWorkValue;
        else
            xValue = *_p_xCurrentValue;
    }
    else if (_lCurrentValue == -1)
    {
        xValue = *_p_xInitialValue;
    }
    else
    {
        if (_hCineInfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
            xValue = *_p_xVisValue;
        else
            xValue = *_p_xCurrentValue;
    }

    return xValue;
}

/* 0x00500CB0 */
MTH3D_tdstVector *__cdecl CAM_fn_p_stGetAVectorParameter
(
    struct tdstCineinfo_       *_hCineInfo,
    MTH3D_tdstVector           *_p_stInitialValue,
    MTH3D_tdstVector           *_p_stCurrentValue,
    MTH3D_tdstVector           *_p_stWorkValue,
    MTH3D_tdstVector           *_p_stVisValue,
    long                        _lCurrentValue
)
{
    MTH3D_tdstVector *p_stValue = NULL;

    if (_lCurrentValue == 1)
    {
        if (_hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
            p_stValue = _p_stWorkValue;
        else
            p_stValue = _p_stCurrentValue;
    }
    else if (_lCurrentValue == -1)
    {
        p_stValue = _p_stInitialValue;
    }
    else
    {
        if (_hCineInfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
            p_stValue = _p_stVisValue;
        else
            p_stValue = _p_stCurrentValue;
    }

    return p_stValue;
}

/* 0x00500CF0 */
tdstNodeInterpret *__cdecl CAM_fn_p_stGetVectorParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    HIE_tdstSuperObject        *hCamera;
    MS_tdxHandleToCineinfo      hCineInfo;
    long                        lCurrentValue;
    MTH3D_tdstVector           *p_stInitialValue = NULL;
    MTH3D_tdstVector           *p_stCurrentValue = NULL;
    MTH3D_tdstVector           *p_stWorkValue = NULL;
    MTH3D_tdstVector           *p_stVisValue = NULL;
    enum tdeFuncId_             eFuncId = M_eFuncIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hCamera);

    hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

    M_EvalNextParameter(p_stValue);
    lCurrentValue = M_GetSetParam_lValue(p_stValue);

    switch(eFuncId)
    {
        case eFct_Cam_GetShiftTarget:
            p_stInitialValue = &(hCineInfo->hInit->stShiftTarget);
            p_stCurrentValue = &(hCineInfo->hCurrent->stShiftTarget);
            p_stWorkValue = &(hCineInfo->hWork->stShiftTarget);
            p_stVisValue = &(hCineInfo->hVisibility->stShiftTarget);
            break;
        case eFct_Cam_GetShiftPos:
            p_stInitialValue = &(hCineInfo->hInit->stShiftPos);
            p_stCurrentValue = &(hCineInfo->hCurrent->stShiftPos);
            p_stWorkValue = &(hCineInfo->hWork->stShiftPos);
            p_stVisValue = &(hCineInfo->hVisibility->stShiftPos);
            break;
        default:
            break;
    }

    M_Full_GetSetParam_p_stVertex
    (
        p_stValue,
        CAM_fn_p_stGetAVectorParameter
        (
            hCineInfo,
            p_stInitialValue,
            p_stCurrentValue,
            p_stWorkValue,
            p_stVisValue,
            lCurrentValue
        )
    );

    return(p_stTree);
}

/* 0x00500DF0 */
tdstNodeInterpret *__cdecl CAM_fn_p_stGetRealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    HIE_tdstSuperObject *hCamera;
    MS_tdxHandleToCineinfo hCineInfo;
    long                 lCurrentValue;
    MTH_tdxReal         *p_xInitialValue = NULL;
    MTH_tdxReal         *p_xCurrentValue = NULL;
    MTH_tdxReal         *p_xWorkValue = NULL;
    MTH_tdxReal         *p_xVisValue = NULL;
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hCamera);

    hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

	M_EvalNextParameter(p_stValue);
    lCurrentValue = M_GetSetParam_lValue(p_stValue);

    switch (eFuncId)
    {
    case eFct_Cam_GetDistMin:
        p_xInitialValue = &(hCineInfo->hInit->xDistMin);
        p_xCurrentValue = &(hCineInfo->hCurrent->xDistMin);
        p_xWorkValue = &(hCineInfo->hWork->xDistMin);
        p_xVisValue = &(hCineInfo->hVisibility->xDistMin);
        break;
    case eFct_Cam_GetDistMax:
        p_xInitialValue = &(hCineInfo->hInit->xDistMax);
        p_xCurrentValue = &(hCineInfo->hCurrent->xDistMax);
        p_xWorkValue = &(hCineInfo->hWork->xDistMax);
        p_xVisValue = &(hCineInfo->hVisibility->xDistMax);
        break;
    case eFct_Cam_GetBoundDistMin:
        p_xInitialValue = &(hCineInfo->hInit->xBoundDistMin);
        p_xCurrentValue = &(hCineInfo->hCurrent->xBoundDistMin);
        p_xWorkValue = &(hCineInfo->hWork->xBoundDistMin);
        p_xVisValue = &(hCineInfo->hVisibility->xBoundDistMin);
        break;
    case eFct_Cam_GetBoundDistMax:
        p_xInitialValue = &(hCineInfo->hInit->xBoundDistMax);
        p_xCurrentValue = &(hCineInfo->hCurrent->xBoundDistMax);
        p_xWorkValue = &(hCineInfo->hWork->xBoundDistMax);
        p_xVisValue = &(hCineInfo->hVisibility->xBoundDistMax);
        break;
    case eFct_Cam_GetAngleAlpha:
        p_xInitialValue = &(hCineInfo->hInit->xAngleAlpha);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngleAlpha);
        p_xWorkValue = &(hCineInfo->hWork->xAngleAlpha);
        p_xVisValue = &(hCineInfo->hVisibility->xAngleAlpha);
        break;
    case eFct_Cam_GetAngleShiftAlpha:
        p_xInitialValue = &(hCineInfo->hInit->xAngleShiftAlpha);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngleShiftAlpha);
        p_xWorkValue = &(hCineInfo->hWork->xAngleShiftAlpha);
        p_xVisValue = &(hCineInfo->hVisibility->xAngleShiftAlpha);
        break;
    case eFct_Cam_GetAngleTheta:
        p_xInitialValue = &(hCineInfo->hInit->xAngleTheta);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngleTheta);
        p_xWorkValue = &(hCineInfo->hWork->xAngleTheta);
        p_xVisValue = &(hCineInfo->hVisibility->xAngleTheta);
        break;
    case eFct_Cam_GetAngleShiftTheta:
        p_xInitialValue = &(hCineInfo->hInit->xAngleShiftTheta);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngleShiftTheta);
        p_xWorkValue = &(hCineInfo->hWork->xAngleShiftTheta);
        p_xVisValue = &(hCineInfo->hVisibility->xAngleShiftTheta);
        break;
    case eFct_Cam_GetLinearSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xLinearSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xLinearSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xLinearSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xLinearSpeed);
        break;
    case eFct_Cam_GetLinearIncreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xLinearIncreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xLinearIncreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xLinearIncreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xLinearIncreaseSpeed);
        break;
    case eFct_Cam_GetLinearDecreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xLinearDecreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xLinearDecreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xLinearDecreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xLinearDecreaseSpeed);
        break;
    case eFct_Cam_GetAngularSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xAngularSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngularSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xAngularSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xAngularSpeed);
        break;
    case eFct_Cam_GetAngularIncreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xAngularIncreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngularIncreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xAngularIncreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xAngularIncreaseSpeed);
        break;
    case eFct_Cam_GetAngularDecreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xAngularDecreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngularDecreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xAngularDecreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xAngularDecreaseSpeed);
        break;
    case eFct_Cam_GetTargetSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xTargetSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xTargetSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xTargetSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xTargetSpeed);
        break;
    case eFct_Cam_GetTargetIncreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xTargetIncreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xTargetIncreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xTargetIncreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xTargetIncreaseSpeed);
        break;
    case eFct_Cam_GetTargetDecreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xTargetDecreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xTargetDecreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xTargetDecreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xTargetDecreaseSpeed);
        break;
    case eFct_Cam_GetFocal:
        p_xInitialValue = &(hCineInfo->hInit->xFocal);
        p_xCurrentValue = &(hCineInfo->hCurrent->xFocal);
        p_xWorkValue = &(hCineInfo->hWork->xFocal);
        p_xVisValue = &(hCineInfo->hVisibility->xFocal);
        break;
    case eFct_Cam_GetZMin:
        p_xInitialValue = &(hCineInfo->hInit->xZMin);
        p_xCurrentValue = &(hCineInfo->hCurrent->xZMin);
        p_xWorkValue = &(hCineInfo->hWork->xZMin);
        p_xVisValue = &(hCineInfo->hVisibility->xZMin);
        break;
    case eFct_Cam_GetZMax:
        p_xInitialValue = &(hCineInfo->hInit->xZMax);
        p_xCurrentValue = &(hCineInfo->hCurrent->xZMax);
        p_xWorkValue = &(hCineInfo->hWork->xZMax);
        p_xVisValue = &(hCineInfo->hVisibility->xZMax);
        break;
    default:
        break;
    }

	M_Full_GetSetParam_Float
	(
		p_stValue,
		CAM_fn_xGetARealParameter
		(
			hCineInfo,
			p_xInitialValue,
			p_xCurrentValue,
			p_xWorkValue,
			p_xVisValue,
			lCurrentValue
		)
	);
	return(p_stTree);
}

/* 0x00501110 */
tdstNodeInterpret *__cdecl CAM_fn_p_stGetTargetedSuperObject(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

	HIE_tdstSuperObject	*hCamera;
	MS_tdxHandleToCineinfo		hCineInfo;
	HIE_tdstSuperObject	*hSuperObjectTargeted;
	long						lCurrentValue;
	enum tdeFuncId_				eFuncId=M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hCamera);

	hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

	M_EvalNextParameter(p_stValue);
	lCurrentValue = M_GetSetParam_lValue(p_stValue);

	if (lCurrentValue == 1)
	{
		if (hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
			hSuperObjectTargeted = hCineInfo->hWork->hSuperObjectTargeted;
		else
			hSuperObjectTargeted = hCineInfo->hCurrent->hSuperObjectTargeted;
	}
	else if(lCurrentValue == -1)
	{
		hSuperObjectTargeted = hCineInfo->hInit->hSuperObjectTargeted;
	}
	else
	{
		if (hCineInfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
			hSuperObjectTargeted = hCineInfo->hVisibility->hSuperObjectTargeted;
		else
			hSuperObjectTargeted = hCineInfo->hCurrent->hSuperObjectTargeted;
	}

	M_Full_GetSetParam_Perso
	(
		p_stValue,
		hSuperObjectTargeted
	);

	return(p_stTree);
}

/* 0x005011C0 */
tdstNodeInterpret *__cdecl CAM_fn_p_stGetTypeOfViewport(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{

	HIE_tdstSuperObject	*hCamera;
	MS_tdxHandleToCineinfo		hCineInfo;
	long						lTypeOfViewport;
	long						lCurrentValue;
	enum tdeFuncId_				eFuncId=M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hCamera);

	hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

	M_EvalNextParameter(p_stValue);
	lCurrentValue = M_GetSetParam_lValue(p_stValue);

	if (lCurrentValue == 1)
	{
		if (hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
			lTypeOfViewport = (long)(hCineInfo->hWork->eTypeOfViewport);
		else
			lTypeOfViewport = (long)(hCineInfo->hCurrent->eTypeOfViewport);
	}
	else if(lCurrentValue == -1)
	{
		lTypeOfViewport = (long)(hCineInfo->hInit->eTypeOfViewport);
	}
	else
	{
		if (hCineInfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
			lTypeOfViewport = (long)(hCineInfo->hVisibility->eTypeOfViewport);
		else
			lTypeOfViewport = (long)(hCineInfo->hCurrent->eTypeOfViewport);
	}

	M_Full_GetSetParam_Integer
	(
		p_stValue,
		lTypeOfViewport
	);
	return(p_stTree);
}

extern char cNoDynChangeTheta;

/* 0x00501280 */
tdstNodeInterpret *__cdecl CAM_fn_p_stGetSectorCameraType(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree-1);
    HIE_tdstSuperObject *hCamera;
    MS_tdxHandleToSectInfo hCamCineinfo;
    HIE_tdstSuperObject *hCurrentSectorCamera;
    long                 lType;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);

    hCamCineinfo = M_GetMSHandle(hCamera, SectInfo);
    hCurrentSectorCamera = (HIE_tdstSuperObject *)fn_h_SectInfoGetCurrentSector(hCamCineinfo);

	lType = (long) fn_cGetSectorCameraType(hCurrentSectorCamera);
	M_Full_GetSetParam_Integer
	(
		p_stValue,
		lType
	);
	return(p_stTree);
}

/* 0x005012D0 */
tdstNodeInterpret* CAM_fn_p_stGetCameraOfViewport(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    switch (eFuncId)
    {
    case eFct_Cam_GetCameraOfViewport:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        p_stValue->uParam.p_stEngObjValue = CAM_fn_hGetActiveCamera(p_stValue->uParam.lValue) == 0 ? 0 : (CAM_fn_hGetActiveCamera(p_stValue->uParam.lValue)->ulTypeOfLinkedObject != 2 ? 0 : CAM_fn_hGetActiveCamera(p_stValue->uParam.lValue)->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
        return p_stTree;
    case eFct_Cam_GetMainCamera:
        p_stValue->uParam.p_stEngObjValue = CAM_fn_hGetActiveCamera(0) == 0 ? 0 : (CAM_fn_hGetActiveCamera(0)->ulTypeOfLinkedObject != 2 ? 0 : CAM_fn_hGetActiveCamera(0)->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x27, 0);
        return p_stTree;
    }
}

/* 0x005013C0 */
tdstNodeInterpret *__cdecl CAM_fn_p_stComputeTargetWithTgtPerso(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree-1);
    HIE_tdstSuperObject *hCamera;
    MS_tdxHandleToCineinfo hCineInfo;
    CAM_tdstUpdateCamera stStruct;
    unsigned short       uwMemoFlags;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hCineInfo = (MS_tdxHandleToCineinfo)M_GetMSHandle(hCamera, Cineinfo);

    CAM_fn_vSetCineinfoWorkFromCurrent(hCineInfo);
    CAM_fn_vInitCameraStructure(hCamera, &stStruct);

    if (stStruct.hCineinfoCurrent->hSuperObjectTargeted == NULL)
    {

        M_Full_GetSetParam_p_stVertex(p_stValue, NULL);
        return p_stTree;
    }

    uwMemoFlags = stStruct.hCineinfoWork->uwIAFlags;
    stStruct.hCineinfoWork->uwIAFlags |= C_IAFlags_NoDynamicTarget;
    stStruct.hCineinfoWork->uwIAFlags &= ~C_IAFlags_TargetIsAlreadyComputed;

    CAM_fn_vComputeReferencePoint(&stStruct);
    CAM_fn_vComputeTarget(&stStruct);

    stStruct.hCineinfoWork->uwIAFlags = uwMemoFlags;

    M_Full_GetSetParam_p_stVertex(p_stValue,&stStruct.stCptPos.stTarget);
    return p_stTree;
}

/* 0x005014C0 */
tdstNodeInterpret *__cdecl CAM_fn_p_stComputeCurrentTarget(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    HIE_tdstSuperObject    *hCamera;
    MS_tdxHandleToCineinfo  hCineInfo;
    MS_tdxHandleToDynam     h_Dynam;
    DNM_tdstParsingDatas   *p_stParsingDatas;
    enum tdeFuncId_         eFuncId = M_eFuncIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);

    hCineInfo = M_GetMSHandle(hCamera, Cineinfo);
    if ((h_Dynam = M_GetMSHandle(hCamera, Dynam)) == NULL)
        return (p_stTree);
    if ((p_stParsingDatas = fn_p_stDynamGetParsingDatas(h_Dynam)) == NULL)
        return (p_stTree);

    M_Full_GetSetParam_p_stVertex(p_stValue, DNM_M_p_stCPDGetTarget(p_stParsingDatas));

    return (p_stTree);
}

extern char cCanTestStatic;

/* 0x00501520 */
tdstNodeInterpret *__cdecl CAM_fn_p_stGetBestPos(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    HIE_tdstSuperObject    *hCamera;
    struct tdstCineinfo_   *hCineinfo;
    enum tdeFuncId_         eFuncId = M_eFuncIdInterpret(p_stTree-1);
    MTH3D_tdstVector        stVec;
    CAM_tdstUpdateCamera    stStruct;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);

    hCineinfo = M_GetMSHandle(hCamera, Cineinfo);

    if (!hCineinfo->bCanDoBestPos)
    {

        M_Full_GetSetParam_p_stVertex(p_stValue, POS_fn_p_stGetTranslationVector(hCamera->hGlobalMatrix));

        return(p_stTree);
    }

    CAM_fn_vSetCineinfoWorkFromCurrent(hCineinfo);
    CAM_fn_vInitCameraStructure(hCamera, &stStruct);

    cRefAxisIsAlreadyComputed = stStruct.hCineinfoWork->uwIAFlags & C_IAFlags_RefAxisIsAlreadyComputed ? 1 : 0;
    cNoDynChangeTheta = stStruct.hCineinfoWork->uwIAFlags & C_IAFlags_NoDynChangeTheta ? 1 : 0;
    cCanTestStatic = 1;

    CAM_fn_vComputeReferencePoint(&stStruct);
    CAM_fn_vComputeTarget(&stStruct);
    CAM_fn_vComputeRealWantedPos(&stStruct);
    CAM_fn_vComputeMovePosWithDynTheta(&stStruct);

    if(stStruct.hCineinfoCurrent->hSuperObjectTargeted == NULL)
        return(p_stTree);

    CAM_fn_vForceFailureVisibility(&stStruct);
    if(stStruct.hCineinfo->eState == CAM_e_State_FailureVisibility)
    {
        MTH3D_M_vCopyVector(&stVec, &stStruct.hCineinfo->stLastFailedWanted);
        hCineinfo->bCanDoBestPos = FALSE;
    }
    else
    {
        MTH3D_M_vNullVector(&stVec);
    }
    stStruct.hCineinfo->eState = CAM_e_State_GoToOptimal;

    M_Full_GetSetParam_p_stVertex(p_stValue, &stVec);

    return(p_stTree);
}

extern void CAM_fn_vSetMirrorFlag(struct tdstCineinfo_* _hCineinfo, unsigned char _bFlag);
extern unsigned char CAM_fn_bGetMirrorFlag(struct tdstCineinfo_* _hCineinfo);

tdstNodeInterpret* CAM_fn_p_stGetSetMirrorFlag(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    unsigned char bValue;
    struct tdstCineinfo_* hCineinfo;
    HIE_tdstSuperObject* hCamera;

    eFuncId = (p_stTree - 1)->uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);

    hCineinfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    switch (eFuncId)
    {
    case eFunc_Cam_SetMirrorFlag:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        bValue = p_stValue->uParam.ucValue;
        CAM_fn_vSetMirrorFlag(hCineinfo, bValue);
        p_stValue->eType = E_vt_Integer; p_stValue->uParam.lValue = (long)bValue;

        p_stValue->uParam.ucValue = bValue; return p_stTree;

    case eFunc_Cam_GetMirrorFlag:
        bValue = CAM_fn_bGetMirrorFlag(hCineinfo);
        p_stValue->uParam.lValue = (long)bValue; p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }

    return p_stTree;
}

extern unsigned char CAM_fn_ucGetTransparencyFlag(struct tdstCineinfo_* _hCineinfo);

tdstNodeInterpret* CAM_fn_p_stGetSetTransparencyFlag(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    long lValue;
    struct tdstCineinfo_* hCineinfo;
    HIE_tdstSuperObject* hCamera;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hCineinfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    lValue = CAM_fn_ucGetTransparencyFlag(hCineinfo);
    p_stValue->uParam.lValue = lValue; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

extern void FUN_00424DD0(void* p_stCamera, long lNbPoints, GLI_tdstAligned3DVector* a_stSource, GLI_tdstAligned3DVector* a_stDest);
extern void FUN_00424ED0(long lNbPoints, MTH3D_tdstVector* a_stSource, GLI_tdstAligned3DVector* a_stDest, MAT_tdstTransformation* p_stMatrix);

void fn_vGetViewportCoordinates(MTH3D_tdstVector* pDestination2D, MTH3D_tdstVector* pWorldPoint, GLD_tdstViewportAttributes* _p_stViewport)
{
    GLI_tdstAligned3DVector stRotated;
    GLI_tdstAligned3DVector stProjected;
    struct GLI_tdstCamera_* p_stCamera;
    float xRatioX;
    float xRatioY;

    p_stCamera = ((GLI_tdstSpecificAttributesFor3D*)_p_stViewport->p_vSpecificToXD)->p_stCam;
    FUN_00424ED0(1, pWorldPoint, &stRotated, &p_stCamera->stMatrix);
    FUN_00424DD0(p_stCamera, 1, &stRotated, &stProjected);
    if (_p_stViewport->dwHeightInPercent != 0 && _p_stViewport->dwWidthInPercent != 0)
    {
        xRatioY = (float)(_p_stViewport->dwHeightInPercent / _p_stViewport->dwWidthInPercent);
        xRatioX = 1.0f / xRatioY;
        if (xRatioY < 1.0f)
            xRatioY = 1.0f;
        if (xRatioX < 1.0f)
            xRatioX = 1.0f;
    }
    else
    {
        xRatioY = 1.0f;
        xRatioX = 1.0f;
    }
    pDestination2D->xX = (stProjected.xX - _p_stViewport->dwLeftInPixForClip) / _p_stViewport->dwWidth * xRatioX * 100.0f;
    pDestination2D->xY = (stProjected.xY - _p_stViewport->dwTopInPixForClip) / _p_stViewport->dwHeight * xRatioY * 100.0f;
    pDestination2D->xZ = stProjected.xZ;
}

tdstNodeInterpret* CAM_fn_p_GetViewportCoordinates(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    GLD_tdstViewportAttributes* _p_stViewport;
    MTH3D_tdstVector vWorldPoint;
    MTH3D_tdstVector st2DVertex;
    struct tdstCineinfo_* hCineInfo;
    HIE_tdstSuperObject* hCamera;
    tdstGetSetParam stValue;
    tdeFuncId eFuncId;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    _p_stViewport = &g_stEngineStructure.a_stViewportAttr[hCineInfo->hCurrent->eTypeOfViewport];
    vWorldPoint.xX = stValue.uParam.stVectorValue.xX;
    vWorldPoint.xY = stValue.uParam.stVectorValue.xY;
    vWorldPoint.xZ = stValue.uParam.stVectorValue.xZ;
    fn_vGetViewportCoordinates(&st2DVertex, &vWorldPoint, _p_stViewport);
    MTH3D_M_vCopyVector(&p_stValue->uParam.stVectorValue, &st2DVertex); p_stValue->eType = E_vt_Vector;
    return p_stTree;
}
