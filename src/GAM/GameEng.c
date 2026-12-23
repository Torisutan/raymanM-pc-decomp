#include "GAM.h"
#include "SPO/HieExt.h"
#include "GAM/Actions/StdGame.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "ERM/CpaError.h"
#include "SND/SND.h"
#include "MGT/MGT.h"
#include "GAM/PlayAnim.h"
#include "GAM/ChanList.h"
#include "GLI/Material.h"
#include "GLI/Texture.h"
#include "GLI.h"
#include "GLI/send.h"
#include "GLI/Specif/PC_DevVpt.h"
#include "GLI/watrplan.h"
#include "GLI/GLD.h"
#include "GEO/Culling.h"
#include "GLI/light.h"
#include "AGO/AGO.h"
#include "MOR/MOR.h"
#include "GAM/Micros.h"
#include "SCT/SectExt.h"
#include "GAM/AlwAct.h"
#include "MEC.h"
#include "GAM/ToolCam.h"
#include "GAM/ZdxStuff.h"
#include "PRF.h"

#include "GAM/STRUCTUR/Engmode.h"

#include "MEC/dnmcame.h"

#include "GAM/PlayAnim/PlayAnim.h"

#include "GAM/effect.h"
#include "GAM/Actions/MSPrtSrc.h"

#include "GAM/Actions/SectInfo.h"

#include "GAM/Actions/cineinfo.h"

char gc_EraseBackground=1;
#include <windows.h>
#include "GAM/Specif/PC_DrawLock.h"

#include "SHW/ShwFunct.h"

#include "GAM/Specif/PC_WinMain.h"

#include "GLI/Object.h"

#include "GAM/ErrGame.h"

#include "GAM/Macros.h"

#include "GAM/DspFix.h"
#include "GLI/Specif/PC_UDraw.h"

GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);

void fn_vUpdateDynamicHierarchy(void);

void __cdecl GEO_fn_vMorphAddInMainLoop(void);

extern ACP_tdxBool g_bInGameMenu;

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

/* 0x0043E0A0 */
long GAM_fn_lGetNbPersoActivableInSector(HIE_tdstSuperObject *hSector)
{
	long lNbPerso=0;
	SECT_tdxHandleOfElementLstCharacter hCharacterList;
	int i;

	SECT_M_ForEachCharListInSector(hSector,hCharacterList,i) {
		if( M_ObjectIsActivable((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(SECT_GetCharacterInList(hCharacterList))) )
			lNbPerso++;
	}

	return lNbPerso;
}

/* 0x0043E120 */
unsigned char __cdecl GAM_fn_bIsCharacterActive(HIE_tdstSuperObject *hSuperObj)
{
    return (unsigned char)
           ( ((HIE_fn_hGetSuperObjectFather(hSuperObj)==gp_stDynamicWorld) ||
              (HIE_fn_hGetSuperObjectFather(HIE_fn_hGetSuperObjectFather(hSuperObj))==gp_stDynamicWorld))
             && (fn_bf1StandardGameGetIsActive(M_GetEngineObject(hSuperObj)->h_StandardGame)==1)
           );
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
        if (( HIE_fn_ulGetSuperObjectType(hCharacter)==HIE_C_ulActor ) &&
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
        cCounter = (char)g_stEngineStructure.stEngineTimer.ulTrameNumber;

        ((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->cCounter = cCounter;

        for (i = LST2_M_StaticGetNumberOfElements(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->stListOfSectorsInActivityInteraction),
             hActivityList = LST2_M_StaticGetFirstElement(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSOCurrentSector))->stListOfSectorsInActivityInteraction);
             i > 0;
             i--, hActivityList = LST2_M_StaticGetNextElement(hActivityList))
        {
            hChildSector = SECT_GetSectorInActivityList(hActivityList);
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
					if (HIE_fn_ulGetSuperObjectType(hChild) == HIE_C_ulActor)
					{
						PLA_fn_vDesInitAllChildOfCharacter(hChild,(struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hChild));
						M_UnactivateObject((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hChild));
						SND_fn_vKillObjectSound2((long)hChild,g_lSoundObjectTypeAnim);
					}
				}
			}
			PLA_fn_vDesInitAllChildOfCharacter(hCharacter,(struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter));
			M_UnactivateObject((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter));
			SND_fn_vKillObjectSound2((long)hCharacter,g_lSoundObjectTypeAnim);
		}
	}
}

void __cdecl fn_vSendBackGroundColor(HIE_tdstSuperObject *_hSprObjSector)
{
	ACP_tdxIndex							xI;
	SECT_tdxHandleOfSectorObject			hSectorObject;
	SECT_tdxHandleOfElementLstStaticLights	hStaticLightsElement;

	hSectorObject=(SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

	LST2_M_StaticForEachElementOf
		(
		&(hSectorObject->stListOfStaticLights),
		hStaticLightsElement,
		xI
		)
	{
		if ((ACP_tdxIndex)GLI_lGetLightType(hStaticLightsElement->hStaticLights) == GLI_C_lFogLight)
		{
			struct GEO_tdstColor_	stColor;
			GLI_xGetLightBackgroundColor(hStaticLightsElement->hStaticLights, &stColor);
			GLD_bSetBackgroundColorForDevice(
				fn_hGetGLDDevice(0),
				RGB(
				(char)(MTH_M_xRealToLong(MTH_M_xMul(stColor.xR, MTH_M_xLongToReal(255)))),
				(char)(MTH_M_xRealToLong(MTH_M_xMul(stColor.xG, MTH_M_xLongToReal(255)))),
				(char)(MTH_M_xRealToLong(MTH_M_xMul(stColor.xB, MTH_M_xLongToReal(255))))));
			break;
		}
	}
}
