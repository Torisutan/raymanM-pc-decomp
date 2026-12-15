#include <windows.h>
#include <stdint.h>
#include "MMG/MMG_globals.h"
#include "MMG/MMG_module.h"
#include "MMG/MMG_alloc.h"
#include "ERM/CpaError.h"
#include "MMG/PrivMmg.h"
#include <crtdbg.h>
#include "MMG/ErrMmg.h"
#include <string.h>
#include <stdint.h>
#include "MMG/MMG_alloc.h"
#include "MMG/MMG_globals.h"
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"
#include "MMG/PrivMmg.h"
#include "TMP/TmpMem.h"
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"
#include "MMG/PrivMmg.h"
#include "MMG/MMG_pubaccess.h"
#include "MMG/MMG_alloc.h"
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"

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
void __cdecl Mmg_fn_v_SetModeAlloc(uint8_t ucModuleId,
                              uint8_t ucNewMode,
                              unsigned char ucChannel)
{
    (((tdstCurrentModeInfo *)g_p_d_stCurrentModeInfo)[ucChannel]).ucMode = ucNewMode;
    (((tdstCurrentModeInfo *)g_p_d_stCurrentModeInfo)[ucChannel]).ucModuleId = ucModuleId;
    if (ucNewMode != 0xff) {
        (((tdstCurrentModeInfo *)g_p_d_stCurrentModeInfo)[ucChannel]).p_vTdstBlockInfoOrTdstDynInfo =
            (void *)(g_a_p_stMmgModuleBlocksInfo[ucModuleId] + ucNewMode);
    }
}

#define MMG_POOL_GUARD_DWORD 0xe123456eu

/* 0x00407940 */
void __cdecl Mmg_fn_vWriteOverflowCheckKey(void *pDst)
{
    char *p_cTarget = (char *)pDst;
    char *p_cScan;
    char *p_cSource;
    unsigned long ulOverflowCheckKey = MMG_POOL_GUARD_DWORD;

    for (p_cScan = p_cTarget, p_cSource = (char *)(&ulOverflowCheckKey);
         p_cScan < p_cTarget + sizeof(uint32_t);
         p_cScan++, p_cSource++) {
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
