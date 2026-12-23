








#include <stdio.h>
#include "AI.h"
#include "AI/CFast.h"
#include "AI/ProtKey.h"
#include "ERM/CpaError.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"
#include "GAM.h"
#include "AI/ActConst.h"
#include "AI/StrIntel.h"
#include "AI/EnumKey.h"
#include "AI/WP_Handl.h"
#include "FON/FonPub.h"


#include "GAM/Macros.h"
#include "GAM/MainChar.h"
#include "AI/Keyword.h"


extern tdst_WhileInfo a_stWhileInfo[50];
extern int iNumWhile;


tdstNodeInterpret *__cdecl fn_p_stSkipThenElseParameter(
    tdstNodeInterpret *p_stTree, tdstNodeInterpret *p_stTreeInit);

char gcSimulateRelease = 1;


char gcSimulateNotU64 = 0;







#include "GAM/ObjType.h"
#include "GAM/Macros.h"
#include "AI/AI_Struc.h"

/* 0x005019A0 */
tdstNodeInterpret* fn_p_stNoActionKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.p_stMacro = NULL;
    p_stValue->eType = E_vt_Action;
    return p_stTree;
}

/* 0x005019C0 */
tdstNodeInterpret *__cdecl fn_p_stMeKeyWord(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
  M_GetSetParam_p_stEngineObjValue(p_stValue) = M_GetEngineObject(p_SuperObjPerso);
  M_GetSetParam_Type(p_stValue) = E_vt_Perso;
  return(p_stTree);
}

/* 0x00501A00 */
tdstNodeInterpret* fn_p_stMainActorKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.p_stEngObjValue = (MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())->ulTypeOfLinkedObject != 2) ? NULL : MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode())->hLinkedObject.p_stCharacter;
    p_stValue->eType = E_vt_Perso;
    return p_stTree;
}

/* 0x00501A50 */
tdstNodeInterpret* fn_p_stNoInputKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.ulValue = 0;
    p_stValue->eType = E_vt_Button;
    return p_stTree;
}

/* 0x00501A70 */
tdstNodeInterpret* fn_p_stNoSuperObjectKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.hSuperObject = NULL;
    p_stValue->eType = E_vt_SuperObject;
    return p_stTree;
}

/* 0x00501A90 */
tdstNodeInterpret* fn_p_stNoSOLinksWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.hSOLinks = NULL;
    p_stValue->eType = E_vt_SOLinks;
    return p_stTree;
}

/* 0x00501AB0 */
tdstNodeInterpret* fn_p_stNoSoundEventKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.pSoundEvent = NULL;
    p_stValue->eType = E_vt_SoundEvent;
    return p_stTree;
}

/* 0x00501AD0 */
tdstNodeInterpret* fn_p_stNobodyKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.p_stEngObjValue = NULL;
    p_stValue->eType = E_vt_Perso;
    return p_stTree;
}

/* 0x00501AF0 */
tdstNodeInterpret* fn_p_stNowhereKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.m_hWayPoint = NULL;
    p_stValue->eType = E_vt_WayPoint;
    return p_stTree;
}

/* 0x00501B10 */
tdstNodeInterpret* fn_p_stEmptyTextKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.hText = -1;
    p_stValue->eType = E_vt_Text;
    return p_stTree;
}

/* 0x00501B30 */
tdstNodeInterpret* fn_p_stCapsNullKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.ulValue = 0;
    p_stValue->eType = E_vt_Caps;
    return p_stTree;
}

/* 0x00501B50 */
tdstNodeInterpret* fn_p_stNoGraphKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.hGraph = NULL;
    p_stValue->eType = E_vt_Graph;
    return p_stTree;
}

/* 0x00501B70 */
tdstNodeInterpret* fn_p_stNoGMTKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.hGameMaterial = NULL;
    p_stValue->eType = E_vt_GameMaterial;
    return p_stTree;
}

/* 0x00501B90 */
tdstNodeInterpret* fn_p_stNoVMTKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.hVisualMaterial = NULL;
    p_stValue->eType = E_vt_VisualMaterial;
    return p_stTree;
}


tdstNodeInterpret *__cdecl fn_p_stElseKeyWord(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    p_stTree--;
    return fn_p_stSkipThenElseParameter(p_stTree, p_stTree);
}

