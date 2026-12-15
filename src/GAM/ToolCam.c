#include "GAM/GAM_types.h"
#include <string.h>
#include "GAM/GAM_pc.h"
#include "GAM/cineinfo.h"
#include "HIE/HIE_types.h"
#include "POS/POS_types.h"
#include "MTH/MTH_flt.h"
#include "GLI/Camera.h"
#include "GLI/Init_Gli_helpers.h"
#include "GAM/GAM_globals.h"
#include "GAM/GAM_PC_DrawLock.h"
#include "GAM/ToolCam.h"

/* 0x00437710 */
void __cdecl CAM_fn_vAssignCameraToAViewport(long _lViewportNumber, void *_hCamera)
{
	tdxHandleToViewportManagement	hViewport;

	hViewport = CAM_fn_p_stGetViewPortManagement(_lViewportNumber);
	hViewport->hCamera = _hCamera;
	hViewport->bValid = TRUE;
}

/* 0x004377E0 */
ACP_tdxBool __cdecl CAM_fn_bSuperObjectIsACamera(HIE_tdstSuperObject *hSuperObj)
{
    if (hSuperObj->ulTypeOfLinkedObject != HIE_C_ulActor)
        return FALSE;

    if ((struct tdstCineinfo_ *)M_GetMSHandle(hSuperObj,Cineinfo) != NULL)
        return TRUE;
    return FALSE;
}
