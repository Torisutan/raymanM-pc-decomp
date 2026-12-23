#include "COL/COL.h"
#include <string.h>
#include "AI/Procedu1.h"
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
#include "GAM/STRUCTUR/Objects.h"
#include "POS/PosPubSt.h"
#include "IPT/IPT_Str.h"
#include "COL/CollObj.h"
#include "GAM/ZdxStuff.h"

extern unsigned short AI_gs_uwNbrBatchOrder;
extern struct AI_tdstBatchOrder_ AI_gs_a_stBatchSetPersoTab[20];
extern void AI_vCopyVectorF(MTH3D_tdstVector* _pDst, MTH3D_tdstVector* _pSrc);
extern void AI_vComputeNewRotationMatrix(MAT_tdstTransformation* hMatrix, MTH3D_tdstVector stImposedAxis, MTH3D_tdstVector stProposedAxis, unsigned short uwMode);
extern void AI_vCopyVectorV(MTH3D_tdstVector* _pDst, MTH3D_tdstVector* _pSrc);
extern void TXT_ChangeDefaultColor(float xR, float xG, float xB);
extern void IPT_fn_vSetKeyAndPadButtonForPadNumber(unsigned char ucPadNumber, unsigned char ucButtonNumber, IPT_tdstEntryElement *hPadButton, long lKey);

extern void fn_vStandardGameSetCustomFloatSO(HIE_tdstSuperObject* _hSO, long _lIndex, float _xValue);
extern void fn_vStandardGameSetCustomLongSO(HIE_tdstSuperObject* _hSO, long _lIndex, int _lValue);
extern void fn_vStandardGameSetCustomVectorSO(HIE_tdstSuperObject* _hSO, long _lIndex, MTH3D_tdstVector* _p_stVec);

void IPT_fn_vSetJoystickAxesForPadNumber2(unsigned char ucPadNumber, IPT_tdxHandleToEntryElement hJoyAxeX, IPT_tdxHandleToEntryElement hJoyAxeY, IPT_tdxHandleToEntryElement hJoyAxeX1, IPT_tdxHandleToEntryElement hJoyAxeY1);

extern void GAM_fn_vWriteStringInUbiIniFile( char *_szKey, char *_szID, char *_szBuffer );
extern void IPT_fn_vGetJoystickAxesForPadNumber(unsigned char ucPadNumber, IPT_tdstEntryElement** p_hJoyAxeX, IPT_tdstEntryElement** p_hJoyAxeY);
extern void IPT_fn_vGetMinMaxAxeXForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickXmin, signed char* p_cJoystickXmax);
extern void IPT_fn_vGetMinMaxAxeYForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickYmin, signed char* p_cJoystickYmax);
extern void IPT_fn_vSetMinMaxAxeXForPadNumber(unsigned char ucPadNumber, signed char cJoystickXmin, signed char cJoystickXmax);
extern void IPT_fn_vSetMinMaxAxeYForPadNumber(unsigned char ucPadNumber, signed char cJoystickYmin, signed char cJoystickYmax);
extern void IPT_fn_vSetCenterForPadNumber(unsigned char ucPadNumber, signed char cJoystickXCenter, signed char cJoystickYCenter);
extern float IPT_fn_xGetAnalogicValue(IPT_tdstEntryElement* _hEntryElement);
extern void IPT_fn_vSetGlobalVectorForPadNumber(unsigned char ucPadNumber, MTH3D_tdstVector* p_stGlobalVector);
extern void IPT_fn_vSetHAxisForPadNumber(unsigned char, short);
extern void IPT_fn_vSetVAxisForPadNumber(unsigned char, short);
extern void IPT_fn_vSetAnalogForceForPadNumber(unsigned char, float);
extern void IPT_fn_vSetTrueAnalogForceForPadNumber(unsigned char, float);
extern void IPT_fn_vSetRotationAngleForPadNumber(unsigned char, float);
extern void IPT_fn_vSetSectorForPadNumber(unsigned char ucPadNumber, int lSector);

