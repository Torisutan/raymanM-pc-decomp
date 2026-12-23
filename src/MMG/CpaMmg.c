#include "acp_base.h"
#ifdef WIN32
#include <windows.h>
#endif
#include <stdint.h>

#include "ERM/CpaError.h"

#define __DeclareGlobalVariableErrMmg_h__
#include "MMG/ErrMmg.h"
#undef __DeclareGlobalVariableErrMmg_h__

#define __DeclareGlobalVariableInCpaMmg_h__
#include "MMG/CpaMmg.h"
#undef __DeclareGlobalVariableInCpaMmg_h__

#include "MMG/PrivMmg.h"

#if !defined(U64) && !defined(NITRO)

#include <crtdbg.h>
#define CPA_MALLOC(size)	GlobalAlloc(GMEM_FIXED,size)
#define CPA_FREE(ptr)		GlobalFree(ptr)

#endif

void * fn_p_vDynAlloc			(unsigned long ulSize, unsigned char ucChannel);
void fn_vDynFree				(void *p_vMemBlock, unsigned char ucChannel);
void * fn_p_vDynRealloc			(void *p_vMemBlock, unsigned long ulSize, unsigned char ucChannel);
void * fn_p_vStaAlloc			(unsigned long ulSize, unsigned char ucChannel);
void fn_vStaFree				(void *p_vMemBlock, unsigned char ucChannel);
void * fn_p_vStaRealloc			(void *p_vMemBlock, unsigned long ulSize, unsigned char ucChannel);
void fn_vSortMallocInfoTable	(tdstMallocInfo * p_stMyMallocInfo, unsigned long ulSizeTable);

#include <string.h>
#include <stdint.h>

#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"
#include "MMG/PrivMmg.h"

#include "TMP/TmpMem.h"
unsigned char TMP_g_ucMemoryBlock;
CRITICAL_SECTION g_csMmg;

extern unsigned char Mmg_g_bAllocationError;

#include <string.h>
#include <stdint.h>

#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"
#include "MMG/PrivMmg.h"

#include <string.h>

#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"

/* 0x00407940 */
void Mmg_fn_vWriteOverflowCheckKey (char * p_cTarget){
		char * p_cScan;
		char * p_cSource;
		unsigned long ulOverflowCheckKey = C_ulOverflowCheckKey;

		for (p_cScan = p_cTarget, p_cSource = (char*) (&ulOverflowCheckKey);
				p_cScan < p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree);
				p_cScan++, p_cSource++){
			*p_cScan = *p_cSource;
		}
}

char Mmg_fn_b_cIsItEqualToOverflowCheckKey (char * p_cTarget){
		char * p_cScan;
		char * p_cSource;
		unsigned long ulOverflowCheckKey = C_ulOverflowCheckKey;

		for (p_cScan = p_cTarget, p_cSource = (char*) (&ulOverflowCheckKey);
				p_cScan < p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree);
				p_cScan++, p_cSource++){
			if (*p_cScan != *p_cSource) break;
		}
		return ((char) (p_cScan == p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree)));
}

#ifndef M_CheckPointer
#define M_CheckPointer(a)
#endif

/* 0x00408010 */
void Mmg_fn_vWhereIs (void * p_vPtr, unsigned short *p_uwModuleBlockId, void ** pp_vBeginAdr){
	unsigned char ucModuleId, ucBlockId;
    tdstBlockInfoPriv *a_stMyBlockInfo;

	*p_uwModuleBlockId = 0xFFFF;
	for (ucModuleId=0; (ucModuleId<g_ucErmNbOfModule) && (*p_uwModuleBlockId == 0xFFFF); ucModuleId++){
        a_stMyBlockInfo = g_a_p_stMmgModuleBlocksInfo[ucModuleId];
		if (a_stMyBlockInfo != NULL){
			for (ucBlockId=0; (ucBlockId<g_a_ucBlocksNbInModule[ucModuleId]) && (*p_uwModuleBlockId == 0xFFFF); ucBlockId++, a_stMyBlockInfo++){
				if ( (a_stMyBlockInfo != NULL) && (a_stMyBlockInfo->p_cBeginBlock != C_p_cBlockNotValidKey)){
					if ((p_vPtr >= (void *)a_stMyBlockInfo->p_cBeginBlock) && (p_vPtr <= (void *)a_stMyBlockInfo->p_cEndBlock)){
						*p_uwModuleBlockId = (unsigned short)((ucModuleId<<8) | ucBlockId);
						*pp_vBeginAdr = (void *)a_stMyBlockInfo->p_cBeginBlock;
					}
				}
			}
		}
	}
}

