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

void fn_vKillAllAlways()
{

	unsigned long				i;
	tdstEngineObject			*p_stEngineObject;
	HIE_tdxHandleToSuperObject	hSO;

	for (i=0;i<g_stAlways.ulMaxNumberOfAlways;i++)
	{
		hSO = HIE_fn_hGetElementFromSuperObjectTab(g_stAlways.d_stAlwaysSuperObject,i);
		if ( HIE_fn_SO_bIsSuperimposed( hSO ) )
    {
			HIE_fn_SO_vClearSuperimposedFlag( hSO );

		  fn_vSectInfoSetCurrentSector(
			  M_GetMSHandle(hSO,SectInfo),
			  fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode( MC_fn_hGetFirstMainCharNode()),SectInfo))
      );
		  fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hSO,SectInfo)),hSO);
    }

		p_stEngineObject=(tdstEngineObject *)HIE_fn_hGetSuperObjectObject( hSO );

		if (p_stEngineObject->h_StandardGame!=NULL)
			fn_vKillAlwaysByPersonalType(M_ObjectGetPersonalType(p_stEngineObject));
	}
}

/* 0x0043F150 */
void fn_vKillAllAlwaysInNonActiveSectors(void)
{
    struct tdstEngineObject_ *p_stAlwaysEngObj;
    HIE_tdxHandleToSuperObject *p_hGenerator, *p_hLastGenerator;
    HIE_tdxHandleToSuperObject  hAlwaysSuperObject;

    hAlwaysSuperObject = g_stAlways.d_stAlwaysSuperObject;
    p_hGenerator       = g_stAlways.d_hAlwaysGenerator;
    p_hLastGenerator   = p_hGenerator + g_stAlways.ulMaxNumberOfAlways;

    for (; p_hGenerator < p_hLastGenerator; hAlwaysSuperObject++, p_hGenerator++)
    {
        p_stAlwaysEngObj =
            (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(hAlwaysSuperObject);

        if (p_stAlwaysEngObj->h_StandardGame
            &&
            (
              (fn_eStandardGameGetInitFlagWhenOutOfZone(p_stAlwaysEngObj->h_StandardGame)
                   == OI_WhenGeneratorIsDesactivated
               && !M_ObjectIsActive(
                       (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(*p_hGenerator)))
              ||
              ((fn_ulStandardGameGetCustomBits(p_stAlwaysEngObj->h_StandardGame)
                    & GAM_C_CustBitDestroyWhenAnimEnded)
               && PLA_fn_bTestIfEndOfAction(hAlwaysSuperObject))
            ))
        {
            fn_vKillEngineObjectOrAlwaysByPointer(p_stAlwaysEngObj);
        }
        if (*p_hGenerator == NULL)
            hAlwaysSuperObject->hNextBrotherDyn = NULL;
    }
}