tdstNodeInterpret *__cdecl fn_p_stCustomBitsProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *hNewSuperObjPerso;
    unsigned long ulCurrentBits;
    MS_tdxHandleToStandardGame hStdGame;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    hStdGame = M_GetMSHandle(hNewSuperObjPerso,StandardGame);

    M_EvalNextParameter(&stParam);
    switch ( eProcedureId )
    {
    case eProc_ChangeOneCustomBit:
        {
            short wBit = (short)(M_GetSetParam_lValue(&stParam) - 1);
            unsigned char bSet;
            unsigned long ulMask;

            M_EvalNextParameter(&stParam);
            bSet = (M_GetSetParam_lValue(&stParam) != 0);
            if ( wBit < 32 )
            {
                ulMask = 1 << wBit;
                ulCurrentBits = fn_ulStandardGameGetCustomBits(hStdGame);
                if ( bSet )
                    ulCurrentBits |= ulMask;
                else
                    ulCurrentBits &= ~ulMask;
                fn_vStandardGameSetCustomBits(hStdGame, ulCurrentBits);
            }
            else
            {

                ulMask = 1 << (wBit - 32);
                ulCurrentBits = fn_ulStandardGameGetAICustomBits(hStdGame);
                if ( bSet )
                    ulCurrentBits |= ulMask;
                else
                    ulCurrentBits &= ~ulMask;
                fn_vStandardGameSetAICustomBits(hStdGame, ulCurrentBits);
            }
        }
        break;

    case eProc_ChangeManyCustomBits:
    case eProc_ChangeManyCustomBitsExtended:
        {
            unsigned long ulBitMask, ulNewBits;

            ulBitMask = M_GetSetParam_lValue(&stParam);

            M_EvalNextParameter(&stParam);
            ulNewBits = M_GetSetParam_lValue(&stParam);

            if ( eProcedureId == eProc_ChangeManyCustomBits )
                ulCurrentBits = fn_ulStandardGameGetCustomBits(hStdGame);
            else
                ulCurrentBits = fn_ulStandardGameGetAICustomBits(hStdGame);

            ulCurrentBits &= ~ulBitMask;

            ulCurrentBits |= ulNewBits & ulBitMask;

            if ( eProcedureId == eProc_ChangeManyCustomBits )
                fn_vStandardGameSetCustomBits(hStdGame, ulCurrentBits);
            else
                fn_vStandardGameSetAICustomBits(hStdGame, ulCurrentBits);
        }
        break;

    default:
        break;
    }
    return p_stTree;
}

/* 0x004C8BC0 */
tdstNodeInterpret* fn_p_stCustomValuesProc(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = p_stTree[-1].uId.eProcedureId;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    short xIndex;
    float xValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch ((int)eProcedureId) {
    case eProc_ChangeOneCustomFloat:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

        fn_vStandardGameSetCustomFloatSO(hNewSuperObjPerso, xIndex, xValue = stParam.uParam.xValue);
        break;
    case eProc_ChangeOneCustomLong:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vStandardGameSetCustomLongSO(hNewSuperObjPerso, xIndex, stParam.uParam.lValue);
        break;
    case eProc_ChangeOneCustomVector: {
            MTH3D_tdstVector stTmpVec;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stTmpVec = stParam.uParam.stVectorValue;
        fn_vStandardGameSetCustomVectorSO(hNewSuperObjPerso, xIndex, &stTmpVec);
        } break;
    }
    return p_stTree;
}

tdstNodeInterpret* fn_p_stChangeTextDefaultColor(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    float xR;
    float xG;
    tdstGetSetParam stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xR = (float)stParam.uParam.lValue / 255.0f;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xG = (float)stParam.uParam.lValue / 255.0f;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    TXT_ChangeDefaultColor(xR, xG, (float)stParam.uParam.lValue / 255.0f);
    return p_stTree;
}

