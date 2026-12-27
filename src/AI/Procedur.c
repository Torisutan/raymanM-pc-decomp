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

void *MMG_PC_g_pvTamperResumeA;
void *MMG_PC_g_pvTamperExitA;
void *MMG_PC_g_pvTamperResumeB;
void *MMG_PC_g_pvTamperExitB;
void *MMG_PC_g_pvTamperResumeC;
void *MMG_PC_g_pvTamperExitC;

#define MMG_PC_C_lTamperIntelligenceShift  0x60
#define MMG_PC_C_lTamperDsgMemShift        0x78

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
#if defined(RAYMAN2_LANGUAGE_ONCE)
#endif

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
#include "GAM/GamSave2.h"
#include "AI/Array.h"

tdstNodeInterpret *__cdecl fn_p_stSetHitPoints( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject);
tdstNodeInterpret *__cdecl fn_p_stAddHitPoints( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject);
tdstNodeInterpret *__cdecl fn_p_stSubHitPoints( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject);
tdstNodeInterpret *__cdecl fn_p_stSetHitPointsMax( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject);
tdstNodeInterpret *__cdecl fn_p_stAddHitPointsMax( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject);
tdstNodeInterpret *__cdecl fn_p_stSubHitPointsMax( HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject);

extern int bChangedGamedataDirectory;
extern void GAM_fn_vSetObjectSectorSynchro(HIE_tdstSuperObject* hCharacter, HIE_tdstSuperObject* hSynchroCharacter);
extern void GAM_fn_vSetFamilyToLoad(tdstFamily* h_Family);
extern void GAM_fn_vSetActorToLoad(tdstEngineObject* p_stEngineObject);
extern int fn_bBbStartMonitoring();

extern void TXT_vSetColor(int StringNumber, unsigned long ulRed, unsigned long ulGreen, unsigned long ulBlue);
extern void TXT_vSetTransparence(int StringNumber, unsigned long ulTransparence);
extern void TXT_vDoFadeIn(int StringNumber);
extern void TXT_vDoFadeOut(int StringNumber);
extern void TXT_vSetFrameMode(int StringNumber, unsigned char bOnOff);
extern unsigned short GAM_g_uwLoadingLevel;
extern void fn_vSetUnusedTextures(int bUnused);

extern unsigned char g_bInGameMenu;
extern unsigned char GAM_MultiVP_fn_ucGetNumberOfPlayers(void);
extern unsigned char GAM_MultiVP_fn_ucGetNumberOfColumns(void);
extern void GAM_MultiVP_fn_vSetNumberOfPlayers(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);

extern void MAT_fn_vGetRotationVectorBaseJ(MAT_tdstTransformation *_hMatrix, MTH3D_tdstVector *_p_stVector);
extern void MAT_fn_vGetRotationVectorBaseK(MAT_tdstTransformation *_hMatrix, MTH3D_tdstVector *_p_stVector);
extern ACP_tdxBool PLA_fn_bSetNewState(HIE_tdstSuperObject *, tdxHandleToState, ACP_tdxBool, ACP_tdxBool, ACP_tdxBool, long, MTH_tdxReal);
extern HIE_tdstSuperObject *g_hLastSPOWithChangedFlag;
extern void GAM_fn_vAskToChangeLevelWithTransition(char *szNewLevelName, ACP_tdxBool _bAskForAutosave);
extern void fn_v3dDataSetGlobalAccelerationFactor(MTH_tdxReal xFactor);
extern void fn_vChangeDynamicAlwaysActiveState(HIE_tdxHandleToSuperObject hCharacter, unsigned char bNewState);

HIE_tdstSuperObject *g_hSPOChangeFlag = NULL;

extern BOOL a_lCheatCodeVariable[];

#define MMG_PC_C_lTamperIntelligenceShift 0x60
#define MMG_PC_C_lTamperDsgMemShift 0x78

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

#define TEXT_MAX_PARAMETERS 10
int		TEXT_gai_IntParameters[TEXT_MAX_PARAMETERS];
float	TEXT_gaf_FloatParameters[TEXT_MAX_PARAMETERS];

long AI_PAD_lCurXValue;

long AI_PAD_lCurYValue;

#include "AI/CFast.h"
#define AI_M_ucGetProcedureUltra(eProcedureId)   (a_stProcedureTable[eProcedureId].bUltraProcedureFlag)

#define AI_MAGNET_ON           1
#define AI_MAGNET_GROWING      2
#define AI_MAGNET_RECOVERING   3

#include "MGT/MGTProto.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"

#define M_ulApi(i)  (MMG_PC_g_a_stImport[i].ulPtrXorKey ^ MMG_PC_g_a_stImport[i].ulKey)

#undef M_ulApi

typedef unsigned long (__cdecl *MMG_PC_tdpfnTamperBlock)(unsigned char *p_ucDst, unsigned long *p_ulTable);

extern HIE_tdstSuperObject *g_hCurrentSuperObjPerso;

extern unsigned long g_ulOverRideRayTraceSpoMask;

#include "GLI/watrplan.h"

#include "GAM/PlayAnim/PlayAnim.h"
#include "MEC.h"

tdstNodeInterpret *AI_g_a_p_stLoopInit[50];
long                  AI_g_a_lLoopCpt[50];
tdstNodeInterpret *AI_g_a_p_stLoopTree[50];

#include "GAM/Objinit.h"

#include "GAM/ia_dnm.h"

#include "GAM/ObjsTbls.h"

#include "GAM/ChanList.h"

#define AI_C_EM_ModeStoppingProgram  2

#include "GAM/Actions/3dData.h"

extern void fn_vAskToDisplayVignette(char *szName);

#include "AI/ActConst.h"
#define AI_C_VALID_GET  1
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

IPT_tdxHandleToEntryElement g_xJoystickAxeX=0;
IPT_tdxHandleToEntryElement g_xJoystickAxeY=0;

signed char g_cJoystickXcenter = 0;
signed char g_cJoystickYcenter = 0;

#define C_Pad_DefaultXMinCalibration -50
#define C_Pad_DefaultXMaxCalibration 50
#define C_Pad_DefaultYMinCalibration -50
#define C_Pad_DefaultYMaxCalibration 50
signed char g_cJoystickXmin = C_Pad_DefaultXMinCalibration;
signed char g_cJoystickXmax = C_Pad_DefaultXMaxCalibration;
signed char g_cJoystickYmin = C_Pad_DefaultYMinCalibration;
signed char g_cJoystickYmax = C_Pad_DefaultYMaxCalibration;

struct stPadOutput_ g_stPadOutput = { { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ZERO }, 0, 0, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ZERO, 0 };

IPT_tdxHandleToEntryElement g_xKeyUp = 0;
IPT_tdxHandleToEntryElement g_xKeyDown = 0;
IPT_tdxHandleToEntryElement g_xKeyLeft = 0;
IPT_tdxHandleToEntryElement g_xKeyRight = 0;
IPT_tdxHandleToEntryElement g_xKeySpeedUp = 0;
unsigned char g_bCancelKeyboardInertia = 0;

#ifndef CHEAT_CODE_DELTA_TIME
	 #define	CHEAT_CODE_DELTA_TIME	1
#endif
#ifndef PRF_C_lMaxNbCheatCodeVariable
	 #define	PRF_C_lMaxNbCheatCodeVariable 3
#endif
#ifndef CHEAT_CODE_INVERT_PAD
	 #define	CHEAT_CODE_INVERT_PAD	2
#endif
#ifndef CHEAT_CODE_RANDOM_PAD
	 #define	CHEAT_CODE_RANDOM_PAD	3
#endif
		extern	void (*a_p_fnCheatCodeFonction[PRF_C_lMaxNbCheatCodeVariable] )(void);
		extern	BOOL a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable];

#include "MTH/MTH_Real.h"

static void fn_vInternalChangeComportProcedure(tdstIntelligence *p_stAimedPersoIntelligenceOrReflex, tdstComport *p_stComport, ACP_tdxBool _bContinueExecution);

extern void GAM_fn_vWriteStringInUbiIniFile( char *_szKey, char *_szID, char *_szBuffer );

extern MTH_tdxReal MEC_g_xBaseCoeff;

extern MTH_tdxReal MEC_g_xWalkCoeff;
extern tdstNodeInterpret *__cdecl fn_p_stSkipLoop(tdstNodeInterpret *p_stTreeInit);
extern void IPO_fn_vSetChangeOfRLITable(unsigned char _ucIndex, unsigned int _ulDuration, unsigned char _bSmooth);
extern void IPO_fn_vSetAddRLITable(unsigned char _ucIndex, unsigned int _ulDuration, float _fRatio);
extern void IPO_fn_vSetRLITransitionsBlocking(char _cBlocking);
extern void IPT_fn_vDeletePreCreatedConstantFFBEffect(unsigned char ucPadNumber, signed char cEffectNumber);
extern void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(unsigned char ucPadNumber);
extern void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void);
extern void IPT_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
extern void IPT_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
extern void IPT_fn_vStopFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
extern void IPT_fn_vStopAllConstantFFBEffectForDevice(unsigned long ulCurrentTime, unsigned char ucPadNumber);
extern void IPT_fn_vStopAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime);
extern void IPT_fn_vPauseAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime);
extern void IPT_fn_vResumeAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime);

#include "GAM/STRUCTUR/Engmode.h"

#include "GAM/PlayAnim/PlayAnim.h"

int iNumLoop = 0;
tdstNodeInterpret *__cdecl fn_p_stSkipLoop(tdstNodeInterpret *p_stTreeInit);

ACP_tdxBool  g_bInGameMenu=FALSE;

#include "IPO/IPOHandl.h"
#include "IPO/IPOFunct.h"
#include "PO/POProto.h"
char	TEXT_gc_ViewportFixed = 1;

#include "GAM/Specif/PC_SaveSlot.h"
#include "GLI/Memory.h"
extern void VID_fn_vNextVideoToPlay(char* p_szVideoName, unsigned char bCanBeInterrupt, unsigned char bLoop);
extern void VID_fn_vPlayVideoAfterLevel(void);
extern void VID_fn_vPlayVideoNow(void);
extern void GAM_MultiVP_fn_vSetAspectRatio(unsigned char _ucRatio);
extern void GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(unsigned char ucVpNum, unsigned int* a2_ulSize, unsigned int* a2_ulPos);
extern void GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts(void);
extern void GAM_MultiVP_fn_vSetPlayerForViewPort(unsigned char _ucViewPortIndex, HIE_tdstSuperObject* hCameraTargetSO);
extern void GAM_MultiVP_fn_vInvertViewPorts(unsigned char _ucVPIndex1, unsigned char _ucVPIndex2);
extern void VID_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality);
extern unsigned char g_bSectorDisplayPriorityFixed;
extern unsigned char g_a4_ucSectorDisplayPriority[4];

extern int iNumLoop;

void __cdecl MMG_PC_fn_vTamperRandomEntry(void)
{
    HIE_tdstSuperObject *p_stNode;
    HIE_tdstSuperObject *p_stRoot;
    struct tdstEngineObject_ *p_stObj;
    MS_tdxHandleToStandardGame hStdGame;
    MS_tdxHandleToBrain hBrain;
    AI_tdstMind *p_stMind;
    int iLeft;

    iLeft = rand();
    p_stRoot = gp_stDynamicWorld;
    for (;;)
    {
        for (p_stNode = p_stRoot->hFirstElementDyn; p_stNode != NULL; p_stNode = p_stNode->hNextBrotherDyn)
        {
            p_stObj = (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(p_stNode);
            hStdGame = p_stObj->h_StandardGame;
            if (hStdGame != NULL && (fn_ulStandardGameGetCustomBits(hStdGame) & GAM_C_CustBitNoAI) == 0)
            {
                hBrain = p_stObj->h_Brain;
                if (hBrain != NULL)
                {
                    p_stMind = hBrain->p_stMind;
                    if (p_stMind != NULL)
                    {
                        if (iLeft == 0)
                        {
                            p_stMind->p_stIntelligence = (struct tdstIntelligence_ *)
                                ((char *)p_stMind->p_stIntelligence + MMG_PC_C_lTamperIntelligenceShift);
                            p_stMind->p_stDsgMem = (struct tdstDsgMem_ *)
                                ((char *)p_stMind->p_stDsgMem + MMG_PC_C_lTamperDsgMemShift);
                            return;
                        }
                        iLeft--;
                    }
                }
            }
        }
    }
}

void __cdecl MMG_PC_fn_vFillTamperApiTable(unsigned long *_p_ulTable)
{
    _p_ulTable[6] = (unsigned long)strchr;
    _p_ulTable[13] = 0;
    _p_ulTable[2] = 0;
    _p_ulTable[7] = 0;
    _p_ulTable[0] = 0;
    _p_ulTable[4] = 0;
    _p_ulTable[10] = 0;
    _p_ulTable[3] = 0;
    _p_ulTable[14] = 0;
    _p_ulTable[5] = 0;
    _p_ulTable[15] = 0;
    _p_ulTable[9] = 0;
    _p_ulTable[8] = 0;
    _p_ulTable[11] = 0;
    _p_ulTable[12] = 0;
    _p_ulTable[1] = (unsigned long)MMG_PC_fn_vTamperRandomEntry;
}

tdstNodeInterpret *__cdecl fn_p_stMiscUltraProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{

    enum tdeProcedureId_  eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam    stParam;

    HIE_tdstSuperObject  *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    switch(eProcedureId)
    {
    case eProc_SetCharacterPriority :
        {
            M_EvalNextParameter(&stParam);
            CS_fn_vSetCharacterPriority(M_GetMSHandle(hNewSuperObjPerso, CollSet), (unsigned char) M_ReturnParam_lValue(&stParam));
        }
        return(p_stTree);
        break;

    case eProc_EraseLastGoThroughMaterial:
        M_vSetLastCollidedGoThroughMaterialOfBrain(M_GetMSHandle(hNewSuperObjPerso,Brain), GMT_C_ulInvalidHandle);
        return p_stTree;
        break;

    case eProc_FactorAnimationFrameRate:
        M_EvalNextParameter(&stParam);
        fn_v3dDataFactorFrameRate(((struct tdstEngineObject_ *)(HIE_fn_hGetSuperObjectObject(hNewSuperObjPerso)))->h_3dData,M_ReturnParam_lValue(&stParam));
        return(p_stTree);
        break;

    case eProc_SetGoThroughMechanicsHandling:
        {
            ACP_tdxBool bFlag;
            M_EvalNextParameter(&stParam);
            bFlag = M_GetSetParam_lValue(&stParam);
            M_vSetWarnMechanicsFlagOfBrain(M_GetMSHandle(hNewSuperObjPerso,Brain), bFlag);
        }
        return(p_stTree);
        break;

    case eProc_SetDynamicAlwaysActive:
        M_EvalNextParameter(&stParam);
        fn_vChangeDynamicAlwaysActiveState(hNewSuperObjPerso, (unsigned char)M_GetSetParam_lValue(&stParam));
        return(p_stTree);

    default:
        break;
    }
    return(p_stTree);
}

/* 0x004C6CB0 */
tdstNodeInterpret* fn_p_stMiscNoProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    void* hMecIdCard;
    DNM_tdstDynamics* p_stDynamics;
    struct tdstDynam_* h_Dynam;
    tdstComport* p_stComport;
    tdstIntelligence* p_stIntelligence;
    tdeProcedureId eProcedureId;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_IgnoreTraceFlagForNextPicking:
        g_ulOverRideRayTraceSpoMask = 0;
        return p_stTree;
    case eProc_BreakAI:
        {
            AI_tdstMind* p_stMind;

            p_stMind = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
            if (p_stMind->bDoingIntel)
                p_stIntelligence = p_stMind->p_stIntelligence;
            else
                p_stIntelligence = p_stMind->p_stReflex;
            p_stComport = p_stIntelligence->p_stCurrentComport;
            fn_vInitActionTable(p_stIntelligence);
            if (p_stComport->p_stSchedule == NULL)
                p_stIntelligence->p_stCurrentSchedule = NULL;
            else
                p_stIntelligence->p_stCurrentSchedule = p_stComport->p_stSchedule->p_stNodeInterpret;
            iNumLoop = 0;
            fn_vSetProcedureActionReturn(11);
            return p_stTree;
        }
    case eProc_ResetDynamicsWithCard:
        h_Dynam = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
        if (h_Dynam)
        {
            p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
            if (p_stDynamics)
            {
                hMecIdCard = (void*)fn_h_GetCurrentDNMIdCard(p_SuperObjPerso);
                if (hMecIdCard)
                    DNM_fn_vChangeIdCard(p_stDynamics, hMecIdCard);
            }
        }
        return p_stTree;
    case eProc_PlayerIsDead:
        fn_vSnifThePlayerIsDead();
        return p_stTree;
    }

    return p_stTree;
}

/* 0x004C6D90 */
tdstNodeInterpret *__cdecl fn_p_stKillPersoAndClearVariableProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct tdstEngineObject_ *hKilledObject;
    tdstGetSetParam  stParam;
    AI_tdstMind        *p_stMind;
    unsigned char       ucVarId;

    switch (eProcedureId)
    {
    case eProc_KillPersoAndClearVariable:
        M_vEvalNextVarId(p_stMind, ucVarId);
        if (fn_ucGetDsgVar(ucVarId, (unsigned char)0, p_stMind, &stParam) == AI_C_VALID_GET)
        {

            hKilledObject = M_GetSetParam_p_stEngineObjValue(&stParam);

            fn_vKillEngineObjectOrAlwaysByPointer(hKilledObject);

            if (hKilledObject == M_GetEngineObject(p_SuperObjPerso))
            {
                fn_vSetProcedureActionReturn(C_ACTION_ENGINE_STOP | C_ACTION_ENGINE_STOP_RULE);
            }

            M_GetSetParam_p_stEngineObjValue(&stParam) = NULL;
            ucVarId = fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
        }
        return p_stTree;

    case eProc_KillPerso:
        {
            M_EvalNextParameter(&stParam);

            hKilledObject = M_GetSetParam_p_stEngineObjValue(&stParam);

            fn_vKillEngineObjectOrAlwaysByPointer(hKilledObject);

            if (hKilledObject == M_GetEngineObject(p_SuperObjPerso))
            {
                fn_vSetProcedureActionReturn(C_ACTION_ENGINE_STOP | C_ACTION_ENGINE_STOP_RULE);
            }
        }
        return p_stTree;

    default:
        break;
    }
    return p_stTree;
}

/* 0x004C6EB0 */
tdstNodeInterpret *__cdecl fn_p_stMiscProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam stValue;
    tdstEngineObject *p_stObj;
    ACP_tdxBool bFreeze;
    MS_tdxHandleToStandardGame hStdGame;
    ACP_tdxBool bPlatform;
    HIE_tdstSuperObject *hChild;
    DNM_tdstDynamics *p_stDynamic;
    MS_tdxHandleToDynam hDynam;
    long lIndex;

    M_EvalNextParameter(&stValue);

    switch (eProcedureId)
    {
    case eProc_ForcePersoHandling:
        p_stObj = M_GetSetParam_p_stEngineObjValue(&stValue);
        if (p_stObj->h_StandardGame->ulLastTrame == g_stEngineStructure.stEngineTimer.ulTrameNumber)
        {
            p_stObj->h_StandardGame->ulLastTrame = g_stEngineStructure.stEngineTimer.ulTrameNumber - 1;
            HIE_fn_vInvalidateHierarchy(fn_h_StandardGameGetSuperObject(p_stObj->h_StandardGame));
        }
        return p_stTree;

    case eProc_HierFreezeEngine:
        bFreeze = M_GetSetParam_ucValue(&stValue);
        if (bFreeze)
            fn_vSaveEngineClock();
        else if (g_stEngineStructure.bEngineFrozen)
            fn_vLoadEngineClock();
        g_stEngineStructure.bEngineFrozen = bFreeze;
        return p_stTree;

    case eProc_HierSetPlatformType:
        hStdGame = M_GetMSHandle(p_SuperObjPerso, StandardGame);
        bPlatform = M_GetSetParam_ucValue(&stValue);
        if (hStdGame->ucPlatFormType != bPlatform)
        {
            if (hStdGame->ucPlatFormType)
            {
                LST2_M_DynamicForEachElementOf(p_SuperObjPerso, hChild, lIndex)
                {
                    if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
                    {
                        hDynam = M_GetMSHandle(hChild, Dynam);
                        if (hDynam)
                        {
                            p_stDynamic = fn_p_stDynamGetDynamics(hDynam);
                            if (p_stDynamic)
                            {
                                if (MEC_fn_bIsBaseMechanic(p_stDynamic))
                                    MEC_fn_vFreePlatformLink(p_stDynamic, hChild);
                            }
                        }
                        fn_vReputCharacterSuperObjectAtTheWorld(hChild);
                    }
                }
            }
            hStdGame->ucPlatFormType = bPlatform;
            HIE_fn_vChangeFather(p_SuperObjPerso, HIE_M_hGetSuperObjectFather(p_SuperObjPerso), bPlatform);
        }
        return p_stTree;

    case eProc_SetMainActor:
        MC_fn_vSetNewMainCharacter(MC_fn_hGetFirstMainCharNode(), fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stValue)->h_StandardGame));
        return p_stTree;

    case eProc_ActivateObject:
        fn_vForceActiveAnObject(M_GetSetParam_p_stEngineObjValue(&stValue));
        return p_stTree;

    case eProc_DesactivateObject:
        fn_vDesactiveAnObject(M_GetSetParam_p_stEngineObjValue(&stValue));
        return p_stTree;

    case eProc_ChangeMapNoAutosave:
    case eProc_ChangeMap:
        GAM_fn_vAskToChangeLevel(fn_szGetStringFromTextOrStringParam(&stValue), eProcedureId == eProc_ChangeMap);
        return p_stTree;

    case eProc_ChangeMapWithTransition:
        GAM_fn_vAskToChangeLevelWithTransition(fn_szGetStringFromTextOrStringParam(&stValue), eProcedureId == eProc_ChangeMap);
        return p_stTree;

    case eProc_SetActionReturn:
        g_ucNewActionReturn = M_GetSetParam_cValue(&stValue);
        g_ucUseDefaultActionReturn = 1;
        return p_stTree;

    case eProc_SetGlobalAccelerationFactorForAnims:
        fn_v3dDataSetGlobalAccelerationFactor(M_GetSetParam_xValue(&stValue));
        return p_stTree;
    }
    return p_stTree;
}

/* 0x004C7110 */
tdstNodeInterpret *__cdecl fn_p_stMiscMoreProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam1, stParam2;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextTwoParameter();

	switch(eProcedureId)
	{
	case eProc_PlayerIsDeadWithPlacement:
		fn_vSnifThePlayerIsDeadWithResurrectionAt(
			M_GetSetParam_p_stEngineObjValue(&stParam1) ? M_GetSetParam_p_stSupObjValue(&stParam1) : NULL,
			M_GetSetParam_p_stEngineObjValue(&stParam2) ? M_GetSetParam_p_stSupObjValue(&stParam2) : NULL
		);
		return(p_stTree);
		break;

	default:
		break;
	}
	return(p_stTree);
}

/* 0x004C71A0 */
tdstNodeInterpret *__cdecl fn_p_stDynamProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    HIE_tdstSuperObject  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case eProc_ForcePersoAveragePosition:
        {
            if (g_stEngineStructure.h_StdCamCaracter != NULL)
            {
                MS_tdxHandleToCineinfo hCineinfo = M_GetMSHandle(g_stEngineStructure.h_StdCamCaracter, Cineinfo);

                if (CAM_fn_hCineInfoGetSuperObjectTargeted(hCineinfo->hCurrent) == hNewSuperObjPerso)
                {
                    unsigned long     ulIndex;
                    float             xBaseTime;
                    MTH3D_tdstVector *p_stVectorPos;

                    p_stVectorPos = POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso));

                    xBaseTime = 0.03f;
                    for (ulIndex = 0; ulIndex < C_ucNbOfCheckedSpeeds; ulIndex++)
                    {
                        hCineinfo->AveragePosition.a_CheckedTime[ulIndex] = xBaseTime;

                        MTH3D_M_vNullVector(&(hCineinfo ->AveragePosition.a_CheckedSpeed[ulIndex]));
                        MTH3D_M_vCopyVector(&(hCineinfo ->AveragePosition.a_CheckedPos[ulIndex]),p_stVectorPos);
                    }
                }
            }
        }
        return p_stTree;

    default:
        break;
    }
    return p_stTree;
}

/* 0x004C7240 */
tdstNodeInterpret *__cdecl fn_p_stSelectDriver(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    long               lDriver;

    M_EvalNextParameter(&stParam);
    lDriver = M_GetSetParam_lValue(&stParam);

    return(p_stTree);
}

tdstNodeInterpret *fn_p_stHitPointsProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	struct tdstEngineObject_ *hPerso;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	switch (eProcedureId)
	{
	case eProc_SetHitPoints:
		return fn_p_stSetHitPoints(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam));
	case eProc_SetHitPointsInit:
		hPerso = M_GetSetParam_p_stEngineObjValue(&stParam);
		M_EvalNextParameter(&stParam);
		fn_vSetHitPointsInit(hPerso, M_GetSetParam_ucValue(&stParam));
		return p_stTree;
	case eProc_SetHitPointsToInitValue:
		fn_vSetHitPointsToInitValue(M_GetSetParam_p_stEngineObjValue(&stParam));
		return p_stTree;
	case eProc_SetHitPointsToMaxValue:
		fn_vSetHitPointsToMaxValue(M_GetSetParam_p_stEngineObjValue(&stParam));
		return p_stTree;
	case eProc_AddHitPoints:
		return fn_p_stAddHitPoints(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam));
	case eProc_SubHitPoints:
		return fn_p_stSubHitPoints(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam));
	}
	return p_stTree;
}

