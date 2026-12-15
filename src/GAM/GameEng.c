#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "POS/POS_types.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "ERM/CpaError.h"
#include "SND/SND.h"
#include "MGT/MGT.h"
#include "GAM/PlayAnim.h"
#include "GAM/ChanList.h"
#include "GLI/Material.h"
#include "GLI/Texture.h"
#include "GLI/misc_trivial.h"
#include "GLI/watrplan.h"
#include "GLI/GLD.h"
#include "GLI/light.h"
#include "AGO/AGO.h"
#include "MOR/MOR.h"
#include "GAM/GAM_globals.h"
#include "SCT/SectExt.h"
#include "GAM/AlwAct.h"
#include "DNM/DNM_types.h"
#include "GEO/Culling.h"
#include "GAM/ToolCam.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/dnmcame.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/effect.h"
#include "GAM/Actions/MSPrtSrc.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/cineinfo.h"
#include "SHW/ShwFunct.h"
#include "GAM/GAM_pc.h"
#include "GLI/Object.h"
#include "GAM/ErrGame.h"
#include "SPO/HieExt.h"

/* 0x0043DF90 */
void __cdecl fn_vReputCharacterSuperObjectAtTheWorld(struct HIE_tdstSuperObject_ *h_SupObject)
{
    HIE_fn_vChangeFather(
        h_SupObject,
        gp_stDynamicWorld,
        fn_ucStandardGameGetPlatFormType(M_GetMSHandle(h_SupObject, StandardGame)));
}

/* 0x0043DFB0 */
void fn_vRecurseDestructChildLink(HIE_tdstSuperObject *_hSuperObjRoot)
{
    HIE_tdstSuperObject *hChild, *hNextChild, *hPlatformChild, *hPlatformNextChild;

    for (hChild = _hSuperObjRoot->hFirstElementDyn,
         hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild);
         hChild != (HIE_tdstSuperObject *)0;
         hChild = hNextChild,
         hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild))
    {
        if (hChild->ulTypeOfLinkedObject == 2  )
        {
            if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hChild, StandardGame)) == 0)
                break;

            for (hPlatformChild = hChild->hFirstElementDyn,
                 hPlatformNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hPlatformChild);
                 hPlatformChild != (HIE_tdstSuperObject *)0;
                 hPlatformChild = hPlatformNextChild,
                 hPlatformNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hPlatformChild))
            {
                if (hPlatformChild->ulTypeOfLinkedObject == 2  )
                    HIE_fn_vChangeFather(hPlatformChild, _hSuperObjRoot, 0  );
            }
        }
    }
}

/* 0x0043E160 */
void fn_vClearDynamicHierarchy(HIE_tdstSuperObject *_hSOCurrentSector)
{
    HIE_tdstSuperObject *hCharacter;
    HIE_tdstSuperObject *hNextCharacter;
    HIE_tdstSuperObject *hChildSector;
    SECT_tdxHandleOfElementLstActivityInteraction hActivityList;
    long                 i;
    char                 cCounter;

    for (hCharacter = gp_stDynamicWorld->hFirstElementDyn,
         hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter);
         hCharacter != (HIE_tdstSuperObject *)0;
         hCharacter = hNextCharacter,
         hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter))
    {
        if ((hCharacter->ulTypeOfLinkedObject == HIE_C_ulActor) &&
            !CAM_fn_bSuperObjectIsACamera(hCharacter))
        {
            HIE_fn_vIsolate(hCharacter);
            if (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hCharacter, StandardGame)) != 0)
            {
                HIE_fn_vSuperObjectAddHead(gp_stInactiveDynamicWorld, hCharacter);
            }
            else
            {
                HIE_fn_vSuperObjectAddTail(gp_stInactiveDynamicWorld, hCharacter);
            }
        }
    }

    if (_hSOCurrentSector)
    {
        cCounter = (char)GAM_g_ulEngineTrameNumber;

        ((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->cCounter = cCounter;

        for (i = LST2_M_StaticGetNumberOfElements(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->stListOfSectorsInActivityInteraction),
             hActivityList = LST2_M_StaticGetFirstElement(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->stListOfSectorsInActivityInteraction);
             i > 0;
             i--, hActivityList = LST2_M_StaticGetNextElement(hActivityList))
        {
            hChildSector = hActivityList->hPointerOfSectorSO;
            ((SECT_tdxHandleOfSectorObject)hChildSector->hLinkedObject.p_Void)->cCounter = cCounter;
        }
    }
}

/* 0x0043E2E0 */
void fn_vDesinitInactivePerso()
{
	HIE_tdxHandleToSuperObject hCharacter,hChild;

	for (hCharacter = gp_stInactiveDynamicWorld->hFirstElementDyn; hCharacter != NULL; hCharacter = hCharacter->hNextBrotherDyn)
	{
		if (M_ObjectIsActive((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter)))
		{
			if( fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hCharacter,StandardGame))!=0 )
			{
				for (hChild = hCharacter->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
				{
					if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
					{
						PLA_fn_vDesInitAllChildOfCharacter(hChild,(struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hChild));
						M_UnactivateObject((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hChild));
						SND_fn_vKillObjectSound2((long)hChild,GAM_g_lSoundObjectTypeAnim);
					}
				}
			}
			PLA_fn_vDesInitAllChildOfCharacter(hCharacter,(struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter));
			M_UnactivateObject((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter));
			SND_fn_vKillObjectSound2((long)hCharacter,GAM_g_lSoundObjectTypeAnim);
		}
	}
}

void fn_vDestructAllFatherSonLinks(void)
{
	HIE_tdxHandleToSuperObject hChild,hNextChild,hMainCharacter;
	long xI;

	hMainCharacter = MC_fn_hGetCharacterInMainCharacterNode( MC_fn_hGetFirstMainCharNode());
	HIE_M_ForEachMovingChildOf(hMainCharacter,hChild,hNextChild,xI)
	{
		if( HIE_fn_ulGetSuperObjectType(hChild)==HIE_C_ulActor )
		{
			HIE_fn_vChangeFather(hChild,gp_stDynamicWorld, fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hChild,StandardGame)));
		}
	}

	fn_vRecurseDestructChildLink(gp_stDynamicWorld);

	fn_vRecurseDestructChildLink(gp_stInactiveDynamicWorld);
}