tdstNodeInterpret *fn_p_stCreateTextWithFormat(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	char *szStringFormat, *szStringDest, *szTmp;
	char szFormatedText[200];
	char szNumTmp[20];
	unsigned char ucNbParam = 0;
	unsigned char i;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	switch (eProcedureId)
	{
	case eProc_CreateTextWithParamFormat:
		ucNbParam = 1;
		break;
	case eProc_CreateTextWith2ParamsFormat:
		ucNbParam = 2;
		break;
	}
	szFormatedText[0] = 0;
	M_EvalNextParameter(&stParam);
	szStringDest = fn_szGetStringFromTextOrStringParam(&stParam);
	M_EvalNextParameter(&stParam);
	szStringFormat = fn_szGetStringFromTextOrStringParam(&stParam);
	for (i = 0; i < ucNbParam; i++)
	{
		szTmp = strstr(szStringFormat, "%");
		strncat(szFormatedText, szStringFormat, szTmp - szStringFormat);
		szStringFormat = szTmp + 2;
		M_EvalNextParameter(&stParam);
		switch (M_GetSetParam_Type(&stParam))
		{
		case E_vt_Integer:
			sprintf(szNumTmp, "%d", M_GetSetParam_lValue(&stParam));
			strcat(szFormatedText, szNumTmp);
			break;
		case E_vt_Float:
			sprintf(szNumTmp, "%.3f", M_GetSetParam_xValue(&stParam));
			strcat(szFormatedText, szNumTmp);
			break;
		case E_vt_String:
		case E_vt_Text:
			strcat(szFormatedText, fn_szGetStringFromTextOrStringParam(&stParam));
			break;
		}
	}
	strcpy(szStringDest, szFormatedText);
	return p_stTree;
}

tdstNodeInterpret *fn_p_stStringProc(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	short wAffectedPos, wNewCharacter;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	char *pszString = NULL;
	short wStringLength = 0;

	M_EvalNextParameter(&stParam);
	if (eProcedureId != eProc_ChangeLanguage)
	{
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		if (pszString != NULL)
			wStringLength = (short)strlen(pszString);
		M_EvalNextParameter(&stParam);
	}
	wAffectedPos = (short)M_GetSetParam_lValue(&stParam);

	switch (eProcedureId)
	{
	case eProc_ChangeLanguage:
		g_stEngineStructure.ucCurrentLanguage = (unsigned char)wAffectedPos;
		GAM_fn_vWriteStringInUbiIniFile("RaymanM", "Language", g_stEngineStructure.p_stLanguageTable[g_stEngineStructure.ucCurrentLanguage].szLanguageCode);
		break;
	case eProc_StringAddChar:
	case eProc_StringReplaceChar:
		if (wAffectedPos >= 0 && wAffectedPos < wStringLength)
		{
			M_EvalNextParameter(&stParam);
			wNewCharacter = (short)M_GetSetParam_lValue(&stParam);
			pszString += wAffectedPos;
			if (eProcedureId == eProc_StringAddChar)
				memmove(pszString + 1, pszString, wStringLength - wAffectedPos + 1);
			*pszString = (char)wNewCharacter;
		}
		break;
	case eProc_StringRemoveChar:
		if (wAffectedPos >= 0 && wAffectedPos < wStringLength)
		{
			pszString += wAffectedPos;
			memmove(pszString, pszString + 1, wStringLength - wAffectedPos);
		}
		break;
	}
	return p_stTree;
}

tdstNodeInterpret *fn_p_stRealToText(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	char *pszString;
	char cFormater[32];
	float xValue;
	long lPrecision;

	M_EvalNextParameter(&stParam);
	pszString = fn_szGetStringFromTextOrStringParam(&stParam);
	M_EvalNextParameter(&stParam);
	xValue = M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	lPrecision = M_GetSetParam_Type(&stParam) == E_vt_Float ? (long)M_GetSetParam_xValue(&stParam) : M_GetSetParam_lValue(&stParam);
	sprintf(cFormater, "%%.%uf", lPrecision);
	sprintf(pszString, cFormater, xValue);
	return p_stTree;
}

tdstNodeInterpret *fn_p_stCollideReinitCommunicationProc(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	HIE_tdstSuperObject *hNewSuperObjPerso = p_SuperObjPerso;
	MS_tdxHandleToCollSet hCollSet;
	short wIndex;
	MTH3D_tdstVector stVector;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
	hCollSet = M_GetMSHandle(hNewSuperObjPerso, CollSet);
	fn_vCollSetSetColliderType(hCollSet, 0);
	fn_vCollSetSetColliderPriority(hCollSet, 0);
	for (wIndex = 0; wIndex < 2; wIndex++)
		fn_vCollSetSetColliderActor(hCollSet, wIndex, NULL);
	for (wIndex = 0; wIndex < 2; wIndex++)
	{
		MTH3D_M_vNullVector(&stVector);
		fn_vCollSetSetColliderVector(hCollSet, wIndex, &stVector);
	}
	for (wIndex = 0; wIndex < 2; wIndex++)
		fn_vCollSetSetColliderReal(hCollSet, wIndex, 0.0f);
	return p_stTree;
}

