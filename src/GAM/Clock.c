#define D_SectInfo_StructureDefine
#include "GAM.h"
#include "SCT/Sector.h"
#include "GAM/Actions/SectInfo.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "GAM/Specif/PC_SaveSlot.h"

#ifndef CHEAT_CODE_DELTA_TIME
	 #define	CHEAT_CODE_DELTA_TIME	1
#endif
#ifndef PRF_C_lMaxNbCheatCodeVariable
	 #define	PRF_C_lMaxNbCheatCodeVariable 3
#endif

	extern	BOOL a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable];
	extern	void (*a_p_fnCheatCodeFonction[PRF_C_lMaxNbCheatCodeVariable])(void);

#if defined(RAYMAN2_USER_FOLDER)
#endif
#include "ERM/CpaError.h"
#include "TMR/TMR.h"
#include "GLI/Camera.h"

#include <stdlib.h>
#include <string.h>
#include "GAM/Specif/PC_DrawLock.h"
#include "AI/CAM_Tool.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

#include "TMR/TimerPrv.h"

#include "GAM/PlayAnim.h"

#include "AI/AI_Proto.h"
#include "GAM/Objinit.h"
#include "MEC/MecBase.h"
#include "GAM/Actions/cineinfo.h"
#include "SAI/SAI.h"
#include "FIL/FIL_Pub.h"
#include "MMG/Specif/PC_SNAReloc.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/Specif/PC_DevVpt.h"
#include "GLD/Specif/DevVpt.h"
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "GLI.h"
#include "GEO/GeoMem.h"
#include "GAM/ZeMem.h"
#include "SAI/Sai_main.h"
#include "MMG/CpaMmg.h"
#include "GLI/Init_Gli.h"
#include "GAM/Basic.h"
#include "FIL/Specif/PC_Ini.h"
#include "FIL/Specif/PC_Ini.h"

SYSTEMTIME g_stLocalTime;
long g_lLocalTimeCounter = 0;
char g_bSlowEngine = 0;
/* 0x00437A80 */
void fn_vFirstInitEngineClock(void)
{

    unsigned long ulTimerFreq;

    TMR_fn_wInitLibrary();
    g_stEngineStructure.stEngineTimer.sTimerHandle = TMR_fn_wCreateTimer(1);
    ulTimerFreq        = fn_ulTimerTickPerSecond(1);
    g_stEngineStructure.stEngineTimer.ulTickPerMS = ulTimerFreq / 1000;
}

/* 0x00437AB0 */
void __cdecl fn_vInitFrameLenght(void)
{
    MTH_tdxReal xTicks;

    xTicks = (MTH_tdxReal)GLI_g_ulFrameLength;
    g_stEngineStructure.stEngineTimer.xFrameLength = xTicks / (MTH_tdxReal)fn_ulTimerTickPerSecond(1);
}

unsigned long fn_ulDetermineUsefulDT(void);

#include <math.h>

float GAM_g_a_xMat[5];
unsigned long GAM_g_ulMatc = 0;
unsigned long GAM_g_ulMai = 0;

/* 0x00437B00 */
unsigned long fn_ulDetermineUsefulDT(void)
{
    float xAverage;
    unsigned long i;
    float xFrameLengthInMs;
    long lResult;

    xFrameLengthInMs = 1000.0f * g_stEngineStructure.stEngineTimer.xFrameLength;
    lResult = (long)g_stEngineStructure.stEngineTimer.ulDeltaTimerCount;
    if ((float)lResult < xFrameLengthInMs)
        lResult = MTH_M_xRealToLong(xFrameLengthInMs);
    else if (lResult > MTH_M_xRealToLong(8.0f * xFrameLengthInMs))
        lResult = MTH_M_xRealToLong(8.0f * xFrameLengthInMs);
    xAverage = (float)ceil(MTH_M_xDiv(MTH_M_xMul((float)lResult, 0.001f), g_stEngineStructure.stEngineTimer.xFrameLength));
    GAM_g_a_xMat[GAM_g_ulMai] = (float)lResult;
    GAM_g_ulMai++;
    GAM_g_ulMatc++;
    if (GAM_g_ulMai >= 5)
        GAM_g_ulMai = 0;
    if (GAM_g_ulMatc >= 5)
    {
        GAM_g_ulMatc = 5;
        xAverage = 0.0f;
        for (i = 0; i < 5; i++)
            xAverage += GAM_g_a_xMat[i];
        xAverage /= 5.0f;
    }
    else
    {
        xAverage = 0.0f;
        for (i = 0; i <= GAM_g_ulMatc; i++)
            xAverage += GAM_g_a_xMat[i];
        xAverage /= (float)(GAM_g_ulMatc + 1);
    }
    return (unsigned long)xAverage;
}

