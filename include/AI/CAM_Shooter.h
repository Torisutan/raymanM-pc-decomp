#ifndef __CAM_SHOOTER_H__
#define __CAM_SHOOTER_H__

#include "MTH/MTH3D.h"

typedef struct CAM_Shooter_CV_
{
	float xTheta_Init;
	float xDistMax_Init;
	float xTheta_Init_mario;
	float xDistMax_Init_mario;
	float xTheta_Init_Climb;
	float xDistMax_Init_Climb;
	float xTheta_Init_Swim;
	float xDistMax_Init_Swim;
	float xMouseFactorX;
	float xMouseFactorY;
	struct GLI_tdstMaterial_ * hVMTViewFinder_white;
	struct GLI_tdstMaterial_ * hVMTViewFinder_red;
	MTH3D_tdstVector vViewFinderWhiteIconUV1;
	MTH3D_tdstVector vViewFinderWhiteIconUV2;
	MTH3D_tdstVector vViewFinderRedIconUV1;
	MTH3D_tdstVector vViewFinderRedIconUV2;
	float xAngleRotationCollisionShift[4];
	long iMouseSensitivity;
} CAM_Shooter_CV;

#endif
