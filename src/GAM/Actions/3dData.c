#include "GAM/GAM_types.h"
#include "GAM/PlayAnim.h"
#include "ACP/ACP_types.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Family.h"
#include "SAI/SAI.h"
#include "ERM/CpaError.h"
#include "GAM/GAM_globals.h"
#include "RND/RND.h"
#include <string.h>
#include "TMP/Tmp_Ext.h"
#include "GAM/InitEnum.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"
#include "HIE/HieSpObj.h"

/* 0x00435D70 */
void __cdecl fn_v3dDataAlloc(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        M_GameFatalError(E_uwGameMiniStructObjectNull);

    if (p_stObject->h_3dData != NULL)
        M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

    p_stObject->h_3dData = fn_h_3dDataRealAlloc();
    fn_v3dDataInitValueSAI(p_stObject->h_3dData);
}

/* 0x004456E0 */
void __cdecl GAM_PC_fn_vCopyArrayOfElts20(tdstObjectsTablesList *p_stList)
{
    memcpy(p_stList->d_stObjectsTable, p_stList->d_stInitObjectsTable,
           (unsigned int)p_stList->wNumberOfElement * 20);
}

void fn_vFreeArrayOfElts3d(struct tdst3dData_* h_3dData)
{
    struct tdstElement3d_* p_stElts3d;

    p_stElts3d = h_3dData->stFrame3d.p_stArrayOfElts3d;
    if (p_stElts3d)
    {
        HMU_fn_vFree((void**)&p_stElts3d, 1);
    }
    h_3dData->stFrame3d.p_stArrayOfElts3d = NULL;
    h_3dData->wSizeOfArrayOfElts3d = 0;
}