/* 0x004C7340 */
tdstNodeInterpret *__cdecl fn_p_stSetHitPoints(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	SAF_M_AssertWithMsg(M_ReturnParam_lValue(&stParam) >= 0, "Un perso ne peut avoir un nombre négatif de points de vie!");
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
	fn_vSetHitPoints(p_stObject,ucValue);
	return p_stTree;
}

/* 0x004C73A0 */
tdstNodeInterpret *__cdecl fn_p_stAddHitPoints(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	SAF_M_AssertWithMsg(M_ReturnParam_lValue(&stParam) >= 0, "Il est interdit d'ajouter une nombre de points de vie négatif!");
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
	fn_vAddHitPoints(p_stObject,ucValue);

	return p_stTree;
}

/* 0x004C7400 */
tdstNodeInterpret *__cdecl fn_p_stSubHitPoints(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	SAF_M_AssertWithMsg(M_ReturnParam_lValue(&stParam) >= 0, "Il est interdit de retirer une nombre de points de vie négatif!");
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
	(void) fn_ucSubHitPoints(p_stObject,ucValue);

	return p_stTree;
}

/* 0x004C7460 */
tdstNodeInterpret *__cdecl fn_p_stHitPointsMaxProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
    enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
#if defined(__DEBUG_AI__)
	M_VerifyTypeOfParamAction(&stParam, E_vt_Perso);
#endif

	switch(eProcedureId)
	{
	case eProc_SetHitPointsMax :
		return(fn_p_stSetHitPointsMax(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam)));
		break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
	case eProc_SetHitPointsMaxToInitValue :
		fn_vSetHitPointsMaxToInitValue(M_GetSetParam_p_stEngineObjValue(&stParam));
		return p_stTree;
		break;

	case eProc_SetHitPointsMaxToMaxValue :
		fn_vSetHitPointsMaxToMaxValue(M_GetSetParam_p_stEngineObjValue(&stParam));
		return p_stTree;
		break;
#endif

	case eProc_AddHitPointsMax :
		return(fn_p_stAddHitPointsMax(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam)));
		break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
	case eProc_SubHitPointsMax :
		return(fn_p_stSubHitPointsMax(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam)));
		break;
#endif

	default:
		break;
	}

	return(p_stTree);
}

/* 0x004C7520 */
tdstNodeInterpret *__cdecl fn_p_stSetHitPointsMax(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	SAF_M_AssertWithMsg(M_ReturnParam_lValue(&stParam) >= 0, "Un perso ne peut avoir un nombre négatif de points de vie max!");
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
	fn_vSetHitPointsMax(p_stObject,ucValue);
	return p_stTree;
}

/* 0x004C7580 */
tdstNodeInterpret *__cdecl fn_p_stAddHitPointsMax(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	SAF_M_AssertWithMsg(M_ReturnParam_lValue(&stParam) >= 0, "Il est interdit d'ajouter une nombre de points de vie max négatif!");
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);

	fn_vAddHitPointsMax(p_stObject,ucValue);

	return p_stTree;
}

/* 0x004C75E0 */
tdstNodeInterpret *__cdecl fn_p_stSubHitPointsMax(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	tdstGetSetParam stParam;
	unsigned char ucValue;

	M_EvalNextParameter(&stParam);
	SAF_M_AssertWithMsg(M_ReturnParam_lValue(&stParam) >= 0, "Il est interdit de retirer une nombre de points de vie max négatif!");
	ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);

	(void) fn_ucSubHitPointsMax(p_stObject,ucValue);

	return p_stTree;
}

/* 0x004C7640 */
tdstNodeInterpret *__cdecl fn_p_stListZDDZDEProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    void *p_stList=NULL;

    M_EvalNextParameter(&stValue);
    p_stList=(void *) M_GetSetParam_Dsg_List(&stValue);

    if (eProcedureId==eProc_ListAffectTypeZDEWithTypeZDE)
    {
        GMT_tdxMask xPersoMask,xOthersMask;

        M_EvalNextParameter(&stValue);
        xPersoMask=M_GetSetParam_xMaskValue(&stValue);

        M_EvalNextParameter(&stValue);
        xOthersMask=M_GetSetParam_xMaskValue(&stValue);

        fn_vAffectTypeZdeWithTypeZdeInList(p_stList,p_SuperObjPerso,xPersoMask,xOthersMask);
    }
    else
    {
        ACP_tdxIndex xIndex;

        M_EvalNextParameter(&stValue);
        xIndex=(ACP_tdxIndex) M_GetSetParam_lValue(&stValue);

        if (eProcedureId==eProc_ListAffectPersoZDD)
        {
            fn_vAffectZddInList(p_stList,p_SuperObjPerso, AI_ZDX_CHARACTER,xIndex);
        }
        else
        if (eProcedureId==eProc_ListAffectModuleZDD)
        {
            fn_vAffectZddInList(p_stList,p_SuperObjPerso, AI_ZDX_MODULE, xIndex);
        }
        else
        {
            GMT_tdxMask xMask;

            if ( (eProcedureId==eProc_ListAffectPersoZDE)
                 ||
                 (eProcedureId==eProc_ListAffectModuleZDE)
               )
            {
                GMT_fn_vResetEntireMask(&xMask);
            }
            else
            {
                M_EvalNextParameter(&stValue);
                xMask=M_GetSetParam_xMaskValue(&stValue);
            }

            if (
                    (eProcedureId==eProc_ListAffectPersoZDE)
                    ||
                    (eProcedureId==eProc_ListAffectPersoTypeZDE)
                )
            {
                fn_vAffectZdeInList(p_stList, p_SuperObjPerso, AI_ZDX_CHARACTER, xIndex, xMask);
            }
            else
            if ( (eProcedureId==eProc_ListAffectModuleZDE)
                 ||
                 (eProcedureId==eProc_ListAffectModuleTypeZDE)
               )
            {
                fn_vAffectZdeInList(p_stList, p_SuperObjPerso, AI_ZDX_MODULE, xIndex, xMask);
            }
        }
    }
    return(p_stTree);
}

/* 0x004C7780 */
void fn_vFillListWithAllPersoOfAFamilly(tdstList* _p_stList, HIE_tdstSuperObject* _hFather, tdstFamily* _hFamily)
{
    HIE_tdstSuperObject* hChild;

    if (_p_stList->ucNbElt >= _p_stList->ucMaxSize)
        return;
    if (_hFather->ulTypeOfLinkedObject == 2 && _hFather->hLinkedObject.p_stCharacter->h_3dData->h_Family == _hFamily)
        fn_vPutInList(_p_stList, _hFather);
    for (hChild = _hFather->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        fn_vFillListWithAllPersoOfAFamilly(_p_stList, hChild, _hFamily);
}

/* 0x004C77D0 */
void fn_vFillListWithAllPersoOfAModel(tdstList* _p_stList, HIE_tdstSuperObject* _hFather, AI_tdstAIModel* _p_stModel)
{
    struct tdstBrain_* hBrain;
    HIE_tdstSuperObject* hChild;

    if (_p_stList->ucNbElt >= _p_stList->ucMaxSize)
        return;
    if (_hFather->ulTypeOfLinkedObject == 2)
    {
        hBrain = _hFather->hLinkedObject.p_stCharacter->h_Brain;
        if (hBrain && hBrain->p_stMind->p_stAIModel == _p_stModel)
            fn_vPutInList(_p_stList, _hFather);
    }
    for (hChild = _hFather->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        fn_vFillListWithAllPersoOfAModel(_p_stList, hChild, _p_stModel);
}

/* 0x004C7830 */
tdstNodeInterpret* fn_p_stListProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam1;
    tdstGetSetParam stParam2;
    tdeProcedureId eProcedureId;
    tdstList* p_stList;
    tdstFamily* hFamily;
    HIE_tdstSuperObject* hPerso;
    AI_tdstAIModel* p_stModel;
    unsigned char ucPos;
    struct tdstBrain_* hBrain;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stList = *(tdstList**)&stParam1;

    switch (eProcedureId)
    {
    case eProc_AddPersoInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vPutInList(p_stList, fn_h_StandardGameGetSuperObject(stParam1.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;

    case eProc_AddPersoInListAt:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        fn_vInsertPersoAtPositionInList(p_stList, fn_h_StandardGameGetSuperObject(stParam1.uParam.p_stEngObjValue->h_StandardGame), stParam2.uParam.ucValue);
        return p_stTree;

    case eProc_DeletePersoAtInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vDeletePersoAtPositionInList(p_stList, stParam1.uParam.ucValue);
        return p_stTree;

    case eProc_FindPersoAndDeleteInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_bFindPersoAndDeleteInList(p_stList, fn_h_StandardGameGetSuperObject(stParam1.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;

    case eProc_ListSelect:
        return fn_p_stListSelect(p_stList, 0, p_stTree);

    case eProc_ListUnSelect:
        p_stTree = fn_p_stListSelect(p_stList, 1, p_stTree);
        return p_stTree;

    case eProc_ListSort:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        p_stTree = fn_p_stListSort(p_stList, stParam1.uParam.ucValue, stParam2.uParam.cValue, p_stTree);
        return p_stTree;

    case eProc_ListSortByFamily:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vSortListByFamily(p_stList, stParam1.uParam.hFamily);
        return p_stTree;

    case eProc_ListSortByModel:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vSortListByModel(p_stList, stParam1.uParam.p_stModel);
        return p_stTree;

    case eProc_FillListWithAllPersoOfAFamily:
        p_stList->ucNbElt = 0;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        hFamily = stParam2.uParam.hFamily;
        fn_vFillListWithAllPersoOfAFamilly(p_stList, gp_stDynamicWorld, hFamily);
        return p_stTree;

    case eProc_FillListWithAllPersoOfAModel:
        p_stList->ucNbElt = 0;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        p_stModel = stParam2.uParam.p_stModel;
        fn_vFillListWithAllPersoOfAModel(p_stList, gp_stDynamicWorld, p_stModel);
        return p_stTree;

    case eProc_DeleteFamilyInList:
        {
            HIE_tdstSuperObject* hPerso;
            tdstFamily* hFamily;
            unsigned char ucPos = 0;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
            hFamily = stParam2.uParam.hFamily;

            hPerso = fn_p_stGetPersoInList(p_stList, ucPos);
            while (hPerso)
            {
                if (hPerso->hLinkedObject.p_stCharacter->h_3dData->h_Family == hFamily)
                    fn_vDeletePersoAtPositionInList(p_stList, ucPos);
                else
                    ucPos++;
                hPerso = fn_p_stGetPersoInList(p_stList, ucPos);
            }
        }
        return p_stTree;
        break;

    case eProc_DeleteModelInList:
        {
            HIE_tdstSuperObject* hPerso;
            AI_tdstAIModel* p_stModel;
            unsigned char ucPos = 0;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
            p_stModel = stParam2.uParam.p_stModel;

            hPerso = fn_p_stGetPersoInList(p_stList, ucPos);
            while (hPerso)
            {
                struct tdstBrain_* hBrain;
                if (((hBrain = hPerso->hLinkedObject.p_stCharacter->h_Brain) != 0) && (hBrain->p_stMind->p_stAIModel == p_stModel))
                    fn_vDeletePersoAtPositionInList(p_stList, ucPos);
                else
                    ucPos++;
                hPerso = fn_p_stGetPersoInList(p_stList, ucPos);
            }
        }
        return p_stTree;
        break;

    default:
        break;
    }

    return p_stTree;
}

/* 0x004C7B40 */
tdstNodeInterpret *__cdecl fn_p_stListEnsembleProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    tdstList *p_stListA,*p_stListB,*p_stListC;

    M_EvalNextParameter(&stValue);
    p_stListA=(tdstList *) M_GetSetParam_Dsg_List(&stValue);

    M_EvalNextParameter(&stValue);
    p_stListB=(tdstList *) M_GetSetParam_Dsg_List(&stValue);

    if (eProcedureId==eProc_ListAdd)
    {
        fn_vAddList(p_stListA,p_stListB);
    }
    else
    {
        M_EvalNextParameter(&stValue);
        p_stListC=(tdstList *) M_GetSetParam_Dsg_List(&stValue);

        switch(eProcedureId)
        {
        case eProc_ListUnion :
            fn_vUnionList(p_stListA,p_stListB,p_stListC);
            return(p_stTree);
            break;

        case eProc_ListInter :
            fn_vInterList(p_stListA,p_stListB,p_stListC);
            return(p_stTree);
            break;

        case eProc_ListDiff :
            fn_vDiffList(p_stListA,p_stListB,p_stListC);
            return(p_stTree);
            break;

        default:
            break;
        }
    }
    return(p_stTree);
}

/* 0x004C7C10 */
tdstNodeInterpret *__cdecl fn_p_stLinkTableProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    unsigned char         ucObj1;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    M_EvalNextParameter(&stParam);
    switch (eProcedureId)
    {
    case eProc_SwapLinkTableObjects:
        ucObj1 = M_GetSetParam_ucValue(&stParam);
        M_EvalNextParameter(&stParam);
        fn_vExchangeTwoObjectsInCurrentObjectsTable(p_SuperObjPerso, ucObj1,
                                                    M_GetSetParam_ucValue(&stParam));
        return p_stTree;
    case eProc_ChangeCurrentObjectTable:

        M_GetMSHandle(p_SuperObjPerso,3dData)->h_CurrentObjectsTable =
            (tdxHandleToObjectsTablesList)M_GetSetParam_ulValue(&stParam);
        return p_stTree;
    default:
        break;
    }
    return p_stTree;
}

/* 0x004C7C80 */
tdstNodeInterpret *__cdecl fn_p_stBuildObjectTableFromTableAndStringProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    char                 *pszChar;

    M_EvalNextParameter(&stParam);
    switch (eProcedureId)
    {
    case eProc_BuildObjectTableFromFormattedString:
    {
        float         xScreenWidth;
        long          lStart, lEnd;
        tdstTfmtStatus stStatus;

        pszChar = fn_szGetStringFromTextOrStringParam(&stParam);
        M_EvalNextParameter(&stParam);
        xScreenWidth = M_ReturnParam_xValue(&stParam);
        M_EvalNextParameter(&stParam);
        lStart = M_ReturnParam_lValue(&stParam);
        M_EvalNextParameter(&stParam);
        lEnd = M_ReturnParam_lValue(&stParam);

        if (lStart < 0)
            lStart = 0;

        TFMT_wPositionModulesAccordingToText(&stStatus, p_SuperObjPerso, pszChar,
                                             lStart, lEnd, xScreenWidth, NULL, -1);
    }
        return p_stTree;

    case eProc_BuildObjectTableFromTableAndString:
    {
			short wNbObjectsInTargetTable = 0, wNbObjectsInSourceTable = 0;
			short wTargetObject = 0;

			tdxHandleToObjectsTablesList hSourceObjectTable = M_GetSetParam_hObjectTable(&stParam);

			tdxHandleToObjectsTablesList hTargetObjectTable = fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(p_SuperObjPerso,3dData));
			wNbObjectsInTargetTable = fn_uwGetObjectTableNumberOfelements(hTargetObjectTable);
			wNbObjectsInSourceTable = fn_uwGetObjectTableNumberOfelements(hSourceObjectTable);

			M_EvalNextParameter(&stParam);
			pszChar = fn_szGetStringFromTextOrStringParam(&stParam);

			while ( (*pszChar) && (wTargetObject < wNbObjectsInTargetTable) )
			{

				short wSourceObject = toupper(*pszChar) - ' ';
				if ( wSourceObject < 0 || wSourceObject >= wNbObjectsInSourceTable )
					wSourceObject = 0;

				fn_vCopyObjectFromObjectTabletoAnother(hTargetObjectTable, hSourceObjectTable, wTargetObject, wSourceObject);

				pszChar ++;
				wTargetObject ++;
			}

			while ( wTargetObject < wNbObjectsInTargetTable )
			{

				fn_vCopyObjectFromObjectTabletoAnother(hTargetObjectTable, hSourceObjectTable, wTargetObject, 0);

				wTargetObject ++;
			}
    }
        return p_stTree;

    default:
        break;
    }
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stLipsSynchroProcedure(
	HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	switch (eProcedureId)
	{
	case eProc_StartSpeech:
		fn_vStartLipsSynchro(p_SuperObjPerso, M_GetSetParam_hLipsSynchro(&stParam));
		break;
	case eProc_StopSpeech:
		fn_vStopLipsSynchro(p_SuperObjPerso);
		break;
	}
	return p_stTree;
}

/* 0x004C7E90 */
tdstNodeInterpret* fn_p_stModuleControlProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    int lModuleId;
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam1 = {0};

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    if (eProcedureId != eProc_ReleaseAllModulesControl)
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);

    switch (eProcedureId)
    {
    case eProc_TakeManyModulesControl:
        lModuleId = stParam1.uParam.lValue;
        lModuleId--;
        while (lModuleId >= 0)
        {
            fn_vTakeControlOfChannel(p_SuperObjPerso->hLinkedObject.p_stCharacter, lModuleId, 1);
            lModuleId--;
        }
        return p_stTree;
    case eProc_TakeModuleControl:
        fn_vTakeControlOfChannel(p_SuperObjPerso->hLinkedObject.p_stCharacter, stParam1.uParam.uwValue, 1);
        return p_stTree;
    case eProc_ReleaseModuleControl:
        fn_vTakeControlOfChannel(p_SuperObjPerso->hLinkedObject.p_stCharacter, stParam1.uParam.uwValue, 0);
        return p_stTree;
    case eProc_ReleaseAllModulesControl:
        fn_vTakeControlOfChannel(p_SuperObjPerso->hLinkedObject.p_stCharacter, 0xffff, 0);
        return p_stTree;
    }

    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stSaveGameProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    if (M_eProcedureIdInterpret(p_stTree-1) == eProc_QuitGame)
    {
        fn_vChangeEngineMode(2);
        fn_vSetProcedureActionReturn(3);
    }
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stChangeActivationChannelProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    unsigned short        uwChannel;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    uwChannel = M_GetSetParam_uwValue(&stParam);

    switch (eProcedureId)
    {
    case eProc_ActivateChannel:
        fn_vActivateChannel(hNewSuperObjPerso, uwChannel, 1);
        return p_stTree;
    case eProc_DeactivateChannel:
        fn_vActivateChannel(hNewSuperObjPerso, uwChannel, 0);
        return p_stTree;
    default:
        break;
    }
    return p_stTree;
}

/* 0x004C8080 */
tdstNodeInterpret *__cdecl fn_p_stFogProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam    stParam;

    static char           cGlobalFogIsOn;

    switch(eProcedureId)
    {
    case eProc_FogActivate:
        {
            unsigned char ucValue;
            M_EvalNextParameter(&stParam);
            ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
            if (ucValue)
                GLI_cGlobalFogIsOn=1;
            else
                GLI_cGlobalFogIsOn=0;
        }
        return(p_stTree);
        break;

    case eProc_SetFogColor:
        {
            GEO_tdstColor stColor;
            M_EvalNextParameter(&stParam);
            fn_vConvertParamToColor(&stParam,&stColor);

            memcpy(&GLI_stFogColor, &stColor, sizeof(GEO_tdstColor));

        }
        return(p_stTree);
        break;

    case eProc_SetFogNearFarInf:
        {
            MTH_tdxReal xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogNear = xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogFar = xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogInfinite = xDist;
        }
        return(p_stTree);
        break;

    case eProc_SetFogBlend:
        {
            MTH_tdxReal xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogBlendNear = xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogBlendFar = xDist;
        }
        return(p_stTree);
        break;

    case eProc_RestoreFog:
        {

            if (GLI_g_bSaveFog)
            {
                GLI_stFogColor.xR = GLI_g_stSaveFog.stColor.xR;
                GLI_stFogColor.xG = GLI_g_stSaveFog.stColor.xG;
                GLI_stFogColor.xB = GLI_g_stSaveFog.stColor.xB;
                GLI_stFogColor.xA = GLI_g_stSaveFog.stColor.xA;
                GLI_xFogNear      = GLI_g_stSaveFog.xDepthStart;
                GLI_xFogFar       = GLI_g_stSaveFog.xDepthEnd;
                GLI_xFogInfinite  = GLI_g_stSaveFog.xInfinite;
                GLI_xFogBlendNear = GLI_g_stSaveFog.xBlendStart;
                GLI_xFogBlendFar  = GLI_g_stSaveFog.xBlendEnd;
                GLI_g_bSaveFog = FALSE;
                GLI_cGlobalFogIsOn = cGlobalFogIsOn;
            }
        }
        return(p_stTree);
        break;

    case eProc_SaveFog:
        {

            if (!GLI_g_bSaveFog)
            {
                GLI_g_stSaveFog.stColor.xR  = GLI_stFogColor.xR;
                GLI_g_stSaveFog.stColor.xG  = GLI_stFogColor.xG;
                GLI_g_stSaveFog.stColor.xB  = GLI_stFogColor.xB;
                GLI_g_stSaveFog.stColor.xA  = GLI_stFogColor.xA;
                GLI_g_stSaveFog.xDepthStart = GLI_xFogNear;
                GLI_g_stSaveFog.xDepthEnd   = GLI_xFogFar;
                GLI_g_stSaveFog.xInfinite   = GLI_xFogInfinite;
                GLI_g_stSaveFog.xBlendStart = GLI_xFogBlendNear;
                GLI_g_stSaveFog.xBlendEnd   = GLI_xFogBlendFar;
                GLI_g_bSaveFog = TRUE;
                cGlobalFogIsOn = GLI_cGlobalFogIsOn;
            }
        }
        return(p_stTree);
        break;

    default:
        break;
    }
    return(p_stTree);
}

tdstNodeInterpret *__cdecl fn_p_stPersoLightProcedure(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    MS_tdxHandleToMSLight h_MSLight = NULL;

    HIE_tdstSuperObject  *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    h_MSLight = M_GetEngineObject(hNewSuperObjPerso)->h_MSLight;

    if (h_MSLight == NULL)
    {
        return(fn_p_stSwapNextParameter2(p_stTree));
    }
    else
    {
        tdstGetSetParam stParam;

        switch(eProcedureId)
        {
        case eProc_PersoLightOn:
            fn_vMSLightSetOnOff(h_MSLight,1);
            return(p_stTree);
            break;

        case eProc_PersoLightOff:
            fn_vMSLightSetOnOff(h_MSLight,0);
            return(p_stTree);
            break;

        case eProc_SetPersoLightNearFar:
            {
                MTH_tdxReal xNear,xFar;

                M_EvalNextParameter(&stParam);
                xNear=M_ReturnParam_xValue(&stParam);

                M_EvalNextParameter(&stParam);
                xFar=M_ReturnParam_xValue(&stParam);

                fn_vMSLightSetNearFar(h_MSLight,xNear,xFar);
            }
            return(p_stTree);
            break;

        case eProc_SetPersoLightColor:
            {
                GEO_tdstColor stColor;
                M_EvalNextParameter(&stParam);
                fn_vConvertParamToColor(&stParam,&stColor);
                fn_vMSLightSetColorRGBA(h_MSLight,stColor.xR,stColor.xG,stColor.xB,stColor.xA);
            }
            return(p_stTree);
            break;

            #if !defined(_AI_EXCLUDE_NEVER_USED_)
            case eProc_SetPersoLightLittleBigAlpha:
                {
                    MTH_tdxReal xAlpha;

                    M_EvalNextParameter(&stParam);
                    xAlpha=M_ReturnParam_xValue(&stParam);
                    fn_vMSLightSetLittleAlpha(h_MSLight,xAlpha);

                    M_EvalNextParameter(&stParam);
                    xAlpha=M_ReturnParam_xValue(&stParam);
                    fn_vMSLightSetBigAlpha(h_MSLight,xAlpha);
                }
                return(p_stTree);
                break;

            case eProc_SetPersoLightGyrophare:
                {
                    MTH_tdxReal xStep;
                    ACP_tdxBool bOnOff;

                    M_EvalNextParameter(&stParam);
                    bOnOff=M_GetSetParam_lValue(&stParam)?TRUE:FALSE;

                    M_EvalNextParameter(&stParam);
                    xStep=M_ReturnParam_xValue(&stParam);

                    fn_vMSLightSetGiroPhare(h_MSLight,(unsigned char) bOnOff,xStep);
                }
                return(p_stTree);
                break;

            case eProc_SetPersoLightPulse:
                {
                    MTH_tdxReal xStep,xMaxRange;
                    ACP_tdxBool bOnOff;

                    M_EvalNextParameter(&stParam);
                    bOnOff=M_GetSetParam_lValue(&stParam)?TRUE:FALSE;

                    M_EvalNextParameter(&stParam);
                    xStep=M_ReturnParam_xValue(&stParam);

                    M_EvalNextParameter(&stParam);
                    xMaxRange=M_ReturnParam_xValue(&stParam);

                    fn_vMSLightSetPulse(h_MSLight,(unsigned char) bOnOff,xStep,xMaxRange);
                }
                return(p_stTree);
                break;

            case eProc_SetPersoLightParalleleType:
                fn_vMSLightSetTypeOfLight(h_MSLight,1);
                return(p_stTree);
                break;
                #endif

        case eProc_SetPersoLightSphericalType:
            fn_vMSLightSetTypeOfLight(h_MSLight,2);
            return(p_stTree);
            break;

            #if !defined(_AI_EXCLUDE_NEVER_USED_)
            case eProc_SetPersoLightHotSpotType:
                fn_vMSLightSetTypeOfLight(h_MSLight,3);
                return(p_stTree);
                break;

            case eProc_SetPersoLightAmbientType:
                fn_vMSLightSetTypeOfLight(h_MSLight,4);
                return(p_stTree);
                break;
                #endif

        default:
            break;
        }
        return(p_stTree);
    }
}

