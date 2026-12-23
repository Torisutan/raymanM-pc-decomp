#include <string.h>
#include <stdlib.h>
#include "COL/CollGO.h"
#include "PO/POProto.h"
#include "MOR/MOR.h"
#include "SPO.h"
#include "GEO.h"
#include "GEO/GeoObj.h"
#include "MTH/MTH3D.h"
#include "TMP/Tmp_Ext.h"
#include "GAM.h"
#include "GAM/ChanList.h"

MOR_tdstMorphStruct MorphList[MAX_MORPH_TASKS];

int MaxMorphTask = -1;

#include "PO/POStruc.h"
#include "GLI/VisuS_st.h"

#include "GLI/VisuSet.h"

#include "GAM/PlayAnim.h"

#include "GLI/VisuSet.h"

void MOR_fn_vCleanMorph (MOR_tdstMorphStruct * mp)
{
	if( mp -> bInUse == FALSE)
	{
		return;
	}

	memset(mp , 0 , sizeof (MOR_tdstMorphStruct));

	mp -> bInUse = FALSE;
}

/* 0x0053AB00 */
void  fn_vLastDeinitMorphTaskList()
{
	ACP_tdxIndex i;
	for(i=0 ; i<=MaxMorphTask ; i++)
	{

		if(MorphList[i] . bInUse != FALSE )
		{
			MOR_fn_vCleanMorph (MorphList + i);
		}
	}
}

ACP_tdxBool MOR_fn_bIsChannelMorphed (HIE_tdxHandleToSuperObject _hActorSuperObject , unsigned short _xChannelIndex)
{
    short i;
    MOR_tdstMorphStruct *mp;
    int bEveryTargetIsFinishedMorphing;
    unsigned char j;

    for (i = 0; i <= MaxMorphTask; i++)
    {
        mp = MorphList + i;
        if (mp->bInUse && mp->hActorSuperObject == _hActorSuperObject && mp->xChannelIndex == (short)_xChannelIndex)
        {
            bEveryTargetIsFinishedMorphing = 1;
            for (j = 0; j < mp->ucNbTarget && bEveryTargetIsFinishedMorphing; j++)
            {
                if ((mp->axEnd[j] - mp->axCurrent[j]) * (mp->axEnd[j] - mp->axStart[j]) > 0.0f)
                    bEveryTargetIsFinishedMorphing = 0;
            }
            if (mp->ucMorphType == 3 || !bEveryTargetIsFinishedMorphing)
                return 1;
            return 0;
        }
    }
    return 0;
}

void MOR_fn_vRemoveAllMorphedObjects(void)
{
    short i;
    MOR_tdstMorphStruct *mp;

    for (i = 0; (int)i <= MaxMorphTask; i++) {
        mp = MorphList + i;
        if (mp->bInUse != 0) {
            MOR_fn_bRemoveMorphedObjectFromHierarchy(mp->hActorSuperObject, mp->pMorphedPhysicalObject, mp->pOriginalPhysicalObject);
            if (mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_StandardGame) {
                fn_vRemoveChannelFromMorphList(
                    ((MS_tdxHandleTo3dData)mp->hActorSuperObject->hLinkedObject.p_stCharacter->h_3dData)->hMorphChannelList,
                    (unsigned short)mp->xChannelIndex);
            }
            MOR_fn_vDeletePhysicalObject(mp->pMorphedPhysicalObject);
            MOR_fn_vCleanMorph(mp);
        }
    }
    MaxMorphTask = -1;
}

/* 0x0053ACA0 */
unsigned char __cdecl MOR_fn_bRemoveMorphedObjectFromHierarchy(
    HIE_tdstSuperObject *hSuperObject, PO_tdstPhysicalObject *p_stPhysicalObjectToRemove,
    PO_tdstPhysicalObject *p_stPhysicalObjectToPut)
{
    HIE_tdxHandleToSuperObject hChildSuperObject;
    ACP_tdxIndex i;

    if (HIE_fn_hGetSuperObjectObject(hSuperObject) == p_stPhysicalObjectToRemove)
    {
        HIE_fn_vSetSuperObjectObjectAndType(hSuperObject, p_stPhysicalObjectToPut, HIE_C_ulPO);
        return TRUE;
    }

    HIE_M_ForEachChildOf(hSuperObject, hChildSuperObject, i)
    {
        if (MOR_fn_bRemoveMorphedObjectFromHierarchy(hChildSuperObject,
                p_stPhysicalObjectToRemove, p_stPhysicalObjectToPut))
            return TRUE;
    }

    return FALSE;
}

extern void FUN_0053a3c0(MOR_tdstMorphStruct *mp);
void MOR_fn_vDoMorph(ACP_tdxIndex _xIndex)
{
    FUN_0053a3c0(&MorphList[_xIndex]);
}

extern void FUN_0053a740(MOR_tdstMorphStruct *mp);
void FUN_0053AD50(ACP_tdxIndex _xIndex)
{
    FUN_0053a740(&MorphList[_xIndex]);
}

/* 0x0053B2D0 */
void __cdecl MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_ *_pPhysicalObject)
{
    short i;

    for (i = 0; i < _pPhysicalObject->_hVisualSet->xNbLodDefinitions; i++)
        MOR_fn_vDeleteGeometricObject(&_pPhysicalObject->_hVisualSet->d_p_stLodDefinitions[i]);

    TMP_M_Free(_pPhysicalObject->_hVisualSet->d_xThresholdsTable);

    TMP_M_Free(_pPhysicalObject->_hVisualSet->d_p_stLodDefinitions);
    TMP_M_Free(_pPhysicalObject->_hVisualSet);
    TMP_M_Free(_pPhysicalObject);
}
