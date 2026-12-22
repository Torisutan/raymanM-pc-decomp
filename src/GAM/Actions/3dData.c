#include "GAM.h"
#include "GAM/PlayAnim.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Family.h"
#include "SAI/SAI.h"
#include "ERM/CpaError.h"
#include "RND/RND.h"

#ifdef ACP_PC_RETAIL_LAYOUT
typedef char GAM_PC_ct_3dData_lDrawMask[(offsetof(tdst3dData, lDrawMask) == 0xE8) ? 1 : -1];
typedef char GAM_PC_ct_3dData_xSHWHeight[(offsetof(tdst3dData, xSHWHeight) == 0x114) ? 1 : -1];
typedef char GAM_PC_ct_3dData_sizeof[(sizeof(tdst3dData) == 0x118) ? 1 : -1];
#endif
#include <string.h>
#include "TMP/Tmp_Ext.h"
#include "GAM/InitEnum.h"

#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "GAM/ZeMem.h"
#include "HIE/HieSpObj.h"

#define C3D_M_h3dData(p) ((MS_tdxHandleTo3dData)(p)->h_3dData)

#include "GAM/ChanList.h"
#include "GAM/PlayAnim/PlayAnim.h"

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
