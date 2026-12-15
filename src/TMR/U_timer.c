#include "GLI/cpu_timer.h"
#include "TMR/TMR_globals.h"
#include "GLI/timer_sub2.h"
#include "GLI/int64_arithmetic.h"
#include <string.h>
#include "ERM/CpaError.h"
#include "TMR/errTmr.h"

/* 0x0053F140 */
unsigned long __cdecl fn_ulTimerEventTickPerSecond(short channel)
{
    unsigned long ulFreq;
    switch (channel) {
    case 0:
        TMR_PC_fn_vSetupTimerPeriod();
        return 1000ul;
    case 1:
        ulFreq = 0;
        break;
    case 2:
        ulFreq = 0;
        break;
    default:
        return 0ul;
    }

    return ulFreq;
}
