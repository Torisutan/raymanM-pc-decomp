#ifndef GAM_SPECIF_PC_GAMSAVE_H
#define GAM_SPECIF_PC_GAMSAVE_H

char *__cdecl GAM_PC_fn_szFormatSaveSlotDate(long lSlotId);

unsigned char __cdecl GAM_PC_fn_bDeleteSaveSlot(unsigned int uSlot);

unsigned char __cdecl GAM_PC_fn_ucErasePrepSaveSlot(unsigned long ulSlotId);

unsigned long __cdecl GAM_PC_fn_ulEraseSaveSlotDir(long lSlotIndex);

#endif
