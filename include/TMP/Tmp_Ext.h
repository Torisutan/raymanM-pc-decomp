#if !defined(__Tmp_Ext_h__)
#define __Tmp_Ext_h__

#include "cpa_expt.h"
#include "HMU.h"

#if defined(__cplusplus)
extern "C"
{
#endif

extern CPA_EXPORT void TMP_fn_vFirstInit(void);
extern CPA_EXPORT void TMP_fn_vCreateFixMemory(unsigned long _ulSize);
extern CPA_EXPORT void TMP_fn_vFreeFixMemory(void);

extern CPA_EXPORT void TMP_fn_vCreateLevelMemory(unsigned long _ulSize);
extern CPA_EXPORT void TMP_fn_vFreeLevelMemory(void);

extern CPA_EXPORT void TMP_PrintUsedStaticMemory(void);

#define TMP_M_p_Malloc(ulSize) HMU_fn_p_vMalloc(ulSize, 1)
#define TMP_M_Free(p_vPointer) HMU_fn_vFree((void **)&p_vPointer, 1)

extern CPA_EXPORT void *TMP_fnp_vMalloc(unsigned long ulSize);
extern CPA_EXPORT void TMP_fn_vFree(void **p_vPointer);

#if defined(__cplusplus)
}
#endif

#endif
