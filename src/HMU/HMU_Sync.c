#include "HMU/HMU_Priv.h"

unsigned char HMU_g_bInitialized = 0;
CRITICAL_SECTION g_stHMU_CS;

void HMU_fn_vCreateCriticalSection(void)
{
	InitializeCriticalSection(&g_stHMU_CS);
}

void HMU_fn_vEnterCriticalSection(void)
{
	EnterCriticalSection(&g_stHMU_CS);
}

void HMU_fn_vLeaveCriticalSection(void)
{
	LeaveCriticalSection(&g_stHMU_CS);
}

unsigned char HMU_fn_bIsInitialized(void)
{
	return HMU_g_bInitialized;
}
