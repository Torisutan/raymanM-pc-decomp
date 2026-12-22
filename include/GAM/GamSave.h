#if !defined(__GAMSAVE_H__)
#define __GAMSAVE_H__

#if _MSC_VER >= 1000
#pragma once
#endif

#include "GAM/Header.h"
#include "acp_base.h"
#include "HDL/HDL.h"

#if defined(__cplusplus)
extern "C"
{
#endif

extern CPA_EXPORT unsigned char fn_bPlayerSaveGameAll(void);
extern CPA_EXPORT unsigned char fn_bLevelSaveGameAll(void);

extern CPA_EXPORT unsigned char fn_bPlayerSaveGameGeneral(char *_szFileName);

extern CPA_EXPORT unsigned char fn_bLevelSaveGameItSelf(char *_szFileName);

extern CPA_EXPORT unsigned char fn_bLoadPlayerSaveGameAfterLoadLevel(void);
extern CPA_EXPORT unsigned char fn_bLoadLevelSaveGameAfterLoadLevel(void);

extern CPA_EXPORT unsigned char fn_bDestroySavedGame(unsigned long _ulSlotId);
extern CPA_EXPORT ACP_tdxBool fn_bRenameSaveGameSlot(char *_szOldName, char *_szNewName);
extern CPA_EXPORT ACP_tdxBool fn_bSaveGameInSlot(unsigned long _ulSlotId);
extern CPA_EXPORT ACP_tdxBool fn_bLoadGameFromSlot(unsigned long _ulSlotId);
extern CPA_EXPORT ACP_tdxBool fn_bEraseGameInSlot(unsigned long _ulSlotId);
extern CPA_EXPORT ACP_tdxBool fn_bCopyGameInSlotFromSlot(unsigned long _ulDstSlotId, unsigned long _ulSrcSlotId);
extern CPA_EXPORT ACP_tdxBool fb_bAreSlotsCorrupted();
extern CPA_EXPORT ACP_tdxBool fn_b_RepairCorruptSlot();

extern CPA_EXPORT ACP_tdxBool fn_bIsSlotOccupied(unsigned long _ulSlotId);

extern unsigned char GAM_g_ucSaveGameBeforeChangeLevel;

extern void GAM_fn_vSaveHiddenSlot(unsigned char * p_ucDestSlot);
extern void GAM_fn_vLoadHiddenSlot( unsigned char *p_ucDemoSlot);

#if defined(__cplusplus)
}
#endif

char *__cdecl fn_szRecupSlotName(long lSlotId);

char *__cdecl fn_szRecupSlotName(long lSlotId);

#endif
