#include "AI/AI_types.h"
#include "AI/ProtCond.h"
#include "AI/StrIntel.h"
#include "AI/AI_Struc.h"
#include "AI/EnumType.h"
#include "AI/AI_globals.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/Caps.h"
#include "GMT/GMT_types.h"
#include "AI/List.h"
#include "GAM/GameEng.h"
#include "GAM/Always.h"
#include "GAM/STRUCTUR/State.h"
#include "MOR/MOR.h"
#include "IPT/IPT.h"
#include "GAM/Actions/MSMag.h"
#include "MEC/MECTools.h"
#include "AI/EnumCond.h"
#include "AI/AITools.h"
#include "MEC/DNMSurSt.h"
#include "AI/GSParam.h"
#include "GAM/ZdxStuff.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "AI/AI_Erm.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "SCT/SectExt.h"
#include "DNM/DNM_types.h"
#include "GAM/PlayAnim.h"
#include "AI/WPWayPt.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/3dData.h"
#include "SND/sound3D.h"
#include "MEC/dnmcame.h"

/* 0x00502690 */
ACP_tdxBool __cdecl fn_bTestTypeOfGameMaterial(GMT_tdxHandleToGameMaterial hGameMat,
                                               GMT_tdxMask xTestMask)
{
    GMT_tdxHandleToCollideMaterial hCollMat;
    GMT_tdxMask                    xCollMask;

    if (!GMT_fn_b_ulIsValid(hGameMat))
        return FALSE;
    hCollMat = GMT_fn_hGetCollideMaterial(hGameMat);
    if (hCollMat == (GMT_tdxHandleToCollideMaterial)GMT_C_InvalidCollideMaterial)
        return FALSE;
    xCollMask = GMT_fn_hGetCollideMaterialIdentifier(hCollMat);
    return ((xCollMask & xTestMask) == xTestMask);
}

/* 0x005026E0 */
ACP_tdxBool __cdecl fn_bIsTypeOfGMT(HIE_tdstSuperObject *p_SuperObjPerso, GMT_tdxMask xTestMask)
{
    DNM_tdstReport *p_stDynamReport;

    p_stDynamReport = fn_pstGetDNMReport(p_SuperObjPerso);
    if (p_stDynamReport == NULL)
        return FALSE;
    return fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetGround(p_stDynamReport)), xTestMask);
}
