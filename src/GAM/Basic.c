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
#include "SND/sound3D.h"
#include "AI/AI_Proto.h"
#include "GAM/MainChar.h"

char* fn_p_szGetFirstLevelName(void)
{
    return g_stEngineStructure.szFirstLevelName;
}

int fn_lGetSubMapNumber(void)
{
    return g_stEngineStructure.lSubMapNumber;
}

char* fn_p_szGetNextLevelName(void)
{
    return g_stEngineStructure.szNextLevelName;
}

void fn_vFreeNextLevelName(void)
{
    g_stEngineStructure.szNextLevelName[0] = 0;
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
