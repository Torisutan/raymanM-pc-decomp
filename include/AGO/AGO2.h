#ifndef __AGO2_H__
#define __AGO2_H__

#include "MTH/MTH3D.h"

typedef struct AGO_V4D_
{
	float xX;
	float xY;
	float xZ;
	float xW;
} AGO_V4D;

typedef struct AGO2_Part_
{
	unsigned long ulType;
	unsigned long ulBaseID;
	unsigned long Channel;
	long pMaterial1;
	long pMaterial2;
	void (*pDisplayFnct)(struct AGO2_Part_*);
	void (*pProcessFnct)(struct AGO2_Part_*);
	void (*pTransparencyFunction)(struct AGO2_Part_*);
	void (*pSizingFunction)(struct AGO2_Part_*);
	struct HIE_tdstSuperObject_ * pLauchingCharacter;
	unsigned long AnimTime;
	unsigned long InternalHasBeenDisplayed;
	float fAnimTimeScale;
	unsigned long AssociatedViewport;
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	float xTransparency;
	float xTransparencySpeed;
	float xSize[2];
	float xShrinkingSpeed;
	float xLimit;
	unsigned long hGroup;
	unsigned long GroupNumber;
	struct AGO_V4D_ LightColor;
	float xLightNear;
	float xLightFar;
	struct AGO_V4D_ Vector1;
	struct AGO_V4D_ Vector2;
	struct AGO_V4D_ Vector3;
	struct AGO_V4D_ Vector4;
} AGO2_Part;

typedef struct AGO2_Types_
{
	unsigned char (*pCreationFunction)(unsigned int, struct AGO2_Part_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, void*, void*, float, float, float, float, struct HIE_tdstSuperObject_*, unsigned int);
	void (*pStartDisplayFunction)(struct GLD_tdstViewportAttributes_*);
	void (*pDisplayFunction)(struct AGO2_Part_*);
	void (*pEndDisplayFunction)(struct GLD_tdstViewportAttributes_*);
	void (*pProcessFunction)(struct AGO2_Part_*);
	void (*pTransparencyFunction)(struct AGO2_Part_*);
	void (*pSizingFunction)(struct AGO2_Part_*);
} AGO2_Types;

typedef struct AGO2_MEM_FreeZone_
{
	long pStart;
	long pEnd;
	unsigned long Size;
} AGO2_MEM_FreeZone;

typedef struct AGO2_RainParticle_
{
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	float xTransparency;
	unsigned long Flags;
	unsigned long Pads[2];
} AGO2_RainParticle;

typedef struct AGO2_BalloonPart_
{
	MTH3D_tdstVector CenterPosition;
	MTH3D_tdstVector Points[4];
	MTH3D_tdstVector RotationAngles;
	MTH3D_tdstVector Direction;
	float VertexUVs[2][2];
	float fTransparency;
	float fTransparencySpeed;
	unsigned long HasBeenDisplayed;
	float f_GSpeed;
} AGO2_BalloonPart;

typedef struct AGO2_FlowParticle_
{
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	float xTransparency;
	unsigned long Flags;
	unsigned long Pads[2];
	struct AGO_V4D_ PreviousPosition;
} AGO2_FlowParticle;

typedef struct AGO2_LeavesParticle_
{
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	struct AGO_V4D_ StillPosition;
	struct AGO_V4D_ V1;
	struct AGO_V4D_ V2;
	struct AGO_V4D_ UsedV1;
	struct AGO_V4D_ UsedV2;
	struct AGO_V4D_ Parameters;
	float xTransparency;
	unsigned long Flags;
	float Pads[2];
} AGO2_LeavesParticle;

typedef struct AGO2_BeeParticle_
{
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	float xTransparency;
	unsigned long Flags;
	long Pads[2];
	struct AGO_V4D_ PreviousPosition;
	struct AGO_V4D_ Parameters;
} AGO2_BeeParticle;

#endif
