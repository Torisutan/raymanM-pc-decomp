#define D_MSPrtSrc_StructureDefine
#define D_MSPrtSrc_VariableDefine
#include "SAI/SAI.h"
#include "GAM.h"
#include "ERM/CpaError.h"
#include "GAM/effect.h"
#include "POS.h"
#include "SPO.h"

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH2D.h"
#include "GEO.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"
#include "GAM/Actions/MSPrtSrc.h"
#include "GAM/Actions/Specif/PC_MSPrtSrc.h"
#include "GAM/Actions/SectInfo.h"

extern ACP_tdxBool  fn_bIsInFix(struct tdstEngineObject_ *p_stObject);

#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

#define C_PrtSrc_SAIInitFlags (SAI_eInitWhenPlayerDead|SAI_eInitWhenReinitTheMap|SAI_eInitWhenMapLoaded)

#include "GAM/ZeMem.h"
#include "GAM/InitEnum.h"

#include "PRT/PrtMeca.h"

/* 0x00443C70 */
void __cdecl fn_vMSPrtSrcAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSPrtSrc != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_MSPrtSrc = fn_h_MSPrtSrcRealAlloc();
    fn_vMSPrtSrcInitValueSAI(p_stObject->h_MSPrtSrc);
}

/* 0x00443D20 */
void __cdecl fn_vMSPrtSrcFree(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSPrtSrc==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    fn_vMSPrtSrcFreeInitValueSAI(p_stObject->h_MSPrtSrc);
    M_GameFreeInHLM(p_stObject->h_MSPrtSrc);
}

/* 0x00443E30 */
void __cdecl fn_vMSPrtSrcDesinit(struct tdstEngineObject_ *p_stObject, int eObjectInit)
{
    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_MSPrtSrc==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch (eObjectInit)
    {
    case OTI_ReinitTheMap:
        break;
    case OTI_MapLoaded:
        break;
    case OTI_PlayerDead:
        break;
    default:
        break;
    }
}

/* 0x00443EA0 */
void __cdecl fn_vMSPrtSrcCopyClone(struct tdstEngineObject_ * _p_stObjectDest, struct tdstEngineObject_ * _p_stObjectSrc)
{
    memcpy(_p_stObjectDest->h_MSPrtSrc, _p_stObjectSrc->h_MSPrtSrc, fn_ulMSPrtSrcSizeOf());
}

unsigned char __cdecl fn_bIsGeneratorActiveInThisEnvironment(HIE_tdstSuperObject *_hCharacterSource, tdstParticleGenerator *_p_stGenerator);

#include "PRT/PrtSrc.h"