/* 0x00437BF0 */
void fn_vStartEngineClock(void)
{
    stTimerCount stCurrent;
    unsigned long i;

    TMR_fn_wResetTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
    TMR_fn_wStartTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrent);

    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart  = stCurrent.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart = stCurrent.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount = stCurrent.m_ulLowPart / g_stEngineStructure.stEngineTimer.ulTickPerMS;
    g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime = fn_ulDetermineUsefulDT();

    g_stEngineStructure.stEngineTimer.ulTrameNumber = 1;
    g_stEngineStructure.stEngineTimer.a_ulCounter[0] = 1;
    for (i = 1; i < C_NumberOfCounter; i++)
        g_stEngineStructure.stEngineTimer.a_ulCounter[i] = 0;
}

/* 0x00437C70 */
void fn_vStopEngineClock(void)
{
    TMR_fn_wStopTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
}

void fn_vActualizeEngineClock(void)
{
    static unsigned long s_ulTimeRemainder;
    unsigned long i;
    struct _stTimerCount stCurrentTimerCount;
    unsigned long ulDeltaTime;

    g_lLocalTimeCounter++;
    if (g_lLocalTimeCounter >= 60)
    {
        GetLocalTime(&g_stLocalTime);
        g_lLocalTimeCounter = 0;
    }

    if (g_bSlowEngine)
    {
        fn_vLoadEngineClock();
        Sleep(33);
        fn_vSaveEngineClock();
    }

    g_stEngineStructure.stEngineTimer.ulTrameNumber++;

    if (a_lCheatCodeVariable[CHEAT_CODE_DELTA_TIME])
    {
        (*a_p_fnCheatCodeFonction[CHEAT_CODE_DELTA_TIME])();
    }

    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrentTimerCount);

    if ( stCurrentTimerCount.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart )
    {
        ulDeltaTime = stCurrentTimerCount.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
    }
    else
    {
        if ( stCurrentTimerCount.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart )
            ulDeltaTime = stCurrentTimerCount.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
        else
        {
            ulDeltaTime = stCurrentTimerCount.m_ulLowPart + (0xffffffff - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
        }
    }
    ulDeltaTime += s_ulTimeRemainder;
    g_stEngineStructure.stEngineTimer.ulDeltaTimerCount = ulDeltaTime / g_stEngineStructure.stEngineTimer.ulTickPerMS;
    s_ulTimeRemainder = ulDeltaTime % g_stEngineStructure.stEngineTimer.ulTickPerMS;

    g_stEngineStructure.stEngineTimer.stRealTimeCount = stCurrentTimerCount;

    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount += g_stEngineStructure.stEngineTimer.ulDeltaTimerCount;

    g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime = fn_ulDetermineUsefulDT();

    for (i = 2; i < C_NumberOfCounter; i++)
    {
        if (g_stEngineStructure.stEngineTimer.a_ulCounter[i] == i - 1)
            g_stEngineStructure.stEngineTimer.a_ulCounter[i] = 0;
        else
            g_stEngineStructure.stEngineTimer.a_ulCounter[i]++;
    }
}

/* 0x00437D80 */
void fn_vSaveEngineClock(void)
{
    stTimerCount stCurrent;
    unsigned long ulDelta;

    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrent);

    if ( stCurrent.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart )
    {
        ulDelta = stCurrent.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
    }
    else
    {
        if ( stCurrent.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart )
            ulDelta = stCurrent.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
        else
        {
            ulDelta = stCurrent.m_ulLowPart + (0xffffffff - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
        }
    }
    g_stEngineStructure.stEngineTimer.stPauseTime.m_ulLowPart  = stCurrent.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stPauseTime.m_ulHighPart = stCurrent.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulPauseTime = ulDelta / g_stEngineStructure.stEngineTimer.ulTickPerMS + g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

/* 0x00437DE0 */
void fn_vLoadEngineClock(void)
{
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart  = g_stEngineStructure.stEngineTimer.stPauseTime.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart = g_stEngineStructure.stEngineTimer.stPauseTime.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount       = g_stEngineStructure.stEngineTimer.ulPauseTime;

    TMR_fn_wSetTimerValue(g_stEngineStructure.stEngineTimer.sTimerHandle,
                          &g_stEngineStructure.stEngineTimer.stRealTimeCount);
    TMR_fn_wStartTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
}
