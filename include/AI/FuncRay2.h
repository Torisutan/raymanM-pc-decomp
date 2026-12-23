#ifndef __FUNCRAY2_H__
#define __FUNCRAY2_H__

#include "MTH/MTH3D.h"

typedef struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn
{
	struct CINE_tdstCineActor_ * hFirstElementDyn;
	struct CINE_tdstCineActor_ * hLastElementDyn;
	long lNumberOfElementsDyn;
} LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn;

typedef struct CINE_tdstCine_
{
	struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn hActorList;
	struct CINE_tdstCine_ * hNextBrotherDyn;
	struct CINE_tdstCine_ * hPrevBrotherDyn;
	struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn * hFatherDyn;
	unsigned char bPlaying;
	long lGenerateEvent;
	char szName[255];
} CINE_tdstCine;

#endif