/* 0x00501BD0 */
tdstNodeInterpret *__cdecl fn_p_stSkipThenElseParameter(tdstNodeInterpret *p_stTree, tdstNodeInterpret *p_stTreeInit)
{
	if(M_NodeToSkip(p_stTreeInit))
	{
		return (p_stTreeInit+M_NodeToSkip(p_stTreeInit));
	}
	else
	{
		p_stTree = fn_p_stSwapNextParameter(p_stTree + 1);
		M_NodeToSkip(p_stTreeInit)=(unsigned short) (p_stTree-p_stTreeInit);
	}
	return p_stTree;
}

/* 0x00501C10 */
tdstNodeInterpret *__cdecl fn_p_stIfDebug(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeKeyWordId_	eKeyId=M_eKeyWordIdInterpret(p_stTree-1);
	p_SuperObjPerso=p_SuperObjPerso;
	p_stValue=p_stValue;
	if((eKeyId == eKeyWord_IfDebug) && (gcSimulateRelease))
	{
		p_stTree = fn_p_stSkipThenElseParameter(p_stTree-1, p_stTree-1);
	}
	M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);
    return(p_stTree);
}

/* 0x00501C50 */
tdstNodeInterpret *__cdecl fn_p_stIfNotU64(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeKeyWordId_	eKeyId=M_eKeyWordIdInterpret(p_stTree-1);
	p_SuperObjPerso=p_SuperObjPerso;
	p_stValue=p_stValue;
	if((eKeyId == eKeyWord_IfNotU64) && (gcSimulateNotU64))
	{
		p_stTree = fn_p_stSkipThenElseParameter(p_stTree-1, p_stTree-1);
	}
	M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);
    return(p_stTree);
}


tdstNodeInterpret *__cdecl fn_p_stIfKeyWord(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstNodeInterpret	*p_stTreeInit=p_stTree-1;
    char				cMax;
    char				cInvert = 0;

    if(M_eKeyWordIdInterpret(p_stTreeInit) == eKeyWord_If)
    {
        M_EvalNextParameter(p_stValue);
    }
    else
    {
        switch(M_eKeyWordIdInterpret(p_stTreeInit))
        {
        case eKeyWord_IfNot2:
            cInvert = 1;
        case eKeyWord_If2:
            cMax = gcGlobAleat & 0x01;
            goto ComIf;
        case eKeyWord_IfNot4:
            cInvert = 1;
        case eKeyWord_If4:
            cMax = gcGlobAleat & 0x03;
            goto ComIf;
        case eKeyWord_IfNot8:
            cInvert = 1;
        case eKeyWord_If8:
            cMax = gcGlobAleat & 0x07;
            goto ComIf;
        case eKeyWord_IfNot16:
            cInvert = 1;
        case eKeyWord_If16:
            cMax = gcGlobAleat & 0x0F;
            goto ComIf;
        case eKeyWord_IfNot32:
            cInvert = 1;
        case eKeyWord_If32:
            cMax = gcGlobAleat & 0x1F;
            goto ComIf;
        case eKeyWord_IfNot64:
            cInvert = 1;
        case eKeyWord_If64:
            cMax = gcGlobAleat & 0x3F;
            goto ComIf;
            ComIf:
            if(cMax)
            {
                M_GetSetParam_lValue(p_stValue) = 0;
                p_stTree = fn_p_stSkipThenElseParameter(p_stTreeInit, p_stTree);
            }
            else
            {
                M_EvalNextParameter(p_stValue);
                if (cInvert)
                    M_GetSetParam_lValue(p_stValue) = M_GetSetParam_lValue(p_stValue) != 0 ? 0 : 1;
            }
            break;

        case eKeyWord_IfNot:
            M_EvalNextParameter(p_stValue);
            M_GetSetParam_lValue(p_stValue) = M_GetSetParam_lValue(p_stValue) != 0 ? 0 : 1;
            break;

        default:
            break;

        }
    }




    if (M_GetSetParam_lValue(p_stValue) != 0)
        {
        p_stTree++;
    }
    else
        {
        if (!M_IsTheEndOfTree(p_stTree))
            p_stTree = fn_p_stSkipThenElseParameter(p_stTree, p_stTreeInit);

        if (M_DepthInterpret(p_stTree) == M_DepthInterpret(p_stTreeInit))
        {
            if (   (M_GetTypeInterpret(p_stTree) == E_ti_KeyWord)
                && (M_eKeyWordIdInterpret(p_stTree) == eKeyWord_Else))
            {
                p_stTree++;
            }
        }
    }
    M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);
    return(p_stTree);
}

