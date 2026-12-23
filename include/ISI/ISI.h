#ifndef __ISI_H__
#define __ISI_H__

#include "MTH/MTH3D.h"

typedef struct ISI_tdstISILOD_
{
	short xNbVertexRLI;
	struct ISI_tdstColor_ * d_stVertexRLI;
	long d_fLightMapU;
} ISI_tdstISILOD;

typedef struct ISI_tdstISI_
{
	short xNbISILOD;
	struct ISI_tdstISILOD_ * d_stISILOD;
} ISI_tdstISI;

#endif
