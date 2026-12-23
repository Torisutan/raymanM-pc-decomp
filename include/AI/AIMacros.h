#pragma once







void fn_vOnAIErm_M_UpdateLastError(unsigned short FatalErrorNum,char *szMsg);
#define M_AIFatalErrorMsg(FatalErrorNum,szMsg) fn_vOnAIErm_M_UpdateLastError(FatalErrorNum,szMsg)
#define M_AIFatalError(FatalErrorNum) M_AIFatalErrorMsg(FatalErrorNum,NULL)





#define MODE_STATIC_MEM_FOR_AI
#ifdef MODE_STATIC_MEM_FOR_AI
  #define M_AIChooseMemoryBlock() Mmg_M_SetModeAlloc4Ch(AI,(unsigned char)AI_g_ucMemoryBlockUsed,C_ucMmgDefaultChannel)
#else
  #define M_AIChooseMemoryBlock() Mmg_M_SetModeAlloc4Ch(AI,E_ucDynamic,C_ucMmgDefaultChannel)
#endif

#include "HMU.h"


void __cdecl fn_vErrorOnAIAlloc(void);


void __cdecl fn_vErrorOnAIFree(void);




#if !defined(U64) && !defined(NITRO)
#define M_AIAlloc(Var, cast, ucSize) Var = (cast)HMU_fn_p_vMalloc(ucSize, 0)
#else
#define M_AIAlloc(Var, cast, ucSize) Var = (cast)HMU_fn_p_vMalloc(ucSize, 0)
#endif


#if !defined(U64) && !defined(NITRO)
#define M_AIFree(p_cAdr) HMU_fn_vFree((void **)&p_cAdr, 0)
#else
#define M_AIFree(p_cAdr) HMU_fn_vFree((void **)&p_cAdr, 0)
#endif


#define M_AIWarningErrorAndNeverStopForDebug(ErrorNum, ucOpenInfoWindow, szMytxt)\
 \
{ \
 if (ErrorNum > E_uwAIStartOfWarning) \
 { \
    Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, ErrorNum, C_lErmNoDebugData, ucOpenInfoWindow, C_ucNeverStopForDebug, szMytxt);\
	Erm_M_ClearLastError(C_ucErmDefaultChannel);\
 } \
 else \
 { \
    M_AIFatalError(E_uwAIFatalNotAFatalError);\
 } \
}


#define M_AIIfErrorUpdateFatalError(UsedModule, ErrorNum)\
 \
	if (Erm_M_uwCheckError(UsedModule, C_ucErmDefaultChannel)){\
		Erm_M_ClearLastError(C_ucErmDefaultChannel);\
		M_AIFatalError(ErrorNum);\
	}
