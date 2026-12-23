#include "CPA_std.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "AI/GSParam.h"
#include "MTH/MTH3D.h"
#include "AI/Intell.h"
#include "GAM/ChanList.h"
#include "PCS/PCS_Str.h"
#include "COL/CollObj.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/3dData.h"
#include "PO/POProto.h"
#include "PCS/PCS_Prt.h"
#include "AI/WPgraphe.h"
#include "AI/WPWayPt.h"
#include "AI/AIMacros.h"
#include "GAM/Actions/MSWay.h"
#include "AI/ConvFunc.h"
#include "GAM/Caps.h"
#include "POS/PosPubSt.h"
#include "AI/EnumFunc.h"
#include "AI/VarType.h"
#include "AI/AITools.h"
#include "AI/FuncRay2.h"
#include "GAM/TextFrmt.h"
#include "MEC/dnmdynam.h"

extern float g_DistanceActMin;
extern float g_DistanceActMax;

extern HIE_tdstSuperObject* g_hCharacterMaskedForResearch;

void fn_vInitDistanceAct(void)
{
    g_DistanceActMin = 0.0f;
    g_DistanceActMax = 0.0f;
}

void fn_vSetDistanceActMin(float xDistACT)
{
    g_DistanceActMin = xDistACT;
}

void fn_vSetDistanceActMax(float xDistACT)
{
    g_DistanceActMax = xDistACT;
}

void fn_vInitRecherchePerso(void)
{
    g_hCharacterMaskedForResearch = NULL;
}

void fn_vSetCharacterMaskedForResearch(HIE_tdstSuperObject* hCharacter)
{
    g_hCharacterMaskedForResearch = hCharacter;
}

extern void MAT_M_vSetTranslation(MAT_tdstTransformation* h, MTH3D_tdstVector* v);
extern HIE_tdstSuperObject* fn_hGetNearestActorInSectorWithAnyCustombit(HIE_tdstSuperObject* _hMe, HIE_tdstSuperObject* _hSector, unsigned int _ulFilterCustomBits, tdeFuncId _eFuncId);

tdstNodeInterpret* fn_p_stCINEGetGenerateEvent(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    int lLastEvent;
    char* p_szString;
    tdstGetSetParam stParam;
    CINE_tdstCine* hCine;
    eFuncId = *((tdeFuncId*)p_stTree - 2);
    if (eFuncId == eFunc_CINEGetGenerateEvent) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        hCine = CINE_fn_pFindCine(p_szString);
        if (hCine != NULL) {
            lLastEvent = hCine->lGenerateEvent;
            hCine->lGenerateEvent = 0;
        } else
            lLastEvent = 0;
        p_stValue->uParam.lValue = lLastEvent; p_stValue->eType = (tdeVariableType)6;
        return p_stTree;
    } else {
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
    }
    return p_stTree;
}
