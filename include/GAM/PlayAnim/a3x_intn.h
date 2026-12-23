#ifndef __A3X_INTN_H__
#define __A3X_INTN_H__

#include "MTH/MTH3D.h"

typedef struct tdstA3dGENERAL_ForTransitions_
{
	unsigned short uwPrevious;
	unsigned short uwNext;
	unsigned short uwPreviousFrame;
	unsigned short uwNextFrame;
	unsigned short uwNumberOfMorphData;
	unsigned short uwNoSpeed;
	float xNLParameter;
} tdstA3dGENERAL_ForTransitions;

#endif
