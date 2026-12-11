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

#endif
