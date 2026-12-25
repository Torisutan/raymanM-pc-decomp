#ifndef __GAM_CINE_H__
#define __GAM_CINE_H__

#include "AI/FuncRay2.h"
#include "POS.h"

struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn
{
    CINE_tdstCine *hFirstElementDyn;
    CINE_tdstCine *hLastElementDyn;
    long lNumberOfElementsDyn;
};

struct CINE_Manager_
{
    struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn hCineList;
    MAT_tdstTransformation gp_stFixedCameraMatrix;
    struct HIE_tdstSuperObject_ *gp_stSPOHandleCamera;
};

#endif