/* 0x00501DE0 */
tdstNodeInterpret* fn_p_stSkipWhile(tdstNodeInterpret* p_stTreeInit)
{
    tdstNodeInterpret* p_stTree;
    int iLevel;

    iLevel = 0;
    p_stTree = p_stTreeInit;
    if (p_stTreeInit->uwNodeToSkip) return p_stTreeInit + p_stTreeInit->uwNodeToSkip;
    while (p_stTree->eType != 8)
    {
        if (p_stTree->eType == 0)
        {
            if (p_stTree->uId.eKeyWordId == eKeyWord_While)
            {
                iLevel++;
            }
            else if (p_stTree->uId.eKeyWordId == eKeyWord_EndWhile)
            {
                iLevel--;
                if (iLevel <= 0)
                {
                    p_stTree++;
                    break;
                }
            }
        }
        p_stTree++;
    }
    p_stTreeInit->uwNodeToSkip = p_stTree - p_stTreeInit;
    return p_stTree;
}


tdstNodeInterpret* fn_p_stWhileKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdstNodeInterpret* p_stTreeInit = p_stTree - 1;
    tdstGetSetParam stValue = { 0 };
    tdst_WhileInfo* p_stWhileInfo = &a_stWhileInfo[iNumWhile];

    p_stWhileInfo->TreeInit = p_stTreeInit;
    p_stWhileInfo->TreeCondition = p_stTree;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    if (!stValue.uParam.lValue) return fn_p_stSkipWhile(p_stTreeInit);
    p_stWhileInfo->Tree = p_stTree;
    iNumWhile++;
    p_stValue->uParam.lValue = 0;
    p_stValue->eType = E_vt_MetaActionReturn;
    return p_stTree;
}


tdstNodeInterpret* fn_p_stThenKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    return fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stTree, p_stValue);
}

/* 0x00501EF0 */
tdstNodeInterpret* fn_p_stEndWhileKeyWord(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    tdst_WhileInfo* p_stWhileInfo;

    if (iNumWhile == 0) return p_stTree;
    p_stWhileInfo = &a_stWhileInfo[iNumWhile - 1];
    fn_p_stEvalTree(p_SuperObjPerso, p_stWhileInfo->TreeCondition, &stValue);
    if (stValue.uParam.lValue) return p_stWhileInfo->Tree;
    iNumWhile--;
    return p_stTree;
}


tdstNodeInterpret *__cdecl fn_p_stEngineGotoKeyWord(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    char szForErrorString[200];
    tdstNodeInterpret *p_stTempTree;
    long lValue;

    M_EvalNextParameter(p_stValue);
    lValue = M_ReturnParam_lValue(p_stValue);

    M_Full_GetSetParam_ActionReturn(p_stValue, C_ACTION_ENGINE_CONTINUE);

    if (lValue == 0)
    {
        sprintf(szForErrorString,"parameter zero in %s", AI_M_szGetSuperObjectName(p_SuperObjPerso));
        M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningEngineGoto,C_ucErmOpenInfoWindow,szForErrorString);
    }
    else
        if (lValue < 0)
    {
        tdstNodeInterpret *p_stBeginTree = M_GetNodeInterpret(M_GetRuleN(g_p_stIntelligence, g_ucNRule));
        p_stTempTree = p_stTree+lValue;
        if (p_stTempTree < p_stBeginTree)
        {
            sprintf(szForErrorString,"out of interpret tree (negative) in %s", AI_M_szGetSuperObjectName(p_SuperObjPerso));
            M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningEngineGoto,C_ucErmOpenInfoWindow,szForErrorString);
        }
        else
            return p_stTempTree;
    }
    else

    {
        long i;
        p_stTempTree = p_stTree;
        for (i = 0; i < lValue; i++)
        {
            if (M_IsTheEndOfTree(p_stTempTree))
            {
                sprintf(szForErrorString,"out of interpret tree (positive) in %s", AI_M_szGetSuperObjectName(p_SuperObjPerso));
                M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningEngineGoto,C_ucErmOpenInfoWindow,szForErrorString);
                return p_stTree;
            }
            else
                p_stTempTree++;
        }
        return p_stTempTree;

    }
    return(p_stTree);
}
