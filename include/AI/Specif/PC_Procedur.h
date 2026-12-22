#ifndef AI_SPECIF_PC_PROCEDUR_H
#define AI_SPECIF_PC_PROCEDUR_H

#include "HIE/HieSpObj.h"
#include "AI/StrIntel.h"

tdstNodeInterpret *__cdecl AI_fn_p_stSetPcEngineFlags(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

tdstNodeInterpret *__cdecl AI_fn_p_stPcSetSoundGlobal(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);

void __cdecl MMG_PC_fn_vInstallTableDsgVars(struct AI_tdstMind_ *p_stMind);

void __cdecl MMG_PC_fn_vRunTamperCodeBlock(struct AI_tdstMind_ *p_stMind);

void __cdecl MMG_PC_fn_vFillTamperApiTable(unsigned long *_p_ulTable);

extern long AI_PAD_lCurYValue;

extern long AI_PAD_lCurXValue;

#endif
