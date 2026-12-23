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
