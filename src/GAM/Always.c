#include "GAM/Always.h"
#include "GAM/Macros.h"
#include "GAM/InitEnum.h"
#include "MMG/MMG_globals.h"
#include "GAM/PlayAnim.h"
#include "GAM/GAM_PC_session.h"
#include "GLI/GLI_types.h"
#include "ERM/CpaError.h"
#include <stddef.h>
#include "SPO/HieDef.h"
#include "GAM/Actions/3dData.h"
#include "AI/AI_types.h"
#include "GAM/Family.h"
#include "SND/SND.h"
#include "MGT/MGT.h"
#include "GAM/PlayAnim.h"
#include "GAM/ChanList.h"
#include "ERM/CpaError.h"
#include "GAM/GAM_globals.h"
#include "DNM/DNM_types.h"
#include "GAM/GAM_types.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/Actions/StdGame.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieExt.h"
#include "GAM/MSMag.h"
#include "GAM/Actions/SectInfo.h"
#include "SCT/SectExt.h"
#include "GAM/Always.h"

/* 0x0043EA10 */
void fn_vLastDesinitAlwaysStructure(void)
{
    fn_vKillAllAlways();

    if (g_stAlways.ulMaxNumberOfAlways)
    {
        g_stAlways.d_stAlwaysEngineObjectInit = NULL;
        g_stAlways.d_stAlwaysSuperObject      = NULL;
        g_stAlways.d_hAlwaysGenerator         = NULL;
    }
}

/* 0x0043EA90 */
void __cdecl fn_vInitAlwaysModel(enum tdeObjectTreeInit_ eObjIniType)
{
    unsigned long i;
    ALW_tdxHandleToModelList h_AlwaysModelChild;

    LST2_M_DynamicForEachElementOf(&(g_stAlways.ALW_h_LstAlwaysModel), h_AlwaysModelChild, i)
    {
        fn_vInitOneObject(h_AlwaysModelChild->p_stAlwaysObject, eObjIniType);
    }
}

/* 0x0043EAE0 */
unsigned char __cdecl fn_ucIsAnAlwaysModel(struct tdstEngineObject_ *p_stEngineObject)
{

	unsigned long				i;
	ALW_tdxHandleToModelList	h_AlwaysModelChild;

	if (M_ObjectGetPersonalType(p_stEngineObject) >= C_AlwaysObjectType)
		return TRUE;

	LST2_M_DynamicForEachElementOf(&(g_stAlways.ALW_h_LstAlwaysModel),h_AlwaysModelChild,i)
	{
		if (M_ObjectGetPersonalType(p_stEngineObject)==M_ObjectGetPersonalType(h_AlwaysModelChild->p_stAlwaysObject))
			return TRUE;
	}

	return( FALSE );
}

/* 0x0043EAC0 */
unsigned char __cdecl fn_ucIsAnAlwaysObject(struct tdstEngineObject_ *p_stEngineObject)
{

	return (unsigned char)(p_stEngineObject->h_StandardGame->ucMiscFlags & GAM_C_Always ? TRUE : FALSE);
}
