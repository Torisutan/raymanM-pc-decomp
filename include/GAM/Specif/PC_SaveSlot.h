#pragma once

long  __cdecl GAM_PC_fn_lGetSaveSlotId(long lSlotId);

int   __cdecl GAM_PC_fn_lEnsureDefaultSaveSlot(void);

char *__cdecl GAM_PC_fn_szFormatSaveSlotDate(long lSlotId);

#include "GAM/GamOpt.h"
#include "GAM/Specif/PC_GamOpt.h"
#include "GAM/GamSave.h"
#include "GAM/Specif/PC_GamSave.h"

unsigned char __cdecl GAM_PC_fn_bBuildSaveSlotPath(char *pszOut, long lSlotId);

long  __cdecl GAM_PC_fn_lCountSaveSlotDirs(char *pszPath);

unsigned char __cdecl GAM_PC_fn_ucGrowSaveSlotList(long lCount);

typedef struct GAM_tdstSaveSlot_ {
    long                       lSlotId;
    struct GAM_tdstSaveSlot_  *pNext;
    char                       szNameScore[0xB];
    char                       szScoreTail[0xD];
} GAM_tdstSaveSlot;

extern long              GAM_PC_g_lNbSaveSlots;
extern unsigned long     GAM_PC_g_ulSaveSlotCount2;
extern GAM_tdstSaveSlot *GAM_PC_g_p_stSaveSlotHead;

extern char *GAM_PC_g_a_szSlotDirName[4];

extern char GAM_g_szSlotNameWork[4];

int   __cdecl GAM_PC_fn_bDeleteDirectoryTree(char *pszDir);