/* 0x004C86B0 */
tdstNodeInterpret *__cdecl fn_p_stKeyboardProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
  tdstGetSetParam stValue;
  IPT_tdxHandleToEntryElement IPT_xHandle;
  enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

  M_EvalNextParameter(&stValue);
  IPT_xHandle=(IPT_tdxHandleToEntryElement) M_GetSetParam_lValue(&stValue);

  switch(eProcedureId)
  {
  case eProc_DeactivateBut :
	  IPT_fn_vDesactivateEntryElement(IPT_xHandle);
	  break;
  case eProc_ActivateBut :
	  IPT_fn_vActivateEntryElement(IPT_xHandle);
	  break;
	default:
break;
  }
  return p_stTree;
}

/* 0x004C8710 */
tdstNodeInterpret* fn_p_stNoneProcedure(tdstNodeInterpret* p_stTree, tdstNodeInterpret* p_stTree2)
{
    return p_stTree2;
}

/* 0x004C8720 */
tdstNodeInterpret* fn_p_stTraceProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    static int s_iActivated;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    if (s_iActivated)
        printf("trace %d\n", (stValue.eType == E_vt_Float) ? MTH_M_xRealToLong(stValue.uParam.xValue) : stValue.uParam.lValue);

    return p_stTree;
}

/* 0x004C8780 */
tdstNodeInterpret *__cdecl fn_p_stChangeComportIntelligenceProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *p_stAimedObject;
	ACP_tdxBool bTest;
	AI_tdstMind *p_stMind ;

	M_EvalNextParameter(&stParam);
	p_stAimedObject=M_GetSetParam_p_stSupObjValue(&stParam);
	p_stMind = AI_M_stGetMindOfSuperObj(p_stAimedObject) ;

	M_EvalNextParameter(&stParam);

	bTest = (p_stAimedObject != p_SuperObjPerso) || !AI_M_bGetDoingIntel(p_stMind);

	fn_vInternalChangeComportProcedure(AI_M_p_stGetIntelligence(p_stMind),M_GetSetParam_pComport(&stParam),bTest);

    return(p_stTree);
}

static void fn_vInternalChangeComportProcedure(
	tdstIntelligence *p_stAimedPersoIntelligenceOrReflex,
	tdstComport *p_stComport,
	ACP_tdxBool _bContinueExecution
)
{

	if ( M_GetCurrentComport(p_stAimedPersoIntelligenceOrReflex) == p_stComport )
	{
		return;
	}

	if ( !fn_ucChangeComportIntell(p_stAimedPersoIntelligenceOrReflex, p_stComport) )
		return;

	if ( !_bContinueExecution )
	{

		iNumLoop = 0;

		fn_vSetProcedureActionReturn(C_ACTION_CHANGE_COMPORT);
	}
}

/* 0x004C8840 */
tdstNodeInterpret *__cdecl fn_p_stChangeComportReflexProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *p_stAimedObject;
	ACP_tdxBool bTest;
	AI_tdstMind *p_stMind ;

	M_EvalNextParameter(&stParam);
	p_stAimedObject = M_GetSetParam_p_stSupObjValue(&stParam);
	p_stMind = AI_M_stGetMindOfSuperObj(p_stAimedObject) ;

	M_EvalNextParameter(&stParam);

	bTest = (p_stAimedObject != p_SuperObjPerso) || AI_M_bGetDoingIntel(p_stMind);

	fn_vInternalChangeComportProcedure(AI_M_p_stGetReflex(p_stMind),M_GetSetParam_pComport(&stParam),bTest);

    return(p_stTree);
}

/* 0x004C88C0 */
tdstNodeInterpret *__cdecl fn_p_stChangeMyComportIntelligenceProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	AI_tdstMind *p_stMind = AI_M_stGetMindOfSuperObj(p_SuperObjPerso);

	M_EvalNextParameter(&stParam);

	fn_vInternalChangeComportProcedure(AI_M_p_stGetIntelligence(p_stMind),M_GetSetParam_pComport(&stParam),(ACP_tdxBool)!AI_M_bGetDoingIntel(p_stMind));

	return(p_stTree);
}

/* 0x004C8910 */
tdstNodeInterpret *__cdecl fn_p_stChangeMyComportReflexProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	AI_tdstMind *p_stMind=AI_M_stGetMindOfSuperObj(p_SuperObjPerso);

	M_EvalNextParameter(&stParam);

	fn_vInternalChangeComportProcedure(AI_M_p_stGetReflex(p_stMind),M_GetSetParam_pComport(&stParam),AI_M_bGetDoingIntel(p_stMind));

	return(p_stTree);
}

/* 0x004C8950 */
tdstNodeInterpret *__cdecl fn_p_stChangeMyComportIntelligenceAndReflexProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	AI_tdstMind *p_stMind=AI_M_stGetMindOfSuperObj(p_SuperObjPerso);
	tdstComport **pp_stComport = &M_GetSetParam_pComport(&stParam), *p_stIntell, *p_stReflex;

	M_EvalNextParameter(&stParam);
	p_stIntell = *pp_stComport;

	M_EvalNextParameter(&stParam);
	p_stReflex = *pp_stComport;

	fn_vInternalChangeComportProcedure(AI_M_p_stGetIntelligence(p_stMind), p_stIntell, FALSE);
 	fn_vInternalChangeComportProcedure(AI_M_p_stGetReflex(p_stMind), p_stReflex, FALSE);

	return(p_stTree);
}

/* 0x004C89B0 */
tdstNodeInterpret *__cdecl fn_p_stTurnProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	MTH_tdxReal xAngle;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
	DNM_tdstDynamics *p_stDynamics;
	MS_tdxHandleToDynam hDynam;

	HIE_tdstSuperObject *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	M_EvalNextParameter(&stParam);
	xAngle=M_ReturnParam_xValue(&stParam);

	hDynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
	if (hDynam)
	{
		p_stDynamics = fn_p_stDynamGetDynamics(hDynam);
		if (p_stDynamics)
		{

			switch(eProcedureId)
			{
				case eProc_Turn:
					xAngle=MTH_M_xDegToRad(xAngle);
					xAngle =MTH_M_xMul(xAngle,MTH_M_xMul(MTH_M_xLongToReal(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime),MTH_M_xConstFloatToReal(0.001f)));
					MEC_vTurnAroundZAxis ( p_stDynamics,xAngle );
				break;
				case eProc_Turn2:
					xAngle=MTH_M_xDegToRad(xAngle);
					MEC_vTurnAroundZAxis ( p_stDynamics,xAngle );
				break;
			default:
				break;
			}
		}
	}

	return(p_stTree);
}

/* 0x004C90D0 */
tdstNodeInterpret *__cdecl fn_p_stIntToText(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	char* pszString;
	int iValue;

	M_EvalNextParameter(&stParam);
	pszString = (char *)fn_szGetStringFromTextOrStringParam(&stParam);

	M_EvalNextParameter(&stParam);
	iValue = M_ReturnParam_lValue (&stParam);

	itoa ( iValue, pszString, 10 );

	return(p_stTree);
}

tdstNodeInterpret *__cdecl fn_p_stCollideCommunicationProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hNewSuperObjPerso = p_SuperObjPerso;
    void                 *hCollSet;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    unsigned char         ucPriority;
    short                 wIndex = -1;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    hCollSet = M_GetMSHandle(hNewSuperObjPerso,CollSet);

    M_EvalNextParameter(&stParam);
    ucPriority = M_GetSetParam_lValue(&stParam);

    M_EvalNextParameter(&stParam);
    switch (eProcedureId)
    {
    case eProc_SetColliderType:
        break;

    case eProc_SetColliderActor:
    case eProc_SetColliderVector:
    case eProc_SetColliderReal:

        wIndex = M_GetSetParam_wValue(&stParam);
        M_EvalNextParameter(&stParam);
        break;

    default:
        return p_stTree;
    }

    if (hCollSet && ucPriority >= fn_ucCollSetGetColliderPriority(hCollSet))
    {

        fn_vCollSetSetColliderPriority(hCollSet, ucPriority);
        switch (eProcedureId)
        {
        case eProc_SetColliderType:
            fn_vCollSetSetColliderType(hCollSet, (unsigned char)M_GetSetParam_cValue(&stParam));
            break;

        case eProc_SetColliderActor:
            fn_vCollSetSetColliderActor(hCollSet, wIndex, fn_h_StandardGameGetSuperObject(((tdstEngineObject *)M_GetSetParam_p_stEngineObjValue(&stParam))->h_StandardGame));
            break;
        case eProc_SetColliderVector:
            fn_vCollSetSetColliderVector(hCollSet, wIndex,
                                         &M_GetSetParam_stVectorValue(&stParam));
            break;

        case eProc_SetColliderReal:
            fn_vCollSetSetColliderReal(hCollSet, wIndex, M_ReturnParam_xValue(&stParam));
            break;
        }
    }
    return p_stTree;
}

/* 0x004C9420 */
void __cdecl fn_vUpdateSuperObjectAfter3DChanges(
    HIE_tdstSuperObject *_p_SuperObj, POS_tdstCompletePosition *_hGLobalMovedMatrix,
    MTH3D_tdstVector *_p_stNewPosition, ACP_tdxBool _bIsAnActor)
{

    HIE_fn_vComputeNewRelativeMatrix(_p_SuperObj);

    if (_bIsAnActor)
    {

        if ( _hGLobalMovedMatrix && M_GetMSHandle(_p_SuperObj, Dynam) )
        {
            MEC_vImposeRotationMatrix(
                fn_p_stDynamGetDynamics(M_GetMSHandle(_p_SuperObj, Dynam)),
                _hGLobalMovedMatrix
            );
        }
    }
}

tdstNodeInterpret *__cdecl fn_p_stChangePersoHorizSighting(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_      eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam        stParam;
    MTH3D_tdstVector          stSightVector;
    MTH3D_tdstVector          stXvect, stZvect;
    POS_tdstCompletePosition *hGlobalMatrix;
    POS_tdstCompletePosition *hLocalMatrix;
    void                     *hDynam;
    unsigned long             ulCustomBits;
    HIE_tdstSuperObject      *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    stSightVector = M_GetSetParam_stVectorValue(&stParam);

    hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso);
    hLocalMatrix  = HIE_fn_hGetSuperObjectMatrix(hNewSuperObjPerso);
    hDynam        = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    stSightVector.xZ = 0.0f;

    if (MTH3D_M_bIsNullVector(&stSightVector))
    {
        MAT_fn_vGetRotationVectorBaseJ(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stSightVector);
        MTH3D_M_vNegVector(&stSightVector, &stSightVector);
        stSightVector.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&stSightVector))
            MAT_fn_vGetRotationVectorBaseK(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stSightVector);
    }

    {
        MTH3D_M_vMulScalarVector(&stSightVector, MTH_M_xInv(MTH_M_xSqrt(MTH3D_M_xSqrVector(&stSightVector))), &stSightVector);
    }

    stXvect.xZ = 0.0f;
    MTH3D_M_vSetBaseKVector(&stZvect);

    stXvect.xY = stSightVector.xX;
    stSightVector.xX = MTH_M_xNeg(stSightVector.xX);
    stSightVector.xY = MTH_M_xNeg(stSightVector.xY);
    stXvect.xX = stSightVector.xY;

    POS_fn_vSetRotationMatrix(hGlobalMatrix, &stXvect, &stSightVector, &stZvect);

    HIE_fn_vValidateGlobalMatrix(hNewSuperObjPerso);

    if (HIE_M_xGetSuperObjectMember(HIE_M_hGetSuperObjectFather(hNewSuperObjPerso), ulTypeOfLinkedObject) & HIE_C_ulActor)
        HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
    else
        POS_fn_vSetRotationMatrix(hLocalMatrix, &stXvect, &stSightVector, &stZvect);

    if (((ulCustomBits = fn_ulStandardGameGetCustomBitsSO(hNewSuperObjPerso)) & GAM_C_CustBitNeedModuleMatrices)
        && (!hDynam || (ulCustomBits & GAM_C_CustBitNoMechanic)))
    HIE_fn_vRefreshHierarchy(hNewSuperObjPerso);

    if (hDynam != NULL)
        MEC_vImposeRotationVector(fn_p_stDynamGetDynamics(hDynam),
    &stXvect, &stSightVector, &stZvect);
    return p_stTree;
}

#include "AI/Procedu1.h"
static unsigned short AI_gs_uwNbrBatchOrder = 0;
static struct AI_tdstBatchOrder_ AI_gs_a_stBatchSetPersoTab[20] = {0};
extern void AI_vCopyVectorF(MTH3D_tdstVector* _pDst, MTH3D_tdstVector* _pSrc);
extern void AI_vComputeNewRotationMatrix(MAT_tdstTransformation* hMatrix, MTH3D_tdstVector stImposedAxis, MTH3D_tdstVector stProposedAxis, unsigned short uwMode);
extern void AI_vCopyVectorV(MTH3D_tdstVector* _pDst, MTH3D_tdstVector* _pSrc);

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

tdstNodeInterpret *__cdecl fn_p_stWorldMapProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam    stParam;

    switch (eProcedureId)
    {
    case eProc_SetGlobalCounter:
        M_EvalNextParameter(&stParam);
        g_stEngineStructure.ucLevelGlobalCounter = M_GetSetParam_ucValue(&stParam);
        break;

    case eProc_GetUsedExitIdentifier:
    {
        unsigned char ucVarId;

        ucVarId  = (unsigned char)M_ucVarIdInterpret(p_stTree);
        p_stTree ++;

        if (g_stEngineStructure.xDemoMode != 0)
        {
            g_stEngineStructure.ucPreviousLevel = 0;
            M_Full_GetSetParam_Integer(&stParam, g_stEngineStructure.ucPreviousLevel);
        }
        else
            M_Full_GetSetParam_Integer(&stParam, g_stEngineStructure.ucPreviousLevel);

        ucVarId = fn_ucSetDsgVar(ucVarId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam);

        ucVarId  = (unsigned char)M_ucVarIdInterpret(p_stTree);
        p_stTree ++;
        if (g_stEngineStructure.xDemoMode != 0)
        {
            g_stEngineStructure.ucExitIdToQuitPrevLevel = 0;
            M_Full_GetSetParam_Integer(&stParam, g_stEngineStructure.ucExitIdToQuitPrevLevel);
        }
        else
            M_Full_GetSetParam_Integer(&stParam, g_stEngineStructure.ucExitIdToQuitPrevLevel);

        ucVarId = fn_ucSetDsgVar(ucVarId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam);
        break;
    }

    case eProc_SetUsedExitIdentifier:
        M_EvalNextParameter(&stParam);
        if (g_stEngineStructure.xDemoMode == 0)
            g_stEngineStructure.ucPreviousLevel = M_GetSetParam_ucValue(&stParam);

        M_EvalNextParameter(&stParam);
        if (g_stEngineStructure.xDemoMode == 0)
            g_stEngineStructure.ucExitIdToQuitPrevLevel = M_GetSetParam_ucValue(&stParam);
        break;

    default:
        break;
    }
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stChangeScreen(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam			stParam;
	unsigned long				ulMode;
	long						lVal1, lVal2, lVal3;
	enum tdeProcedureId_		eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
	unsigned long				ulChangeScreenPositionInPercent = 0;

	M_EvalNextParameter(&stParam);
	ulMode = M_GetSetParam_lValue(&stParam);

	switch ( eProcedureId )
	{
	case eProc_ChangeScreenClip:
		M_EvalNextParameter(&stParam);
		lVal1 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		lVal2 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		lVal3 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
				fn_vChangeViewPortPercent(0, ulMode, 2, 0, 0, lVal1, lVal2, lVal3, M_GetSetParam_lValue(&stParam), 0, 0);
		break;

	case eProc_ChangeScreenSize:
		M_EvalNextParameter(&stParam);
		lVal1 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		lVal2 = M_GetSetParam_lValue(&stParam);

		if(lVal1 < 0) lVal1 = 0;
		if(lVal1 > 100) lVal1 = 100;
		if(lVal2 < 0) lVal2 = 0;
		if(lVal2 > 100) lVal2 = 100;
		fn_vChangeViewPortPercent(0, ulMode, 1, lVal1, lVal2, 0, 0, 0, 0, 0, 0);
		break;

	case eProc_ChangeScreenPosPercent:
		ulChangeScreenPositionInPercent = 1;

	case eProc_ChangeScreenPos:
		M_EvalNextParameter(&stParam);
		lVal1 = (int) M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		fn_vChangeViewPortPercent(0, ulMode, ulChangeScreenPositionInPercent + 3, 0, 0, 0, 0, 0, 0, lVal1, M_GetSetParam_lValue(&stParam));
		break;

	case eProc_ChangeScreenPosPerThousand:
		M_EvalNextParameter(&stParam);
		lVal1 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		fn_vChangeViewPortPercent(0, ulMode, 3, 0, 0, 0, 0, 0, 0, lVal1, M_GetSetParam_lValue(&stParam));
		break;

	case eProc_ChangeScreenRatio:
		M_EvalNextParameter(&stParam);
		fn_vChangeViewportRatio(0, ulMode,M_ReturnParam_xValue(&stParam));
		break;

	default:
		break;
	}
	return p_stTree;
}

tdstNodeInterpret *fn_p_stFixePositionPerso(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hPerso;
	MS_tdxHandleToDynam h_Dynam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	hPerso = M_GetSetParam_p_stSupObjValue(&stParam);
	M_EvalNextParameter(&stParam);

	switch (eProcedureId)
	{
	case eProc_FixePositionPerso:
		h_Dynam = M_GetMSHandle(hPerso, Dynam);
		if (h_Dynam != NULL)
		{
			struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);

			MEC_vInitTranslation(p_stDynamics, hPerso, &M_GetSetParam_stVertexValue(&stParam));
		}
		else
		{
			POS_fn_vSetTranslationVectorInlined(hPerso->hGlobalMatrix, &M_GetSetParam_stVertexValue(&stParam));
			HIE_fn_vComputeNewRelativeMatrix(hPerso);
		}
		return p_stTree;

	default:
		M_AIFatalError(E_uwAIFatalNotValidProcedure);
		break;
	}
	return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stFixePositionZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    void                 *hPerso;
    MTH3D_tdstVector     *p_stVector;
    MTH3D_tdstVector      stVectorMin, stVectorMax, stTmpVector;
    short                 xMaxPoint, xMinPoint;
    ACP_tdxHandleOfObject hGeoObj;
    long                  lZoneNumber;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    M_EvalNextParameter(&stParam);
    hPerso   = M_GetSetParam_p_stSupObjValue(&stParam);

    M_EvalNextParameter(&stParam);
    lZoneNumber = M_GetSetParam_lValue(&stParam);

    M_EvalNextParameter(&stParam);
    p_stVector = &M_GetSetParam_stVertexValue(&stParam);

    switch (eProcedureId)
    {
    case eProc_FixePositionZDM:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hPerso);
        break;

    case eProc_FixePositionZDD:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hPerso);
        break;

    case eProc_FixePositionZDE:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;

    default:

        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return p_stTree;
    }

    if (hGeoObj)
    {
        switch (*hGeoObj->d_xListOfElementsTypes)
        {
        case 7:

            COL_vSetPointOfObject(hGeoObj, p_stVector, 0);
            break;

        case 8:

            COL_vGetMinMaxPointOfIndexedAlignedBox(hGeoObj, 0, 0, &xMinPoint, &xMaxPoint);

            COL_vGetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMax, xMaxPoint);

            MTH3D_M_vSubVector(&stTmpVector, p_stVector, &stVectorMin);

            MTH3D_M_vAddVector(&stVectorMin, &stVectorMin, &stTmpVector);
            MTH3D_M_vAddVector(&stVectorMax, &stVectorMax, &stTmpVector);

            COL_vSetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            COL_vSetPointOfObject(hGeoObj, &stVectorMax, xMaxPoint);

            break;
        }
    }
    return p_stTree;
}

