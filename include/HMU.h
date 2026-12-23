#ifndef __HMU_H__
#define __HMU_H__

#include "cpa_expt.h"

#if defined(__cplusplus)
extern "C"
{
#endif

extern CPA_EXPORT void *HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char bTempMalloc);
extern CPA_EXPORT void HMU_fn_vFree(void **p_vPointer, unsigned char bTempMalloc);

extern CPA_EXPORT void *HMU_fn_pvSndMalloc(unsigned long ulSize);
extern CPA_EXPORT void HMU_fn_vSndFree(void **p_vPointer);

extern CPA_EXPORT void HMU_fn_vFirstInit(void);
extern CPA_EXPORT void HMU_fn_vInitNormalFixMemory(unsigned long _ulNormalMemSize);
extern CPA_EXPORT void HMU_fn_vInitTempFixMemory(unsigned long _ulTempMemSize);
extern CPA_EXPORT void HMU_fn_vInitNormalLevelMemory(unsigned long _ulNormalMemSize);
extern CPA_EXPORT void HMU_fn_vInitTempLevelMemory(unsigned long _ulTempMemSize);
extern CPA_EXPORT void HMU_fn_vDeleteLevelMemories(void);
extern CPA_EXPORT void HMU_fn_vSetMemoriesInFixMode(void);
extern CPA_EXPORT void HMU_fn_vSetMemoriesInLevelMode(void);
extern CPA_EXPORT void HMU_fn_vSetActualNormalMemoryBlock(unsigned char ucBlocNumber);
extern CPA_EXPORT void HMU_fn_vSetActualTempMemoryBlock(unsigned char ucBlocNumber);
extern CPA_EXPORT unsigned char HMU_fn_ucGetActualNormalMemoryBlockUsed(void);
extern CPA_EXPORT unsigned char HMU_fn_ucGetActualTempMemoryBlockUsed(void);
extern CPA_EXPORT unsigned char HMU_fn_ucGetFixNormalMemoryBlock(void);
extern CPA_EXPORT unsigned char HMU_fn_ucGetLevelNormalMemoryBlock(void);
extern CPA_EXPORT void HMU_fn_vInitBinaryMemory(unsigned long _ulNormalMemSize);
extern CPA_EXPORT void HMU_fn_vSetMemoriesInBinaryMode(void);

#if defined(__cplusplus)
}
#endif

#endif
