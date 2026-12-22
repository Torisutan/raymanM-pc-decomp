#pragma once

#include <stddef.h>
#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/ChanList.h"
#include "GAM/ObjsTbls.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "GAM/Actions/3dData.h"

#include "GAM/ia_dnm.h"

ACP_tdxBool __cdecl PLA_fn_bSetNewState(HIE_tdstSuperObject *p_stSuperObject,
                                        tdxHandleToState h_WantedState,
                                        ACP_tdxBool _bForce,
                                        ACP_tdxBool _bHandleSkippedEventsIfRelevant,
                                        ACP_tdxBool _bPcSkipTransition);

ACP_tdxBool __cdecl PLA_fn_bDoAnimPlayerForCharacter(HIE_tdstSuperObject *p_stSuperObject,
                                                     ACP_tdxBool bNoDisplay,
                                                     ACP_tdxBool _bHandleSkippedEventsIfRelevant);

void __cdecl PLA_fn_vComputeNextFrame(HIE_tdstSuperObject *p_stSuperObject);

void __cdecl PLA_fn_vInitAllChildInHeapNewAnim(HIE_tdstSuperObject *p_stSuperObject,
                                               tdstAnim3d *p_stCurrentAnim,
                                               unsigned short _uwFrameNumber);

void __cdecl PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(HIE_tdstSuperObject *_hSprObj);

void __cdecl PLA_fn_vRefreshGlobalMatrixUnderCharacter(HIE_tdstSuperObject *_hSprObj);

void __cdecl PLA_fn_vDoFrame(tdstAnim3d *p_stCurrentAnim, unsigned short uwCurrentFrame,
                             HIE_tdstSuperObject *p_stSuperObject);

void __cdecl PLA_fn_vInitMatrixHeap(void);
void __cdecl PLA_fn_vCreateMatrixHeap(void);
void __cdecl PLA_fn_vInitSupObjHeap(void);
void __cdecl PLA_fn_vCreateSupObjHeap(void);
void __cdecl PLA_fn_vInitHeaps(void);
void __cdecl PLA_fn_vCreateAndInitHeaps(void);

unsigned short __cdecl PLA_fn_uwGetNbFrameInCurrAnim(HIE_tdstSuperObject *p_stSuperObject);

void __cdecl PLA_fn_vDesInitAllChildOfCharacter(HIE_tdstSuperObject *p_stSuperObject,
                                                struct tdstEngineObject_ *p_stObject);

#ifdef __cplusplus
}
#endif
