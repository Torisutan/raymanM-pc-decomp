#include "GAM.h"
#include <string.h>
#include "GAM/Specif/PC_WinMain.h"
#include "GAM/Actions/cineinfo.h"

#include "SPO.h"
#include "POS.h"

#include "MTH/MTH_flt.h"
#include "GLI/Camera.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GAM/Specif/PC_DrawLock.h"

#include "GAM/ToolCam.h"

#include "GAM/ZeMem.h"
#define CAM_p_pGameMallocInHLM(sz)   fnp_vGameMallocInHLM((unsigned int)(sz))

void CAM_fn_vLoadCameraConstants(void);

HIE_tdstSuperObject *__cdecl CAM_fn_hGetActiveCamera(long _lViewportNumber)
{
	tdxHandleToViewportManagement	hViewport;

	hViewport = CAM_fn_p_stGetViewPortManagement(_lViewportNumber);
	return (hViewport->hCamera);
}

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
