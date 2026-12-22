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