tdstNodeInterpret* fn_p_stBatchSetPersoAtModulePosition(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = p_stTree[-1].uId.eProcedureId;
    HIE_tdstSuperObject* hNewSuperObjPerso = p_SuperObjPerso;
    AI_tdstBatchOrder* p_stBatchOrder;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->hPersoToMove = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.stPerso.hRefPerso = fn_h_StandardGameGetSuperObject(((tdstEngineObject*)stParam.uParam.lValue)->h_StandardGame);
    if (p_stBatchOrder->u.stPerso.hRefPerso == hNewSuperObjPerso)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.stPerso.ucRefChannel = stParam.uParam.cValue;
    if (p_stBatchOrder->u.stPerso.ucRefChannel == 0xff)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *(MTH3D_tdstVector*)&p_stBatchOrder->u.stOrientation.xZ = stParam.uParam.stVectorValue;
    p_stBatchOrder->ucBatchOrderType = 0;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

tdstNodeInterpret* fn_p_stBatchSetPersoOrientation(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = p_stTree[-1].uId.eProcedureId;
    HIE_tdstSuperObject* hNewSuperObjPerso = p_SuperObjPerso;
    AI_tdstBatchOrder* p_stBatchOrder;
    float* p_fVector;
    float xZ;
    float xY;
    float xX;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->hPersoToMove = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->ucChannel = stParam.uParam.cValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *(MTH3D_tdstVector*)&p_stBatchOrder->u.stOrientation.xX = stParam.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *(MTH3D_tdstVector*)&p_stBatchOrder->u.stOrientation.xW = stParam.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->uwChannel = stParam.uParam.uwValue;
    p_stBatchOrder->ucBatchOrderType = 1;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

/* 0x004CA7A0 */
tdstNodeInterpret* fn_p_stBatchSynchroPersoWithPerso(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = p_stTree[-1].uId.eProcedureId;
    HIE_tdstSuperObject* hNewSuperObjPerso = p_SuperObjPerso;
    AI_tdstBatchOrder* p_stBatchOrder;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->hPersoToMove = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.stPerso.hRefPerso = fn_h_StandardGameGetSuperObject(((tdstEngineObject*)stParam.uParam.lValue)->h_StandardGame);
    p_stBatchOrder->u.stPerso.ucRefChannel = 0xff;
    p_stBatchOrder->ucBatchOrderType = 2;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

void AI_vProcessSetPersoAtModulePosition(AI_tdstBatchOrder* p_stBatchOrder);
void AI_vProcessSetPersoOrientation(AI_tdstBatchOrder* p_stBatchOrder);
void AI_vProcessSetPersoWithPerso(AI_tdstBatchOrder* p_stBatchOrder);

void AI_vBatchProccessOrder(void)
{
    AI_tdstBatchOrder* p_stBatchOrder;
    unsigned short uwCpt;
    for (uwCpt = 0; uwCpt < AI_gs_uwNbrBatchOrder; uwCpt++)
    {
        p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[uwCpt];
        switch (p_stBatchOrder->ucBatchOrderType)
        {
        case 0:
            AI_vProcessSetPersoAtModulePosition(p_stBatchOrder);
            break;
        case 1:
            AI_vProcessSetPersoOrientation(p_stBatchOrder);
            break;
        case 2:
            AI_vProcessSetPersoWithPerso(p_stBatchOrder);
            break;
        }
    }
    AI_gs_uwNbrBatchOrder = 0;
}

void AI_vProcessSetPersoAtModulePosition(AI_tdstBatchOrder* p_stBatchOrder)
{
    HIE_tdstSuperObject* hPersoToMove;
    HIE_tdstSuperObject* hChannelSO;
    HIE_tdstSuperObject* hChild;
    struct tdstDynam_* h_Dynam;
    MAT_tdstTransformation* hRefMatrix;
    MAT_tdstTransformation* hMatrix;
    MTH3D_tdstVector stTempVector1;
    MTH3D_tdstVector stTempVector2;

    hChannelSO = fn_hGetSuperObjectInChannel(M_GetMSHandle(p_stBatchOrder->u.stPerso.hRefPerso, 3dData)->hArrayOfChannels, p_stBatchOrder->u.stPerso.ucRefChannel);
    if (hChannelSO)
    {
        hPersoToMove = p_stBatchOrder->hPersoToMove;
        HIE_fn_vUpdateGlobalMatrix(hChannelSO);
        HIE_fn_vUpdateGlobalMatrix(hPersoToMove->hFatherDyn);
        hRefMatrix = hChannelSO->hGlobalMatrix;
        hMatrix = hPersoToMove->hGlobalMatrix;
        h_Dynam = M_GetMSHandle(hPersoToMove, Dynam);
        MAT_fn_vApplyOnVector(&stTempVector1, hRefMatrix, (MTH3D_tdstVector*)&p_stBatchOrder->u.stOrientation.xZ);
        POS_fn_vGetTranslationVector(hRefMatrix, &stTempVector2);
        MTH3D_M_vAddVector(&stTempVector1, &stTempVector1, &stTempVector2);
        if (h_Dynam)
        {
            MEC_vInitTranslation(fn_p_stDynamGetDynamics(h_Dynam), hPersoToMove, &stTempVector1);
            *hMatrix = *hRefMatrix;
            POS_fn_vSetTranslationVector(hMatrix, &stTempVector1);
            MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(h_Dynam), hMatrix);
            HIE_fn_vComputeNewRelativeMatrix(hPersoToMove);
        }
        else
        {
            *hMatrix = *hRefMatrix;
            POS_fn_vSetTranslationVector(hMatrix, &stTempVector1);
            HIE_fn_vComputeNewRelativeMatrix(hPersoToMove);
        }
        for (hChild = hPersoToMove->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
            HIE_fn_vInvalidateHierarchy(hChild);
        HIE_fn_vRefreshHierarchy(hPersoToMove);
    }
}

void AI_vProcessSetPersoOrientation(AI_tdstBatchOrder* p_stBatchOrder)
{
    HIE_tdstSuperObject* hPerso;
    HIE_tdstSuperObject* hChild;
    MTH3D_tdstVector stImposedAxis;
    MTH3D_tdstVector stProposedAxis;
    struct tdstDynam_* h_Dynam;
    MAT_tdstTransformation* hMatrix;

    hPerso = p_stBatchOrder->hPersoToMove;
    HIE_fn_vUpdateGlobalMatrix(hPerso);
    h_Dynam = M_GetMSHandle(hPerso, Dynam);
    hMatrix = hPerso->hGlobalMatrix;
    if (p_stBatchOrder->ucChannel == 0)
    {
        MAT_fn_vApplyOnVector(&stImposedAxis, hMatrix, (MTH3D_tdstVector*)&p_stBatchOrder->u.stOrientation.xX);
        MAT_fn_vApplyOnVector(&stProposedAxis, hMatrix, (MTH3D_tdstVector*)&p_stBatchOrder->u.stOrientation.xW);
    }
    else
    {
        stImposedAxis = *(MTH3D_tdstVector*)&p_stBatchOrder->u.stOrientation.xX;
        stProposedAxis = *(MTH3D_tdstVector*)&p_stBatchOrder->u.stOrientation.xW;
    }
    AI_vComputeNewRotationMatrix(hMatrix, stImposedAxis, stProposedAxis, p_stBatchOrder->uwChannel);
    HIE_fn_vComputeNewRelativeMatrix(hPerso);
    for (hChild = hPerso->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        HIE_fn_vInvalidateHierarchy(hChild);
    HIE_fn_vRefreshHierarchy(hPerso);
    if (h_Dynam)
        MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(h_Dynam), hMatrix);
}

extern void IPT_fn_vSetKeyboardAxesForPadNumber(unsigned char ucPadNumber, IPT_tdstEntryElement* hKeyLeft, IPT_tdstEntryElement* hKeyRight, IPT_tdstEntryElement* hKeyUp, IPT_tdstEntryElement* hKeyDown, IPT_tdstEntryElement* hKeyAction);

void AI_vProcessSetPersoWithPerso(AI_tdstBatchOrder* p_stBatchOrder)
{
    HIE_tdstSuperObject* hRefSPO;
    HIE_tdstSuperObject* hPersoToMove;
    HIE_tdstSuperObject* hChild;
    struct tdstDynam_* h_Dynam;
    MAT_tdstTransformation* hGlobalMatrix;
    hRefSPO = p_stBatchOrder->u.stPerso.hRefPerso;
    if (hRefSPO == NULL)
        return;
    hPersoToMove = p_stBatchOrder->hPersoToMove;
    HIE_fn_vUpdateGlobalMatrix(hRefSPO);
    if (hPersoToMove->hFatherDyn != NULL)
        HIE_fn_vUpdateGlobalMatrix(hPersoToMove->hFatherDyn);
    h_Dynam = ((tdstEngineObject*)hPersoToMove->hLinkedObject.p_stCharacter)->h_Dynam;
    hGlobalMatrix = hPersoToMove->hGlobalMatrix;
    *hGlobalMatrix = *hRefSPO->hGlobalMatrix;
    if (h_Dynam != NULL)
        MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(h_Dynam), hGlobalMatrix);
    if (hPersoToMove->hFatherDyn != NULL)
        HIE_fn_vComputeNewRelativeMatrix(hPersoToMove);
    for (hChild = hPersoToMove->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        HIE_fn_vInvalidateHierarchy(hChild);
    }
    HIE_fn_vRefreshHierarchy(hPersoToMove);
}

tdstNodeInterpret *fn_p_stOptionChangerProc(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	char *p_szString;
	IPT_tdxHandleToEntryElement hElement;
	unsigned char ucWhichTest;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	switch (eProcedureId)
	{
	case eProc_CurrentKeyValue:
		p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		strcpy(p_szString, IPT_fn_szGetStringOf((IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam)));
		break;
	case eProc_ChangeKeyValue:
		hElement = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		ucWhichTest = M_GetSetParam_ucValue(&stParam);
		IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
		while (!IPT_fn_bChangeIPTValue(hElement, ucWhichTest))
			IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
		break;
	case eProc_ResetKeyValueToDefault:
		IPT_fn_vResetIPTValueToDefault((IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam));
		break;
	case eProc_ConfigureKey:
		hElement = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		IPT_fn_bModifyIPTAction(hElement, (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam));
		break;
	case eProc_OptionChangeActionKey:
		IPT_fn_bChangeIPTValue((IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam), 1);
		break;
	case eProc_OptionChangeDetailsValue:
		fn_vChangeDetailsValue(M_GetSetParam_lValue(&stParam));
		break;
	}
	return p_stTree;
}

tdstNodeInterpret* fn_p_stChangeGameMaterialZDx(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* hPerso;
    int lZoneNumber;
    tdeProcedureId eProcedureId;
    eProcedureId = p_stTree[-1].uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPerso = fn_h_StandardGameGetSuperObject(((tdstEngineObject*)stParam.uParam.lValue)->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eProcedureId) {
    case eProc_ChangeGameMaterialZDE:
        fn_hGetGeometricZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x28, 0);
        break;
    }
    return p_stTree;
}

/* 0x004CDCB0 */
tdstNodeInterpret* fn_SPO_p_stChangeFlag(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    HIE_tdstSuperObject* hSPO;
    HIE_tdstSuperObject* hSuperObject;
    int lFlag;
    int lSet;
    unsigned int ulFlags;
    unsigned int ulMask;
    tdeProcedureId eProcedureId;
    eProcedureId = p_stTree[-1].uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    hSPO = (HIE_tdstSuperObject*)stValue.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lFlag = stValue.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lSet = stValue.uParam.lValue;
    switch (eProcedureId) {
    case eProc_SPO_ChangeFlagRecursively:
        hSuperObject = hSPO->hFirstElementDyn;
        if (hSuperObject) {
            ulMask = 1 << lFlag;
            do {
                ulFlags = hSuperObject->ulFlags;
                if (lSet)
                    ulFlags |= ulMask;
                else
                    ulFlags &= ~ulMask;
                hSuperObject->ulFlags = ulFlags;
                hSuperObject = hSuperObject->hNextBrotherDyn;
            } while (hSuperObject);
        }
    case eProc_SPO_ChangeFlag:
        ulFlags = hSPO->ulFlags;
        ulMask = 1 << lFlag;
        if (lSet)
            ulFlags |= ulMask;
        else
            ulFlags &= ~ulMask;
        hSPO->ulFlags = ulFlags;
        break;
    default:
        break;
    }
    return p_stTree;
}

tdstNodeInterpret* fn_p_stInitKeyBoardDirections(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    unsigned char ucPadNumber;
    IPT_tdstEntryElement* hKeyUp;
    IPT_tdstEntryElement* hKeyDown;
    IPT_tdstEntryElement* hKeyLeft;
    IPT_tdstEntryElement* hKeyRight;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyUp = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyDown = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyLeft = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyRight = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyboardAxesForPadNumber(ucPadNumber, hKeyLeft, hKeyRight, hKeyUp, hKeyDown, (IPT_tdstEntryElement*)stParam.uParam.lValue);
    return p_stTree;
}

tdstNodeInterpret* fn_p_stInitKeyBoardPadButton(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    unsigned char ucPadNumber;
    unsigned char ucButtonNumber;
    IPT_tdstEntryElement* hPadButton;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucButtonNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue);
    if (ucButtonNumber > 16) ucButtonNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPadButton = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyAndPadButtonForPadNumber(ucPadNumber, ucButtonNumber, hPadButton, stParam.uParam.lValue);
    return p_stTree;
}

