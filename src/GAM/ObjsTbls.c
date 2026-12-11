#include <string.h>
#include "GAM/GAM_types.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PlayAnim.h"

/* 0x00445680 */
void __cdecl fn_vCopyObjectFromObjectTabletoAnother(tdxHandleToObjectsTablesList _hTargetTable,
                                                    tdxHandleToObjectsTablesList _hSourceTable,
                                                    unsigned short _uwTargetObject,
                                                    unsigned short _uwSourceObject)
{
    if (_hTargetTable == NULL || _hSourceTable == NULL) return;

    _hTargetTable->d_stObjectsTable[_uwTargetObject] = _hSourceTable->d_stObjectsTable[_uwSourceObject];
}
