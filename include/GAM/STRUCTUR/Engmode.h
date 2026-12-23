#if !defined(__ENGMODE_H__)
#define __ENGMODE_H__

#if _MSC_VER >= 1000
#pragma once
#endif

#ifdef  __cplusplus
extern "C" {
#endif

#include "TMR/TMR.h"

#include "GAM/Header.h"
#include "GAM/GAMHandl.h"

#define C_NumberOfCounter 16

M_BeginDeclareEnumerate(tdeEngineMode)
 EM_ModeInvalid = 0,
 EM_ModeStartingProgram,
 EM_ModeStoppingProgram,
 EM_ModeEnterGame,
 EM_ModeQuitGame,
 EM_ModeEnterLevel,
 EM_ModeChangeLevel,
 EM_ModeDeadLoop,
 EM_ModePlayerDead,
 EM_ModePlaying,

 EM_ModeUnknown_0A,
 EM_ModeUnknown_0B,

 NbTotalEngineMode
M_EndDeclareEnumerate(tdeEngineMode, unsigned char)

M_BeginDeclareEnumerate(tdeInputMode)
 IM_Normal,
 IM_Commands,
 IM_NumberOfMode
M_EndDeclareEnumerate(tdeInputMode, unsigned char)

M_BeginDeclareEnumerate(tdeDisplayFixMode)
 DFM_DisplayAll       = 0xff,
 DFM_DisplayHitPoints = 0x01,
 DFM_DisplayGameSave  = 0x02,
 DFM_DisplayNothing   = 0x00,
 DFM_NumberOfMode
M_EndDeclareEnumerate(tdeDisplayFixMode, unsigned char)

typedef struct tdstEngineTimerStructure_
{
 unsigned long ulTrameNumber;
 short sTimerHandle;
 unsigned long ulCurrentTimerCount;
 unsigned long ulDeltaTimerCount;
 unsigned long a_ulCounter[C_NumberOfCounter];
 unsigned long ulUsefulDeltaTime;
 unsigned long ulPauseTime;
 MTH_tdxReal xFrameLength;
#if !defined(U64) && !defined(NITRO)
 struct _stTimerCount stRealTimeCount;
 struct _stTimerCount stPauseTime;
 unsigned long ulTickPerMS;
#endif
} tdstEngineTimerStructure;

typedef struct tdstLanguageStructure_
{
	char	szLanguageCode[20];
	char	szLanguageText[20];
}tdstLanguageStructure;

#define M_ulGetUsefulDeltaTimeInMilliSeconds(stTimer) ((stTimer).ulUsefulDeltaTime)
#define M_xGetUsefulDeltaTimeInSeconds(stTimer)\
	(MTH_M_xDiv(MTH_M_xLongToReal(stTimer.ulUsefulDeltaTime),\
				MTH_M_xLongToReal(1000)))
#define M_xGetFrameLength(stTimer) ((stTimer).xFrameLength)

#define _MAX_NAME_LEVEL		30
#define C_ucMaxNbViewports	5
#define C_ucMaxNbDemos	30

typedef struct tdstEngineStructure_
{
	tdeEngineMode eEngineMode;
	char szLevelName[_MAX_NAME_LEVEL];
	char szNextLevelName[_MAX_NAME_LEVEL];
	char szFirstLevelName[_MAX_NAME_LEVEL];

	tdeInputMode eInputMode;
	tdeDisplayFixMode eDisplayFixMode;
	unsigned long ulDisplayMode;

	tdstEngineTimerStructure stEngineTimer;

	unsigned char		ucNumberOfPlayersInMultiMode;
	unsigned char		ucNumberOfColumnsInMultiMode;
	unsigned char		ucMiniScreenRatioInMultiMode;
	HIE_tdxHandleToSuperObject	a_hSO_CurrentMainPlayers[4];

	GLD_tdhDevice		hGLDDevice;
	GLD_tdhViewport		a_hGLDViewport[C_ucMaxNbViewports];
	GLD_tdstViewportAttributes a_stViewportAttr[C_ucMaxNbViewports];
	struct GLI_tdstCamera_	*a_p_stGameViewportCamera[C_ucMaxNbViewports];

	GLD_tdhViewport		a_hGLDFixViewport[C_ucMaxNbViewports];
	GLD_tdstViewportAttributes a_stFixViewportAttr[C_ucMaxNbViewports];
	GLI_tdstSpecificAttributesFor3D a_stFixAttributes3D[C_ucMaxNbViewports];
	struct GLI_tdstCamera_	*a_p_stFixCamera[C_ucMaxNbViewports];
	GLI_tdstSpecificAttributesFor3D a_stGameAttributes3D[C_ucMaxNbViewports];

	tdxHandleToViewportManagement	a_hViewportArray;

	LST2_M_DynamicAnchorDeclaration(tdxHandleToNodeCamera) hCameraList;

	void *				hDrawSem;

	LST2_M_DynamicAnchorDeclaration(tdxHandleToFamilyList) hFamilyList;
	LST2_M_DynamicAnchorDeclaration(tdxHandleToAlwaysActiveCharacterNode) hAlwaysActiveCharactersList;
	LST2_M_DynamicAnchorDeclaration(MC_tdxHandleToMainCharacterNode) hMainCharacterList;

	HIE_tdxHandleToSuperObject	h_StdCamCaracter;
	HIE_tdxHandleToSuperObject	h_DbgCamCharacter;

	tdstLanguageStructure		*p_stLanguageTable;

	FIL_tdxHandleToFileNameList hLevelNameList;

	MAT_tdstTransformation		stMainCharacterPosition;
	MAT_tdstTransformation		stMainCameraPosition;

	long						lSubMapNumber;

	unsigned char				bEngineIsInPaused;
	unsigned char				bEngineHasInPaused;
	unsigned char				bEngineIsInSaveGamePart;

	char						a_szLevelName[80][_MAX_NAME_LEVEL];
	char						a_szDemoName[C_ucMaxNbDemos][12];
	char						a_szDemoLevelName[C_ucMaxNbDemos][12];
	unsigned char				ucNumberOfDemos;
	unsigned char				ucNumberOfLevels;
	unsigned char				ucCurrentLevel;

	unsigned char				ucPreviousLevel;
	unsigned char				ucExitIdToQuitPrevLevel;
	unsigned char				ucLevelGlobalCounter;

	ACP_tdxBool					xDemoMode;
	unsigned char				ucCurrentLanguage;
	unsigned char				ucNbLanguages;

	ACP_tdxBool					bEngineFrozen;

	ACP_tdxBool					bResurection;

	char						cCameraMode;

	unsigned char				ucCurrentImportance;

	unsigned long				ulNumberOfSOLAllocated;
	unsigned long				ulNumberOfSOLLoaded;
	unsigned long				ulNumberOfNonPersitentLinksPerSOL;
	struct tdstSuperObjectLinks_ **p_hSOL;
	struct tdstGraphChainedListNode_ *p_GraphChainedList;
	struct CINE_Manager_		*stCineManager;
} tdstEngineStructure;

#define C_CamModeNormal 0
#define C_CamModeLook	1

EXTERN CPA_EXPORT struct tdstEngineStructure_ g_stEngineStructure;

#ifndef _FIRE_DEADCODE_U64_
EXTERN CPA_EXPORT char	g_cIsLevelOk;
#endif

#ifndef _FIRE_DEADCODE_U64_

#endif
#ifndef _FIRE_DEADCODE_U64_

#endif
#ifndef _FIRE_DEADCODE_U64_

#endif

#ifdef  __cplusplus
}
#endif

#endif
