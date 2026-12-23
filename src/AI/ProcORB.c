#undef _DLL
#include "COL/COL.h"
#include "AI.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/StrIntel.h"
#include "AI/GSParam.h"
#include "GAM.h"
#include "GAM/Always.h"
#include "GAM/Objinit.h"
#include "SPO.h"

#define M_ORB_lNumber(stValue) ((stValue).eType == 8 ? (long)(stValue).uParam.xValue : (stValue).uParam.lValue)

extern char *__cdecl fn_szGetStringFromTextOrStringParam(tdstGetSetParam *p_stValue);

HIE_tdxHandleToSuperObject FUN_004F2A80(HIE_tdxHandleToSuperObject hPerso, struct tdstEngineObject_ *p_stModel);
void FUN_004F21B0(void);

extern HIE_tdxHandleToSuperObject FUN_005501E0(void);
extern void FUN_0054F7D0(void);
extern void FUN_0054F800(void);
extern void FUN_00550D10(long l1, long l2, long l3, long l4, long l5);
extern void FUN_00550D60(long l1, long l2, long l3, long l4, long l5, long l6);
extern void FUN_0054F820(long lPage, long l2);
extern void FUN_0054F840(long lIndex);
extern void FUN_0054F860(long lIndex);
extern void FUN_0054F880(long lIndex);
extern void FUN_0054FAB0(long lIndex);
extern void FUN_0054FAD0(long lIndex);
extern void FUN_0054FB70(long lIndex);
extern void FUN_0054FB90(long lIndex);
extern void FUN_0054FC70(long lIndex);
extern void FUN_0054FC90(long lIndex);
extern long FUN_0054FD70(long lIndex);
extern void FUN_0054FD90(long lIndex);
extern void FUN_0054F8A0(long lIndex);
extern void FUN_0054F8C0(long lIndex);
extern void FUN_0054F8E0(long lIndex);
extern void FUN_0054F900(long lIndex);
extern void FUN_0054F920(long lIndex);
extern void FUN_0054F940(long lIndex);
extern void FUN_0054FEB0(char *szText, long l2, long l3, long l4, long l5);
extern void FUN_005500E0(char *szText, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB);
extern void FUN_00550400(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD);
extern void FUN_0054FF00(long l1, float x2);
extern void FUN_0054FF20(char *szText, HIE_tdxHandleToSuperObject hSuperObject, long l3);
extern void FUN_0054FFA0(long l1, char *szText1, char *szText2, long l4, long l5, long l6, long l7, float x8);
extern void FUN_00550050(char *szText1, char *szText2, long l3, float x4, long l5);
extern void FUN_005500A0(long l1, long l2, float x3, float x4);
extern void FUN_00550210(void);
extern void FUN_00550C10(long l1, long l2, unsigned char uc3);
extern void FUN_0054FE70(unsigned char ucFlag);
extern void FUN_0054FE90(unsigned char ucFlag);
extern void FUN_0054FB20(unsigned char ucFlag);
extern void FUN_0054FB40(unsigned char ucFlag);
extern long FUN_0054FD50(void);
extern void FUN_0054FCB0(void);
extern void FUN_0054FCD0(void);
extern void FUN_00550DC0(HIE_tdxHandleToSuperObject hSuperObject);