tdstNodeInterpret *fn_p_stSetCenterPosition(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	IPT_tdstEntryElement *hJoystickAxeX, *hJoystickAxeY;
	signed char cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax;
	long lX, lY;

	M_EvalNextParameter(&stParam);
	ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
	if (ucPadNumber > 15)
		ucPadNumber = 0;
	IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
	IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
	IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
	lX = hJoystickAxeX != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeX) : 0;
	lY = hJoystickAxeY != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeY) : 0;
	if ((signed char)lX >= cJoystickXmax)
		cJoystickXmax = (signed char)lX + 1;
	if ((signed char)lX <= cJoystickXmin)
		cJoystickXmin = (signed char)lX - 1;
	if ((signed char)lY >= cJoystickYmax)
		cJoystickYmax = (signed char)lY + 1;
	if ((signed char)lY <= cJoystickYmin)
		cJoystickYmin = (signed char)lY - 1;
	IPT_fn_vSetCenterForPadNumber(ucPadNumber, (signed char)lX, (signed char)lY);
	IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
	IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
	return p_stTree;
}

tdstNodeInterpret *fn_p_stSetMaximalValues(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	IPT_tdstEntryElement *hJoystickAxeX, *hJoystickAxeY;
	signed char cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax;
	long lX, lY;

	M_EvalNextParameter(&stParam);
	ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
	if (ucPadNumber > 15)
		ucPadNumber = 0;
	IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
	IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
	IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
	lX = hJoystickAxeX != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeX) : 0;
	lY = hJoystickAxeY != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeY) : 0;
	if ((short)lY > cJoystickYmax)
		cJoystickYmax = (signed char)lY;
	else if ((short)lY < cJoystickYmin)
		cJoystickYmin = (signed char)lY;
	if ((short)lX > cJoystickXmax)
		cJoystickXmax = (signed char)lX;
	else if ((short)lX < cJoystickXmin)
		cJoystickXmin = (signed char)lX;
	IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
	IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
	return p_stTree;
}

