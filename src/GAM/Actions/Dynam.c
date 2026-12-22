#include <stddef.h>
#include <string.h>

#include "MEC.h"
#include "SPO.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"
#include "GAM/InitEnum.h"

#define DNM_C_xCloneComplexBytes   0x338
#define DNM_C_xCloneAdvancedBytes  0x1DC
#define DNM_C_xCloneBaseBytes      0x154
#define DNM_C_xCloneReportBytes    sizeof(DNM_tdstReport)

#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "TMP/Tmp_Ext.h"

#include "MEC/dnmdynam.h"

#include "GAM.h"
#include "MEC/dnmdynam.h"

/* 0x00445140 */
void __cdecl fn_vDynamAlloc(struct tdstEngineObject_ *p_stObject)
{

    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Dynam != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_Dynam = fn_h_DynamRealAlloc();

	fn_v_DynamicAlloc ( p_stObject->h_Dynam, eDynamicSizeBase, FALSE, (ACP_tdxBool)fn_ucIsAnAlwaysObject(p_stObject)  );
}

/* 0x00445410 */
void __cdecl fn_vDynamInit(struct tdstEngineObject_ *p_stObject, tdeObjectTreeInit eObjIniType)
{

    if (eObjIniType >= 0 && eObjIniType <= 4)
    {
        DNM_fn_vInitBaseMechanic(((MS_tdxHandleToDynam)p_stObject->h_Dynam)->p_stDynamics);
        memset(((MS_tdxHandleToDynam)p_stObject->h_Dynam)->p_stParsingDatas, 0, 7 * 4);
    }
}

/* 0x00445450 */
void __cdecl fn_vDynamDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject==NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_Dynam==NULL)
        M_GameFatalError(E_uwGameMiniStructNull);

    switch(eObjectInit)
    {
    case OTI_ReinitTheMap:
        break;
    case OTI_MapLoaded:

        if (DNM_M_bDynamicsIsAlways(p_stObject->h_Dynam->p_stDynamics))
            fn_v_DynamicFree( p_stObject->h_Dynam );
        break;
    case OTI_AlwaysCreated:
    case OTI_PlayerDead:
        break;
    default:
        break;
    }
}

/* 0x004454D0 */
void __cdecl fn_vDynamCopyClone(struct tdstEngineObject_ *_p_stObjectDest,
                                    struct tdstEngineObject_ *_p_stObjectSrc)
{
    MS_tdxHandleToDynam hDest, hSrc;
    DNM_tdstDynamics *p_stSrcDynamic, *p_stDestDynamic;
    eDynamicSize eSize;
    unsigned char bAlloc = 1;
    unsigned char bAlways;

    hDest = _p_stObjectDest->h_Dynam;
    hSrc  = _p_stObjectSrc->h_Dynam;
    p_stSrcDynamic  = hSrc ->p_stDynamics;
    p_stDestDynamic = hDest->p_stDynamics;
    if (!p_stSrcDynamic) return;

	bAlways = (ACP_tdxBool) fn_ucIsAnAlwaysObject (_p_stObjectDest);

    if (DNM_M_bDynamicsIsComplexSize(p_stSrcDynamic))
        eSize = eDynamicSizeComplex;
    else if (DNM_M_bDynamicsIsAdvancedSize(p_stSrcDynamic))
        eSize = eDynamicSizeAdvanced;
    else
        eSize = eDynamicSizeBase;

    if (p_stDestDynamic) {

        switch (eSize) {
        case eDynamicSizeComplex:
            bAlloc = (unsigned char)!DNM_M_bDynamicsIsComplexSize(p_stDestDynamic);
            break;
        case eDynamicSizeAdvanced:
            bAlloc = (unsigned char)!DNM_M_bDynamicsIsAdvancedSize(p_stDestDynamic);
            break;
        case eDynamicSizeBase:
            bAlloc = (unsigned char)!DNM_M_bDynamicsIsBaseSize(p_stDestDynamic);
            break;
        }

        if (DNM_M_bDynamicsIsCollisionReport(p_stSrcDynamic) !=
            DNM_M_bDynamicsIsCollisionReport(p_stDestDynamic))
            bAlloc = 1;

		if (bAlloc) fn_v_DynamicFree (hDest);
    }

    if (bAlloc)
        fn_v_DynamicAlloc(hDest, (int)eSize,
            (unsigned char)DNM_M_bDynamicsIsCollisionReport(p_stSrcDynamic),
            bAlways);

    DNM_fn_vDynamicsCopyClone(hDest->p_stDynamics, hSrc->p_stDynamics);
    memcpy(hDest->p_stParsingDatas, hSrc->p_stParsingDatas,
           sizeof(DNM_tdstParsingDatas));
    hDest->eUsedMechanics = hSrc->eUsedMechanics;

    DNM_M_vDynamicsSetAlways(hDest->p_stDynamics, bAlways);
}

/* 0x004455E0 */
DNM_tdstDynamics * __cdecl fn_p_stDynamGetDynamicsSO(HIE_tdstSuperObject *hSupObj)
{
    struct tdstEngineObject_ *h_Object;
    MS_tdxHandleToDynam h_Dynam;
    DNM_tdstDynamics *p_stDynamics = NULL;

    h_Object = HIE_fn_hGetSuperObjectObject(hSupObj);
    if (h_Object)
    {

        h_Dynam = h_Object->h_Dynam;
        if (h_Dynam)
            p_stDynamics = (DNM_tdstDynamics *)DNM_fn_p_stDynamGetDynamics(h_Dynam);
    }

    return p_stDynamics;
}
