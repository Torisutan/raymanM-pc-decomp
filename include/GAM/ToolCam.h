#ifndef RAYMAN2_GAM_TOOLCAM_H
#define RAYMAN2_GAM_TOOLCAM_H

#include "acp_base.h"
#include "SPO/HieHand.h"
#include "GAM/GAMLst.h"

#define CAM_Nb_Viewport	2

typedef struct tdstViewportManagement_
{
	HIE_tdxHandleToSuperObject	hCamera;
	HIE_tdxHandleToSuperObject	hTempCamera;
	struct GLI_tdstCamera_		*p_stCamera;
	ACP_tdxBool					bValid;
}tdstViewportManagement;

typedef struct tdstNodeCamera_
{
	HIE_tdxHandleToSuperObject	p_stSuperObjectCamera;
	LST2_M_DynamicElementDeclaration(tdxHandleToNodeCamera)
} tdstNodeCamera;

void __cdecl CAM_fn_vCameraManagement(void);

void __cdecl CAM_fn_vActualizeAViewport(long _lViewport);

void		CAM_fn_vAssignCameraToAViewport(long, HIE_tdxHandleToSuperObject);

#if !defined(PRESS_DEMO)
void		CAM_vDisplayInfo(void);
#endif

ACP_tdxBool __cdecl CAM_fn_bSuperObjectIsACamera(HIE_tdstSuperObject *hSuperObj);

void __cdecl CAM_fn_vInitCameras(void);

void		CAM_fn_vReInitCameras(void);

HIE_tdstSuperObject *__cdecl CAM_fn_hGetActiveCamera(long _lViewportNumber);

#endif
