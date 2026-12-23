#include "SND/SND.h"
#include <stddef.h>
#include <string.h>
#include <math.h>

#include "COL/COL.h"
#include "COL/CollGO.h"
#include "GAM.h"
#include "GAM/ToolCam.h"
#include "GAM/ZdxStuff.h"
#include "GEO/GeoObj.h"
#include "ERM/CpaError.h"
#include "HIE/HieSpObj.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Collisio.h"

long COL_g_lMaxNumberOfCollisions = COL_C_xMaxNumberOfCollisions;

void fn_vNewTestStaticCollideFor2Characters(HIE_tdstSuperObject *hCharacter,
                                                   ACP_tdxHandleOfObject _hDynamicZdm,
                                                   HIE_tdstSuperObject *hStaticCharacter,
                                                   POS_tdstCompletePosition *p_stStartMatrix,
                                                   POS_tdstCompletePosition *p_stEndMatrix);

#define COL_PC_SO_Flag_NotPickable     0x00000001u
#define COL_PC_SO_Flag_NoTransform     0x00000004u
#define COL_PC_SO_Flag_ZoomScale       0x00000008u
#define COL_PC_SO_Flag_BoxBV           0x00000010u
#define COL_PC_SO_Flag_CheckChildren   0x00000200u
#define COL_PC_SO_Type_IPO_Any         0x00000060u
#define COL_PC_C_wStaticObject         0
#define COL_PC_C_wMobileObject         1

#include "PO/POProto.h"

#define PCS_MAIN
#include "PCS/PCS_Str.h"
#include "PCS/PCS_Hdl.h"
#include "PCS/PCS_Mcr.h"
#include "PCS/PCS_Prt.h"
#include "PCS/PCS_Fct.h"

#include "IPO/IPOFunct.h"

#include "PO/POStruc.h"

#include "SCT/SectExt.h"

#include "GAM/ZdxStuff.h"

#include "GAM/Always.h"

#define COL_PC_C_ucTypeZdm        1u
#define COL_M_hGetMechanicsMaterial(_hGameMat) \
    GMT_fn_hGetMechanicsMaterial((GMT_tdxHandleToGameMaterial)(_hGameMat))
extern COL_tdstCollisionCase *COL_g_stCollisionCaseReal;

ACP_tdxBool fn_bIsGeometricObjectValidForCollision(ACP_tdxHandleOfObject _hGeoObj)
{
    return (ACP_tdxBool)(GEO_xGetGeometricObjectNumberOfPoints(_hGeoObj) >= 1);
}

/* 0x00541640 */
void fn_vCollideStaticCharacterWithStaticPhysicals(
    HIE_tdstSuperObject      *_hDynamicCharacter,
    ACP_tdxHandleOfObject     _hDynamicGeoCol,
    HIE_tdstSuperObject      *_hModule,
    POS_tdstCompletePosition *p_stStartMatrix,
    POS_tdstCompletePosition *p_stEndMatrix)
{
	PCS_tdxHandleToPhysicalCollSet hStaticCollSet = PO_fn_hGetCollideSet ( ( PO_tdxHandleToPhysicalObject ) HIE_fn_hGetSuperObjectObject ( _hModule ) ) ;

    if (hStaticCollSet)
    {
		GEO_tdstGeometricObject * p_stStaticGeoColl = PCS_fn_hGetGeoObjOfPhysicalCollSet ( C_ucTypeZdr , hStaticCollSet ) ;

        if (p_stStaticGeoColl)
        {
            COL_fn_vCollideStaticGeomObj1WithStaticGeomObj2(
                _hDynamicGeoCol, p_stStartMatrix, p_stEndMatrix, p_stStaticGeoColl,
                HIE_fn_hGetSuperObjectGlobalMatrix(_hModule),
                (void *)_hModule, COL_PC_C_wMobileObject,
                (ACP_tdxBool)HIE_fn_SO_bHasNoTransformationMatrix(_hModule),
                (ACP_tdxBool)HIE_fn_SO_bHasZoomInsteadOfScale(_hDynamicCharacter));
        }
    }
}

#define COL_PC_C_ulCustomBit_Projectile  0x00000008u

#define COL_PC_HIE_C_ulPO                0x00000008u
#define COL_PC_HIE_C_Flag_ulHidden       0x00000002u