/* 0x004080B0 */
void *__cdecl Mmg_fn_p_vGiveTheBeginingAddress(unsigned short uwModuleBlockId)
{
	unsigned char ucModuleId = uwModuleBlockId>>8;
	unsigned char ucBlockId = uwModuleBlockId & 0xFF;

	return (((tdstBlockInfo *)g_a_p_stMmgModuleBlocksInfo[ucModuleId])[ucBlockId].p_cBeginBlock);
}

/* 0x004080E0 */
unsigned char __cdecl Mmg_fn_ucGiveChannelId(unsigned long ulThreadId,
                                             unsigned char ucGroupId)
{

    unsigned char    ucI = 1;
    unsigned char    bFound = 0;
    tdstChannelInfo *p_stChannelInfo = g_stGeneralChannelInfo.d_stTabChannelInfo + 1;

    Mmg_MEnterCriticalSection();

    while (ucI < g_stGeneralChannelInfo.ucNbchannelUsed &&
           !bFound &&
           p_stChannelInfo->ucGroupId == C_ucMmgDefaultGroup)
    {
        if ((p_stChannelInfo->ulThreadId == ulThreadId) &&
            (p_stChannelInfo->ucGroupId == ucGroupId)) {
            bFound = 0xFF;
        } else {
            ucI++;
            p_stChannelInfo++;
        }
    }

    if (!bFound) {
        p_stChannelInfo->ulThreadId = ulThreadId;
        p_stChannelInfo->ucGroupId  = ucGroupId;
        if (ucI == g_stGeneralChannelInfo.ucNbchannelUsed) {
            g_stGeneralChannelInfo.ucNbchannelUsed++;
        }
    }

    Mmg_MLeaveCriticalSection();
    return ucI;
}

/* 0x00408170 */
void __cdecl Mmg_fn_v_SetModeAlloc(unsigned char ucModuleId,
                              unsigned char ucNewMode,
                              unsigned char ucChannel)
{
    (g_d_stCurrentModeInfo[ucChannel]).ucMode = (ucNewMode);
    (g_d_stCurrentModeInfo[ucChannel]).ucModuleId = ucModuleId;
    if ((ucNewMode) != E_ucDynamic){
        (g_d_stCurrentModeInfo[ucChannel]).p_vTdstBlockInfoOrTdstDynInfo = (void *) (g_a_p_stMmgModuleBlocksInfo[ucModuleId]+ucNewMode);
    }
}

/* 0x004081C0 */
void __cdecl Mmg_fn_vFirstInitMmgModule(unsigned char ucMaxNbChannel)
{
    unsigned char ucI;

    g_d_stCurrentModeInfo = (struct tdstCurrentModeInfo_ *) CPA_MALLOC (ucMaxNbChannel * sizeof (struct tdstCurrentModeInfo_));

    g_stGeneralChannelInfo.d_stTabChannelInfo =
        (struct tdstChannelInfo_ *)CPA_MALLOC(ucMaxNbChannel * sizeof (struct tdstChannelInfo_ ));

    for (ucI = 0; ucI < C_ucNbOfMaxModule; ucI++) {
        g_a_p_stMmgModuleBlocksInfo[ucI] = NULL;
    }

    g_stGeneralChannelInfo.ucMAxNbChannel = ucMaxNbChannel;
    g_stGeneralChannelInfo.ucNbchannelUsed = 1;

    Mmg_MCreateCriticalSection();
}

void Mmg_fn_v_InitMmg(unsigned char ucModuleId, unsigned char ucMaxBlocksNb, unsigned long ulMaxNbDynamicMalloc)

{
	unsigned char ucI;
	tdstBlockInfoPriv *p_stMyBlockInfo;

		if (ucMaxBlocksNb > 0){
			g_a_p_stMmgModuleBlocksInfo[ucModuleId] = (tdstBlockInfoPriv *) CPA_MALLOC (sizeof (tdstBlockInfoPriv) * ucMaxBlocksNb);

			for (ucI=0, p_stMyBlockInfo = g_a_p_stMmgModuleBlocksInfo[ucModuleId];ucI<ucMaxBlocksNb; ucI++, p_stMyBlockInfo++){
				p_stMyBlockInfo->p_cBeginBlock = C_p_cBlockNotValidKey;
			}
			g_a_ucBlocksNbInModule[ucModuleId] = ucMaxBlocksNb;
		}
}

void Mmg_fn_vDisableAllocationError(void)
{
    Mmg_g_bAllocationError = 0;
}

void Mmg_fn_vEnableAllocationError(void)
{
    Mmg_g_bAllocationError = 1;
}
