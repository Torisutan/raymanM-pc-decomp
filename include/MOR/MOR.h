#pragma once

#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM/PlayAnim.h"
#include "SPO/HieHand.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MORPH_STOPATEND                 1
#define MORPH_WAITATEND					2
#define MORPH_ROLLBACKATEND				3
#define MORPH_WAITATEND_ANIM			4

#define MAX_MORPH_TASKS                50

#include "MOR/Specif/morph.h"

ACP_tdxIndex MOR_fn_xPrepareMorph (HIE_tdxHandleToSuperObject _hActorSuperObject ,
                                   ACP_tdxIndex _xStartIndexInObjectTable , ACP_tdxIndex *_axEndIndexInObjectTable ,
                                   unsigned char _ucNbTarget , int _iNbMillisecond , float *_axStart , float *_axEnd ,
                                   unsigned char _ucMorphType , ACP_tdxIndex _xChannelIndex);

ACP_tdxIndex MOR_fn_xStopMorph    (HIE_tdxHandleToSuperObject _hActorSuperObject , unsigned short _xChannelNumber);

ACP_tdxIndex MOR_fn_xMorphing (HIE_tdxHandleToSuperObject _hActorSuperObject ,
                               ACP_tdxIndex _xStartIndexInObjectTable , ACP_tdxIndex *_xEndIndexInObjectTable   ,
							   unsigned char _ucNbTargets, MTH_tdxReal *_xRatio , ACP_tdxIndex _xChannelIndex , unsigned char _ucMorphType);

void MOR_fn_vCleanMorph (MOR_tdstMorphStruct * _mp);

ACP_tdxIndex MOR_fn_xMorphing2 (HIE_tdxHandleToSuperObject _hActorSuperObject ,
                                ACP_tdxIndex _xStartIndexInObjectTable , ACP_tdxIndex *_xEndIndexInObjectTable ,
                                unsigned char _ucNbTargets , MTH_tdxReal *_xRatio , ACP_tdxIndex _xChannelIndex , unsigned char _ucMorphType);

void MOR_fn_vMorphTo (MOR_tdstMorphStruct * mp);
void MOR_fn_vMorphTo2 (MOR_tdstMorphStruct * mp);

void MOR_fn_vRemoveAllMorphedObjects (void);

ACP_tdxBool MOR_fn_bIsChannelMorphed (HIE_tdxHandleToSuperObject _hActorSuperObject , unsigned short _xChannelIndex);

void MOR_fn_vDoMorph(ACP_tdxIndex _xIndex);

PO_tdxHandleToPhysicalObject __cdecl MOR_fn_hGetMorphedObject(short _xIndex);

unsigned char __cdecl MOR_fn_bRemoveMorphedObjectFromHierarchy(
    HIE_tdstSuperObject *hSuperObject, void *p_stPhysicalObjectToRemove,
    void *p_stPhysicalObjectToPut);

ACP_tdxHandleOfObject __cdecl MOR_fn_xCopyGeometricObjectForMorph(struct GEO_tdstGeometricObject_ *_pGeometricObjectToCopy);

void __cdecl MOR_fn_vDeleteGeometricObject(ACP_tdxHandleOfObject *_ppGeometricObject);

struct PO_tdstPhysicalObject_;
void __cdecl MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_ *_pPhysicalObject);

#ifdef __cplusplus
}
#endif
