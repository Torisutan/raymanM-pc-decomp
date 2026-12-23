#include "GAM.h"
#include "GAM/Specif/PC_Init.h"
#include "GAM/Specif/PC_Basic.h"
#include "SPO/HieExt.h"
#include "GAM/Basic.h"
#include "SCT/Sector.h"
#include "GAM/Actions/SectInfo.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "GAM/Actions/Specif/PC_SectInfo.h"
#include "GAM/Specif/PC_SaveSlot.h"
#include "ERM/CpaError.h"
#include "TMR/TMR.h"
#include "GLI/Camera.h"
#include <stdlib.h>
#include <string.h>
#include "GAM/Specif/PC_DrawLock.h"
#include "AI/CAM_Tool.h"
#include "GAM/ErrGame.h"
#include "GAM/GamSave.h"
#include "GAM/Macros.h"
#include "TMR/TimerPrv.h"
#include "GAM/ToolCam.h"
#include "RND/RND_Main.h"



void fn_vChangeEngineMode(tdeEngineMode eNewMode)
{


	if (g_stEngineStructure.eEngineMode == EM_ModeInvalid)
	{
		M_GameWarningError(E_uwGameChangeEngineModeOldMode);
	}
	if (eNewMode == EM_ModeInvalid || eNewMode >= NbTotalEngineMode)
	{
		M_GameFatalError(E_uwGameChangeEngineModeNewMode);
	}
	g_stEngineStructure.eEngineMode = eNewMode;
}

/* 0x0042D310 */
long __cdecl fn_lAToI(char *szString)
{

    if ((szString[0]<'0'&&szString[0]>'9')&&szString[0]!='+'&&szString[0]!='-')
    {
        M_GameFatalError(E_uwGameAToIBadEntry);
    }
    return atoi(szString);
}

#include "SND/sound3D.h"
#include "AI/AI_Proto.h"
#include "GAM/MainChar.h"
#include "GAM/PlayAnim.h"
#include "AI/Specif/PC_Function.h"
#include "GAM/Objinit.h"
#include "MEC/MecBase.h"
#include "GAM/Actions/cineinfo.h"
#include "SAI/SAI.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "MMG/Specif/PC_SNAReloc.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLD/Specif/DevVpt.h"
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "GLI.h"
#include "GLI/Specif/PC_Texture.h"
#include "GEO/GeoMem.h"
#include "GAM/ZeMem.h"
#include "SAI/Sai_main.h"
#include "MMG/CpaMmg.h"
#include "GLI/Init_Gli.h"
#include "GAM/Specif/PC_GameITF.h"
#include "FIL/Specif/PC_Ini.h"
#include "FIL/Specif/PC_Ini.h"
#include "GAM/Actions/Specif/PC_MSPrtSrc.h"




void fn_vSetFirstLevelName(char *_szName)
{
    strcpy(g_stEngineStructure.szFirstLevelName, _szName);
}


char* fn_p_szGetFirstLevelName(void)
{
    return g_stEngineStructure.szFirstLevelName;
}

extern char* Strchr(char* p_cString, int cChar);
extern char SAV2_g_LevelNameToSave[20];
extern void AskForLevelStart(void);
extern void PS2MC_fn_vStopPrompts(void);
extern void fn_vSetDoTransition(int bDoTransition);
extern int g_BlackScreenUntilNextMap;
extern int strcasecmp(const char* p_cS1, const char* p_cS2);
extern MAT_tdstTransformation* POS_fn_hCopyMatrix(MAT_tdstTransformation* p_stDst, MAT_tdstTransformation* p_stSrc);
extern void GAM_fn_vPlaceCameraAfterTeleport(HIE_tdstSuperObject* _hCamera, MAT_tdstTransformation* hGlobalMatrix);


char* fn_p_szGetLevelName(void)
{
    return g_stEngineStructure.szLevelName;
}


int fn_lGetSubMapNumber(void)
{
    return g_stEngineStructure.lSubMapNumber;
}


void fn_vSetNextLevelName(char *_szName)
{
    strcpy(g_stEngineStructure.szNextLevelName, _szName);
}


char* fn_p_szGetNextLevelName(void)
{
    return g_stEngineStructure.szNextLevelName;
}


void fn_vFreeNextLevelName(void)
{
    g_stEngineStructure.szNextLevelName[0] = 0;
}


unsigned char fn_bIsNextLevelNameValid(void)
{
    return (unsigned char)(g_stEngineStructure.szNextLevelName[0] != 0);
}


void fn_vSetDisplayFlag(unsigned int ulFlag, unsigned char ucValue)
{
    fn_vSetGLIDisplayFlag(&g_stEngineStructure.ulDisplayMode, ulFlag, ucValue);
}


void fn_vSetGLIDisplayFlag(unsigned int* p_DisplayMode, unsigned int ulFlag, unsigned char ucValue)
{
    if (ulFlag == 0)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 0xFFFFFFFF;
        else
            *p_DisplayMode &= 0;
    }
    else if (ulFlag == 2)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 1;
        else
            *p_DisplayMode &= ~1;
    }
    else if (ulFlag == 1)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 2;
        else
            *p_DisplayMode &= ~2;
    }
    else if (ulFlag == 3)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 0x8000;
        else
            *p_DisplayMode &= ~0x8000;
    }
    else if (ulFlag == 4)
    {
        if (ucValue == 1)
            *p_DisplayMode |= 0x1000;
        else
            *p_DisplayMode &= ~0x1000;
    }
    else if (ulFlag == 5)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 4;
        else
            *p_DisplayMode &= ~4;
    }
    else if (ulFlag == 6)
    {
        if (ucValue == 0)
            *p_DisplayMode |= 0x400000;
        else
            *p_DisplayMode &= ~0x400000;
    }
}

extern long GAM_gs_tdeLoadingMode;
extern void HMU_fn_vSetMemoriesInFixMode(void);
extern void HMU_fn_vSetMemoriesInLevelMode(void);
extern unsigned char HMU_fn_ucGetFixNormalMemoryBlock(void);
extern unsigned char HMU_fn_ucGetLevelNormalMemoryBlock(void);
extern void GLI_vSignalCurrentMemoryChannel(unsigned char ucChannel);


void GAM_fn_vSetEngineInFixMode(void)
{
    GAM_gs_tdeLoadingMode = 0;
    HMU_fn_vSetMemoriesInFixMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetFixNormalMemoryBlock());
}


void GAM_fn_vSetEngineInLevelMode(void)
{
    GAM_gs_tdeLoadingMode = 1;
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
}


void GAM_fn_vGetRandomMapAndDemoName(char** pp_cMapName, char** pp_cDemoName)
{
    long lRandomValue;
    *pp_cMapName = 0;
    *pp_cDemoName = 0;
    if (g_stEngineStructure.ucNumberOfDemos > 0)
    {
        lRandomValue = RND_fn_lGetLongRandomValue(0, 0, g_stEngineStructure.ucNumberOfDemos - 1);
        *pp_cMapName = g_stEngineStructure.a_szDemoLevelName[lRandomValue];
        *pp_cDemoName = g_stEngineStructure.a_szDemoName[lRandomValue];
    }
}
