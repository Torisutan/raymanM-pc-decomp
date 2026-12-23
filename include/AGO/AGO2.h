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

#endif
