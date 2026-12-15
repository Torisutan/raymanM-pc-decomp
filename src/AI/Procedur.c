#include "AI/AI_types.h"
#include "GAM/GameEng.h"
#include "AI/StrIntel.h"
#include "AI/EnumType.h"
#include "GMT/GMT_types.h"
#include "GAM/Actions/CollSet.h"
#include "ERM/CpaError.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "MMG/MMG_globals.h"
#include "AI/AI_globals.h"
#include "AI/GSParam.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ToolCam.h"
#include "AI/CAM_Tool.h"
#include "GAM/TYPECAM.H"
#include "HIE/HIE_types.h"
#include "GAM/Actions/MSMag.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MSPrtSrc.h"
#include "GAM/effect.h"
#include "GAM/Actions/MSSound.h"
#include "SND/sndtype.h"
#include "SND/sndreal.h"
#include "GAM/HitPts.h"
#include "GAM/Caps.h"
#include "GLI/Camera.h"
#include "GLI/light.h"
#include "GLI/GLI_globals.h"
#include "GAM/GAM_globals.h"
#include "MEC/MECPfm.h"
#include "AI/WPgraphe.h"
#include "GAM/Actions/MSlight.h"
#include "AI/CAM_Tool.h"
#include "GEO/GeoObj.h"
#include "MEC/MEC.h"
#include "MEC/DNMSurSt.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"
#include "SCT/Sector.h"
#include "MTH/MTH_xNeg.h"
#include "AI/ActTable.h"
#include "AI/Intell.h"
#include "MEC/MecBase.h"
#include "GAM/Clock.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Def.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/PlayAnim/Anim.h"
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieDef.h"
#include "GAM/Actions/3dData.h"
#include "AI/AITools.h"
#include "PRT/PRT_types.h"
#include "AI/CFast.h"
#include "MGT/MGTProto.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"

/* 0x004C7340 */
tdstNodeInterpret *__cdecl fn_p_stSetHitPoints(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	AI_tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
	fn_vSetHitPoints(p_stObject,ucValue);
	return p_stTree;
}

/* 0x004C73A0 */
tdstNodeInterpret *__cdecl fn_p_stAddHitPoints(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	AI_tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
	fn_vAddHitPoints(p_stObject,ucValue);

	return p_stTree;
}

/* 0x004C7400 */
tdstNodeInterpret *__cdecl fn_p_stAddHitPointsMax(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	AI_tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);

	fn_vAddHitPointsMax(p_stObject,ucValue);

	return p_stTree;
}

/* 0x004C7520 */
tdstNodeInterpret *__cdecl fn_p_stSubHitPoints(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	AI_tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
	(void) fn_ucSubHitPoints(p_stObject,ucValue);

	return p_stTree;
}

/* 0x004C7580 */
tdstNodeInterpret *__cdecl fn_p_stSetHitPointsMax(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	AI_tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
	fn_vSetHitPointsMax(p_stObject,ucValue);
	return p_stTree;
}

/* 0x004C75E0 */
tdstNodeInterpret *__cdecl fn_p_stSubHitPointsMax(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	AI_tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);

	(void) fn_ucSubHitPointsMax(p_stObject,ucValue);

	return p_stTree;
}
