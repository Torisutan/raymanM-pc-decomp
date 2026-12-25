#ifndef __U_MORPH_H__
#define __U_MORPH_H__

#ifdef  __cplusplus
extern "C" {
#endif

#undef CPA_EXPORT
#if defined(CPA_WANTS_IMPORT)
 #define CPA_EXPORT __declspec(dllimport)
#elif defined(CPA_WANTS_EXPORT)
 #define CPA_EXPORT __declspec(dllexport)
#else
 #define CPA_EXPORT
#endif

#define MORPH_C_MAX_GFX_LIST_SIZE (7500)

#include "PO/POHandl.h"
#include "PO/POStruc.h"

typedef struct MOR_stMorphStruct_
{
	ACP_tdxBool	bInUse;
	HIE_tdxHandleToSuperObject hActorSuperObject;
	ACP_tdxIndex               xStartIndexInObjectTable;
	ACP_tdxIndex               axEndIndexInObjectTable[10];
	unsigned char              ucMorphType;
	unsigned char              ucbMarkedForTermination;
	int                        iNbMillisecond;
	ACP_tdxIndex               xChannelIndex;
	unsigned char              ucNbTarget;
	MTH_tdxReal                axStart[10];
	MTH_tdxReal                axEnd[10];
	MTH_tdxReal                axCurrent[10];
	PO_tdxHandleToPhysicalObject pOriginalPhysicalObject;
	PO_tdxHandleToPhysicalObject pMorphedPhysicalObject;
} MOR_tdstMorphStruct;

typedef struct MOR_stMorphVector_
{
	ACP_tdxIndex               xVertexIndex;
	MTH3D_tdstVector           stDeformationVector;
} MOR_tdstMorphVector;

typedef struct MOR_stMorphObject_
{
	struct GEO_tdstGeometricObject_ *hBaseObject;
	unsigned long              ulNbVectors;
	MOR_tdstMorphVector       *d_stMorphVector;
} MOR_tdstMorphObject;

void MOR_fn_vSaveOriginalPoints(MOR_tdstMorphStruct* _p_stMP,PO_tdxHandleToPhysicalObject _pPhysicalObject);

void MOR_fn_vRestoreOriginalPoints(MOR_tdstMorphStruct* _p_stMP,PO_tdxHandleToPhysicalObject _pPhysicalObject);

void MOR_fn_vPrepareMorphingPO(MOR_tdstMorphStruct* _p_stMP,PO_tdstPhysicalObject * _pPhysicalObject);

void MOR_fn_vCleanSuspendedMorphTasks();

#ifdef  __cplusplus
}
#endif

#endif
