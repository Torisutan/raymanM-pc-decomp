#include "CPA_std.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "AI/GSParam.h"
#include "COL/CollObj.h"
#include "AI/Intell.h"
#include "AI/ConvFunc.h"
#include "AI/AIMacros.h"
#include "AI/AITools.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/3dData.h"
#include "GAM/STRUCTUR/Objects.h"
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "mec/dnmdynam.h"
#include "ai/ai_struc.h"
#include "SCT/SectExt.h"
#include "COL/Inters.h"
#include "SCT/Sector.h"
#include "GMT/GmtProto.h"

tdstNodeInterpret* fn_p_stGetPersoSighting(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    HIE_tdstSuperObject* hNewSuperObjPerso;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    MAT_fn_vGetRotationVectorBaseJ(hNewSuperObjPerso->hGlobalMatrix, &p_stValue->uParam.stVectorValue);
    MTH3D_M_vNegVector(&p_stValue->uParam.stVectorValue, &p_stValue->uParam.stVectorValue);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

tdstNodeInterpret* fn_p_GetCollidedSPO(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    DNM_tdstReport* p_stDynamReport;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    HIE_tdstSuperObject* p_CollidedSPO;
    tdeFuncId eValue;
    p_CollidedSPO = NULL;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFunc_GetSPO_GetCollidedSPO), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam == NULL) {
        return p_stTree;
    }
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport != NULL) {
        eValue = p_stTree[-1].uId.eFuncId;
        switch (eValue) {
        case eFunc_GetSPO_GetCollidedSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 1) == 1) {
                p_CollidedSPO = p_stDynamReport->m_stGround.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedWallSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 4) == 4) {
                p_CollidedSPO = p_stDynamReport->m_stWall.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedCeilingSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 16) == 16) {
                p_CollidedSPO = p_stDynamReport->m_stCeil.mp_stSupObj;
            }
            break;
        default:
            break;
        }
    }
    p_stValue->uParam.lValue = p_CollidedSPO;
    p_stValue->eType = (tdeVariableType)30;
    return p_stTree;
}

tdstNodeInterpret* fn_p_stGetDriversAvailable(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.lValue = 0; p_stValue->eType = (tdeVariableType)6;
    return p_stTree;
}

tdstNodeInterpret* fn_p_stGetNbLanguages(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.lValue = g_stEngineStructure.ucNbLanguages; p_stValue->eType = (tdeVariableType)6;
    return p_stTree;
}

tdstNodeInterpret* fn_p_stGetVideoOptions(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.lValue = 1;
    p_stValue->eType = (tdeVariableType)6;
    return p_stTree;
}

tdstNodeInterpret* fn_p_stGetCurrentFrame(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    HIE_tdstSuperObject* hPerso;
    tdeFuncId eFuncId;
    tdst3dData* h3dData;
    unsigned int ulValue;
    ulValue = 0;
    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    h3dData = hPerso->hLinkedObject.p_stCharacter->h_3dData;
    if (h3dData != NULL) {
        switch (eFuncId) {
        case eFunc_GetCurrentFrame:
            ulValue = (unsigned short)MTH_M_xRealToLong(h3dData->xCurrentFrame);
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
            break;
        }
    }
    p_stValue->uParam.lValue = ulValue; p_stValue->eType = (tdeVariableType)6;
    return p_stTree;
}

tdstNodeInterpret* fn_p_stComputeNot(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdstGetSetParam stParam1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stValue->uParam.lValue = ~stParam1.uParam.lValue;
    p_stValue->eType = (tdeVariableType)7;
    return p_stTree;
}