/* 0x004CC5E0 */
tdstNodeInterpret *__cdecl fn_p_SetMechanicOption(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stValue;
	DNM_tdstDynamics* pstDynamic;
	MS_tdxHandleToDynam h_Dynam;
	HIE_tdstSuperObject *hNewSuperObjPerso;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	M_EvalNextParameter(&stValue);

	h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

	if (!h_Dynam)
	{
		return(p_stTree);
	}

	pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

	switch (eProcedureId)
	{

	case eProc_SetMechanicAnimation:
		DNM_M_vDynamicsSetAnimation (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicCollide:
		DNM_M_vDynamicsSetCollide (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);

		if (M_GetSetParam_lValue(&stValue))
			DNM_M_vDynamicsSetCollisionTranslation ( pstDynamic, POS_fn_p_stGetTranslationVector(DNM_M_p_stDynamicsGetCurrentMatrix(pstDynamic)) );
		break;

	case eProc_SetMechanicGravity:
		DNM_M_vDynamicsSetGravity (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicTilt:
		DNM_M_vDynamicsSetTilt (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicGi:
		DNM_M_vDynamicsSetGi (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicClimb:
		DNM_M_vDynamicsSetClimb (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicOnGround:
		DNM_M_vDynamicsSetOnGround (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicSpider:
		DNM_M_vDynamicsSetSpider (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicShoot:
		DNM_M_vDynamicsSetShoot (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicSwim:
		DNM_M_vDynamicsSetSwim (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicNeverFall:
		DNM_M_vDynamicsSetNeverFall (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicCollisionControl:
		DNM_M_vDynamicsSetCollisionControl (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicKeepSpeedZ:
		DNM_M_vDynamicsSetKeepWallSpeedZ (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicSpeedLimit:
		DNM_M_vDynamicsSetSpeedLimit (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicInertia:
		DNM_M_vDynamicsSetInertia (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicStream:
		DNM_M_vDynamicsSetStream (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicStickOnPlatform:
		DNM_M_vDynamicsSetStickOnPlatform (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicScale:
		DNM_M_vDynamicsSetScaleOption (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	case eProc_SetMechanicNewMechanic:
		DNM_M_vDynamicsSetDontUseNewMechanic (pstDynamic,(BOOL) M_GetSetParam_lValue(&stValue)?TRUE:FALSE);
		break;

	default:
		break;
	}

	return p_stTree;
}

/* 0x004CCA50 */
tdstNodeInterpret *__cdecl fn_p_stChangeLigthIntensity(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	struct tdstEngineObject_ *hPerso;
	tdstGetSetParam stParam;
	MS_tdxHandleToMSLight h_MSLight = NULL;

	float xStep ;
	GEO_tdxColorValue xR,xG,xB;

	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	hPerso = M_GetSetParam_p_stEngineObjValue(&stParam) ;
	h_MSLight=hPerso->h_MSLight;
	if ( h_MSLight==NULL )
		return(p_stTree);

	if (eProcedureId == eProc_ChangeLightIntensity ) {
			M_EvalNextParameter(&stParam);
			xR = M_GetSetParam_xValue(&stParam) ;
			M_EvalNextParameter(&stParam);
			xG = M_GetSetParam_xValue(&stParam) ;
			M_EvalNextParameter(&stParam);
			xB = M_GetSetParam_xValue(&stParam) ;
			M_EvalNextParameter(&stParam);
			xStep = M_GetSetParam_xValue(&stParam) ;
			fn_vMSLightSetColorRGBA(h_MSLight,(xR*xStep),(xG*xStep),(xB*xStep), MTH_C_ZERO);
	}

	return(p_stTree);
}

/* 0x004CCB20 */
tdstNodeInterpret *__cdecl fn_p_SetMechanicRealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stValue;
    DNM_tdstDynamics     *pstDynamic;
    void                 *h_Dynam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    MTH_tdxReal           xValue;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stValue);
    xValue = M_GetSetParam_xValue (&stValue);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    if (!h_Dynam)
    {

        return(p_stTree);
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

    switch (eProcedureId)
    {

    case eProc_SetMechanicGravityFactor :
        DNM_M_vDynamicsSetGravityFactor (pstDynamic,xValue);
        break;

    case eProc_SetMechanicSlide :
        DNM_M_vDynamicsSetSlide (pstDynamic,xValue);
        break;

    case eProc_SetMechanicRebound :
        DNM_M_vDynamicsSetRebound (pstDynamic,xValue);
        break;

    case eProc_SetMechanicSlopeLimit :
        DNM_M_vDynamicsSetSlopeLimit ( pstDynamic, MTH_M_xTan (MTH_M_xDegToRad (xValue)) );
        break;

    case eProc_SetMechanicInertiaX :
        DNM_M_vDynamicsSetInertiaFactorX (pstDynamic,xValue);
        break;

    case eProc_SetMechanicInertiaY :
        DNM_M_vDynamicsSetInertiaFactorY (pstDynamic,xValue);
        break;

    case eProc_SetMechanicInertiaZ :
        DNM_M_vDynamicsSetInertiaFactorZ (pstDynamic,xValue);
        break;

    case eProc_SetMechanicTiltIntensity :
        DNM_M_vDynamicsSetTiltIntensity (pstDynamic,xValue);
        break;

    case eProc_SetMechanicTiltInertia :
        DNM_M_vDynamicsSetTiltInertia (pstDynamic,xValue);
        break;

    case eProc_SetMechanicTiltOrigin :
        DNM_M_vDynamicsSetTiltOrigin (pstDynamic,xValue);
        break;

    case eProc_SetMechanicStreamPriority :
        DNM_M_vDynamicsSetStreamPriority (pstDynamic,xValue);
        break;

    case eProc_SetMechanicStreamFactor :
        DNM_M_vDynamicsSetStreamFactor (pstDynamic,xValue);
        break;

    case eProc_MecSetSlideFactorX :
        DNM_M_vDynamicsSetSlideFactorX (pstDynamic,xValue);
        break;

    case eProc_MecSetSlideFactorY :
        DNM_M_vDynamicsSetSlideFactorY (pstDynamic,xValue);
        break;

    case eProc_MecSetSlideFactorZ :
        DNM_M_vDynamicsSetSlideFactorZ (pstDynamic,xValue);
        break;

    case eProc_MecSetHangingLimit :
        DNM_M_vDynamicsSetHanging(pstDynamic, TRUE);
        DNM_M_vDynamicsSetCollide (pstDynamic,TRUE);
        DNM_M_vDynamicsSetKeepWallSpeedZ (pstDynamic,TRUE);
        DNM_M_vDynamicsSetCollisionControl (pstDynamic,TRUE);
        DNM_M_vDynamicsSetSlide (pstDynamic,MTH_C_ONE);
        DNM_M_vDynamicsSetRebound (pstDynamic,MTH_C_ZERO);

        DNM_fn_vSetHangingLimit (pstDynamic,xValue);
        break;

    case AI_PC_C_MecSetBaseCoeff : MEC_g_xBaseCoeff = xValue; break;
    case AI_PC_C_MecSetWalkCoeff : MEC_g_xWalkCoeff = xValue; break;

    default:
        break;
    }
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_SetMechanic3RealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stValue;
    MTH_tdxReal           xValue1, xValue2, xValue3;
    DNM_tdstDynamics     *pstDynamic;
    void                 *h_Dynam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stValue);
    xValue1 = M_GetSetParam_xValue (&stValue);
    M_EvalNextParameter(&stValue);
    xValue2 = M_GetSetParam_xValue (&stValue);
    M_EvalNextParameter(&stValue);
    xValue3 = M_GetSetParam_xValue (&stValue);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    if (!h_Dynam)
    {
        return(p_stTree);
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

    switch (eProcedureId)
    {
    case eProc_SetMechanicInertiaXYZ :
        DNM_M_vDynamicsSetInertiaFactorX (pstDynamic,xValue1);
        DNM_M_vDynamicsSetInertiaFactorY (pstDynamic,xValue2);
        DNM_M_vDynamicsSetInertiaFactorZ (pstDynamic,xValue3);
        break;

    default:
        break;
    }

    return p_stTree;
}

/* 0x004CCE40 */
tdstNodeInterpret *__cdecl fn_p_SetMechanicVectorParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stValue;
	MTH3D_tdstVector *p_stVector, stVector;
	DNM_tdstDynamics* pstDynamic;
	MS_tdxHandleToDynam h_Dynam;
	HIE_tdstSuperObject *hNewSuperObjPerso;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	M_EvalNextParameter(&stValue);
	p_stVector = &M_GetSetParam_stVertexValue(&stValue);

	h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

	if (!h_Dynam)
	{
		return(p_stTree);
	}

	pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

	switch (eProcedureId)
	{
	case eProc_SetMechanicSpeedMax:
		{
			MTH_tdxReal xTmp;

			stVector = *DNM_M_pDynamicsGetMaxSpeed(pstDynamic);

			xTmp = MTH3D_M_xGetXofVector(p_stVector);
			if ( MTH_M_bGreaterZero(xTmp) )
				MTH3D_M_vSetXofVector(&stVector, xTmp);
			xTmp = MTH3D_M_xGetYofVector(p_stVector);
			if ( MTH_M_bGreaterZero(xTmp) )
				MTH3D_M_vSetYofVector(&stVector, xTmp);
			xTmp = MTH3D_M_xGetZofVector(p_stVector);
			if ( MTH_M_bGreaterZero(xTmp) )
				MTH3D_M_vSetZofVector(&stVector, xTmp);

			DNM_M_vDynamicsSetMaxSpeed (pstDynamic,&stVector);
		}
		break;

	case eProc_SetMechanicStreamSpeed:
		DNM_M_vDynamicsSetStreamSpeed (pstDynamic,p_stVector);
		break;

	case eProc_AddMechanicStreamSpeed:
		MTH3D_M_vAddVector ( &stVector, DNM_M_pDynamicsGetStreamSpeed (pstDynamic), p_stVector );
		DNM_M_vDynamicsSetStreamSpeed (pstDynamic,&stVector);
		break;

	default:
		break;
	}

	return p_stTree;
}

/* 0x004CD000 */
tdstNodeInterpret *__cdecl fn_p_SetMechanicSpeedVector(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stValue;
    MTH3D_tdstVector     *p_stVector;
    DNM_tdstDynamics     *pstDynamic;
    void                 *h_Dynam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stValue);
    p_stVector = &M_GetSetParam_stVertexValue(&stValue);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    if (!h_Dynam)
    {
        return(p_stTree);
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

    switch (eProcedureId)
    {

    case eProc_ProposeSpeed :
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetProposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedZ (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeed (pstDynamic,p_stVector);
        break;

    case eProc_ImposeSpeed :
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetImposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedZ (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeed (pstDynamic,p_stVector);
        break;

    case eProc_AddSpeed :
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetAddSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedZ (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeed (pstDynamic,p_stVector);
        break;

    case eProc_ProposeAbsoluteSpeed :
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetProposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedZ (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeed (pstDynamic,p_stVector);
        break;

    case eProc_ImposeAbsoluteSpeed :
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetImposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedZ (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeed (pstDynamic,p_stVector);
        break;

    case eProc_AddAbsoluteSpeed :
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetAddSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedZ (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeed (pstDynamic,p_stVector);
        break;

    case eProc_MoveLimit :

        DNM_M_vDynamicsSetLimitX(pstDynamic, TRUE);
        DNM_M_vDynamicsSetLimitY(pstDynamic, TRUE);
        DNM_M_vDynamicsSetLimitZ(pstDynamic, TRUE);
        MTH3D_M_vCopyVector(DNM_M_pDynamicsGetLimit(pstDynamic), p_stVector);
        break;

    default:
        break;
    }

    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_SetMechanicSpeedReal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stValue;
    DNM_tdstDynamics     *pstDynamic;
    void                 *h_Dynam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    MTH_tdxReal           xValueX, xValueY, xValueZ;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    if (!h_Dynam)
    {
        return(p_stTree);
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

    switch (eProcedureId)
    {

    case eProc_ImposeSpeedX :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetImposeSpeedX (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        break;

    case eProc_ImposeSpeedY :
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetImposeSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_ImposeSpeedZ :
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetImposeSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_ImposeSpeedXY :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetImposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_ImposeSpeedXYZ :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetImposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_ProposeSpeedX :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetProposeSpeedX (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueX);
        break;

    case eProc_ProposeSpeedY :
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetProposeSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_ProposeSpeedZ :
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetProposeSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_ProposeSpeedXY :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetProposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_ProposeSpeedXYZ :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetProposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueY);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_ImposeAbsoluteSpeedX :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetImposeSpeedX (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        break;

    case eProc_ImposeAbsoluteSpeedY :
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetImposeSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_ImposeAbsoluteSpeedZ :
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetImposeSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_ImposeAbsoluteSpeedXY :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetImposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_ImposeAbsoluteSpeedXYZ :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteImposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetImposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetImposeSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_ProposeAbsoluteSpeedX :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetProposeSpeedX (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueX);
        break;

    case eProc_ProposeAbsoluteSpeedY :
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetProposeSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_ProposeAbsoluteSpeedZ :
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetProposeSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_ProposeAbsoluteSpeedXY :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetProposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_ProposeAbsoluteSpeedXYZ :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteProposeSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetProposeSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetProposeSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueY);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetProposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_AddSpeedX :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetAddSpeedX (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetAddSpeed (pstDynamic),xValueX);
        break;

    case eProc_AddSpeedY :
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetAddSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetAddSpeed (pstDynamic),xValueY);
        break;

    case eProc_AddSpeedZ :
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetAddSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetAddSpeed (pstDynamic),xValueZ);
        break;

    case eProc_AddSpeedXY :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetAddSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetAddSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetAddSpeed (pstDynamic),xValueY);
        break;

    case eProc_AddSpeedXYZ :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, FALSE );
        DNM_M_vDynamicsSetAddSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetAddSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetAddSpeed (pstDynamic),xValueY);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetAddSpeed (pstDynamic),xValueZ);
        break;

    case eProc_AddAbsoluteSpeedX :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetAddSpeedX (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        break;

    case eProc_AddAbsoluteSpeedY :
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetAddSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_AddAbsoluteSpeedZ :
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetAddSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_AddAbsoluteSpeedXY :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetAddSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedY (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        break;

    case eProc_AddAbsoluteSpeedXYZ :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_bDynamicsSetAbsoluteAddSpeed (pstDynamic, TRUE );
        DNM_M_vDynamicsSetAddSpeedX (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedY (pstDynamic,TRUE);
        DNM_M_vDynamicsSetAddSpeedZ (pstDynamic,TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueY);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetImposeSpeed (pstDynamic),xValueZ);
        break;

    case eProc_MoveLimitX :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        DNM_M_vDynamicsSetLimitX(pstDynamic, TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetLimit (pstDynamic),xValueX);
        break;

    case eProc_MoveLimitY :
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        DNM_M_vDynamicsSetLimitY(pstDynamic, TRUE);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetLimit (pstDynamic),xValueY);
        break;

    case eProc_MoveLimitXYZ :
        M_EvalNextParameter(&stValue);
        xValueX = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueY = M_GetSetParam_xValue (&stValue);
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_vDynamicsSetLimitX(pstDynamic, TRUE);
        DNM_M_vDynamicsSetLimitY(pstDynamic, TRUE);
        DNM_M_vDynamicsSetLimitZ(pstDynamic, TRUE);
        MTH3D_M_vSetXofVector (DNM_M_pDynamicsGetLimit (pstDynamic),xValueX);
        MTH3D_M_vSetYofVector (DNM_M_pDynamicsGetLimit (pstDynamic),xValueY);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetLimit (pstDynamic),xValueZ);
        break;

    case eProc_MoveLimitZ :
        M_EvalNextParameter(&stValue);
        xValueZ = M_GetSetParam_xValue (&stValue);
        DNM_M_vDynamicsSetLimitZ(pstDynamic, TRUE);
        MTH3D_M_vSetZofVector (DNM_M_pDynamicsGetLimit (pstDynamic),xValueZ);
        break;

    case eProc_StopMoveLimitX :
        DNM_M_vDynamicsSetLimitX(pstDynamic, FALSE);
        break;

    case eProc_StopMoveLimitY :
        DNM_M_vDynamicsSetLimitY(pstDynamic, FALSE);
        break;

    case eProc_StopMoveLimitZ :
        DNM_M_vDynamicsSetLimitZ(pstDynamic, FALSE);
        break;

    case eProc_StopMoveLimitXYZ :
        DNM_M_vDynamicsSetLimitX(pstDynamic, FALSE);
        DNM_M_vDynamicsSetLimitY(pstDynamic, FALSE);
        DNM_M_vDynamicsSetLimitZ(pstDynamic, FALSE);
        break;

    case eProc_MecSetHangingOff :
        DNM_M_vDynamicsSetHanging(pstDynamic, FALSE);
        break;

    default:
        break;
    }

    return(p_stTree);
}

tdstNodeInterpret *fn_p_stChangeActorSpoFlag(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stValue;
	HIE_tdstSuperObject *hNewSuperObjPerso;
	long lFlag, lSet;
	unsigned long ulFlags, ulMask;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	M_EvalNextParameter(&stValue);
	lFlag = M_GetSetParam_lValue(&stValue);
	M_EvalNextParameter(&stValue);
	lSet = M_GetSetParam_lValue(&stValue);

	g_hSPOChangeFlag = hNewSuperObjPerso;
	ulFlags = hNewSuperObjPerso->ulFlags;
	ulMask = 1 << lFlag;
	if (lSet)
		ulFlags |= ulMask;
	else
		ulFlags &= ~ulMask;
	hNewSuperObjPerso->ulFlags = ulFlags;

	return p_stTree;
}

/* 0x004CDDF0 */
tdstNodeInterpret *__cdecl fn_p_PlatformLink(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stValue;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    void                 *h_Dynam;
    void                 *pstDynamic;
    void                 *hPlatform;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
    if (!h_Dynam)
        return p_stTree;

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    switch (eProcedureId)
    {
    case eProc_SetPlatformLink:
        M_EvalNextParameter(&stValue);

        hPlatform = (HIE_tdstSuperObject *)M_GetSetParam_p_stSupObjValue(&stValue);
        MEC_fn_vForcePlatformLink(pstDynamic, hNewSuperObjPerso, hPlatform);
        break;
    case eProc_FreePlatformLink:
        MEC_fn_vFreePlatformLink(pstDynamic, hNewSuperObjPerso);
        break;
    default:
        break;
    }
    return p_stTree;
}

/* 0x004CDE90 */
tdstNodeInterpret *__cdecl fn_p_HierFatherLink(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stValue;
	DNM_tdstDynamics* pstDynamic;
	MS_tdxHandleToDynam h_Dynam;
	HIE_tdstSuperObject *hNewSuperObjPerso;
	HIE_tdstSuperObject *hChildSuperObject;
	HIE_tdstSuperObject *hPlatform;
	tdstList* p_stList;
	int i;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
	if ( h_Dynam )
		pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
	else
		pstDynamic = NULL;

	switch (eProcedureId)
	{
	case eProc_HierSetFather:
		M_EvalNextParameter( &stValue );

		if ( !M_GetSetParam_p_stEngineObjValue(&stValue) )
		{
			HIE_fn_vChangeFather(hNewSuperObjPerso, HIE_M_hGetSuperObjectFather(hNewSuperObjPerso), fn_bStandardGameIsAPlatform(hNewSuperObjPerso));
		}
		else
		{
			hPlatform = (HIE_tdstSuperObject *) M_GetSetParam_p_stSupObjValue( &stValue );

			if ( pstDynamic && MEC_fn_bIsBaseMechanic(pstDynamic) )
			{
				MEC_fn_vForcePlatformLink(pstDynamic,hNewSuperObjPerso,hPlatform);
			}
			else
			{

				HIE_fn_vChangeFather(hNewSuperObjPerso, hPlatform, FALSE);
			}
		}
		break;

	case eProc_HierFreeFather:
		if ( pstDynamic && MEC_fn_bIsBaseMechanic(pstDynamic) )
			MEC_fn_vFreePlatformLink(pstDynamic, hNewSuperObjPerso);
		else
			fn_vReputCharacterSuperObjectAtTheWorld(hNewSuperObjPerso);
		break;

	case eProc_HierListOfSon:
		M_EvalNextParameter(&stValue);
		p_stList=(tdstList *) M_GetSetParam_Dsg_List(&stValue);
		M_ClearList(p_stList);

		if ( M_ucGetMaxSizeOfList(p_stList) > 0 )
		{

			HIE_M_ForEachChildOf (hNewSuperObjPerso,hChildSuperObject,i)
			{
				if (HIE_fn_ulGetSuperObjectType(hChildSuperObject) == HIE_C_ulActor)
				{
					fn_vPutInList(p_stList, hChildSuperObject);

					if ( M_ucNbEltInList(p_stList)==M_ucGetMaxSizeOfList(p_stList) )
					{
						return p_stTree;
						break;
					}
				}
			}
		}
		break;

	default:
		break;
	}
	return p_stTree;
}

/* 0x004CE030 */
tdstNodeInterpret *__cdecl fn_p_SetMechanicListParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stValue;
	tdstList* p_stList;
	MTH3D_tdstVector* p_stVector;
	struct DNM_stDynamics* pstDynamic;
	MS_tdxHandleToDynam h_Dynam;
	unsigned long ulMaxList, ulCounter;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stValue);
	p_stList=(tdstList *) M_GetSetParam_Dsg_List(&stValue);

	M_EvalNextParameter(&stValue);
	p_stVector = &M_GetSetParam_stVertexValue(&stValue);

	switch (eProcedureId)
	{
	case eProc_AddMechanicStreamSpeedList :
		ulMaxList = M_ucNbEltInList (p_stList);
		for (ulCounter = 0; ulCounter < ulMaxList; ulCounter ++)
		{
			HIE_tdstSuperObject *hSuperObject;
			MTH3D_tdstVector stVector;

			hSuperObject = fn_p_stGetPersoInList (p_stList,(unsigned char)ulCounter);
			h_Dynam = M_GetMSHandle(hSuperObject,Dynam);

			if (!h_Dynam)
			{
				return(p_stTree);
				break;
			}

			pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

			MTH3D_M_vAddVector ( &stVector, DNM_M_pDynamicsGetStreamSpeed (pstDynamic), p_stVector );
			DNM_M_vDynamicsSetStreamSpeed (pstDynamic,&stVector);
		}
		break;

	default:
		break;
	}

	return p_stTree;
}

/* 0x004CE110 */
tdstNodeInterpret *__cdecl fn_p_stResetLastCollisionActor(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    DNM_tdstReport       *p_stReport;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case eProc_ResetLastCollisionActor:
        if (M_GetMSHandle(hNewSuperObjPerso,StandardGame) != NULL)
            fn_vSuperObjectSetLastCollidedCharacter(hNewSuperObjPerso, NULL);
        break;
    case eProc_ClearCollisionReport:
        p_stReport = fn_pstGetDNMReport(hNewSuperObjPerso);
        if (p_stReport != NULL)
            DNM_M_ulReportSetSurfaceState(p_stReport, C_WOT_ulNoObstacle);
        break;
    default:
        break;
    }
    return p_stTree;
}

/* 0x004CE180 */
tdstNodeInterpret *__cdecl fn_p_SetMechanic3Real(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stValue;
	DNM_tdstDynamics* pstDynamic;
	MS_tdxHandleToDynam h_Dynam;
	HIE_tdstSuperObject *hNewSuperObjPerso;
	MTH_tdxReal xValue1, xValue2, xValue3;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
	if (!h_Dynam)
	{
		return(p_stTree);
	}

	pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
	if (!pstDynamic) return p_stTree;

	M_EvalNextParameter(&stValue);
	xValue1 = M_GetSetParam_xValue (&stValue);
	M_EvalNextParameter(&stValue);
	xValue2 = M_GetSetParam_xValue (&stValue);
	M_EvalNextParameter(&stValue);
	xValue3 = M_GetSetParam_xValue (&stValue);

	switch (eProcedureId)
	{

	case eProc_MecSetScale:
		DNM_M_vDynamicsSetScale ( pstDynamic, xValue1, xValue2, xValue3 );
		DNM_M_vDynamicsSetChangeScale ( pstDynamic, TRUE );
		break;

	case eProc_MecSetSlideFactorXYZ:
		DNM_M_vDynamicsSetSlideFactorX ( pstDynamic, xValue1 );
		DNM_M_vDynamicsSetSlideFactorY ( pstDynamic, xValue2 );
		DNM_M_vDynamicsSetSlideFactorZ ( pstDynamic, xValue3 );
		break;

	default:
		break;
	}

	return p_stTree;
}

/* 0x004CE280 */
tdstNodeInterpret *__cdecl fn_p_SetMechanicClimbSpeedLimit(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stValue;
	HIE_tdstSuperObject *hNewSuperObjPerso;
	MTH_tdxReal xValue;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	M_EvalNextParameter(&stValue);
	xValue = M_GetSetParam_xValue (&stValue);

	MEC_fn_vSetClimbSpeedLimit (xValue);
	return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stShadow(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    HIE_tdstSuperObject *hNewSuperObjPerso;
    long  lValue;
    MTH_tdxReal xHeight;
    unsigned long lCustomBits;
    MS_tdxHandleToStandardGame hStdGame;
    enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case eProc_DisplayShadow:
        {
            hStdGame = M_GetMSHandle(hNewSuperObjPerso,StandardGame);
            lCustomBits = fn_ulStandardGameGetCustomBits(hStdGame);
            M_EvalNextParameter(&stValue);
            lValue = M_GetSetParam_lValue (&stValue);
            if (lValue)
            {

                lCustomBits |= GAM_C_CustBitActorHasShadow;
            }
            else
            {

                lCustomBits &= ~GAM_C_CustBitActorHasShadow;
            }
            fn_vStandardGameSetCustomBits(hStdGame,lCustomBits);
            break;
        }
        #if !defined(_AI_EXCLUDE_NEVER_USED_)

        case eProc_ChangeShadowHeight:
            M_EvalNextParameter(&stValue);
            xHeight = M_GetSetParam_xValue(&stValue);
            *fn_p_x3dDataGetSHWHeightFromSO(hNewSuperObjPerso) = xHeight;
            break;
        case eProc_ChangeShadowVector:
            M_EvalNextParameter(&stValue);
            MTH3D_M_vCopyVector(fn_p_st3dDataGetSHWDeformationVectorFromSO(hNewSuperObjPerso), &M_GetSetParam_stVectorValue(&stValue));
            break;
            #endif

        default :
        {
            return p_stTree;
        }
        break;
    }

    return p_stTree;
}

/* 0x004CE3E0 */
tdstNodeInterpret *__cdecl fn_p_stSetPrivilegeActivationZDx(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hPerso;
    void                 *hCollSet;
    long                  lZoneNumber;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);

    hCollSet = M_GetMSHandle(hPerso,CollSet);
    M_EvalNextParameter(&stParam);
    lZoneNumber = M_GetSetParam_lValue(&stParam);
    lZoneNumber--;

    switch (eProcedureId)
    {

    case eProc_ForceActivationZDD:
        CS_fn_vSetPrivilegedActivationZone(0, hCollSet, (short)lZoneNumber, 1);
        break;
    case eProc_ForceActivationZDM:
        CS_fn_vSetPrivilegedActivationZone(1, hCollSet, (short)lZoneNumber, 1);
        break;
    case eProc_ForceActivationZDR:
        CS_fn_vSetPrivilegedActivationZone(3, hCollSet, (short)lZoneNumber, 1);
        break;
    case eProc_ForceActivationZDE:
        CS_fn_vSetPrivilegedActivationZone(2, hCollSet, (short)lZoneNumber, 1);
        break;

    case eProc_ForceDesactivationZDE:
        CS_fn_vSetPrivilegedActivationZone(2, hCollSet, (short)lZoneNumber, 2);
        break;
    case eProc_ForceDesactivationZDD:
        CS_fn_vSetPrivilegedActivationZone(0, hCollSet, (short)lZoneNumber, 2);
        break;
    case eProc_ForceDesactivationZDM:
        CS_fn_vSetPrivilegedActivationZone(1, hCollSet, (short)lZoneNumber, 2);
        break;
    case eProc_ForceDesactivationZDR:
        CS_fn_vSetPrivilegedActivationZone(3, hCollSet, (short)lZoneNumber, 2);
        break;

    case eProc_LibereActivationZDD:
        CS_fn_vSetPrivilegedActivationZone(0, hCollSet, (short)lZoneNumber, 0);
        break;
    case eProc_LibereActivationZDR:
        CS_fn_vSetPrivilegedActivationZone(3, hCollSet, (short)lZoneNumber, 0);
        break;
    case eProc_LibereActivationZDM:
        CS_fn_vSetPrivilegedActivationZone(1, hCollSet, (short)lZoneNumber, 0);
        break;
    case eProc_LibereActivationZDE:
        CS_fn_vSetPrivilegedActivationZone(2, hCollSet, (short)lZoneNumber, 0);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return p_stTree;
    }
    return p_stTree;
}

tdstNodeInterpret *fn_p_stSetCollSetCollisionFlag( HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam				stParam;
	HIE_tdxHandleToSuperObject	hPerso;
	ACP_tdxBool                 bValue;
	enum tdeProcedureId_        eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	MS_tdxHandleToCollSet hCollSet;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hPerso);

	hCollSet = M_GetMSHandle(hPerso,CollSet);

	M_EvalNextParameter( &stParam );
	bValue = M_GetSetParam_lValue( &stParam );

	switch(eProcedureId)
	{
	case eProc_SetNoCollisionWithMap:
		fn_vCollSetSetCharacterNoCollisionWithMap( hCollSet, bValue );
		break;

	case eProc_SetNoCollisionWithSecondCharact:
		fn_vCollSetSetCharacterNoCollisionWithSecondaryCharacter( hCollSet, bValue );
		break;

	case eProc_SetNoCollisionWithMainCharact:
		fn_vCollSetSetCharacterNoCollisionWithMainCharacter( hCollSet, bValue );
		break;

	case eProc_SetNoCollisionWithOtherSectors:
		fn_vCollSetSetCharacterNoCollisionWithOtherSectors( hCollSet, bValue );
		break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
	case eProc_SetNoCollisionWithProjectile:
		fn_vCollSetSetCharacterNoCollisionWithProjectile( hCollSet, bValue );
		break;
#endif

	case eProc_SetNoCollisionZdeWithProjectile:
		fn_vCollSetSetCharacterNoCollisionZdeWithProjectile( hCollSet, bValue );
		break;

	default:

		M_AIFatalError(E_uwAIFatalNotValidProcedure);
		return(p_stTree);
		break;
	}
	return p_stTree;
}

/* 0x004CE6D0 */
tdstNodeInterpret *__cdecl fn_p_stSetComputationFrequency(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    HIE_tdstSuperObject  *hPerso;
    tdstGetSetParam    stParam;
    unsigned char         ucFrequency;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);

    M_EvalNextParameter(&stParam);
    ucFrequency = M_GetSetParam_ucValue(&stParam);

    switch (eProcedureId)
    {
    case eProc_SetCollComputeFrequency:
        fn_vCollSetSetCollComputeFrequency(M_GetMSHandle(hPerso,CollSet), ucFrequency);
        break;
    case eProc_SetBrainComputeFrequency:
        fn_v3dDataSetBrainComputationFrequency(M_GetMSHandle(hPerso,3dData), ucFrequency);
        break;
    case eProc_SetLightComputeFrequency:
        fn_v3dDataSetLightComputationFrequency(M_GetMSHandle(hPerso,3dData), ucFrequency);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        break;
    }
    return p_stTree;
}

/* 0x004CE790 */
tdstNodeInterpret *__cdecl fn_p_stActivationZDR(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam				stParam;
	HIE_tdstSuperObject	*hPerso;
    enum tdeProcedureId_        eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hPerso);

	M_EvalNextParameter( &stParam );

	if (M_GetSetParam_lValue( &stParam ))
		HIE_fn_SO_vSetFlags( hPerso, HIE_fn_SO_ulGetFlags(hPerso) & (~HIE_C_Flag_ulNotPickable) );
	else
		HIE_fn_SO_vSetFlags( hPerso, HIE_fn_SO_ulGetFlags(hPerso) | HIE_C_Flag_ulNotPickable );

	return p_stTree;
}

/* 0x004CE7F0 */
tdstNodeInterpret *__cdecl fn_p_LinkControl(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam				stParam;
	HIE_tdstSuperObject	*hPerso;
    enum tdeProcedureId_        eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	ACP_tdxBool                 bValue;
	struct DNM_stDynamics		*pstDynamic;
	MS_tdxHandleToDynam			h_Dynam;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hPerso);

	M_EvalNextParameter( &stParam );
    bValue = M_GetSetParam_lValue( &stParam );

	h_Dynam = M_GetMSHandle(hPerso,Dynam);
	if (!h_Dynam)
	{
		return(p_stTree);
	}

	pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
	if (!pstDynamic)
		return p_stTree;

	DNM_M_bDynamicsSetLockPlatform (pstDynamic,bValue);

	return p_stTree;
}

/* 0x004D09C0 */
tdstNodeInterpret *__cdecl fn_p_stSetBooleanInArray(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam			stParam;
	enum tdeProcedureId_		eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	unsigned char				ucArrayId;
	unsigned long				ulIndex;
	ACP_tdxBool					bState;
	AI_tdstMind *				p_stMind;

  M_vEvalNextVarId(p_stMind, ucArrayId);

	M_EvalNextParameter(&stParam);
	ulIndex = M_GetSetParam_lValue(&stParam);
	ulIndex--;

	M_EvalNextParameter(&stParam);
	bState = (M_GetSetParam_lValue(&stParam) ? TRUE : FALSE);

	switch(eProcedureId)
	{
	case eProc_SetBooleanInArray:
		{
			unsigned long	ulPos		= (ulIndex >> 5);
			unsigned long	ulBit		= (ulIndex & 31);

			if( fn_ucGetDsgVar(ucArrayId , (unsigned char)ulPos , p_stMind , &stParam) == C_VALID_GET )
			{
				unsigned ulValue = M_GetSetParam_lValue(&stParam);
				if(bState)
				{
					ulValue |= (1 << ulBit);
				}
				else
				{
					ulValue &= ~(1 << ulBit);
				}

				M_Full_GetSetParam_Integer(&stParam , ulValue);

				ucArrayId = fn_ucSetDsgVar(ucArrayId , (unsigned char)ulPos , p_stMind , &stParam);
			}
			break;
		}

	default:

		M_AIFatalError(E_uwAIFatalNotValidProcedure);
		break;
	}
	return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stSetDefaultFormatCharacter(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam		stParam;
    MTH_tdxReal			xCharWidth;
    MTH_tdxReal			xLineHeight;
    MTH_tdxReal			xCharZoom;

    M_EvalNextParameter( &stParam );
    xCharWidth = M_GetSetParam_xValue(&stParam );

    M_EvalNextParameter( &stParam );
    xLineHeight = M_GetSetParam_xValue(&stParam );

    M_EvalNextParameter( &stParam );
    xCharZoom = M_GetSetParam_xValue(&stParam );

    TFMT_vSetDefaultValuesCharacter(xCharWidth, xLineHeight,  xCharZoom);

    return p_stTree;
}

/* 0x004D0B40 */
tdstNodeInterpret *__cdecl fn_p_stSelectResolution(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    long               lResolution;

    M_EvalNextParameter(&stParam);
    lResolution = M_GetSetParam_lValue(&stParam);

    GLI_fn_lRequestNewDisplayMode(lResolution);

    return(p_stTree);
}

/* 0x004D0B70 */
tdstNodeInterpret *__cdecl fn_p_stMiscProtectProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    unsigned long         ulModule;
    AI_tdstMind          *p_stMind;
    unsigned char         ucVarId;
    tdstGetSetParam    stParam;
    MTH3D_tdstVector stVector;
    unsigned __int64 ulValue;

    ulModule = (unsigned long)GetModuleHandleA(NULL);

    if (eProcedureId != eProc_UpdateChecksum)
    {
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return p_stTree;
    }

    M_vEvalNextVarId(p_stMind, ucVarId);

    if (fn_ucGetDsgVar(ucVarId, 0, p_stMind, &stParam) != 1)
        return p_stTree;

    {
        stVector = M_GetSetParam_stVectorValue(&stParam);

        M_EvalNextParameter(&stParam);
        ulValue = *(unsigned long *)(ulModule + M_GetSetParam_lValue(&stParam));
        *(unsigned __int64 *)&stVector += ulValue * ulValue;
        M_GetSetParam_stVectorValue(&stParam) = stVector;
        M_GetSetParam_Type(&stParam) = E_vt_Vector;
        fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
    }
    return p_stTree;
}

/* 0x004D0C80 */
tdstNodeInterpret *__cdecl fn_p_stShellExecuteProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    char                 *szFile;

    if (M_eProcedureIdInterpret(p_stTree-1) != eProc_ShellExecute)
    {
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return(p_stTree);
    }
    M_EvalNextParameter(&stParam);
    szFile = fn_szGetStringFromTextOrStringParam(&stParam);
    ShellExecuteA(NULL, NULL, szFile, NULL, NULL, 0);
    return(p_stTree);
}

/* 0x004D11B0 */
tdstNodeInterpret *__cdecl fn_p_stTextSuperImposed(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
  tdstGetSetParam stParam;
  M_EvalNextParameter(&stParam);
  TEXT_gc_ViewportFixed = (char) M_GetSetParam_lValue(&stParam);
  return p_stTree;
}

/* 0x004D11E0 */
tdstNodeInterpret *__cdecl fn_p_stTextIntegerParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	long			l_NumInt, l_ValInt;

	M_EvalNextParameter(&stParam);
	l_NumInt = M_GetSetParam_lValue(&stParam);

	M_EvalNextParameter(&stParam);
	l_ValInt = M_GetSetParam_lValue(&stParam);

	if(l_NumInt >= TEXT_MAX_PARAMETERS)
		l_NumInt = TEXT_MAX_PARAMETERS - 1;

	TEXT_gai_IntParameters[l_NumInt] = l_ValInt;

	return p_stTree;
}

/* 0x004D1240 */
tdstNodeInterpret *__cdecl fn_p_stTextRealParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	long			l_NumInt;
	MTH_tdxReal		x_ValInt;

	M_EvalNextParameter(&stParam);
	l_NumInt = M_GetSetParam_lValue(&stParam);

	M_EvalNextParameter(&stParam);
	x_ValInt = M_GetSetParam_xValue(&stParam);

	if(l_NumInt >= TEXT_MAX_PARAMETERS)
		l_NumInt = TEXT_MAX_PARAMETERS - 1;

	TEXT_gaf_FloatParameters[l_NumInt] = MTH_M_xRealToFloat(x_ValInt);

	return p_stTree;
}

/* 0x004D1660 */
tdstNodeInterpret *__cdecl fn_p_stCode4ChangeCaractere(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
  tdstGetSetParam stParam;
  tdstEngineObject *p_stEngineObject = NULL;

  enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

  unsigned char ucPosLetter = 0 , ucLetter = 0 ;
  char          *pszString = NULL ;

  M_EvalNextParameter(&stParam);
  p_stEngineObject = M_GetSetParam_p_stEngineObjValue(&stParam);

  M_EvalNextParameter(&stParam);
  pszString = (char *)fn_szGetStringFromTextOrStringParam(&stParam);

  M_EvalNextParameter(&stParam);
  ucPosLetter = M_GetSetParam_ucValue(&stParam);

  M_EvalNextParameter(&stParam);
  ucLetter = M_GetSetParam_ucValue(&stParam);

  switch ( eProcedureId )
  {
    case eProc_ChangeCaractere:
        {
					if  ( pszString )
					{
            register int iCpt = 0;
						int iStrLen = strlen(pszString), iTrueLetterPos;

            while( pszString[iCpt++] == '/')
            {
                while( pszString[iCpt++] != ':' )
				{}
            }
						iTrueLetterPos = ucPosLetter + iCpt - 1;

            if ( iTrueLetterPos > iStrLen )
            {
                pszString[iStrLen - 1] = ucLetter;
            }
            else
            {
                pszString[iTrueLetterPos] = ucLetter;
            }

            TFMT_vChangeLetter( M_GetSuperObject(p_stEngineObject), ucPosLetter, ucLetter );
        }
        }
        break;

	default:
		break;
  }

  return p_stTree;
}

/* 0x004D19C0 */
tdstNodeInterpret *__cdecl fn_p_stSetLocalLight(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	MS_tdxHandleToMSLight hMSLight;

	if(eProcedureId == eProc_FixeLumierePersoLocal) {
		HIE_tdstSuperObject *p_SuperObjPersoTreated;
		unsigned char bLocalLight;
		unsigned char bOnlyLocalLight;

		M_EvalNextParameter(&stParam);
		p_SuperObjPersoTreated=M_GetSetParam_p_stSupObjValue(&stParam);

		M_EvalNextParameter(&stParam);
		bLocalLight = M_GetSetParam_ucValue(&stParam);

		M_EvalNextParameter(&stParam);
		bOnlyLocalLight = M_GetSetParam_ucValue(&stParam);

		hMSLight = M_GetMSHandle(p_SuperObjPersoTreated,MSLight);

		if (!hMSLight)
			return(p_stTree);

		if (bLocalLight) {

			SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(hMSLight));

			if (bOnlyLocalLight) { p_SuperObjPersoTreated->ulFlags |= HIE_C_Flag_ExcluLight; }
			else { p_SuperObjPersoTreated->ulFlags &= ~HIE_C_Flag_ExcluLight; }

			fn_vMSLightSetLocalLight(hMSLight,TRUE);
			fn_vMSLightSetOnlyLocalLight(hMSLight,bOnlyLocalLight);
		}
		else {
			HIE_tdstSuperObject *hSector = GAM_fn_hGetCurrentSector(p_SuperObjPersoTreated);

			if (bOnlyLocalLight) { p_SuperObjPersoTreated->ulFlags |= HIE_C_Flag_ExcluLight; }
			else { p_SuperObjPersoTreated->ulFlags &= ~HIE_C_Flag_ExcluLight; }

			if (hSector) {
				SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(hMSLight));
				SECT_fn_vAddTailDNMLightsListNode(hSector,fn_hMSLightGetLightNodeInSector(hMSLight));
			}

			fn_vMSLightSetLocalLight(hMSLight,FALSE);
			fn_vMSLightSetOnlyLocalLight(hMSLight, bOnlyLocalLight);
		}

		return(p_stTree);
	}

	return(p_stTree);
}

/* 0x004D1CE0 */
tdstNodeInterpret *__cdecl fn_p_stCapabilityProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
	unsigned long ubf32Capabilities;
  long lValue;
	struct tdstEngineObject_ * hEngineObj;

	HIE_tdstSuperObject *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

	M_EvalNextParameter(&stParam);
	ubf32Capabilities = (unsigned long) M_GetSetParam_CapsValue(&stParam);

	switch(eProcedureId)
	{
	case eProc_SetCapabilities :
		fn_vSetCapabilities(hEngineObj, ubf32Capabilities);
		return(p_stTree);
		break;

	case eProc_AddCapabilities :
		fn_vAddCapabilities(hEngineObj, ubf32Capabilities);
		return(p_stTree);
		break;

	case eProc_SubCapabilities :
		fn_vSubCapabilities(hEngineObj, ubf32Capabilities);
		return(p_stTree);
		break;

	case eProc_ChangeCapabilities :
	    M_EvalNextParameter(&stParam);
		lValue = M_GetSetParam_lValue(&stParam) ;
		fn_vChangeCapabilities(hEngineObj, ubf32Capabilities, lValue);
		return(p_stTree);
		break;

  default:
		break;
	}
	return(p_stTree);
}

/* 0x004D1DC0 */
tdstNodeInterpret *__cdecl fn_p_stReinitGraphProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    WP_tdHandleOfGraph    hGraph;
    tdstGetSetParam    stParam;

    M_EvalNextParameter(&stParam);
    hGraph = M_GetSetParam_GraphValue(&stParam);

    WPG_fn_vReinitGraph(hGraph);
    return(p_stTree);
}

/* 0x004D1DF0 */
tdstNodeInterpret *fn_p_stSetScrollSpeed(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	ACP_tdxHandleOfMaterial hMaterial;

	M_EvalNextParameter(&stParam);
	hMaterial = (ACP_tdxHandleOfMaterial)M_GetSetParam_lValue(&stParam);
	if (eProcedureId == eProc_FixeVitesseTexture)
	{
		MTH_tdxReal xU, xV;

		M_EvalNextParameter(&stParam);
		xU = M_GetSetParam_xValue(&stParam);
		xU = MTH_M_xMul(xU, 0.01f);
		M_EvalNextParameter(&stParam);
		xV = M_GetSetParam_xValue(&stParam);
		xV = MTH_M_xMul(xV, 0.01f);
		GLI_xSetMaterialTextureScrollingCoef(hMaterial, 0, 1, xU, xV);
		return p_stTree;
	}
	else if (eProcedureId == eProc_ScrollingOnOff)
	{
		unsigned char bOn;

		M_EvalNextParameter(&stParam);
		bOn = M_GetSetParam_ucValue(&stParam);
		GLI_xSetMaterialTextureScrollingOnOff(hMaterial, bOn);
		return p_stTree;
	}
	else if (eProcedureId == eProc_FixeDecalageTexture)
	{
		MTH_tdxReal xU, xV;

		M_EvalNextParameter(&stParam);
		xU = M_GetSetParam_xValue(&stParam);
		xU = MTH_M_xMul(xU, 0.01f);
		M_EvalNextParameter(&stParam);
		xV = M_GetSetParam_xValue(&stParam);
		xV = MTH_M_xMul(xV, 0.01f);
		GLI_xSetMaterialTextureDecalage(hMaterial, 0, 2, xU, xV);
		return p_stTree;
	}
	else if (eProcedureId == eProc_ScrollingPause)
	{
		unsigned char bOn;

		M_EvalNextParameter(&stParam);
		bOn = M_GetSetParam_ucValue(&stParam);
		GLI_xSetMaterialTextureScrollingOnOff(hMaterial, bOn ? 3 : 1);
		return p_stTree;
	}
	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x004D1F60 */
tdstNodeInterpret *__cdecl fn_p_stRLIProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
	MS_tdxHandleToMSLight hMSLight ;
	tdstGetSetParam stParam;
	long lIndex1 = -1;
	long lIndex2 = -1;
	long lNbRLI = -1;
	long lPercent = -1;

  HIE_tdstSuperObject *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	hMSLight = M_GetMSHandle(hNewSuperObjPerso,MSLight);

	switch(eProcedureId) {
		case eProc_NoRLI:
			lNbRLI   = 0 ;
			lIndex1  = 0 ;
			lIndex2  = 0 ;
			lPercent = 0 ;
			break ;
		case eProc_FixeRLI:
			lNbRLI   = 1 ;
			M_EvalNextParameter(&stParam);
			lIndex1  = M_GetSetParam_lValue(&stParam);
			lIndex2  = 0 ;
			lPercent = 0 ;
			break ;
		case eProc_BlendRLI:
			lNbRLI   = 2 ;
			M_EvalNextParameter(&stParam);
			lIndex1  = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lIndex2  = M_GetSetParam_lValue(&stParam) ;
			M_EvalNextParameter(&stParam);
			lPercent = M_GetSetParam_lValue(&stParam) ;
			break ;
	default:
break;
	}
	fn_vMSLightSetRLIParameter ( hMSLight, lNbRLI, lIndex1, lIndex2, lPercent) ;
	return p_stTree;
}

/* 0x004D2060 */
tdstNodeInterpret *__cdecl fn_p_stManageFrame(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam stParam		;

	HIE_tdstSuperObject *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	switch(eProcedureId) {

	case eProc_ChangeCurrFrame :
		{
			short wFrame;

			M_EvalNextParameter(&stParam);
			wFrame = M_GetSetParam_wValue(&stParam);
			;

			PLA_fn_vSetCurrFrame(hNewSuperObjPerso, (short) ((wFrame == PLA_C_wRandomFrame) ? -1 : wFrame));
		}
		return(p_stTree);
		break;

	case eProc_ChangeRandomFrame :
		PLA_fn_vSetCurrFrame(hNewSuperObjPerso,PLA_C_wRandomFrame);
		return(p_stTree);
		break;

	default:
		break;
	}
	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return(p_stTree);
}

/* 0x004D2810 */
tdstNodeInterpret *__cdecl fn_p_stTractionFactorProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
	unsigned char ucTractionFactor;
	struct tdstEngineObject_ * hEngineObj;

	HIE_tdstSuperObject *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

	M_EvalNextParameter(&stParam);
	ucTractionFactor = (unsigned char) M_GetSetParam_ucValue(&stParam);

	switch(eProcedureId)
	{
	case eProc_SetTractionFactor :
		fn_vStandardGameSetTractionFactor(hEngineObj->h_StandardGame, ucTractionFactor);
		return(p_stTree);
		break;

	default:
		break;
	}
	return(p_stTree);
}

