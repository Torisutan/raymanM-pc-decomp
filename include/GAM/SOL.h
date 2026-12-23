#ifndef __SOL_H__
#define __SOL_H__

#include "MTH/MTH3D.h"

#include "POS/PosPubSt.h"

typedef enum tdeSOL_ObjType_ {
    eSOL_Error = 0,
    eSOL_SPO = 1,
    eSOL_Character = 2,
    eSOL_Waypoint = 3,
} tdeSOL_ObjType;

typedef enum tdeSOL_ObjPersistence_ {
    eSOL_UnknownPersistence = 0,
    eSOL_Persistent = 1,
    eSOL_NonPersistent = 2,
} tdeSOL_ObjPersistence;

typedef struct tdstSuperObjectLinks_
{
	struct HIE_tdstSuperObject_ * h_SPORef;
	MAT_tdstTransformation POS_SPO_Init;
	unsigned long ulNbLinkedObjects;
	unsigned long ulNbLinksAllocated;
	long LinkedObj;
	tdeSOL_ObjType * eTypeOfLinkedObj;
	struct MAT_tdstTransformation_ * POS_InitOfLinkedObj;
	tdeSOL_ObjPersistence * ePersistenceOfLinkedObj;
} tdstSuperObjectLinks;

#endif
