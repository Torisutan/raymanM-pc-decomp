#include "COL/COL.h"
#include <string.h>
#include "MMG/Specif/PC_Stub.h"
#include "MMG/Specif/PC_SNAReloc.h"
#include "AI.h"
#include "AI/Specif/PC_Procedur.h"
#include "AI/Action.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/DsgMem.h"
#include "GAM.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/StdGame.h"
#include "acp_opfi.h"
#include "GLI/Specif/PC_Globals.h"
#include "AI/ProtVar.h"
#include "GAM/GameEng.h"
#include "AI/StrIntel.h"
#include "AI/EnumType.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GAM/Actions/CollSet.h"
#include "ERM/CpaError.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "AI/DataRay2.h"
#include "AI/Procedur.h"
#include "AI/GSParam.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ToolCam.h"
#include "AI/CAM_Tool.h"
#include "GAM/TYPECAM.H"
#include "SPO.h"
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
#include "GAM/Micros.h"
#include "MEC/MECPfm.h"
#include "AI/WPgraphe.h"
#include "GAM/Actions/MSlight.h"
#include "AI/CAM_Tool.h"
#include "GEO/GeoObj.h"
#include "MEC/DNMSurSt.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "MTH/MTH_flt.h"
#include "AI/ActTable.h"
#include "AI/Intell.h"
#include "MEC/MecBase.h"
#include "GAM/Clock.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Def.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/PlayAnim/Anim.h"
#include "GAM/MainChar.h"
#include "GAM/Family.h"
#include "GAM/Actions/Brain.h"
#include "FIL/Specif/PC_File.h"
#include <windows.h>
#include <shellapi.h>
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieDef.h"
#include "GAM/Actions/3dData.h"
#include "AI/AITools.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH2D.h"
#include "GEO.h"
#include "POS.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"
#include "AI/CFast.h"
#include "MGT/MGTProto.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"
#include "GLI/watrplan.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "MEC.h"
#include "GAM/Objinit.h"
#include "GAM/ia_dnm.h"
#include "GAM/ObjsTbls.h"
#include "GAM/ChanList.h"
#include "GAM/Actions/3dData.h"
#include "AI/ActConst.h"
#include "AI/DsgMem.h"
#include "GLI/Material.h"
#include "AGO/AGO_pub.h"
#include "GAM/GamOpt.h"
#include "AI/GSParam.h"
#include "SND/sound3D.h"
#include "GAM/Basic.h"
#include "GAM/Actions/SectInfo.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Element.h"
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "GAM/PlayAnim.h"
#include "AI/CAM_Base.h"
#include "HIE/HieSpObj.h"
#include "RAY/Specif/PC_Light.h"
#include "SPO/HieExt.h"
#include "GAM/TextFrmt.h"
#include "MOR/MOR.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/InitRast.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/dnmdynam.h"
#include "GAM/Micros.h"
#include "SND/sndldbin.h"
#include "SND/Specif/PC_Sndldbin.h"
#include "MTH/MTH_Real.h"
#include "GAM/Specif/PC_SaveSlot.h"
#include "GLI/Memory.h"

extern void HIE_fn_vUpdateGlobalMatrix(HIE_tdstSuperObject* hSO);
extern void MAT_fn_vGetRotationVectorBaseI(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stVecI);
extern void MAT_fn_vGetRotationVectors(MAT_tdstTransformation* _hMatrix, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK);

extern void FUN_005238a0(MAT_tdstTransformation* _hMatrix, MTH3D_tdstVector* _p_stVector);

void FUN_00506420(MTH3D_tdstVector* p_stVector, HIE_tdstSuperObject* p_SuperObjPerso)
{
    FUN_005238a0(p_SuperObjPerso->hGlobalMatrix, p_stVector);
    MTH3D_M_vNegVector(p_stVector, p_stVector);
}

void fn_GetPersoNegativeSighting(MTH3D_tdstVector* p_stDest, HIE_tdstSuperObject* hSuperObjPerso)
{
    MAT_fn_vGetRotationVectorBaseJ(hSuperObjPerso->hGlobalMatrix, p_stDest);
}

void fn_GetPersoHorizon(MTH3D_tdstVector* p_stDest, HIE_tdstSuperObject* hSuperObjPerso)
{
    HIE_fn_vUpdateGlobalMatrix(hSuperObjPerso);
    MAT_fn_vGetRotationVectorBaseI(hSuperObjPerso->hGlobalMatrix, p_stDest);
}

void fn_GetPersoBanking(MTH3D_tdstVector* p_stDest, HIE_tdstSuperObject* hSuperObjPerso)
{
    struct tdstDynam_* h_Dynam;
    DNM_tdstDynamics* p_stDynamic;
    MAT_tdstTransformation* hGlobalMatrix;
    MTH3D_tdstVector stV1;
    MTH3D_tdstVector stV2;

    HIE_fn_vUpdateGlobalMatrix(hSuperObjPerso);
    hGlobalMatrix = hSuperObjPerso->hGlobalMatrix;

    h_Dynam = hSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam)
    {
        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic && ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 8) ? 1 : 0))
        {
            p_stDest->xX = 0.0f; p_stDest->xY = 0.0f; p_stDest->xZ = 1.0f;
        }
        else
        {
            p_stDest->xX = 0.0f; p_stDest->xY = 0.0f; p_stDest->xZ = 0.0f;
        }
    }

    MAT_fn_vGetRotationVectors(hGlobalMatrix, &stV1, &stV2, p_stDest);
}

int fn_bCollideWithGround(HIE_tdstSuperObject* hPerso)
{
    DNM_tdstReport* p_stDynamReport;
    p_stDynamReport = fn_pstGetDNMReport(hPerso);
    if (p_stDynamReport == 0) {
        return 0;
    }
    return (p_stDynamReport->m_ulCurrSurfaceState & 1) == 1;
}