/* 0x004D2880 */
tdstNodeInterpret *__cdecl fn_p_stTurnToPosition(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcId = M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam    stParam;
    MTH3D_tdstVector      stPosition, stLocalPosition, stPersoDirection, stCrossProd;
    MTH_tdxReal           xMaxAngle, xAngle;
    POS_tdstCompletePosition mGlobalToPerso;
    HIE_tdstSuperObject  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    stPosition = M_GetSetParam_stVectorValue(&stParam);

    M_EvalNextParameter(&stParam);
    xMaxAngle = M_ReturnParam_xValue(&stParam);
    xMaxAngle = MTH_M_xDegToRad(MTH_M_xAbs(xMaxAngle));

    POS_fn_vInvertMatrix(&mGlobalToPerso, HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso));

    POS_fn_vMulMatrixVertex(&stLocalPosition, &mGlobalToPerso, &stPosition);

    if (MTH3D_M_bIsNullVector(&stLocalPosition))
        return p_stTree;
    MTH3D_M_vSetVectorElements(&stPersoDirection, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
    MTH3D_M_vSetZofVector(&stLocalPosition, MTH_C_ZERO);

    xAngle = MTH3D_M_xDotProductVector(&stPersoDirection, &stLocalPosition);
    xAngle = MTH_M_xDiv(xAngle, MTH3D_M_xNormVector(&stLocalPosition));
    xAngle = MTH_M_xACos(xAngle);

    if (eProcId == eProc_TurnToPositionSpeed)
        xMaxAngle = MTH_M_xMul(xMaxAngle, MTH_M_xMul(MTH_M_xLongToReal(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime), MTH_M_xConstFloatToReal(0.001f)));

    xAngle = MTH_M_xMin(xAngle, xMaxAngle);

    MTH3D_M_vCrossProductVectorWithoutBuffer(&stCrossProd, &stPersoDirection, &stLocalPosition);
    if (MTH_M_bLess(MTH3D_M_xGetZofVector(&stCrossProd), MTH_C_ZERO))
        xAngle = MTH_M_xNeg(xAngle);

    if (!fn_ucInternalTurn(hNewSuperObjPerso, xAngle))
        fn_vSetProcedureActionReturn(1);

    return p_stTree;
}

/* 0x004D2AE0 */
tdstNodeInterpret *__cdecl fn_p_stFreezeAnim(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    enum tdeProcedureId_  eProcId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcId)
    {

    case eProc_FreezeAnim:
        ANI_fn_vFreeze(hNewSuperObjPerso);
        return p_stTree;

    case eProc_UnFreezeAnim:
        ANI_fn_vUnFreeze(hNewSuperObjPerso);
        return p_stTree;
    default:
        break;
    }
    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return p_stTree;
}

/* 0x004D2C60 */
int fni_CompareIntegerLess(const void *_pv_Elem1, const void *_pv_Elem2)
{
    long *p_lElement1 = (long *)_pv_Elem1;
    long *p_lElement2 = (long *)_pv_Elem2;

    return (*p_lElement2 < *p_lElement1) ? -1 : (*p_lElement2 == *p_lElement1) ? 0 : 1;
}

/* 0x004D2C80 */
int fni_CompareIntegerGreater(const void *_pv_Elem1, const void *_pv_Elem2)
{
    long *p_lElement1 = (long *)_pv_Elem1;
    long *p_lElement2 = (long *)_pv_Elem2;

    return (*p_lElement2 > *p_lElement1) ? -1 : (*p_lElement2 == *p_lElement1) ? 0 : 1;
}

/* 0x004D2CA0 */
int fni_CompareFloatGreater(const void *_pv_Elem1, const void *_pv_Elem2)
{
    MTH_tdxReal *p_xElement1 = (MTH_tdxReal *)_pv_Elem1;
    MTH_tdxReal *p_xElement2 = (MTH_tdxReal *)_pv_Elem2;

    return (MTH_M_bGreater(*p_xElement2, *p_xElement1)) ? -1 : (MTH_M_bEqual(*p_xElement2, *p_xElement1)) ? 0 : 1;
}

/* 0x004D2CD0 */
int fni_CompareFloatLess(const void *_pv_Elem1, const void *_pv_Elem2)
{
    MTH_tdxReal *p_xElement1 = (MTH_tdxReal *)_pv_Elem1;
    MTH_tdxReal *p_xElement2 = (MTH_tdxReal *)_pv_Elem2;

    return (MTH_M_bLess(*p_xElement2, *p_xElement1)) ? -1 : (MTH_M_bEqual(*p_xElement2, *p_xElement1)) ? 0 : 1;
}

/* 0x004D2D00 */
tdstNodeInterpret *__cdecl fn_p_stSortArray(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
  tdstGetSetParam			stParam;
  tdstArray					*p_stArray;
  unsigned char				ucVarId;
  long						lNbElements;
  long						lType;
  int (*p_fnCompare)(const void *, const void *);

  ucVarId = (unsigned char) M_ucVarIdInterpret(p_stTree);
  p_stTree ++;
  p_stArray = (tdstArray*) M_GetDsgVarAddr(AI_M_stGetMindOfSuperObj(p_SuperObjPerso),ucVarId);

  M_EvalNextParameter(&stParam);
  lNbElements = M_GetSetParam_lValue(&stParam);

  M_EvalNextParameter(&stParam);
  lType = M_GetSetParam_lValue(&stParam);

  if (lNbElements > (long)p_stArray->ucMaxSize)
	lNbElements = (long)p_stArray->ucMaxSize;

  switch(p_stArray->eType)
  {
  case 5:
	  {

		  if (lType)
			p_fnCompare = fni_CompareIntegerGreater;
		  else
			p_fnCompare = fni_CompareIntegerLess;
		  break;
	  }
  case 7:
	  {

		  if (lType)
			p_fnCompare = fni_CompareFloatGreater;
		  else
			p_fnCompare = fni_CompareFloatLess;
		  break;
	  }
  default :
	  {
		  return p_stTree;
		  break;
	  }
  }

  qsort((void *)p_stArray->d_ArrayElement, (int)lNbElements, C_SizeOfArrayElement, p_fnCompare);
  return p_stTree;
}

/* 0x004D2DB0 */
tdstNodeInterpret *__cdecl fn_p_stActiveJoystickAnal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_ eProcId = M_eProcedureIdInterpret(p_stTree-1);
    (void)p_SuperObjPerso;

    switch (eProcId)
    {

    case eProc_ActiveJoystickAnal:
        IPT_fn_vDesactiveJoystickAndPadControl();
        IPT_fn_vActiveJoystickControl();
        return p_stTree;

    case eProc_UnActiveJoystickAnal:
        IPT_fn_vDesactiveJoystickAndPadControl();
        return p_stTree;
    default:
        break;
    }

    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return p_stTree;
}

