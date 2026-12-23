#ifndef __AGO_H
#define __AGO_H

#include "AGO/AGO_pub.h"
#include "MTH/MTH3D.h"

typedef struct AGO_Bitmap_
{
	float a_fCoords[4];
	unsigned long ulWidth;
	unsigned long ulHeight;
	long p_vBitmapSurface;
	unsigned char ucDestinationViewport;
} AGO_Bitmap;

typedef struct AGO_Part_
{
	unsigned long ulType;
	unsigned long AnimTime;
	MTH_tdxReal fCreationTime;
	MTH_tdxReal a3_fInitialPosition[4];
	MTH_tdxReal a3_fPosition[4];
	MTH_tdxReal a3_fDirection[4];
	MTH_tdxReal a3_fAdditionnalVector[4];
	void *AdditionnalMaterial;
	MTH_tdxReal fScale[2];
	MTH_tdxReal fAnimTimeScale;
	MTH_tdxReal a2_fScaleSpeed[2];
	MTH_tdxReal fShadeSpeed;
	union
	{	MTH_tdxReal f_ZLimit;
		MTH_tdxReal fTimeLimit;
	} LimitParam;
	void *VisualMaterial;
	MTH_tdxReal Transparency;
	unsigned long CreationFrame;
	void *pTempTexture;
	unsigned long Displayed;
	unsigned long Channel;
} AGO_Part;

#endif