/* 0x004D07A0 */
tdstNodeInterpret* fn_p_st_InputProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    IPT_tdstEntryElement* IPT_xHandle;
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;

    eProcedureId = p_stTree[-1].uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_PAD2_SetLongDescValue:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_xHandle = (IPT_tdstEntryElement*)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vSetUniqueValueForHandle(IPT_xHandle, stParam.uParam.lValue);
        break;
    }
    return p_stTree;
}

tdstNodeInterpret *fn_p_st_PAD2_Procedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	MTH3D_tdstVector stVector;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	MTH3D_M_vNullVector(&stVector);
	M_EvalNextParameter(&stParam);
	ucPadNumber = M_GetSetParam_ucValue(&stParam);
	if (ucPadNumber > 15)
		ucPadNumber = 0;

	switch (eProcedureId)
	{
	case eProc_PAD2_SetGlobalVector:
		stVector = M_GetSetParam_stVertexValue(&stParam);
		IPT_fn_vSetGlobalVectorForPadNumber(ucPadNumber, &stVector);
		break;
	case eProc_PAD2_SetHorizontalAxis:
		IPT_fn_vSetHAxisForPadNumber(ucPadNumber, (short)M_GetSetParam_lValue(&stParam));
		break;
	case eProc_PAD2_SetVerticalAxis:
		IPT_fn_vSetVAxisForPadNumber(ucPadNumber, (short)M_GetSetParam_lValue(&stParam));
		break;
	case eProc_PAD2_SetAnalogForce:
		IPT_fn_vSetAnalogForceForPadNumber(ucPadNumber, (M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam)));
		break;
	case eProc_PAD2_SetTrueAnalogForce:
		IPT_fn_vSetTrueAnalogForceForPadNumber(ucPadNumber, (M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam)));
		break;
	case eProc_PAD2_SetRotationAngle:
		IPT_fn_vSetRotationAngleForPadNumber(ucPadNumber, (M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam)));
		break;
	case eProc_PAD2_SetPadSector:
		IPT_fn_vSetSectorForPadNumber(ucPadNumber, M_GetSetParam_lValue(&stParam));
		break;
	}
	return p_stTree;
}