/* 0x004D3240 */
tdstNodeInterpret *__cdecl fn_p_stSetTooFarLimit(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
	long lValue;
	struct tdstEngineObject_ * hEngineObj;

	HIE_tdstSuperObject *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

	M_EvalNextParameter(&stParam);
	lValue = M_GetSetParam_lValue(&stParam);

	if(hEngineObj && hEngineObj->h_StandardGame)
	{
		fn_vStandardGameSetTooFarLimit(hEngineObj->h_StandardGame,(unsigned char)lValue);
	}
	return(p_stTree);
}

/* 0x004D32B0 */
tdstNodeInterpret *__cdecl fn_p_stSetTransparencyZone(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam        stParam;
    HIE_tdstSuperObject      *hNewSuperObjPerso;
    struct tdstEngineObject_ *hEngineObj;
    enum tdeProcedureId_      eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    long                      lValueMin, lValueMax;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    lValueMin = M_GetSetParam_lValue(&stParam);
    M_EvalNextParameter(&stParam);
    lValueMax = M_GetSetParam_lValue(&stParam);

    if (hEngineObj && hEngineObj->h_StandardGame)
    {
        hEngineObj->h_StandardGame->ucTransparencyZoneMin = (unsigned char)lValueMin;
        hEngineObj->h_StandardGame->ucTransparencyZoneMax = (unsigned char)lValueMax;
    }
    return p_stTree;
}

/* 0x004D3330 */
tdstNodeInterpret *__cdecl fn_p_stBaseFrequenceForMenu(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;

    M_EvalNextParameter(&stParam);
    GLI_vSetSinEffetBase(M_GetSetParam_xValue(&stParam));
    return(p_stTree);
}

/* 0x004D3360 */
tdstNodeInterpret *__cdecl fn_p_stSaveSinusEffectContext(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    (void)p_SuperObjPerso;

    if (eProcedureId == eProc_SaveSinusContext)
        GLI_vSaveSinusContext();
    else
        GLI_vRestoreSinusContext();
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stChangeActionProcedure(
HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    tdxHandleToState h_WantedState;
    ACP_tdxBool bHandleSkippedEventsIfRelevant ;
    unsigned long ulNbFramesForMerging = 0;
    MTH_tdxReal xNLParameter = 0.0f;

        enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

        HIE_tdstSuperObject *hNewSuperObjPerso;
        fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    h_WantedState=M_GetSetParam_ActionValue(&stParam);

    if ( eProcedureId == eProc_ChangeActionSmooth || eProcedureId == eProc_ChangeActionForceSmooth
    || eProcedureId == eProc_ChangeActionRandomSmooth || eProcedureId == eProc_ChangeActionWithEventsSmooth )
    {
        M_EvalNextParameter ( & stParam ) ;
        ulNbFramesForMerging = M_GetSetParam_lValue ( & stParam ) ;
    }
    if ( eProcedureId == eProc_ChangeActionSmoothNL || eProcedureId == eProc_ChangeActionForceSmoothNL
    || eProcedureId == eProc_ChangeActionRandomSmoothNL || eProcedureId == eProc_ChangeActionWithEventsSmoothNL )
    {
        M_EvalNextParameter ( & stParam ) ;
        xNLParameter = M_GetSetParam_xValue ( & stParam ) ;
    }
    if ( eProcedureId == eProc_ChangeActionWithEvents )
    {
        M_EvalNextParameter ( & stParam ) ;
        bHandleSkippedEventsIfRelevant = M_GetSetParam_lValue ( & stParam ) ;
    }
    else
        bHandleSkippedEventsIfRelevant = FALSE ;

    if ( PLA_fn_bSetNewState ( hNewSuperObjPerso , h_WantedState , ( ACP_tdxBool ) ( eProcedureId == eProc_ChangeActionForce ) , bHandleSkippedEventsIfRelevant , FALSE , ulNbFramesForMerging , xNLParameter ) )
    {
        MS_tdxHandleToDynam h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    if ( h_Dynam )
    {
        struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
        if ( p_stDynamics )
        {
            DNM_tdxHandleToMecIdentityCard hIdCard = fn_hGetStateMechanicsIdCard (h_WantedState);
            if ( DNM_M_pDynamicsGetCurrentIdCard(p_stDynamics) != hIdCard )
            {
                DNM_fn_vChangeIdCard(p_stDynamics, hIdCard);
            }
        }
    }
}
else
{
    fn_vSetProcedureActionReturn(C_ACTION_ENGINE_STOP_RULE);
}

    return(p_stTree);
}

/* 0x004D5730 */
tdstNodeInterpret *__cdecl fn_p_stChangeActionRandomProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
	tdxHandleToState h_WantedState;

	M_EvalNextParameter(&stParam);
	h_WantedState=M_GetSetParam_ActionValue(&stParam);

  if ( PLA_fn_bSetNewStateWithRandom(p_SuperObjPerso, h_WantedState) )
	{
		MS_tdxHandleToDynam h_Dynam = M_GetMSHandle(p_SuperObjPerso,Dynam);

		if ( h_Dynam )
		{
			struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
			if ( p_stDynamics )
			{
				DNM_tdxHandleToMecIdentityCard hIdCard = fn_hGetStateMechanicsIdCard (h_WantedState);
				if ( DNM_M_pDynamicsGetCurrentIdCard(p_stDynamics) != hIdCard )
				{
					DNM_fn_vChangeIdCard(p_stDynamics, hIdCard);
				}
			}
		}
	}
	else
	{
		fn_vSetProcedureActionReturn(C_ACTION_ENGINE_STOP_RULE);
	}
	return(p_stTree);
}

/* 0x004D57B0 */
tdstNodeInterpret *__cdecl fn_p_stDisplayProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    long lValue;

    HIE_tdstSuperObject *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    if (eProcedureId == eProc_DefaultDisplay)
    {
        lValue = HIE_fn_lGetSuperObjectDrawMask(hNewSuperObjPerso);
        lValue = (lValue | GLI_C_lIsNotGrided);
        fn_v3dDataSetDrawMask(M_GetMSHandle(hNewSuperObjPerso,3dData), lValue);
        HIE_fn_vSetSuperObjectDrawMask(hNewSuperObjPerso, lValue);
    }
    return(p_stTree);
}

tdstNodeInterpret *fn_p_stSkinMaterialProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	tdstGetSetParam stParam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	switch (eProcedureId)
	{
	case eProc_SkinMaterial:
		M_EvalNextParameter(&stParam);
		if (M_GetSetParam_lValue(&stParam) != 0)
			hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hSkinMaterial = (struct GLI_tdstMaterial_ *)M_GetSetParam_lValue(&stParam);
		break;
	case eProc_SkinIndex:
		M_EvalNextParameter(&stParam);
		hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->xSkinIndex = (short)M_GetSetParam_lValue(&stParam);
		break;
	}
	return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stTransparenceProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{

    enum tdeProcedureId_  eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam    stParam;
    MTH_tdxReal           xValue;
    long                  lValue;
    long                  lMode;
    ACP_tdxBool           bModule = FALSE;

    HIE_tdstSuperObject  *hNewSuperObjPerso;
    HIE_tdstSuperObject  *hModule = NULL;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);

    switch(eProcedureId)
    {
    case eProc_SetModuleTransparency :
    case eProc_SetModuleTransparency2 :
        {
            CHN_tdxHandleToChannelArray hChannelArray;
            unsigned short              uwChannelNumber;

            if ( eProcedureId == eProc_SetModuleTransparency )
            {
                uwChannelNumber = (unsigned short) M_GetSetParam_lModuleValue(&stParam);
            }
            else
            {
                uwChannelNumber = (unsigned short) M_GetSetParam_lValue(&stParam);
            }
            M_EvalNextParameter(&stParam);

            hChannelArray = fn_h3dDataGetChannelSOList(M_GetMSHandle(hNewSuperObjPerso, 3dData));
            if (hChannelArray == NULL)
                break;
            else
            {
                hNewSuperObjPerso = fn_hGetSuperObjectInChannel(hChannelArray,uwChannelNumber);
                if (hNewSuperObjPerso==NULL)
                    break;
            }
            HIE_fn_SO_vSetFlags(hNewSuperObjPerso, HIE_fn_SO_ulGetFlags(hNewSuperObjPerso) | HIE_C_Flag_ModuleTransparency);
        }
    case eProc_SetTransparency :
        {
            xValue = M_ReturnParam_xValue(&stParam);
            if (MTH_M_bLessZero(xValue))
                xValue = MTH_C_ZERO;
            else
                if (MTH_M_bGreater(xValue, MTH_M_xLongToReal(255)))
                    xValue = MTH_M_xLongToReal(255);
            HIE_fn_vSetSuperObjectTransparenceLevel(hNewSuperObjPerso, xValue);

            if (eProcedureId== eProc_SetTransparency)
            {

                PLA_fn_vUpdateTransparencyForModules(hNewSuperObjPerso);
            }
        }
        break;

    case eProc_ModuleTransparentDisplay :
    case eProc_ModuleTransparentDisplay2 :
        {
            CHN_tdxHandleToChannelArray hChannelArray;
            unsigned short              uwChannelNumber;

            if ( eProcedureId == eProc_ModuleTransparentDisplay )
            {
                uwChannelNumber = (unsigned short) M_GetSetParam_lModuleValue(&stParam);
            }
            else
            {
                uwChannelNumber = (unsigned short) M_GetSetParam_lValue(&stParam);
            }
            M_EvalNextParameter(&stParam);

            hChannelArray = fn_h3dDataGetChannelSOList(M_GetMSHandle(hNewSuperObjPerso, 3dData));
            if (hChannelArray == NULL)
                break;
            else
            {
                hModule = fn_hGetSuperObjectInChannel(hChannelArray,uwChannelNumber);
                if (hModule==NULL)
                    break;
            }
            bModule = TRUE;
        }
    case eProc_TransparentDisplay :
        {
            lValue = HIE_fn_lGetSuperObjectDrawMask(hNewSuperObjPerso);
            lMode = M_GetSetParam_lValue(&stParam);
            if (lMode)
            {
                lValue = (lValue & ~GLI_C_lIsNotGrided);
            }
            else
            {
                lValue = (lValue | GLI_C_lIsNotGrided);
                if (bModule)
                    HIE_fn_SO_vSetFlags(hModule, HIE_fn_SO_ulGetFlags(hModule) & ~HIE_C_Flag_ModuleTransparency);
            }
            if (!bModule)
            {
                fn_v3dDataSetDrawMask(M_GetMSHandle(hNewSuperObjPerso,3dData), lValue);
                HIE_fn_vSetSuperObjectDrawMask(hNewSuperObjPerso, lValue);

            }
            else
            {
                HIE_fn_vSetSuperObjectDrawMask(hModule, lValue);
            }
        }
        break;

    default:
        break;
    }
    return(p_stTree);
}

extern void FUN_00415740(struct GLI_tdstMaterial_ *p_stMaterial);

/* 0x004D5A70 */
tdstNodeInterpret *__cdecl FUN_004d5a70(
    HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	ACP_tdxHandleOfMaterial		hVisualMaterial;
	tdstNodeInterpret *p_stTreeOrg=p_stTree;
	GEO_tdstColor stColor;
	long lValue=0;

	M_EvalNextParameter(&stParam);
	hVisualMaterial=(ACP_tdxHandleOfMaterial)M_GetSetParam_lValue(&stParam);

	if (hVisualMaterial==NULL)
	{
	  return(fn_p_stSwapNextParameter2(p_stTreeOrg));
	}

	switch(eProcedureId)
	{
	case eProc_SetVMTColor:
		M_EvalNextParameter(&stParam);
		fn_vConvertParamToColor(&stParam,&stColor);
		GLI_xSetMaterialColor(hVisualMaterial,&stColor);
		return(p_stTree);
		break;

	case eProc_SetVMTSpecularExponant:
		M_EvalNextParameter(&stParam);
		GLI_xGetMaterialSpecularCoef(hVisualMaterial,&lValue,&stColor);
		lValue=M_ReturnParam_lValue(&stParam);
		GLI_xSetMaterialSpecularCoef(hVisualMaterial,lValue,&stColor) ;
		return(p_stTree);
		break;

	case eProc_SetVMTSpecularCoef:
		M_EvalNextParameter(&stParam);
		GLI_xGetMaterialSpecularCoef(hVisualMaterial,&lValue,&stColor);
		fn_vConvertParamToColor(&stParam,&stColor);
		GLI_xSetMaterialSpecularCoef(hVisualMaterial,lValue,&stColor) ;
		return(p_stTree);
		break;

	case eProc_SetVMTDiffuseCoef:
		M_EvalNextParameter(&stParam);
		fn_vConvertParamToColor(&stParam,&stColor);
		GLI_xSetMaterialDiffuseCoef(hVisualMaterial,&stColor) ;
		return(p_stTree);
		break;

	case eProc_SetVMTAmbientCoef:
		M_EvalNextParameter(&stParam);
		fn_vConvertParamToColor(&stParam,&stColor);
		GLI_xSetMaterialAmbientCoef(hVisualMaterial, &stColor) ;
		return(p_stTree);
		break;

	case eProc_SetVMTAsChromed:
		M_EvalNextParameter(&stParam);
		GLI_vSetMaterialAsChromed(hVisualMaterial, M_GetSetParam_lValue(&stParam));
		return(p_stTree);
		break;

	case eProc_SetVMTTextureScrollingCoef:
		{
			MTH_tdxReal fUSpeed,fVSpeed;
			M_EvalNextParameter(&stParam);
			fUSpeed=M_ReturnParam_xValue(&stParam);
			M_EvalNextParameter(&stParam);
			fVSpeed=M_ReturnParam_xValue(&stParam);
			GLI_xSetMaterialTextureScrollingCoef(hVisualMaterial, 0  , 1 , fUSpeed , fVSpeed) ;
		}
		return(p_stTree);
		break;

	case eProc_LockVMT:
		M_EvalNextParameter(&stParam);
		GLI_vLockAnimatedTexture(hVisualMaterial);
		return(p_stTree);
		break;

	case eProc_UnlockVMT:
		GLI_vUnLockAnimatedTexture(hVisualMaterial);
		return(p_stTree);
		break;

	case eProc_SetVMTFrame:
		M_EvalNextParameter(&stParam);

		GLI_vSetCurrentAnimatedTextureNumber(hVisualMaterial,M_ReturnParam_lValue(&stParam));
		return(p_stTree);
		break;

	case eProc_DoNotLoadMaterialTextures:
		FUN_00415740(hVisualMaterial);
		return(p_stTree);
		break;

	default:
		break;
	}

	return(p_stTree);
}

/* 0x004D5D90 */
tdstNodeInterpret *__cdecl fn_p_stMenuAndVignetteProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam stParam;

    char *p_szString;

    switch (eProcedureId)
    {
    case eProc_DisplayVignette:
        M_EvalNextParameter(&stParam);
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        fn_vAskToDisplayVignette(p_szString);
        return p_stTree;

    case eProc_DeleteVignette:
        fn_vAskToDisplayVignette(NULL);
        return p_stTree;

    default:
        break;
    }
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_st_SinusEffect_SetFreq(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam stParam;
    long			lXFreq, lYFreq, lZFreq;

    M_EvalNextParameter(&stParam);
    lXFreq = (ACP_tdxIndex) M_GetSetParam_lValue(&stParam);
    M_EvalNextParameter(&stParam);
    lYFreq = (ACP_tdxIndex) M_GetSetParam_lValue(&stParam);
    lZFreq = 0 ;
    if ( eProcedureId != eProc_SinEffect_SetFreq ) {
        M_EvalNextParameter(&stParam);
        lZFreq = (ACP_tdxIndex) M_GetSetParam_lValue(&stParam);
    }

    if ( eProcedureId == eProc_SinEffect_SetFreq || eProcedureId == eProc_SinEffect_SetFreq3D ) {
        GLI_fn_SinusEffect_vSetFreq( lXFreq, lYFreq, lZFreq );
        GLI_fn_SinusEffect_vSetFreqRLI( lXFreq, lYFreq, lZFreq );
    }
    else if ( eProcedureId == eProc_SinEffect_SetFreq3DMesh ) {
        GLI_fn_SinusEffect_vSetFreq( lXFreq, lYFreq, lZFreq );
    }
    else if ( eProcedureId == eProc_SinEffect_SetFreq3DRLI ) {
        GLI_fn_SinusEffect_vSetFreqRLI( lXFreq, lYFreq, lZFreq );
    }
    return(p_stTree);
}

extern void GLI_fn_vSetSinusPreMultiplier(MTH_tdxReal X, MTH_tdxReal Y, MTH_tdxReal Z);
tdstNodeInterpret *fn_p_st_SinusEffect_SetPreMultiplier(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    MTH_tdxReal X, Y, Z;

    M_EvalNextParameter(&stParam);
    X = M_GetSetParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    Y = M_GetSetParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    Z = M_GetSetParam_xValue(&stParam);
    GLI_fn_vSetSinusPreMultiplier(X, Y, Z);
    return(p_stTree);
}

/* 0x004D5F30 */
tdstNodeInterpret *__cdecl fn_p_st_SinusEffect_SetAmplitude(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    MTH3D_tdstVector      stAmp;

    M_EvalNextParameter(&stParam);
    stAmp = M_GetSetParam_stVectorValue(&stParam);
    stAmp.xX = MTH_M_xMul(stAmp.xX, MTH_M_xConstFloatToReal(0.1f));
    stAmp.xY = MTH_M_xMul(stAmp.xY, MTH_M_xConstFloatToReal(0.1f));
    stAmp.xZ = MTH_M_xMul(stAmp.xZ, MTH_M_xConstFloatToReal(0.1f));
    GLI_fn_SinusEffect_vSetAmplitude(&stAmp);
    return(p_stTree);
}

