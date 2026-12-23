#ifndef RAYMAN2_GAM_MSSOUND_H
#define RAYMAN2_GAM_MSSOUND_H

#include "cpa_expt.h"
#include "SND/sndtype.h"

#if defined(D_MSSound_StructureDefine)
struct tdstMSSound_
{
    RollOffParam stRollOff;
    struct HIE_tdstSuperObject_ *hMechaCharacter;
};
#endif

typedef struct tdstMSSound_ * MS_tdxHandleToMSSound;

#include "GAM/InitEnum.h"
struct tdstEngineObject_;

extern CPA_EXPORT unsigned long fn_ulMSSoundSizeOf();
extern CPA_EXPORT void fn_vMSSoundAlloc(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT MS_tdxHandleToMSSound fn_h_MSSoundRealAlloc();
extern CPA_EXPORT void fn_vMSSoundFree(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT void fn_vMSSoundInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vMSSoundDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vMSSoundCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc);

extern CPA_EXPORT SndReal fn_xMSSoundGetSaturationDistance(MS_tdxHandleToMSSound h_MSSound);
extern CPA_EXPORT void fn_vMSSoundSetSaturationDistance(MS_tdxHandleToMSSound h_MSSound,SndReal _xSaturationDistance);
extern CPA_EXPORT SndReal fn_xMSSoundGetBackGroundDistance(MS_tdxHandleToMSSound h_MSSound);
extern CPA_EXPORT void fn_vMSSoundSetBackGroundDistance(MS_tdxHandleToMSSound h_MSSound,SndReal _xBackGroundDistance);
extern CPA_EXPORT void fn_vMSSoundSetMechaCharacter(MS_tdxHandleToMSSound h_MSSound, struct HIE_tdstSuperObject_ *hMechaCharacter);

struct _RollOffParam;
int __cdecl fn_bRetRollOffFactor(long _lObj, struct _RollOffParam *_p_stRolloff);

#endif
