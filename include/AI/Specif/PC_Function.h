#ifndef AI_SPECIF_PC_FUNCTION_H
#define AI_SPECIF_PC_FUNCTION_H

#include "AI.h"

tdstNodeInterpret *__cdecl fn_p_stSaveCurrentResolution(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);

tdstNodeInterpret *__cdecl fn_p_stIsDisplayModeAvailable(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);

extern char AI_PC_szSlotScoreBuf[16];

extern char AI_PC_szSlotDateBuf[16];

extern char AI_PC_szSlotNameBuf[8];

extern unsigned long g_bReInitAllDynamicActors;

#endif