/* 0x004D5FA0 */
tdstNodeInterpret *__cdecl fn_p_st_SinusEffect_SetRLIParams(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{

  enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
  MTH_tdxReal xRed, xGreen, xBlue ;

  M_EvalNextParameter(&stParam) ;
  xRed = M_GetSetParam_xValue(&stParam) ;
  M_EvalNextParameter(&stParam) ;
  xGreen = M_GetSetParam_xValue(&stParam) ;
  M_EvalNextParameter(&stParam) ;
  xBlue = M_GetSetParam_xValue(&stParam) ;

  if ( eProcedureId == eProc_SinEffect_SetRLIBase ) {
    GLI_vSetSinusEffectOnRLIBase(xRed, xGreen, xBlue) ;
  }
  else if ( eProcedureId == eProc_SinEffect_SetRLIAmplitude) {
    GLI_vSetSinusEffectOnRLIAmp(xRed, xGreen, xBlue) ;
  }
	return(p_stTree);
}

/* 0x004D6040 */
tdstNodeInterpret *__cdecl fn_p_st_SinusEffect_SetState(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{

	tdstGetSetParam stParam;
	char			cState;
	char			cFlag;

	M_EvalNextParameter(&stParam);
	cState = (ACP_tdxIndex) M_GetSetParam_lValue(&stParam);

	if (cState < 64)
		GLI_fn_SinusEffect_vSetState( cState );
	else
	{
		cFlag = GLI_fn_SinusEffect_vGetFlag();
		switch (cState)
		{
			case 64: cFlag &=  ~C_SinusEffect_cAffectSecondViewPort;	break;
			case 65: cFlag |=  C_SinusEffect_cAffectSecondViewPort;		break;
			case 66: cFlag &=  ~C_SinusEffect_cUseZFactor;				break;
			case 67: cFlag |=  C_SinusEffect_cUseZFactor;				break;
		}
		GLI_fn_SinusEffect_vSetFlag( cFlag );
	}

	return(p_stTree);
}

/* 0x004D60E0 */
tdstNodeInterpret *__cdecl fn_p_st_SPO_SetDrawFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{

    tdstGetSetParam				stParam;
	HIE_tdstSuperObject	*hSpo;
	long						lBit;
	long						lMask;
	long						lType;
	long						lDrawMask;

	M_EvalNextParameter(&stParam);
	hSpo=M_GetSetParam_SuperObjectValue(&stParam);
	M_EvalNextParameter(&stParam);
	lBit = M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	lType = M_GetSetParam_lValue(&stParam);

	if ( (hSpo != NULL) && (lBit >= 0) && (lBit <= 31 ) )
	{
		lMask = 1 << lBit;

		lDrawMask = HIE_fn_lGetSuperObjectDrawMask( hSpo );

		if (lType == 2)
			lType = (lDrawMask & lMask) ? 0 : 1;

		switch (lType )
		{
			case 0:
				lDrawMask &= ~lMask;
				break;
			case 1:
				lDrawMask |= lMask;
				break;
			default:
				break;
		}
		HIE_fn_vSetSuperObjectDrawMask( hSpo, lDrawMask );
	}
	return(p_stTree);
}

/* 0x004D6170 */
tdstNodeInterpret *__cdecl fn_p_st_SPO_SetEngineDisplayModeFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{

    tdstGetSetParam				stParam;
	long						lBit;
	long						lMask;
	long						lType;

	M_EvalNextParameter(&stParam);
	lBit = M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	lType = M_GetSetParam_lValue(&stParam);

	if ( (lBit >= 0) && (lBit <= 31 ) )
	{
		lMask = 1 << lBit;

		if (lType == 2)
			lType = (g_stEngineStructure.ulDisplayMode & lMask) ? 0 : 1;

		switch (lType )
		{
			case 0:
				g_stEngineStructure.ulDisplayMode &= ~lMask;
				break;
			case 1:
				g_stEngineStructure.ulDisplayMode |= lMask;
				break;
			default:
				break;
		}
	}
	return(p_stTree);
}

/* 0x004D6200 */
tdstNodeInterpret *__cdecl fn_p_st_ACT_SetDrawFlag(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{

    tdstGetSetParam				stParam;
	HIE_tdstSuperObject	*hCharact;
	long						lBit;
	long						lMask;
	long						lType;
	long						lDrawMask;
	MS_tdxHandleTo3dData h3dData;

	M_EvalNextParameter(&stParam);
	hCharact = M_GetSetParam_p_stSupObjValue(&stParam);
	M_EvalNextParameter(&stParam);
	lBit = M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	lType = M_GetSetParam_lValue(&stParam);

	if ( (hCharact != NULL) && (lBit >= 0) && (lBit <= 31 ) )
	{
		h3dData = M_GetMSHandle(hCharact,3dData);
		lMask = 1 << lBit;

		lDrawMask = fn_l3dDataGetDrawMask( h3dData );

		if (lType == 2)
			lType = (lDrawMask & lMask) ? 0 : 1;

		switch (lType )
		{
			case 0:
				lDrawMask &= ~lMask;
				break;
			case 1:
				lDrawMask |= lMask;
				break;
			default:
				break;
		}
		HIE_fn_vSetSuperObjectDrawMask( hCharact, lDrawMask );
		fn_v3dDataSetDrawMask(h3dData, lDrawMask );
	}
	return(p_stTree);
}

/* 0x004D62B0 */
tdstNodeInterpret *__cdecl fn_p_stSkipLoop(tdstNodeInterpret *p_stTreeInit)
{
    int                   iLevel = 0;
    tdstNodeInterpret *p_stTree = p_stTreeInit;

    if (M_NodeToSkip(p_stTreeInit))
        return p_stTreeInit + M_NodeToSkip(p_stTreeInit);

    while (M_GetTypeInterpret(p_stTree) != 8)
    {
        if (M_GetTypeInterpret(p_stTree) == 4)
        {
            if (M_eProcedureIdInterpret(p_stTree) == eKeyWord_Boucle)
            {
                iLevel++;
            }
            else if (M_eProcedureIdInterpret(p_stTree) == eKeyWord_FinBoucle)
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
    M_NodeToSkip(p_stTreeInit) = (unsigned short)(p_stTree - p_stTreeInit);
    return p_stTree;
}

/* 0x004D6320 */
tdstNodeInterpret *__cdecl fn_p_stLoopKeyWord(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstNodeInterpret *p_stTreeInit = p_stTree - 1;
    tdstGetSetParam    stValue;

    AI_g_a_p_stLoopInit[iNumLoop] = p_stTreeInit;

    M_EvalNextParameter(&stValue);
    AI_g_a_lLoopCpt[iNumLoop] = M_GetSetParam_lValue(&stValue);
    if (AI_g_a_lLoopCpt[iNumLoop] == 0)
        return fn_p_stSkipLoop(p_stTreeInit);

    AI_g_a_p_stLoopTree[iNumLoop] = p_stTree;
    iNumLoop++;
    return p_stTree;
}

/* 0x004D6390 */
tdstNodeInterpret *__cdecl fn_p_stEndLoopKeyWord(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    (void)p_SuperObjPerso;

    if (iNumLoop == 0)
        return p_stTree;

    AI_g_a_lLoopCpt[iNumLoop - 1]--;
    if (AI_g_a_lLoopCpt[iNumLoop - 1] > 0)
        return AI_g_a_p_stLoopTree[iNumLoop - 1];

    iNumLoop--;
    return p_stTree;
}

tdstNodeInterpret * __cdecl fn_p_stBreakKeyword(HIE_tdstSuperObject * p_SuperObjPerso, tdstNodeInterpret * p_stTree)
{
    tdstGetSetParam stValue;
    long lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lValue = M_GetSetParam_lValue(&stValue);
    if (iNumLoop >= 1)
    {
        if (lValue > iNumLoop - 1)
        {
            lValue = iNumLoop - 1;
        }
        p_stTree = fn_p_stSkipLoop(AI_g_a_p_stLoopInit[iNumLoop - lValue - 1]);
        iNumLoop -= (lValue + 1);
    }
    return p_stTree;
}

extern void AGO_vSetIcon(int NumeroVp, int Num, float *V1, float *V2, float xTransparency, void *Mat);
extern void AGO_vSetGauge(int NumeroVp, int NumeroGauge, float *V1, float *V2, float xNiveau, float xTransparency, void *hVisualMaterial1, void *hVisualMaterial2);
extern void AGO_vAddParticle(unsigned long PartType, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stDirection, void *hVisualMaterial, float parameter);
extern void GAM_fn_vSetFixClippingCoordinates(int _lTop, int _lLeft, int _lBottom, int _lRight);
void *AGO_g_SuperObjectForAGOs = NULL;
extern long AGO_g_iIndexOfClippedSprite;

/* 0x004D6420 */
tdstNodeInterpret *fn_p_stAGOProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	MTH3D_tdstVector stPosition;
	MTH3D_tdstVector stDirection;

	switch (eProcedureId)
	{
	case eProc_MP_SetIcon:
	{
		long NumeroVp;
		long NumeroIcone;
		MTH3D_tdstVector stV1, stV2;
		float xTransparency;

		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroVp = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroIcone = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stV1 = stParam.uParam.stVectorValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stV2 = stParam.uParam.stVectorValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xTransparency = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		AGO_vSetIcon(NumeroVp, NumeroIcone, (float*)&stV1, (float*)&stV2, xTransparency, stParam.uParam.hVisualMaterial);
		return p_stTree;
	}

	case eProc_MP_SetGauge:
	{
		long NumeroVp;
		long NumeroGauge;
		struct GLI_tdstMaterial_ *hVisualMaterial1;
		MTH3D_tdstVector stV1, stV2;
		float xNiveau, xTransparency;

		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroVp = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroGauge = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stV1 = stParam.uParam.stVectorValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stV2 = stParam.uParam.stVectorValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xNiveau = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xTransparency = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		hVisualMaterial1 = stParam.uParam.hVisualMaterial;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		AGO_vSetGauge(NumeroVp, NumeroGauge, (float*)&stV1, (float*)&stV2, xNiveau, xTransparency, hVisualMaterial1, stParam.uParam.hVisualMaterial);
		return p_stTree;
	}

	case eProc_MP_SetBitmapFile:
	case eProc_MP_SetBitmapMemory:
	{
		long NumeroVp;
		long NumeroBitmap;
		char *p_ucFilenameOrMemoryAddress;
		MTH3D_tdstVector stVect1, stVect2;

		p_ucFilenameOrMemoryAddress = NULL;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroVp = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroBitmap = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stVect1 = stParam.uParam.stVectorValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stVect2 = stParam.uParam.stVectorValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		if (eProcedureId == eProc_MP_SetBitmapFile)
			p_ucFilenameOrMemoryAddress = fn_szGetStringFromTextOrStringParam(&stParam);
		else if (eProcedureId == eProc_MP_SetBitmapMemory)
			p_ucFilenameOrMemoryAddress = (char*)stParam.uParam.lValue;

		if (p_ucFilenameOrMemoryAddress == NULL || *p_ucFilenameOrMemoryAddress == 0)
			GAM_fn_bLoadBitmapForAGO(NumeroBitmap, NULL, 2, NumeroVp, &stVect1, &stVect2);
		else if (eProcedureId == eProc_MP_SetBitmapFile)
			GAM_fn_bLoadBitmapForAGO(NumeroBitmap, p_ucFilenameOrMemoryAddress, 0, NumeroVp, &stVect1, &stVect2);
		else if (eProcedureId == eProc_MP_SetBitmapMemory)
			GAM_fn_bLoadBitmapForAGO(NumeroBitmap, p_ucFilenameOrMemoryAddress, 1, NumeroVp, &stVect1, &stVect2);
		return p_stTree;
	}

	case eProc_SetAGO:
	{
		struct GLI_tdstMaterial_ *hVisualMaterial;
		unsigned long PartType;
		float fRate;

		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		PartType = stParam.uParam.ulValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stPosition = stParam.uParam.stVectorValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stDirection = stParam.uParam.stVectorValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		hVisualMaterial = stParam.uParam.hVisualMaterial;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		fRate = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		AGO_g_SuperObjectForAGOs = p_SuperObjPerso;
		AGO_vAddParticle(PartType, &stPosition, &stDirection, hVisualMaterial, fRate);
		return p_stTree;
	}

	case eProc_SetAGOClipping:
	{
		long NumeroVp, lTop, lLeft, lBottom, lRight;
		float fRate;

		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroVp = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		lTop = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		lLeft = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		lBottom = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		fRate = lTop * 0.001f;
		lTop = (long)(g_stEngineStructure.a_stFixViewportAttr[0].dwTopInPix + g_stEngineStructure.a_stFixViewportAttr[0].dwHeight  *fRate);
		fRate = lBottom * 0.001f;
		lBottom = (long)(g_stEngineStructure.a_stFixViewportAttr[0].dwTopInPix + g_stEngineStructure.a_stFixViewportAttr[0].dwHeight  *fRate);
		fRate = lLeft * 0.001f;
		lLeft = (long)(g_stEngineStructure.a_stFixViewportAttr[0].dwLeftInPix + g_stEngineStructure.a_stFixViewportAttr[0].dwWidth  *fRate);
		fRate = stParam.uParam.lValue * 0.001f;
		lRight = (long)(g_stEngineStructure.a_stFixViewportAttr[0].dwLeftInPix + g_stEngineStructure.a_stFixViewportAttr[0].dwWidth * fRate);
		AGO_g_iIndexOfClippedSprite = NumeroVp;
		GAM_fn_vSetFixClippingCoordinates(lTop, lLeft, lBottom, lRight);
		return p_stTree;
	}
	}

	return p_stTree;
}

/* 0x004D6990 */
tdstNodeInterpret* fn_p_stInGameMenuProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    static unsigned char s_ucPreviousNumberOfColumns;
    static unsigned char s_ucPreviousNumberOfPlayers;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_RM640:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        if (stParam.uParam.lValue)
        {
            g_bInGameMenu = 1;
            s_ucPreviousNumberOfPlayers = GAM_MultiVP_fn_ucGetNumberOfPlayers();
            s_ucPreviousNumberOfColumns = GAM_MultiVP_fn_ucGetNumberOfColumns();
            GAM_MultiVP_fn_vSetNumberOfPlayers(1, 1);
        }
        else
        {
            g_bInGameMenu = 0;
            GAM_MultiVP_fn_vSetNumberOfPlayers(s_ucPreviousNumberOfPlayers, s_ucPreviousNumberOfColumns);
        }
        return p_stTree;
    }

    return p_stTree;
}

tdstNodeInterpret *__cdecl FUN_004d6a10(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;

    switch (M_eProcedureIdInterpret(p_stTree-1))
    {
    case eProc_RM661:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a_lCheatCodeVariable[1] = (M_GetSetParam_lValue(&stParam) != 0);
        break;

    case eProc_RM662:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a_lCheatCodeVariable[2] = (M_GetSetParam_lValue(&stParam) != 0);
        break;

    case eProc_RM663:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a_lCheatCodeVariable[3] = (M_GetSetParam_lValue(&stParam) != 0);
        break;

    case eProc_RM664:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    }

    return p_stTree;
}

typedef struct _stMenuPause_
{
	long pauseEnabled;
	long lIAmInTheInventory;
	long NumeroVp;
	float xXXXTransparency;
	unsigned long ulTimer;
	long iVmsStringNumber;
	MTH3D_tdstVector stVmsPosition;
	float xVmsParameterInit;
	float xVmsParameter;
	char *pszVmsString;
	char szVmsStringToDraw[256];
	long lVmsPad;
	long iPadStringNumber;
	MTH3D_tdstVector stPadPosition;
	float xPadParameterInit;
	float xPadParameter;
	char *pszPadString;
	char szPadStringToDraw[256];
	long iDemoStringNumber;
	MTH3D_tdstVector stDemoPosition;
	float xDemoParameterInit;
	float xDemoParameter;
	char *pszDemoString;
	char szDemoStringToDraw[256];
} _stMenuPause;

_stMenuPause myMenuPause;

extern void FUN_0053F420(int _iStringNumber);
extern void TXT_PauseInvIWantToDrawThisStringNumber(int _iStringNumber);
extern void MJ_JFFTXT_vAddText(int ViewportNumber, int StringNumber, MTH3D_tdstVector *p_stPosition, char *pszString, float xParameter);
extern void MJ_JFFTXT_vAddText3D(int ViewportNumber, int StringNumber, MTH3D_tdstVector *p_stPosition, float xSize, char *pszString, float xParameter, MTH3D_tdstVector *p_stOffset);

/* 0x004D6AD0 */
tdstNodeInterpret *fn_p_stJFFTXTProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	long StringNumber;
	MTH3D_tdstVector stPosition;
	float xParameter;
	long ID;
	char *pszString;
	long Position;

	switch (eProcedureId)
	{
	case eProc_MP_JFFTXT_Display:
	{
		long NumeroVp;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroVp = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		StringNumber = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stPosition.xX = stParam.uParam.stVectorValue.xX;
		stPosition.xY = stParam.uParam.stVectorValue.xY;
		stPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xParameter = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		MJ_JFFTXT_vAddText(NumeroVp, StringNumber, &stPosition, pszString, xParameter);
		return p_stTree;

	}

	case eProc_MP_JFFTXT_DisplayOver3dPoint:
	{
		long NumeroVp;
		MTH3D_tdstVector stOffset;
		float xSize;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroVp = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		StringNumber = stParam.uParam.lValue;
		if (StringNumber < 0 || StringNumber > 60)
			StringNumber = 0;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stPosition.xX = stParam.uParam.stVectorValue.xX;
		stPosition.xY = stParam.uParam.stVectorValue.xY;
		stPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xSize = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xParameter = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stOffset.xX = stParam.uParam.stVectorValue.xX;
		stOffset.xY = stParam.uParam.stVectorValue.xY;
		stOffset.xZ = stParam.uParam.stVectorValue.xZ;
		MJ_JFFTXT_vAddText3D(NumeroVp, StringNumber, &stPosition, xSize, pszString, xParameter, &stOffset);
		return p_stTree;

	}

	case eProc_MP_JFFTXT_DisplayOver3dPointAtt:
	{
		long NumeroVp;
		float xSize;
		float xNear;
		float xFar;
		MTH3D_tdstVector stOffset;
		MTH3D_tdstVector stCameraPosition;
		float xSqDistance;
		float xRatio, xRange;

		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		NumeroVp = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		StringNumber = stParam.uParam.lValue;
		if (StringNumber < 0 || StringNumber > 60)
			StringNumber = 0;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stPosition.xX = stParam.uParam.stVectorValue.xX;
		stPosition.xY = stParam.uParam.stVectorValue.xY;
		stPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stCameraPosition.xX = stParam.uParam.stVectorValue.xX;
		stCameraPosition.xY = stParam.uParam.stVectorValue.xY;
		stCameraPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xSize = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stOffset.xX = stParam.uParam.stVectorValue.xX;
		stOffset.xY = stParam.uParam.stVectorValue.xY;
		stOffset.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xNear = stParam.uParam.stVectorValue.xX;
		xFar = stParam.uParam.stVectorValue.xY;
		xParameter = stParam.uParam.stVectorValue.xZ;

		xNear = xNear * xNear;
		xFar = xFar * xFar;
		{
			float xDeltaX, xDeltaY, xDeltaZ;
			xDeltaZ = stCameraPosition.xZ - stPosition.xZ;
			xDeltaY = stCameraPosition.xY - stPosition.xY;
			xDeltaX = stCameraPosition.xX - stPosition.xX;
			xSqDistance = xDeltaX * xDeltaX + xDeltaY * xDeltaY + xDeltaZ * xDeltaZ;
		}
		if (xSqDistance >= xFar)
			MJ_JFFTXT_vAddText3D(NumeroVp, StringNumber, &stPosition, 1.0f, pszString, 0, &stOffset);
		else if (xSqDistance <= xNear)
			MJ_JFFTXT_vAddText3D(NumeroVp, StringNumber, &stPosition, xSize, pszString, xParameter, &stOffset);
		else
		{
			xRatio = xSqDistance - xNear;
			xRange = xFar - xNear;
			if (xRange <= 0.0f)
				xRange = 1.0f;
			xRatio = xRatio / xRange;
			xSize = xSize - (xSize - 1.0f) * xRatio;
			xParameter = xParameter - xParameter * xRatio;
			MJ_JFFTXT_vAddText3D(NumeroVp, StringNumber, &stPosition, xSize, pszString, xParameter, &stOffset);
		}
		return p_stTree;
	}

	case eProc_RM642:
		myMenuPause.NumeroVp = 0;
		myMenuPause.xXXXTransparency = 0.0f;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.iVmsStringNumber = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.stVmsPosition.xX = stParam.uParam.stVectorValue.xX;
		myMenuPause.stVmsPosition.xY = stParam.uParam.stVectorValue.xY;
		myMenuPause.stVmsPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.pszVmsString = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.xVmsParameterInit = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		return p_stTree;

	case eProc_RM643:
		myMenuPause.NumeroVp = 0;
		myMenuPause.xXXXTransparency = 0.0f;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.iPadStringNumber = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.stPadPosition.xX = stParam.uParam.stVectorValue.xX;
		myMenuPause.stPadPosition.xY = stParam.uParam.stVectorValue.xY;
		myMenuPause.stPadPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.pszPadString = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.xPadParameterInit = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		return p_stTree;

	case eProc_RM644:
		myMenuPause.NumeroVp = 0;
		myMenuPause.xXXXTransparency = 0.0f;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.iPadStringNumber = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.stPadPosition.xX = stParam.uParam.stVectorValue.xX;
		myMenuPause.stPadPosition.xY = stParam.uParam.stVectorValue.xY;
		myMenuPause.stPadPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.xPadParameterInit = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		return p_stTree;

	case eProc_RM645:
		myMenuPause.NumeroVp = 0;
		myMenuPause.xXXXTransparency = 0.0f;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.iDemoStringNumber = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.stDemoPosition.xX = stParam.uParam.stVectorValue.xX;
		myMenuPause.stDemoPosition.xY = stParam.uParam.stVectorValue.xY;
		myMenuPause.stDemoPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.pszDemoString = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.xDemoParameterInit = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		return p_stTree;

	case eProc_RM650:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.pauseEnabled = stParam.uParam.lValue;
		return p_stTree;

	case eProc_RM651:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		myMenuPause.lIAmInTheInventory = stParam.uParam.lValue;
		return p_stTree;

	case eProc_RM652:
		myMenuPause.pauseEnabled = 1;
		myMenuPause.lIAmInTheInventory = 0;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		return p_stTree;

	case eProc_RM648:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		FUN_0053F420(stParam.uParam.lValue);
		return p_stTree;

	case eProc_RM649:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		TXT_PauseInvIWantToDrawThisStringNumber(stParam.uParam.lValue);
		return p_stTree;

	case eProc_RM641:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		StringNumber = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stPosition.xX = stParam.uParam.stVectorValue.xX;
		stPosition.xY = stParam.uParam.stVectorValue.xY;
		stPosition.xZ = stParam.uParam.stVectorValue.xZ;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		xParameter = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue;
		JFFTXT_vAddText(StringNumber, &stPosition, pszString, xParameter);
		return p_stTree;

	case eProc_RM646:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		StringNumber = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		ID = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		JFFTXT_vExtendText(StringNumber, ID, (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue);
		return p_stTree;

	case eProc_RM647:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		StringNumber = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		Position = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		JFFTXT_vModifyCaracter(StringNumber, Position, stParam.uParam.lValue);
		return p_stTree;
	}

	return p_stTree;
}

/* 0x004D7430 */
tdstNodeInterpret* fn_p_stJFFTXTSettings(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    unsigned long ulRed;
    unsigned long ulGreen;
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    int StringNumber;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    StringNumber = stParam.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_JffTxt_SetColor:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulRed = stParam.uParam.ulValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulGreen = stParam.uParam.ulValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        TXT_vSetColor(StringNumber, ulRed, ulGreen, stParam.uParam.ulValue);
        return p_stTree;
    case eProc_JffTxt_SetTransp:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        TXT_vSetTransparence(StringNumber, stParam.uParam.ulValue);
        return p_stTree;
    case eProc_JffTxt_DoFadeIn:
        TXT_vDoFadeIn(StringNumber);
        return p_stTree;
    case eProc_JffTxt_DoFadeOut:
        TXT_vDoFadeOut(StringNumber);
        return p_stTree;
    case eProc_JffTxt_SetFrameMode:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        TXT_vSetFrameMode(StringNumber, stParam.uParam.ucValue);
        return p_stTree;
    }

    return p_stTree;
}

/* 0x004D7540 */
tdstNodeInterpret *fn_p_stJFFTXTGetBdBox(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	unsigned char ucVarId;
	AI_tdstMind *p_stMind;
	tdstGetSetParam stParam;
	long StringNumber;
	int *x1, *y1f, *x2, *y2;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	StringNumber = stParam.uParam.ulValue;
	M_vEvalNextVarId(p_stMind, ucVarId);
	x1 = (int *)M_GetDsgVarAddr(p_stMind, ucVarId);
	M_vEvalNextVarId(p_stMind, ucVarId);
	y1f = (int *)M_GetDsgVarAddr(p_stMind, ucVarId);
	M_vEvalNextVarId(p_stMind, ucVarId);
	x2 = (int *)M_GetDsgVarAddr(p_stMind, ucVarId);
	M_vEvalNextVarId(p_stMind, ucVarId);
	y2 = (int *)M_GetDsgVarAddr(p_stMind, ucVarId);
	TXT_GetBoundingBox(StringNumber, x1, y1f, x2, y2);
	return p_stTree;
}

tdstNodeInterpret* fn_p_stMultiPlayerProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    tdstGetSetParam stParam;
    unsigned char ucNumberOfPlayers;
    unsigned char unNumberOfColumns;
    unsigned char ucVpNum;
    unsigned int a2_ulSize[2];
    unsigned int a2_ulPos[2];

    switch (eProcedureId)
    {
    case eProc_RM665:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GAM_MultiVP_fn_vSetAspectRatio(stParam.uParam.ucValue);
        return p_stTree;

    case eProc_MP_SetViewportDisplayOrder:
    {
        unsigned char a4_ucPrio[4];

        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a4_ucPrio[0] = stParam.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a4_ucPrio[1] = stParam.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a4_ucPrio[2] = stParam.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a4_ucPrio[3] = stParam.uParam.ucValue;

        if (a4_ucPrio[0] >= 4 || a4_ucPrio[1] >= 4 || a4_ucPrio[2] >= 4 || a4_ucPrio[3] >= 4)
        {
            g_a4_ucSectorDisplayPriority[0] = 0;
            g_a4_ucSectorDisplayPriority[1] = 1;
            g_a4_ucSectorDisplayPriority[2] = 2;
            g_a4_ucSectorDisplayPriority[3] = 3;
            g_bSectorDisplayPriorityFixed = 0;
        }
        else
        {
            g_a4_ucSectorDisplayPriority[0] = a4_ucPrio[0];
            g_a4_ucSectorDisplayPriority[1] = a4_ucPrio[1];
            g_a4_ucSectorDisplayPriority[2] = a4_ucPrio[2];
            g_a4_ucSectorDisplayPriority[3] = a4_ucPrio[3];
            g_bSectorDisplayPriorityFixed = 1;
        }
        return p_stTree;
    }

    case eProc_MP_SetViewportSizeAndPos:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucVpNum = stParam.uParam.ucValue;
        ucVpNum--;
        if (ucVpNum >= 4)
            ucVpNum = 0;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a2_ulSize[0] = (unsigned int)stParam.uParam.stVectorValue.xX;
        a2_ulSize[1] = (unsigned int)stParam.uParam.stVectorValue.xY;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a2_ulPos[0] = (unsigned int)stParam.uParam.stVectorValue.xX;
        a2_ulPos[1] = (unsigned int)stParam.uParam.stVectorValue.xY;
        GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(ucVpNum, a2_ulSize, a2_ulPos);
        return p_stTree;

    case eProc_RM666:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucNumberOfPlayers = stParam.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        unNumberOfColumns = stParam.uParam.ucValue;
        GAM_MultiVP_fn_vSetNumberOfPlayers(ucNumberOfPlayers, unNumberOfColumns);
        GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts();
        return p_stTree;

    case eProc_MP_SetPlayerForViewport:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        unNumberOfColumns = stParam.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GAM_MultiVP_fn_vSetPlayerForViewPort(unNumberOfColumns, fn_h_StandardGameGetSuperObject(stParam.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;

    case eProc_MP_InvertViewports:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucVpNum = stParam.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GAM_MultiVP_fn_vInvertViewPorts(ucVpNum, stParam.uParam.ucValue);
        return p_stTree;
    }

    return p_stTree;
}

tdstNodeInterpret* fn_p_stRLIProcedure2(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    unsigned int ulDuration;
    unsigned char ucValue;
    unsigned char ucSmooth;
    tdstGetSetParam stParam;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_TransitionRLI:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucValue = (stParam.eType == E_vt_Float) ? (unsigned char)MTH_M_xRealToLong(stParam.uParam.xValue) : (unsigned char)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulDuration = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucSmooth = (stParam.eType == E_vt_Float) ? (unsigned char)MTH_M_xRealToLong(stParam.uParam.xValue) : (unsigned char)stParam.uParam.lValue;
        IPO_fn_vSetChangeOfRLITable(ucValue, ulDuration, ucSmooth);
        return p_stTree;
    case eProc_AddRLI:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucValue = (stParam.eType == E_vt_Float) ? (unsigned char)MTH_M_xRealToLong(stParam.uParam.xValue) : (unsigned char)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulDuration = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPO_fn_vSetAddRLITable(ucValue, ulDuration, (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (float)stParam.uParam.lValue);
        return p_stTree;
    case eProc_BlockingRLITransitions:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucValue = (stParam.eType == E_vt_Float) ? (unsigned char)MTH_M_xRealToLong(stParam.uParam.xValue) : (unsigned char)stParam.uParam.lValue;
        IPO_fn_vSetRLITransitionsBlocking(ucValue);
        return p_stTree;
    }

    return p_stTree;
}

tdstNodeInterpret* fn_p_stVideoProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    char* p_szVideoName;
    char cCanInterrupt;
    char cParam2;
    tdstGetSetParam stParam;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_DeclareVideo:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_szVideoName = fn_szGetStringFromTextOrStringParam(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        cCanInterrupt = (char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        cParam2 = (char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue);
        VID_fn_vNextVideoToPlay(p_szVideoName, cCanInterrupt, cParam2);
        VID_fn_vPlayVideoAfterLevel();
        return p_stTree;
    case eProc_VideoQuality:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        cParam2 = (char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue);
        VID_fn_vSetVideoQuality(32, cParam2);
        return p_stTree;
    case eProc_PlayVideo:
        VID_fn_vPlayVideoNow();
        return p_stTree;
    case eProc_PlayVideoAfterLevel:
        VID_fn_vPlayVideoAfterLevel();
        return p_stTree;
    }

    return p_stTree;
}

/* 0x004D7CA0 */
tdstNodeInterpret* fn_p_stSetVSyncWait(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;
    long lValue;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_SetVSyncWait:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        if (stParam.eType == E_vt_Float) lValue = MTH_M_xRealToLong(stParam.uParam.xValue);

        return p_stTree;
    }
    return p_stTree;
}

/* 0x004D7CD0 */
tdstNodeInterpret* fn_p_stBrainActivationProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    struct tdstBrain_* h_Brain;
    tdstGetSetParam stParam;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    h_Brain = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    switch (eProcedureId)
    {
    case eProc_ActiveBrainDuringTransitions:
        h_Brain->bActiveDuringTransition = 1;
        return p_stTree;
    case eProc_DeactiveBrainDuringTransitions:
        h_Brain->bActiveDuringTransition = 0;
        return p_stTree;
    }

    return p_stTree;
}

/* 0x004D7D20 */
tdstNodeInterpret* fn_p_stDisplaySegment(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_DisplaySegment:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        return p_stTree;
    }

    return p_stTree;
}

#include "GAM/CINE.h"
extern CINE_tdstCine *CINE_fn_pFindCine(char *szName);
extern unsigned char FUN_004421C0(CINE_tdstCine *hCine);
extern void fn_vSetRepeatAnimationInState(tdstState *h_State, unsigned char ucRepeat);
extern void fn_vSetSpeedInState(tdstState *h_State, signed char scSpeed);

