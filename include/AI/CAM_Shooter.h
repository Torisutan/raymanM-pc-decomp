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

typedef struct CAM_Shooter_
{
	long aiExternDsgVarInt[5];
	long axExternDsgVarFloat[5];
	long apExternDsgVarPerso[5];
	long abExternDsgVarBoolean[5];
	long avExternDsgVarVector[5];
	struct HIE_tdstSuperObject_ * pCamera;
	struct HIE_tdstSuperObject_ * pTargetActor;
	struct HIE_tdstSuperObject_ * pTargetSkin;
	struct HIE_tdstSuperObject_ * pMultiControl;
	struct HIE_tdstSuperObject_ * apMainActors[4];
	struct HIE_tdstSuperObject_ * apSkins[4];
	short iNumberOfMainActors;
	struct GLD_tdstViewportAttributes_ * p_stViewport;
	struct tdstCineinfo_ * hCineInfo;
	struct HIE_tdstSuperObject_ * pLockedActor;
	MTH3D_tdstVector* pTargetActor_position;
	MTH3D_tdstVector* pTargetActor_speed;
	MTH3D_tdstVector vStartProjectilePosition;
	MTH3D_tdstVector vViewFinderPosition;
	MTH3D_tdstVector v2DViewFinderPosition;
	MTH3D_tdstVector vRefAxis;
	MTH3D_tdstVector vDirection;
	MTH3D_tdstVector vNormalCollision;
	MTH3D_tdstVector vCollisionPoint;
	MTH3D_tdstVector vCheckCollisionShift;
	MTH3D_tdstVector vCheckCollisionShift1;
	MTH3D_tdstVector vCollisionPointWall;
	MTH3D_tdstVector vRayCastCeiling;
	MTH3D_tdstVector vNormalCollisionWall;
	MTH3D_tdstVector vTheoreticalPosition;
	MTH3D_tdstVector vOldPosition;
	MTH3D_tdstVector vProposedSpeed;
	MTH3D_tdstVector vActualSpeed;
	MTH3D_tdstVector vCollisionDirectionV;
	MTH3D_tdstVector vCollisionDirectionH;
	MTH3D_tdstVector vRayCastOrigin;
	MTH3D_tdstVector vRayCastDirection;
	MTH3D_tdstVector vCameraSighting;
	MTH3D_tdstVector vOldSighting;
	MTH3D_tdstVector* vCameraPosition;
	long iIndexSector;
	float xTheta_Default;
	float xTheta_Min;
	float xTheta_Max;
	float xTheta_Current;
	float xTheta_User;
	float xDeltaTheta_User;
	float xTheta_Imposed;
	float xAlpha_User;
	float xDistMax_Default;
	float xDistMax;
	float xOldDistMax;
	float xTargetAngle;
	float xShift;
	float xAlphaLock;
	float xThetaLock;
	float xStartAlignAngle;
	struct tdstComport_ * pMAComport_Climb;
	struct tdstComport_ * pMAComport_Fall;
	struct tdstComport_ * pMAComport_Reborn;
	struct tdstComport_ * pMAComport_Heli;
	struct tdstComport_ * pMAComport_Hang;
	struct tdstComport_ * pMAComport_Wait;
	struct tdstComport_ * pMAComport_Victory;
	struct tdstComport_ * pMAComport_Run;
	long bWasClimbing;
	long bMouseDriven;
	long bIsDigitalInput;
	long bAlignCamera;
	long bStartAlignCamera;
	long bAutoAlign;
	long bCollision;
	long bCollisionAlign;
	long bSideCollision;
	long bVerticalCollision;
	long bObstacleCollision;
	long bIsJumpFalling;
	long bFastAlign;
	long bLowCeiling;
	long bIsBot;
	long bRaiseCamera;
	long bAutoAim;
	float xFastAlign_StartDistance;
	unsigned long ulDelayTime;
	unsigned long ulAlignDelayTime;
	unsigned long ulZeroPadStartTime;
	unsigned long iTime;
	unsigned long iTimeToRaiseCamera;
	unsigned long iViewFinderIconId;
	long iViewportIndex;
	unsigned char iMode;
	MTH3D_tdstVector vCeilingCollisionPoint;
	__int64 iOldInputAxisZ;
	unsigned long m_ulOldButtons;
	unsigned long m_ulJustPressedButtons;
	__int64 llUnknown2A0;

	struct GMT_tdstGameMaterial_ * hWaterGMT;
	float xViewFinderWidth_2;
	float xViewFinderHeight_2;
} CAM_Shooter;

#endif
