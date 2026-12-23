#include "HMU/HMU_Priv.h"

void HMU_fn_vFirstInit(void)
{
	HMU_fn_vCreateCriticalSection();
	HMU_fn_vEnterCriticalSection();

	if (g_ucHMUModuleId == 0xff) g_ucHMUModuleId = Erm_fn_ucInitErrMsg();
	Mmg_fn_v_InitMmg(g_ucHMUModuleId, E_ucHMUMaxBlocksNb, C_ulDefaultMaxNbDynamicMalloc);
	Mmg_fn_cCheckAlignmentValidity();

	HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMUFixNormalMemoryBlock;
	HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = E_ucHMUFixTempMemoryBlock;
	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUFixNormalMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUFixNormalMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUFixTempMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUFixTempMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMULevelNormalMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelNormalMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMULevelTempMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelTempMemoryBlock] = 0;

	HMU_g_bInitialized = 1;

	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitNormalFixMemory(unsigned long _ulNormalMemSize)
{
	HMU_fn_vEnterCriticalSection();

	Mmg_M_InitSpecificBlock(HMU, E_ucHMUFixNormalMemoryBlock, _ulNormalMemSize, C_ulDefaultMaxNbStaticMalloc, 4, C_BlockWithoutFreeFlag|C_Check_AlignementFlag|C_Check_OverflowFlag);

	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUFixNormalMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUFixNormalMemoryBlock] = 1;

	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitTempFixMemory(unsigned long _ulTempMemSize)
{
	HMU_fn_vEnterCriticalSection();

	Mmg_M_InitSpecificBlock(HMU, E_ucHMUFixTempMemoryBlock, _ulTempMemSize, C_ulDefaultMaxNbStaticMalloc, 4, C_BlockWithFreeFlag|C_Check_AlignementFlag|C_Check_OverflowFlag);

	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUFixTempMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUFixTempMemoryBlock] = 1;

	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitNormalLevelMemory(unsigned long _ulNormalMemSize)
{
	HMU_fn_vEnterCriticalSection();

	Mmg_M_InitSpecificBlock(HMU, E_ucHMULevelNormalMemoryBlock, _ulNormalMemSize, C_ulDefaultMaxNbStaticMalloc, 4, C_BlockWithoutFreeFlag|C_Check_AlignementFlag|C_Check_OverflowFlag);

	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMULevelNormalMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelNormalMemoryBlock] = 1;

	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vInitTempLevelMemory(unsigned long _ulTempMemSize)
{
	HMU_fn_vEnterCriticalSection();

	Mmg_M_InitSpecificBlock(HMU, E_ucHMULevelTempMemoryBlock, _ulTempMemSize, C_ulDefaultMaxNbStaticMalloc, 4, C_BlockWithFreeFlag|C_Check_AlignementFlag|C_Check_OverflowFlag);

	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMULevelTempMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelTempMemoryBlock] = 1;

	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vDeleteLevelMemories(void)
{
	HMU_fn_vEnterCriticalSection();

	Mmg_M_DeleteBlock(HMU, E_ucHMULevelNormalMemoryBlock);
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelNormalMemoryBlock] = 0;

	Mmg_M_DeleteBlock(HMU, E_ucHMULevelTempMemoryBlock);
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMULevelTempMemoryBlock] = 0;

	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetMemoriesInFixMode(void)
{
	HMU_fn_vEnterCriticalSection();
	HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMUFixNormalMemoryBlock;
	HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = E_ucHMUFixTempMemoryBlock;
	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetMemoriesInLevelMode(void)
{
	HMU_fn_vEnterCriticalSection();
	HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMULevelNormalMemoryBlock;
	HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = E_ucHMULevelTempMemoryBlock;
	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetActualNormalMemoryBlock(unsigned char ucBlocNumber)
{
	HMU_fn_vEnterCriticalSection();
	HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = ucBlocNumber;
	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetActualTempMemoryBlock(unsigned char ucBlocNumber)
{
	HMU_fn_vEnterCriticalSection();
	HMU_g_stMemoryStructure.m_eActualTempMemoryBlock = ucBlocNumber;
	HMU_fn_vLeaveCriticalSection();
}

unsigned char HMU_fn_ucGetActualNormalMemoryBlockUsed(void)
{
	unsigned char ucReturn;
	HMU_fn_vEnterCriticalSection();
	ucReturn = HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock;
	HMU_fn_vLeaveCriticalSection();
	return ucReturn;
}

unsigned char HMU_fn_ucGetActualTempMemoryBlockUsed(void)
{
	unsigned char ucReturn;
	HMU_fn_vEnterCriticalSection();
	ucReturn = HMU_g_stMemoryStructure.m_eActualTempMemoryBlock;
	HMU_fn_vLeaveCriticalSection();
	return ucReturn;
}

unsigned char HMU_fn_ucGetFixNormalMemoryBlock(void)
{
	HMU_fn_vEnterCriticalSection();
	HMU_fn_vLeaveCriticalSection();
	return E_ucHMUFixNormalMemoryBlock;
}

unsigned char HMU_fn_ucGetLevelNormalMemoryBlock(void)
{
	HMU_fn_vEnterCriticalSection();
	HMU_fn_vLeaveCriticalSection();
	return E_ucHMULevelNormalMemoryBlock;
}

void HMU_fn_vInitBinaryMemory(unsigned long _ulNormalMemSize)
{
	HMU_fn_vEnterCriticalSection();

	Mmg_M_InitSpecificBlock(HMU, E_ucHMUBinaryMemoryBlock, _ulNormalMemSize, C_ulDefaultMaxNbStaticMalloc, 4, C_BlockWithFreeFlag|C_Check_AlignementFlag|C_Check_OverflowFlag);

	HMU_g_stMemoryStructure.bUseDynamicMemory[E_ucHMUBinaryMemoryBlock] = 0;
	HMU_g_stMemoryStructure.bIsInitialized[E_ucHMUBinaryMemoryBlock] = 1;

	HMU_fn_vLeaveCriticalSection();
}

void HMU_fn_vSetMemoriesInBinaryMode(void)
{
	HMU_fn_vEnterCriticalSection();
	HMU_g_stMemoryStructure.m_eActualNormalMemoryBlock = E_ucHMUBinaryMemoryBlock;
	HMU_fn_vLeaveCriticalSection();
}