/* 0x004D7D70 */
tdstNodeInterpret *fn_p_stStartCine(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId;
	char *p_szString;
	tdstGetSetParam stParam;
	CINE_tdstCine *hCine;
	CINE_tdstCineActor *hElement;
	HIE_tdstSuperObject *p_stSuperObjCine;
	HIE_tdstSuperObject *hChild;
	MS_tdxHandleTo3dData h_Current3dData;
	MS_tdxHandleToDynam hDynam;
	AI_tdstMind *p_stMind;
	tdxHandleToSubAnimInUse hSubAnimInUse;
	tdxHandleToSubAnimInUse hNextSubAnimInUse;
	unsigned long ulCurrentBits;
	SND_tduRefEvt stEvt;

	eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	switch (eProcedureId)
	{
	case eProc_StopCine:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
		hCine = CINE_fn_pFindCine(p_szString);
		if (hCine != NULL)
		{
			if (FUN_004421C0(hCine))
			{
				for (hElement = hCine->hActorList.hFirstElementDyn; hElement != NULL; hElement = hElement->hNextBrotherDyn)
				{
					if (hElement->bPlayingAnim)
					{
						struct tdstStandardGame_ *hStdGame;

						p_stSuperObjCine = fn_h_StandardGameGetSuperObject(hElement->p_stActor->h_StandardGame);
						h_Current3dData = M_GetMSHandle(p_stSuperObjCine, 3dData);
						hStdGame = M_GetMSHandle(p_stSuperObjCine, StandardGame);
						if (hElement->bIsASubAnim)
						{
							for (hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn, hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL; hSubAnimInUse != NULL; hSubAnimInUse = hNextSubAnimInUse, hNextSubAnimInUse = hSubAnimInUse ? hSubAnimInUse->hNextBrotherDyn : NULL)
							{
								if (hSubAnimInUse == hElement->hSubAnimInUse)
								{
									LST2_M_DynamicIsolate(hElement->hSubAnimInUse);
									fn_vDesInitAllSubEvents(p_stSuperObjCine, hElement->hSubAnimInUse);
									HMU_fn_vFree((void **)&hElement->hSubAnimInUse, 1);
								}
							}
						}
						else
						{
							PLA_fn_bSetNewState(p_stSuperObjCine, hElement->p_stStateAfterCine, TRUE, FALSE, FALSE, FALSE, 0);
							if (!h_Current3dData->h_CurrentCineActor->bPreviousIAState && h_Current3dData->h_CurrentCineActor->bSkipIA)
								hStdGame->ulCustomBits &= ~0x10000;
							if (!h_Current3dData->h_CurrentCineActor->bPreviousMecaState && h_Current3dData->h_CurrentCineActor->bSkipMeca)
								hStdGame->ulCustomBits &= ~0x8000;
							if (hElement->bChangeComportEnd && hElement->p_stIntelEnd != NULL)
							{
								ACP_tdxBool bTest;

								p_stMind = M_GetMSHandle(p_stSuperObjCine, Brain)->p_stMind;
								if (p_stMind->bDoingIntel)
									bTest = TRUE;
								else
									bTest = FALSE;
								fn_vInternalChangeComportProcedure(p_stMind->p_stIntelligence, hElement->p_stIntelEnd, bTest);
							}
							if (hElement->bChangeReflexEnd && hElement->p_stReflexBegin != NULL)
							{
								ACP_tdxBool bTest;

								p_stMind = M_GetMSHandle(p_stSuperObjCine, Brain)->p_stMind;
								if (p_stMind->bDoingIntel)
									bTest = TRUE;
								else
									bTest = FALSE;
								fn_vInternalChangeComportProcedure(p_stMind->p_stReflex, hElement->p_stReflexEnd, bTest);
							}
						}
						if (hElement->bUseSoundRequestEnd && hElement->pSoundRequestEnd != NULL)
						{
							stEvt.pstPtr = (SND_tdstBlockEvent *)hElement->pSoundRequestEnd;
							SND_fn_s32SendRequestSound((long)p_stSuperObjCine, -1, g_lSoundObjectTypeAnim, stEvt, 0, 0);
						}
						if (hElement->bUseMusicRequestEnd && hElement->pMusicRequestEnd != NULL)
						{
							stEvt.pstPtr = (SND_tdstBlockEvent *)hElement->pMusicRequestEnd;
							SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, stEvt, 0, 0);
						}
						if (hElement->bUseVoiceRequestEnd && hElement->pVoiceRequestEnd != NULL)
						{
							stEvt.pstPtr = (SND_tdstBlockEvent *)hElement->pVoiceRequestEnd;
							SND_fn_s32SendRequestSound((long)p_stSuperObjCine, -1, g_lSoundObjectTypeVoice, stEvt, 0, 0);
						}
						if (hElement->bUseAmbianceRequestEnd && hElement->pAmbianceRequestEnd != NULL)
						{
							stEvt.pstPtr = (SND_tdstBlockEvent *)hElement->pSoundRequestEnd;
							SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeAnim, stEvt, 0, 0);
						}
						hStdGame->ulAICustomBits &= ~0x800000;
					}
				}
			}
		}
		return p_stTree;

	case eProc_StartCine:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
		hCine = CINE_fn_pFindCine(p_szString);
		if (hCine != NULL)
		{
			if (!FUN_004421C0(hCine))
			{
				hCine->lGenerateEvent = 0;
				for (hElement = hCine->hActorList.hFirstElementDyn; hElement != NULL; hElement = hElement->hNextBrotherDyn)
				{
					struct tdstStandardGame_ *hStdGame;

					p_stSuperObjCine = fn_h_StandardGameGetSuperObject(hElement->p_stActor->h_StandardGame);
					h_Current3dData = M_GetMSHandle(p_stSuperObjCine, 3dData);
					h_Current3dData->h_CurrentCineActor = hElement;
					hStdGame = M_GetMSHandle(p_stSuperObjCine, StandardGame);
					h_Current3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
					h_Current3dData->lLastComputeFrame = -1;
					if (hElement->bMoveActorAtTheBegin && hElement->hSPORef != NULL)
					{
						hDynam = M_GetMSHandle(p_stSuperObjCine, Dynam);
						HIE_fn_vUpdateGlobalMatrix(p_stSuperObjCine);
						*p_stSuperObjCine->hGlobalMatrix = *hElement->hSPORef->hGlobalMatrix;
						HIE_fn_vComputeNewRelativeMatrix(p_stSuperObjCine);
						for (hChild = p_stSuperObjCine->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
							HIE_fn_vInvalidateHierarchy(hChild);
						HIE_fn_vValidateGlobalMatrix(p_stSuperObjCine);
						HIE_fn_vRefreshHierarchy(p_stSuperObjCine);
						if (hDynam != NULL)
							MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), HIE_fn_hGetSuperObjectGlobalMatrix(p_stSuperObjCine));
					}
					hElement->bPlayingAnim = TRUE;
					if (hElement->bIsASubAnim)
					{
						hElement->hSubAnimInUse = (tdxHandleToSubAnimInUse)HMU_fn_p_vMalloc(sizeof(tdstSubAnimInUse), 1);
						hElement->hSubAnimInUse->p_stTheSubAnim = &hElement->stSubAnim;
						hElement->hSubAnimInUse->ulCustombit = 0;
						hElement->hSubAnimInUse->xFrameNumber = 0;
						hElement->hSubAnimInUse->bStop = TRUE;
						hElement->hSubAnimInUse->ulLoop = hElement->ucRepeatAnimation + 1;
						hElement->hSubAnimInUse->ulStartFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
						fn_vInitAllSubEvents(p_stSuperObjCine, hElement->hSubAnimInUse);
						LST2_M_DynamicInitElement(hElement->hSubAnimInUse);
						LST2_M_DynamicAddTail(&h_Current3dData->hForSubAnimInUseArray, hElement->hSubAnimInUse);
					}
					else
					{
						fn_vSetAnimInState(hElement->p_stStateDuringCine, hElement->stSubAnim.p_stSubAnim);
						if (hElement->p_stStateAfterCine != hElement->p_stStateDuringCine)
							fn_vSetNextStateInState(hElement->p_stStateDuringCine, hElement->p_stStateAfterCine);
						else
							fn_vSetNextStateInState(hElement->p_stStateDuringCine, NULL);
						fn_vSetRepeatAnimationInState(hElement->p_stStateDuringCine, hElement->ucRepeatAnimation);
						fn_vSetSpeedInState(hElement->p_stStateDuringCine, hElement->scSpeedAnim);
						PLA_fn_bSetNewState(p_stSuperObjCine, hElement->p_stStateDuringCine, TRUE, FALSE, FALSE, FALSE, 0);
						if (hElement->bChangeComportBegin && hElement->p_stIntelBegin != NULL)
						{
							p_stMind = M_GetMSHandle(p_stSuperObjCine, Brain)->p_stMind;
							fn_vInternalChangeComportProcedure(p_stMind->p_stIntelligence, hElement->p_stIntelBegin, (ACP_tdxBool)!p_stMind->bDoingIntel);
						}
						if (hElement->bChangeReflexBegin && hElement->p_stReflexBegin != NULL)
						{
							p_stMind = M_GetMSHandle(p_stSuperObjCine, Brain)->p_stMind;
							fn_vInternalChangeComportProcedure(p_stMind->p_stReflex, hElement->p_stReflexBegin, p_stMind->bDoingIntel);
						}
					}
					ulCurrentBits = hStdGame->ulCustomBits;
					hElement->bPreviousIAState = (unsigned char)(ulCurrentBits & 0x10000);
					hElement->bPreviousMecaState = (unsigned char)(ulCurrentBits & 0x8000);
					if (hElement->bSkipIA)
					{
						ulCurrentBits |= 0x10000;
						hStdGame->ulCustomBits = ulCurrentBits;
					}
					if (hElement->bSkipMeca)
					{
						ulCurrentBits |= 0x8000;
						hStdGame->ulCustomBits = ulCurrentBits;
					}
					if (hElement->bUseSoundRequestBegin && hElement->pSoundRequestBegin != NULL)
					{
						stEvt.pstPtr = (SND_tdstBlockEvent *)hElement->pSoundRequestBegin;
						SND_fn_s32SendRequestSound((long)p_stSuperObjCine, -1, g_lSoundObjectTypeAnim, stEvt, 0, 0);
					}
					if (hElement->bUseMusicRequestBegin && hElement->pMusicRequestBegin != NULL)
					{
						stEvt.pstPtr = (SND_tdstBlockEvent *)hElement->pMusicRequestBegin;
						SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, stEvt, 0, 0);
					}
					if (hElement->bUseVoiceRequestBegin && hElement->pVoiceRequestBegin != NULL)
					{
						stEvt.pstPtr = (SND_tdstBlockEvent *)hElement->pVoiceRequestBegin;
						SND_fn_s32SendRequestSound((long)p_stSuperObjCine, -1, g_lSoundObjectTypeVoice, stEvt, 0, 0);
					}
					if (hElement->bUseAmbianceRequestBegin && hElement->pAmbianceRequestBegin != NULL)
					{
						stEvt.pstPtr = (SND_tdstBlockEvent *)hElement->pSoundRequestBegin;
						SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeAnim, stEvt, 0, 0);
					}
					hStdGame->ulAICustomBits |= 0x400000;
				}
				hCine->bPlaying = TRUE;
			}
		}
		else
			Erm_fn_iMessageBox("Try to start an undefined cinematic", "Cinematic error", 0x40030);
		return p_stTree;
	}

	return p_stTree;
}

tdstNodeInterpret* fn_p_stLoadingLevel(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    char cLevel;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    if (eProcedureId != eProc_SetLoadingLevel) return p_stTree;
    else
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

        cLevel = (stParam.eType == E_vt_Float) ? (char)MTH_M_xRealToLong(stParam.uParam.xValue) : (char)stParam.uParam.lValue;

        switch (cLevel)
        {
        case 1:
            GAM_fn_vSetLoadingLevel("S");
            break;

        case 2:
            GAM_fn_vSetLoadingLevel("M");
            break;

        default:
            GAM_fn_vSetLoadingLevel(NULL);

        }

    }
    return p_stTree;
}

/* 0x004D8510 */
tdstNodeInterpret* fn_p_stDataPath(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    char* pszChar;
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_SetDataPath:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        pszChar = fn_szGetStringFromTextOrStringParam(&stParam);
        fn_vSetGameDataPath(pszChar);
        bChangedGamedataDirectory = 1;
        return p_stTree;
    }

    return p_stTree;
}

/* 0x004D8560 */
tdstNodeInterpret* fn_p_stSetGameMode(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_Procedure_SetSingleplayerMode:
        GAM_g_uwLoadingLevel &= ~2;
        GAM_g_uwLoadingLevel |= 1;
        break;
    case eProc_Procedure_SetMultiplayerMode:
        GAM_g_uwLoadingLevel &= ~1;
        GAM_g_uwLoadingLevel |= 2;
        break;
    }
    return p_stTree;
}

/* 0x004D85B0 */
tdstNodeInterpret* fn_p_stDoNotLoadTextures(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    tdstGetSetParam stValue;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    switch (eProcedureId)
    {
    case eProc_Procedure_DoNotLoadTextures:
        fn_vSetUnusedTextures(stValue.uParam.lValue);
        break;
    }

    return p_stTree;
}

extern void SAV2_fn_vFindGoodTypeAndOptionsFromString(char *p_szElementOptions, SAV2_tdeDataType *p_ucType, unsigned char *p_bStatic, unsigned char *p_bSave);
extern void SAV2_fn_vDeclareAField(char *p_szElementName, int ucType, unsigned int ulNumberOfElement, unsigned char bStatic, unsigned char bSave);
extern void SAV2_fn_vDeleteAField(char *p_szElementName);
extern void SAV2_fn_vDeleteAllPipeline(void);
extern void SAV2_fn_vDeleteAllList(void);
extern void SAV2_fn_vSetASingleValue(char *p_szElementName, void *p_stParam);
extern void SAV2_fn_vSetAValueAtIndex(char *p_szElementName, unsigned int ulElementNumber, void *p_stParam);
extern void SAV2_fn_vSetValueInPipeline(char *p_szElementName, void *p_stParam);
extern void SAV2_fn_vSetValueForSave(char *p_szElementName, void *p_stParam);
extern SAV2_tdeDataType SAV2_fn_eGiveElementTypeFromAIType(tdeVariableType _eIAType);
extern void SAV2_fn_xGetASingleValue(char *p_szElementName, void *p_stParam);
extern void SAV2_fn_xGetAValueAtIndex(char *p_szElementName, unsigned int ulElementNumber, void *p_stParam);
extern void SAV2_fn_vDeletePipelineElement(char *p_szElementName);
extern unsigned char SAV2_fn_bSaveAllOnDisk(char *p_szSaveName);
extern unsigned char SAV2_fn_bReadAllFromDisk(char *p_szSaveName);
extern unsigned char SAV2_fn_bRemoveSaveFromDisk(char *p_szSaveName);
extern unsigned char SAV2_fn_bActualizeExistingSave(void);
extern char *SAV2_fn_p_szGetSaveNameOfSaveNumber(unsigned char ucNumber);

/* 0x004D85F0 */
tdstNodeInterpret *fn_p_stSAV2SaveProcedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdeProcedureId eProcedureId = (p_stTree - 1)->uId.eProcedureId;
	tdstGetSetParam stParam;
	char *p_szElementName = NULL;
	char *p_szElementOptions;
	SAV2_tdeDataType ucType;
	unsigned char bStatic;
	unsigned char bSave;
	unsigned long i;
	AI_tdstMind *p_stMind;
	unsigned char ucArrayId;
	tdstArray *p_stArray;
	unsigned long ulMyVarSize;
	SAV2_tdeDataType eDataType;

	if (eProcedureId != eProc_SAV2_DeleteAllPipeline && eProcedureId != eProc_SAV2_DeleteAll && eProcedureId != eProc_SAV2_ActualizeExistingSave && eProcedureId != eProc_SAV2_GetSaveNameFromSaveNumber)
	{
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_szElementName = fn_szGetStringFromTextOrStringParam(&stParam);
	}

	switch (eProcedureId)
	{
	case eProc_SAV2_DeclareField:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_szElementOptions = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		ulMyVarSize = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue;
		SAV2_fn_vFindGoodTypeAndOptionsFromString(p_szElementOptions, &eDataType, &bStatic, &bSave);
		SAV2_fn_vDeclareAField(p_szElementName, eDataType, ulMyVarSize, bStatic, bSave);
		return p_stTree;

	case eProc_SAV2_DeleteField:
		SAV2_fn_vDeleteAField(p_szElementName);
		return p_stTree;

	case eProc_SAV2_DeleteAllPipeline:
		SAV2_fn_vDeleteAllPipeline();
		return p_stTree;

	case eProc_SAV2_DeleteAll:
		SAV2_fn_vDeleteAllList();
		return p_stTree;

	case eProc_SAV2_SetValue:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		SAV2_fn_vSetASingleValue(p_szElementName, &stParam);
		return p_stTree;

	case eProc_SAV2_SetValueIndex:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		i = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		SAV2_fn_vSetAValueAtIndex(p_szElementName, i, &stParam);
		return p_stTree;

	case eProc_SAV2_AddSingleValueInPipeline:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		SAV2_fn_vSetValueInPipeline(p_szElementName, &stParam);
		return p_stTree;

	case eProc_SAV2_AddArrayInPipeline:
	case eProc_SAV2_AddArrayForSave:
		M_vEvalNextVarId(p_stMind, ucArrayId);
		p_stArray = (tdstArray *)M_GetDsgVarAddr(p_stMind, ucArrayId);
		ulMyVarSize = p_stArray->ucMaxSize;
		fn_ucGetDsgVar(ucArrayId, 0, p_stMind, &stParam);
		ucType = SAV2_fn_eGiveElementTypeFromAIType(stParam.eType);
		if (eProcedureId == eProc_SAV2_AddArrayForSave)
			SAV2_fn_vDeclareAField(p_szElementName, ucType, ulMyVarSize, 1, 1);
		else
			SAV2_fn_vDeclareAField(p_szElementName, ucType, ulMyVarSize, 0, 0);
		for (i = 0; i < ulMyVarSize; i++)
		{
			fn_ucGetDsgVar(ucArrayId, i, p_stMind, &stParam);
			SAV2_fn_vSetAValueAtIndex(p_szElementName, i, &stParam);
		}
		return p_stTree;

	case eProc_SAV2_AddSingleValueForSave:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		SAV2_fn_vSetValueForSave(p_szElementName, &stParam);
		return p_stTree;

	case eProc_SAV2_GetValueString:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		SAV2_fn_xGetASingleValue(p_szElementName, &stParam);
		SAV2_fn_vDeletePipelineElement(p_szElementName);
		return p_stTree;

	case eProc_SAV2_GetValueStringIndex:
	{
		unsigned long lIndex;

		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		if (stParam.eType == E_vt_Float)
			lIndex = MTH_M_xRealToLong(stParam.uParam.xValue);
		else
			lIndex = stParam.uParam.lValue;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		SAV2_fn_xGetAValueAtIndex(p_szElementName, lIndex, &stParam);
		return p_stTree;
	}

	case eProc_SAV2_GetArray:
	{
		M_vEvalNextVarId(p_stMind, ucArrayId);
		p_stArray = (tdstArray *)M_GetDsgVarAddr(p_stMind, ucArrayId);
		ulMyVarSize = p_stArray->ucMaxSize;
		for (i = 0; i < ulMyVarSize; i++)
		{
			fn_ucGetDsgVar(ucArrayId, i, p_stMind, &stParam);
			SAV2_fn_xGetAValueAtIndex(p_szElementName, i, &stParam);
			fn_ucSetDsgVar(ucArrayId, i, p_stMind, &stParam);
		}
		SAV2_fn_vDeletePipelineElement(p_szElementName);
		return p_stTree;
	}

	case eProc_SAV2_Save:
		SAV2_fn_bSaveAllOnDisk(p_szElementName);
		return p_stTree;

	case eProc_SAV2_Load:
		SAV2_fn_bReadAllFromDisk(p_szElementName);
		return p_stTree;

	case eProc_SAV2_RemoveSaveOnDisk:
		SAV2_fn_bRemoveSaveFromDisk(p_szElementName);
		return p_stTree;

	case eProc_SAV2_ActualizeExistingSave:
		SAV2_fn_bActualizeExistingSave();
		return p_stTree;

	case eProc_SAV2_GetSaveNameFromSaveNumber:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_szElementOptions = SAV2_fn_p_szGetSaveNameOfSaveNumber(((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue));
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		strcpy(fn_szGetStringFromTextOrStringParam(&stParam), p_szElementOptions);
		return p_stTree;
	}

	return p_stTree;
}

/* 0x004D8AE0 */
tdstNodeInterpret* fn_p_stSCT_UltraProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    HIE_tdstSuperObject* hNewSuperObjPerso;
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case eProc_SCT_EnableSectorSynchro:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GAM_fn_vSetObjectSectorSynchro(hNewSuperObjPerso, fn_h_StandardGameGetSuperObject(stParam.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;

    case eProc_SCT_DisableSectorSynchro:
        GAM_fn_vSetObjectSectorSynchro(hNewSuperObjPerso, NULL);
        return p_stTree;
    }

    return p_stTree;
}

/* 0x004D8B70 */
tdstNodeInterpret* fn_p_stPortalActivationProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    HIE_tdstSuperObject* hSuperObjectTemp;
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSuperObjectTemp = stParam.uParam.hSuperObject;

    switch (eProcedureId)
    {
    case eProc_ActivePortal:
        hSuperObjectTemp->ulTypeOfLinkedObject = 0x40;
        return p_stTree;
    case eProc_DeactivePortal:
        hSuperObjectTemp->ulTypeOfLinkedObject = 0x20;
        return p_stTree;
    }

    return p_stTree;
}

tdstNodeInterpret* fn_p_stFFBProcedures(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    unsigned long ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    tdstGetSetParam stParam;
    unsigned char ucDevice = 0;

    if (eProcedureId != eProc_RM729 && eProcedureId != eProc_RM724 && eProcedureId != eProc_RM725 && eProcedureId != eProc_RM726)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucDevice = stParam.uParam.ucValue;
        if (ucDevice > 15)
            ucDevice = 0;
    }

    switch (eProcedureId)
    {
    case eProc_RM727:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vDeletePreCreatedConstantFFBEffect(ucDevice, stParam.uParam.cValue);
        break;
    case eProc_RM728:
        IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(ucDevice);
        break;
    case eProc_RM729:
        IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
        break;
    case eProc_RM721:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vStartPreCreatedFFBEffect(ulCurrentTime, ucDevice, stParam.uParam.cValue);
        break;
    case eProc_RM722:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vStopPreCreatedFFBEffect(ulCurrentTime, ucDevice, stParam.uParam.cValue);
        break;
    case eProc_RM723:
        IPT_fn_vStopAllConstantFFBEffectForDevice(ulCurrentTime, ucDevice);
        break;
    case eProc_RM724:
        IPT_fn_vStopAllConstantFFBEffectForAllDevices(ulCurrentTime);
        break;
    case eProc_RM725:
        IPT_fn_vPauseAllConstantFFBEffectForAllDevices(ulCurrentTime);
        break;
    case eProc_RM726:
        IPT_fn_vResumeAllConstantFFBEffectForAllDevices(ulCurrentTime);
        break;
    case eProc_RM730:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vStopFFBEffect(ulCurrentTime, ucDevice, stParam.uParam.cValue);
        break;
    }
    return p_stTree;
}

/* 0x004D8D80 */
tdstNodeInterpret* fn_p_stHandleFamilyDynamicLoad(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstFamily* hFamily;
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    hFamily = stParam.uParam.hFamily;
    switch (eProcedureId)
    {
    case eProc_SetFamilyToLoad:
        GAM_fn_vSetFamilyToLoad(hFamily);
        break;
    }

    return p_stTree;
}

/* 0x004D8DC0 */
tdstNodeInterpret* fn_p_stHandleActorDynamicLoad(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstEngineObject* p_stEngineObject;
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;

    eProcedureId = (p_stTree - 1)->uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    p_stEngineObject = stParam.uParam.p_stEngObjValue;
    switch (eProcedureId)
    {
    case eProc_SetActorToLoad:
        GAM_fn_vSetActorToLoad(p_stEngineObject);
        break;
    }

    return p_stTree;
}

/* 0x004D8E00 */
tdstNodeInterpret* fn_p_stMonitoringStart(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_bBbStartMonitoring((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uParam.xValue) : stParam.uParam.lValue);
    return p_stTree;
}

tdstNodeInterpret* fn_p_stAddMemoryCardString(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_szGetStringFromTextOrStringParam(&stParam);
    return p_stTree;
}

/* 0x004F39D0 */
tdstNodeInterpret *__cdecl fn_p_stSetDopplerEffect(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{

	tdstGetSetParam	stParam;
	MTH_tdxReal xDoppler;

	M_EvalNextParameter(&stParam);
	xDoppler = M_GetSetParam_xValue(&stParam);

	SND_fn_vSetDopplerFactorSound(M_DoubleToRealSnd(xDoppler));
	return(p_stTree);
}

/* 0x004F3A10 */
tdstNodeInterpret *__cdecl fn_p_stSetInStereoMode(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam				stParam;

	M_EvalNextParameter( &stParam );
	SND_fn_vSetStereoSound((ACP_tdxBool)M_GetSetParam_lValue(&stParam ));
	return(p_stTree);
}

/* 0x004F3A50 */
tdstNodeInterpret *__cdecl fn_p_stChangeBrightness(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam		stParam;
	long                lBrightness;

	M_EvalNextParameter( &stParam );
	lBrightness = M_GetSetParam_lValue(&stParam );

    GLI_fn_vSetBrightness( lBrightness );

	return p_stTree;
}
