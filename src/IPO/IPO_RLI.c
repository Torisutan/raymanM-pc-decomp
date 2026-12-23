#include "CPA_std.h"
#include "HIE/HieSpObj.h"
#include "IPO/IPOStruc.h"
#include "ISI/Specif/PC_Func.h"

extern char IPO_g_cBlockingTransitions;
extern char IPO_g_cChangeMode;
extern unsigned int IPO_g_ulCurrentTransitionID;
extern char IPO_g_cTransitionInProgress;
extern unsigned int IPO_g_ulChangeDuration;
extern unsigned int IPO_g_ulCurrentTime;
extern float IPO_g_fCurrentIncrementRatio;
extern float IPO_g_fCurrentGlobalRatio;
extern float IPO_g_fPreviousGlobalRatio;
extern float IPO_g_fIncrementByMilliSecond;
extern unsigned char IPO_g_ucCurrentRadiosityIndex;
extern unsigned char IPO_g_ucNextRadiosityIndex;
extern unsigned char IPO_g_ucRadiosityIndexToReach;
extern unsigned char IPO_g_ucRadiosityIndexToAdd;
extern float IPO_g_fAddWantedRatio;
extern void IPO_fn_vReInitIPO(HIE_tdstSuperObject* _hSO);
extern HIE_tdstSuperObject* gp_stActualWorld;

void IPO_fn_vLevelReInitRLI(void)
{
    IPO_g_cBlockingTransitions = 1;

    IPO_g_cChangeMode = 0;

    IPO_g_ulCurrentTransitionID = 0;

    IPO_g_cTransitionInProgress = 0;

    IPO_g_ulChangeDuration = 0;

    IPO_g_ulCurrentTime = 0;

    IPO_g_fCurrentIncrementRatio = 0.0f;
    IPO_g_fCurrentGlobalRatio = 0.0f;
    IPO_g_fPreviousGlobalRatio = 0.0f;

    IPO_g_fIncrementByMilliSecond = 0.0f;

    IPO_g_ucCurrentRadiosityIndex = 0;
    IPO_g_ucNextRadiosityIndex = 0;
    IPO_g_ucRadiosityIndexToReach = 0;
    IPO_g_ucRadiosityIndexToAdd = 0;

    IPO_g_fAddWantedRatio = 0.0f;

    IPO_fn_vReInitIPO((HIE_tdstSuperObject*)gp_stActualWorld);
}

char IPO_fn_bRLITransitionInProgress(void)
{
    return IPO_g_cTransitionInProgress;
}

void IPO_fn_vSetRLITransitionsBlocking(char _cBlocking)
{
    IPO_g_cBlockingTransitions = _cBlocking;
}