tdstNodeInterpret *FUN_004F21E0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_Init)
    {
        FUN_0054F7D0();
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2200(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_Destroy)
    {
        FUN_0054F800();
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2350(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    long lPage;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_AddPage)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        lPage = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054F820(lPage, M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F23E0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_RemovePage)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054F840(M_ORB_lNumber(stValue));
        FUN_004F21B0();
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2440(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_AddWindow)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054F860(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F24A0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_RemoveWindow)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054F880(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2500(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Page_AddOrbit)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FAB0(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2560(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_RemoveOrbit)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FAD0(M_ORB_lNumber(stValue));
        FUN_004F21B0();
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F25C0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Orbit_AddDisc)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FB70(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2620(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_RemoveDisc)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FB90(M_ORB_lNumber(stValue));
        FUN_004F21B0();
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2680(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Disc_AddButtonSet)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FC70(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F26E0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_RemoveButtonSet)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FC90(M_ORB_lNumber(stValue));
        FUN_004F21B0();
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2740(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_ButtonSet_AddButton)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FD70(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F27A0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_RemoveButton)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FD90(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2800(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    tdeProcedureId eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    long lIndex;

    p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
    lIndex = M_ORB_lNumber(stValue);
    if (eProcedureId == eProc_ORB_Menu_SetCurrentPage)
        FUN_0054F8A0(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentWindow)
        FUN_0054F8C0(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentOrbit)
        FUN_0054F8E0(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentDisc)
        FUN_0054F900(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentButtonSet)
        FUN_0054F920(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentButton)
        FUN_0054F940(lIndex);
    return p_stTree;
}

tdstNodeInterpret *FUN_004F28D0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    char *szText;
    long l2, l3, l4, l5;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Page_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l2 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l5 = stValue.uParam.lValue;
        FUN_0054FEB0(szText, l2, l3, l4, l5);
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2970(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    char *szText;
    MTH3D_tdstVector stA, stB;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Window_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stA = stValue.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stB = stValue.uParam.stVectorValue;
        FUN_005500E0(szText, &stA, &stB);
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2F60(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    MTH3D_tdstVector stA, stB, stC, stD;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Disc_Display)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stA = stValue.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stB = stValue.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stC = stValue.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stD = stValue.uParam.stVectorValue;
        FUN_00550400(&stA, &stB, &stC, &stD);
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2F40(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Page_Update)
    {
        FUN_00550210();
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F3030(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    long l1, l2;
    unsigned char uc3;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Disc_ChangePointedButtonStatus)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l2 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        uc3 = (unsigned char)M_ORB_lNumber(stValue);
        FUN_00550C10(l1, l2, uc3);
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F3100(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    tdeProcedureId eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    unsigned char ucFlag;

    p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
    ucFlag = (unsigned char)M_ORB_lNumber(stValue);
    if (eProcedureId == eProc_ORB_Button_SetStatusFlag)
        FUN_0054FE70(ucFlag);
    else if (eProcedureId == eProc_ORB_Button_ResetStatusFlag)
        FUN_0054FE90(ucFlag);
    else if (eProcedureId == eProc_ORB_Window_SetStatusFlag)
        FUN_0054FB20(ucFlag);
    else if (eProcedureId == eProc_ORB_Window_ResetStatusFlag)
        FUN_0054FB40(ucFlag);
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2220(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_SetButtonModifiers)
    {
        long l1, l2, l3, l4, l5;

        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l2 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l5 = stValue.uParam.lValue;
        FUN_00550D10(l1, l2, l3, l4, l5);
    }
    else if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Menu_SetMPButtonModifiers)
    {
        long l1, l2, l3, l4, l5, l6;

        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l2 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l5 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l6 = stValue.uParam.lValue;
        FUN_00550D60(l1, l2, l3, l4, l5, l6);
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2A10(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    long l1;
    float x2;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Orbit_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        x2 = stValue.uParam.xValue;
        FUN_0054FF00(l1, x2);
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2AE0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    char *szText;
    struct tdstEngineObject_ *p_stModel;
    long l3;
    HIE_tdxHandleToSuperObject hSuperObject;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Disc_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        p_stModel = stValue.uParam.p_stEngObjValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = stValue.uParam.lValue;
        hSuperObject = FUN_004F2A80(hPerso, p_stModel);
        FUN_0054FF20(szText, hSuperObject, l3);
    }
    return p_stTree;
}

HIE_tdxHandleToSuperObject FUN_004F2A80(HIE_tdxHandleToSuperObject hPerso, struct tdstEngineObject_ *p_stModel)
{
    MAT_tdstTransformation stTransform;
    long lModelType;

    if (p_stModel != NULL && fn_ucIsAnAlwaysModel(p_stModel))
    {
        lModelType = p_stModel->h_StandardGame->otObjectModelType;
        MAT_fn_vSetIdentity(&stTransform);
        return fn_p_stAllocateAlways(lModelType, gp_stDynamicWorld, hPerso, 0, &stTransform);
    }
    return NULL;
}

tdstNodeInterpret *FUN_004F2CC0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    float l4;
    char *szText1;
    char *szText2;
    long l3;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Button_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText1 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText2 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = stValue.uParam.xValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_00550050(szText1, szText2, l3, l4, M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2B60(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    float l8;
    long l1, l4, l5, l6, l7;
    char *szText1;
    char *szText2;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Disc_SetCenterButtonData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText1 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText2 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l5 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l6 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l7 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l8 = stValue.uParam.xValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_0054FFA0(l1, szText1, szText2, l4, l5, l6, l7, l8);
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2EC0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    float l3, x4;
    long l1, l2;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Button_SetIconData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l2 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = stValue.uParam.xValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        x4 = stValue.uParam.xValue;
        FUN_005500A0(l1, l2, l3, x4);
    }
    return p_stTree;
}

tdstNodeInterpret *FUN_004F2DA0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    float l4;
    char *szText1;
    char *szText2;
    long l3;

    if ((p_stTree - 1)->uId.eProcedureId != eProc_ORB_ButtonSet_AddButton_SetData)
        return p_stTree;
    p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
    if (FUN_0054FD70(M_ORB_lNumber(stValue)))
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText1 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText2 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = stValue.uParam.xValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        FUN_00550050(szText1, szText2, l3, l4, M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

void FUN_004F21B0(void)
{
    HIE_tdxHandleToSuperObject hSuperObject;

    while ((hSuperObject = FUN_005501E0()) != NULL)
        fn_vKillEngineObjectOrAlwaysByPointer(hSuperObject->ulTypeOfLinkedObject != 2 ? NULL : hSuperObject->hLinkedObject.p_stCharacter);
}

tdstNodeInterpret *FUN_004F31C0(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    struct tdstEngineObject_ *p_stModel;
    long i;
    tdstNodeInterpret *p_stNext;

    if ((p_stTree - 1)->uId.eProcedureId == eProc_ORB_Disc_GenerateSeparators)
    {
        p_stNext = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        p_stModel = stValue.uParam.p_stEngObjValue;
        i = FUN_0054FD50();
        if (i >= 2)
        {
            FUN_0054FCB0();
            for (; i > 0; i--)
            {
                FUN_00550DC0(FUN_004F2A80(hPerso, p_stModel));
                FUN_0054FCD0();
            }
        }
        p_stTree = p_stNext;
    }
    return p_stTree;
}
