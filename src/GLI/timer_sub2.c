#include "GLI/timer_sub2.h"
#include "TMR/TMR_globals.h"
#include <windows.h>
#include <mmsystem.h>

/* 0x0053F070 */
void __cdecl TMR_PC_fn_vSetupTimerPeriod(void)
{
    typedef MMRESULT (__stdcall *pfn_timeGetDevCaps)(LPTIMECAPS, UINT);
    typedef MMRESULT (__stdcall *pfn_timeBeginPeriod)(UINT);

    {
        TIMECAPS tc;
        pfn_timeGetDevCaps  pfn_GetCaps;
        pfn_timeBeginPeriod pfn_BeginPeriod;
        unsigned int uChosen;

        if (TMR_PC_g_bTimerPeriodSet != 0) {
            return;
        }

        pfn_GetCaps     = timeGetDevCaps;
        pfn_BeginPeriod = timeBeginPeriod;

        if (pfn_GetCaps(&tc, sizeof(tc)) != TIMERR_NOERROR) {
            TMR_PC_g_ulTimerPeriod   = 0;
            TMR_PC_g_bTimerPeriodSet = 1;
            return;
        }

        uChosen = (((tc.wPeriodMin > 1) ? tc.wPeriodMin : 1u) < tc.wPeriodMax)
                  ? ((tc.wPeriodMin > 1) ? tc.wPeriodMin : 1u)
                  : tc.wPeriodMax;

        TMR_PC_g_ulTimerPeriod = uChosen;
        pfn_BeginPeriod(uChosen);
        TMR_PC_g_bTimerPeriodSet = 1;
    }
}
