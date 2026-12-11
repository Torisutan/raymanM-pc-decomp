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

/* 0x00407B60 */
void Mmg_fn_vDeleteBlock (unsigned char ucBlockId, unsigned char ucModuleId, struct tdstBlockInfoPriv_ *p_stMyBlocksInfo)
{
    struct tdstBlockInfoPriv_ *p_stMyBlockInfo = p_stMyBlocksInfo+ucBlockId;

    (void)ucModuleId;

    CPA_FREE(p_stMyBlockInfo->p_cBeginBlock);
    p_stMyBlockInfo->p_cBeginBlock = C_p_cBlockNotValidKey;
}

/* 0x00407C50 */
void __cdecl fn_vDynFree(void *pUser, unsigned char ucChannel)
{
    Mmg_MEnterCriticalSection();
    CPA_FREE((uint8_t *)pUser - 4);
    Mmg_MLeaveCriticalSection();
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

/* 0x004081C0 */
void __cdecl Mmg_fn_vFirstInitMmgModule(unsigned char ucMaxNbChannel)
{
    unsigned char ucI;

    g_p_d_stCurrentModeInfo =
        (uint8_t *)CPA_MALLOC((unsigned long)ucMaxNbChannel * 8);

    g_stGeneralChannelInfo.d_stTabChannelInfo =
        (struct tdstChannelInfo_ *)CPA_MALLOC(ucMaxNbChannel * sizeof (struct tdstChannelInfo_ ));

    for (ucI = 0; ucI < C_ucNbOfMaxModule; ucI++) {
        g_a_p_stMmgModuleBlocksInfo[ucI] = NULL;
    }

    g_stGeneralChannelInfo.ucMAxNbChannel = ucMaxNbChannel;
    g_stGeneralChannelInfo.ucNbchannelUsed = 1;

    Mmg_MCreateCriticalSection();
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