/* 0x004D1060 */
tdstNodeInterpret* fn_p_stSHWSetShadowMode(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    tdstNodeInterpret* p_stResult;
    eProcedureId = p_stTree[-1].uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_SetModifierModeNormal:
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    case eProc_SetModifierModeLight:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    case eProc_SetModifierModeRGB:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x27, 0);
        return p_stTree;
    }
    return p_stResult;
}

tdstNodeInterpret *fn_p_stSetAnalogJoystickAxes2(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	IPT_tdxHandleToEntryElement hJoystickAxeX, hJoystickAxeY, hJoystickAxeZ;

	M_EvalNextParameter(&stParam);
	ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
	if (ucPadNumber > 15)
		ucPadNumber = 0;
	M_EvalNextParameter(&stParam);
	hJoystickAxeX = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	hJoystickAxeY = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	hJoystickAxeZ = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	IPT_fn_vSetJoystickAxesForPadNumber2(ucPadNumber, hJoystickAxeX, hJoystickAxeY, hJoystickAxeZ, (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam));
	return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stTurnPersoProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    void                 *h_Dynam;
    void                 *p_stDynamic;
    HIE_tdstSuperObject  *p_stAimedObject;
    MTH3D_tdstVector      stVertexDirection, stVertex1;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    HIE_tdstSuperObject  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);

    p_stAimedObject = M_GetSetParam_p_stSupObjValue(&stParam);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
    if (h_Dynam)
    {
        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic)
        {

            POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stVertex1);

            switch (eProcedureId)
            {

            case eProc_DeltaTurnPerso:
            {
                MTH_tdxReal xDX, xDY, xDZ;

                M_EvalNextParameter(&stParam);
                xDX = M_ReturnParam_xValue(&stParam);

                M_EvalNextParameter(&stParam);
                xDY = M_ReturnParam_xValue(&stParam);

                M_EvalNextParameter(&stParam);
                xDZ = M_ReturnParam_xValue(&stParam);

                MTH3D_M_vSetVectorElements(&stVertexDirection, xDX, xDY, xDZ);
                MAT_fn_vApplyOnVertex(&stVertexDirection,
                    HIE_fn_hGetSuperObjectGlobalMatrix(p_stAimedObject), &stVertexDirection);
            }
            break;

            case eProc_TurnPerso:
                POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(p_stAimedObject), &stVertexDirection);
                break;

            default:
                return p_stTree;
            }

            MTH3D_M_vSubVector(&stVertexDirection, &stVertexDirection, &stVertex1);
            MEC_vTurnAbsolute(p_stDynamic, &stVertexDirection);
        }
    }

    return p_stTree;
}
