#include "ACP/ACP_types.h"
#include "DNM/DNM_types.h"
#include "POS/POS_types.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "MEC/MEC.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"
#include "MEC/MECDef.h"
#include "HIE/HieSpObj.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include <string.h>
#include "MEC/dnmdynam.h"
#include "MEC/mbase.h"

/* 0x0052CEE0 */
void DNM_fn_vChangeIdCard (DNM_tdstDynamics *_p_stDynamics,DNM_tdxHandleToMecIdentityCard _hNewIdCard)
{
    if (DNM_M_eBaseIdCardGetIdentity((DNM_tdstMecBaseIdCard*)(_hNewIdCard)) == DNM_eBase)
        DNM_fn_vInitDynamic (_p_stDynamics, _hNewIdCard);
    DNM_M_vDynamicsSetCurrentIdCard(_p_stDynamics,_hNewIdCard);
}

/* 0x0052CBB0 */
void __cdecl DNM_fn_vDynamicsInitDefault(DNM_tdstDynamics *_p_stDynamic)
{
    DNM_tdstReport *p_stReport = NULL;
    unsigned long   ulEndFlags = 0;

    memset(&g_stReport, 0, sizeof(DNM_tdstMecReport));

    _p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = 0;
    _p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags &= (DNM_C_CollisionReport|DNM_C_Always|0xF);
    ulEndFlags = _p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags;

    if (DNM_M_bDynamicsIsCollisionReport(_p_stDynamic))
    {
        p_stReport = DNM_M_p_stDynamicsGetReport(_p_stDynamic);
        DNM_p_stReportDefaultInit(p_stReport);
    }

    if (DNM_M_bDynamicsIsComplexSize(_p_stDynamic)) memset ( _p_stDynamic, 0, sizeof(DNM_tdstComplexDynamics) );
    else if (DNM_M_bDynamicsIsAdvancedSize(_p_stDynamic)) memset ( _p_stDynamic, 0, sizeof(DNM_tdstAdvancedDynamics) );
    else memset ( _p_stDynamic, 0, sizeof(DNM_tdstBaseDynamics) );

    _p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags = ulEndFlags;
    if (p_stReport)
        DNM_M_p_stDynamicsGetReport(_p_stDynamic) = p_stReport;

    DNM_M_vDynamicsSetInit(_p_stDynamic, TRUE);

    DNM_M_vDynamicsSetNbFrame(_p_stDynamic, 1);

    if (DNM_M_bDynamicsIsAdvancedSize(_p_stDynamic))
    {
        DNM_M_vDynamicsSetStreamFactor(_p_stDynamic, MTH_C_ONE);
    }

    if (DNM_M_bDynamicsIsComplexSize(_p_stDynamic))
    {

        DNM_M_vDynamicsSetPlatformSO(_p_stDynamic, (void *)0);
    }

    memset(&g_stReport, 0, sizeof(DNM_tdstMecReport));
}

void DNM_fn_vDynamicsCopyClone ( DNM_tdstDynamics *_p_stDst, DNM_tdstDynamics *_p_stSrc )
{
	DNM_tdstReport* p_stReport=NULL;

	if (DNM_M_bDynamicsIsCollisionReport(_p_stDst))
	{

		p_stReport = DNM_M_p_stDynamicsGetReport (_p_stDst);
	}

	if (DNM_M_bDynamicsIsComplexSize(_p_stSrc)) memcpy ( _p_stDst, _p_stSrc, sizeof(DNM_tdstComplexDynamics) );
	else if (DNM_M_bDynamicsIsAdvancedSize(_p_stSrc)) memcpy ( _p_stDst, _p_stSrc, sizeof(DNM_tdstAdvancedDynamics) );
	else memcpy ( _p_stDst, _p_stSrc, sizeof(DNM_tdstBaseDynamics) );

	if (p_stReport)
	{
		DNM_M_DynamicsSetReport ( _p_stDst, p_stReport );
		if (DNM_M_bDynamicsIsCollisionReport(_p_stSrc))
			memcpy ( p_stReport, DNM_M_p_stDynamicsGetReport(_p_stSrc), sizeof(DNM_tdstReport) );
	}
}
