#pragma once

#include "ACP/ACP_types.h"
#include "GAM/PlayAnim.h"
#include "SPO/HieHand.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MOR_C_SUSPENDED     2
#define MOR_C_LOCKED        3

#define MOR_C_MORPH_WAITATEND_ANIM 2

#define MOR_C_NbMorphTasks 0x32

typedef struct MOR_tdstMorphStruct_
{
    unsigned char        bInUse;
    unsigned char        _pad01[3];
    HIE_tdstSuperObject *hActorSuperObject;
    short                xStartIndexInObjectTable;
    short                xEndIndexInObjectTable;
    unsigned char        ucMorphType;
    unsigned char        _pad0d[3];
    long                 iNbMillisecond;
    long                 iStart;
    long                 iEnd;
    long                 iStep;
    long                 iCurrent;
    unsigned short       xChannelIndex;
    unsigned char        _pad26[2];
    void                *hOriginalPhysicalObject;
    void                *p_stMorphPO;
} MOR_tdstMorphStruct;

ACP_tdxIndex MOR_fn_xPrepareMorph (HIE_tdxHandleToSuperObject _hActorSuperObject ,
                                   ACP_tdxIndex _xStartIndexInObjectTable , ACP_tdxIndex _xEndIndexInObjectTable   ,
								   int _iNbMillisecond , int _iStart , int _iEnd ,
                                   unsigned char _ucMorphType , ACP_tdxIndex _xChannelIndex);

ACP_tdxIndex MOR_fn_xStopMorph    (HIE_tdxHandleToSuperObject _hActorSuperObject , unsigned short _xChannelNumber);

ACP_tdxIndex MOR_fn_xMorphing (HIE_tdxHandleToSuperObject _hActorSuperObject ,
                               ACP_tdxIndex _xStartIndexInObjectTable , ACP_tdxIndex _xEndIndexInObjectTable   ,
							   int _iRatio , ACP_tdxIndex _xChannelIndex);

void MOR_fn_vRemoveAllMorphedObjects (void);

ACP_tdxBool MOR_fn_bIsChannelMorphed (HIE_tdxHandleToSuperObject _hActorSuperObject , unsigned short _xChannelIndex);

void MOR_fn_vDoMorph(ACP_tdxIndex _xIndex);

void *__cdecl MOR_fn_hGetMorphedObject(short _xIndex);

void __cdecl GEO_fn_vMorphAddInMainLoop(void);

void __cdecl MOR_fn_vMorphTo(MOR_tdstMorphStruct *mp);

unsigned char __cdecl MOR_fn_bRemoveMorphedObjectFromHierarchy(
    HIE_tdstSuperObject *hSuperObject, void *p_stPhysicalObjectToRemove,
    void *p_stPhysicalObjectToPut);

void __cdecl MOR_fn_vCleanMorphTask(MOR_tdstMorphStruct *mp);

void *__cdecl MOR_fn_xCopyGeometricObjectForMorph(struct GEO_tdstGeometricObject_ *_pGeometricObjectToCopy);

void __cdecl MOR_fn_vDeleteGeometricObject(void *_ppGeometricObject);

struct PO_tdstPhysicalObject_;
void __cdecl MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_ *_pPhysicalObject);

void __cdecl MOR_PC_fn_vCleanAllMorphTasks(void);

#ifdef __cplusplus
}
#endif
