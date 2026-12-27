#include "SPO/HieExt.h"
#include <malloc.h>
#include "GLI/light.h"
#include "GLI/Specif/PC_Light.h"
#include "GEO/Culling.h"
#include "GEO/GeoBdVol.h"
#include "MTH/MTH3D.h"
#include "GAM.h"
#include "GAM/Actions/StdGame.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieDraw.h"
#include "GLI/Object.h"
#include "SPO/HieMtStk.h"

#define GEO_C_lCullingOut_PC 0x00

extern void GLI_vSetModifierIntensity(long _lMulIntensity, long _lAddIntensity);
extern MTH3D_tdstVector *COL_fn_pGetMinPointOfParallelBox(void *_hBox);
extern MTH3D_tdstVector *COL_fn_pGetMaxPointOfParallelBox(void *_hBox);

static BOOL bNotCreateDefaultMaterial = TRUE;

extern HIE_tdstSuperObject* SECT_g_hActiveSectorList_Tail;
extern HIE_tdstSuperObject* SECT_g_hActiveSectorList_Head;
extern unsigned short SECT_g_uwActiveSectorList_NumberOfElements;

#define SCT_PC_C_xBorderEpsilon 0.01f

#include "GLI/light.h"
#include "GEO/Culling.h"
#include "SHW/ShwFunct.h"

#include "GLI/GLI_Defn.h"

extern ACP_tdxBool g_bInGameMenu;

/* 0x0053DD10 */
void SECT_fn_vAddSectorInList(HIE_tdstSuperObject* _hSectorSO)
{
    SECT_tdstSector* hSector = _hSectorSO->hLinkedObject.p_stSector;

    if (!hSector->ucInList)
    {

        if (SECT_g_hActiveSectorList_Tail)
        {

            SECT_g_hActiveSectorList_Tail->hLinkedObject.p_stSector->h_NextSectorInList = _hSectorSO;
            hSector->h_PreviousSectorInList = SECT_g_hActiveSectorList_Tail;

            SECT_g_hActiveSectorList_Tail = _hSectorSO;
        }
        else
        {
            SECT_g_hActiveSectorList_Head = SECT_g_hActiveSectorList_Tail = _hSectorSO;
            hSector->h_PreviousSectorInList = NULL;
        }

        hSector->h_NextSectorInList = NULL;
        hSector->ucInList = 1;
        SECT_g_uwActiveSectorList_NumberOfElements++;
    }
}

long DAT_005BC500 = 1;

void FUN_0053DE90(void)
{
    DAT_005BC500 = 1;
}

extern void FUN_00402EA0();

void SECT_fn_vSendDynamicLightsOfASector(struct GLD_tdstViewportAttributes_ *_p_stVpt, SECT_tdxHandleOfSectorObject _hSectorObject, long _lCullingResult)
{
    SECT_tdxHandleOfElementLstDNMLights hElement;
    SECT_tdxHandleOfElementLstDNMLights hPrev = NULL;
    unsigned char ucLighted;

    for (hElement = _hSectorObject->stListOfDNMLights.hFirstElementDyn; hElement && hElement != hPrev; hPrev = hElement, hElement = hElement->hNextBrotherDyn)
    {
        ucLighted = GLI_ucGetObjectLighted(hElement->hDNMLights);
        if (ucLighted & 2)
            GLI_vAddLightToViewport(_p_stVpt, hElement->hDNMLights);
        if (ucLighted & 4)
            FUN_00402EA0(hElement->hDNMLights);
    }
}

/* 0x0053DF00 */
void SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(
	struct GLD_tdstViewportAttributes_ *_p_stVpt,
	HIE_tdstSuperObject *_hSprObjSector)
{
	SECT_tdxHandleOfSectorObject					hSectorObject;
	SECT_tdxHandleOfElementLstGraphicInteraction	hGraphicInteractionChild;
	ACP_tdxIndex									xI;

	hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

	SECT_fn_vSendDynamicLightsOfASector(_p_stVpt, hSectorObject, GEO_C_lCullingOut);

	LST2_M_StaticForEachElementOf(&hSectorObject->stListOfSectorsInGraphicInteraction, hGraphicInteractionChild, xI)
	{
		SECT_fn_vSendDynamicLightsOfASector(_p_stVpt,
			(SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(hGraphicInteractionChild->hPointerOfSectorSO),
			GEO_C_lCullingOut);
	}
}

short SECT_fn_xSendStaticLightsToViewportForChar(struct GLD_tdstViewportAttributes_ *_p_stVpt, HIE_tdstSuperObject *_hSprObjSector)
{
    short xNotAdd = 0;
    SECT_tdxHandleOfSectorObject hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    SECT_tdxHandleOfElementLstStaticLights hStaticLightsElement;
    struct GLI_tdstLight_ *hStaticLight;
    unsigned char ucLighted;
    ACP_tdxIndex xI;

    LST2_M_StaticForEachElementOf(&hSectorObject->stListOfStaticLights, hStaticLightsElement, xI)
    {
        hStaticLight = hStaticLightsElement->hStaticLights;
        ucLighted = GLI_ucGetObjectLighted(hStaticLight);
        if (ucLighted & 2)
        {
            GLI_vAddLightToViewport(_p_stVpt, hStaticLight);
            xNotAdd++;
        }
        if (ucLighted & 4)
            FUN_00402EA0(hStaticLight);
    }
    return xNotAdd;
}

extern short GLI_lGetLightType(struct GLI_tdstLight_ *p_stLight);
void SECT_fn_vSendFogToViewport(struct GLD_tdstViewportAttributes_ *_p_stVpt, HIE_tdstSuperObject *_hSprObjSector)
{
    SECT_tdxHandleOfSectorObject hSectorObject;
    SECT_tdxHandleOfElementLstStaticLights hStaticLightsElement;
    GEO_tdstColor stColor;
    ACP_tdxIndex xI;
    struct GLI_tdstLight_ *hStaticLight;

    if (GLI_cGlobalFogIsOn)
    {
        GLI_vFogOn();
        return;
    }
    hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    LST2_M_StaticForEachElementOf(&hSectorObject->stListOfStaticLights, hStaticLightsElement, xI)
    {
        hStaticLight = hStaticLightsElement->hStaticLights;
        if (GLI_lGetLightType(hStaticLight) == 6)
        {
            GLI_xGetLightColor(hStaticLight, &stColor);
            GLI_vSetFog2(GLI_fn_xFogGetBlendNear(hStaticLight), GLI_fn_xFogGetNear(hStaticLight), GLI_fn_xFogGetBlendFar(hStaticLight), GLI_fn_xFogGetFar(hStaticLight), GLI_fn_xFogGetInfinite(hStaticLight), &stColor);
            GLI_vFogOn();
            return;
        }
    }
    GLI_vFogOff();
}

long SCT_fn_lSendSectorToViewportStatic(MTH3D_tdstVector *_p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_ *_p_stVpt,
                                        HIE_tdstSuperObject *_hSprObjSector, long _lDrawMask)
{
	SECT_tdxHandleOfSectorObject			hSectorObject;
	MTH3D_tdstVector						*p_stBdvMinPoint;
	MTH3D_tdstVector						*p_stBdvMaxPoint;
	MTH3D_tdstVector						*p_stBorderMinPoint;
	MTH3D_tdstVector						*p_stBorderMaxPoint;
	long									lCullingResult = GEO_C_lCullingOut;
	MTH3D_tdstVector						stDeltaMin, stDeltaMax;

	hSectorObject =(SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

	SECT_fn_vSendFogToViewport(_p_stVpt, _hSprObjSector);

	{
		void * hParallelBox = (void *) _hSprObjSector->hVisualBoundingVolume;

		p_stBorderMinPoint = SECT_fn_p_stGetMinPointInBorder(hSectorObject);
		p_stBorderMaxPoint = SECT_fn_p_stGetMaxPointInBorder(hSectorObject);

		if ( hParallelBox )
		{

			p_stBdvMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
			p_stBdvMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);

			lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBdvMinPoint, p_stBdvMaxPoint, GEO_C_lCullingOut);

			MTH3D_M_vSubVector(&stDeltaMin, p_stBorderMinPoint, p_stBdvMinPoint);
			MTH3D_M_vSubVector(&stDeltaMax, p_stBorderMaxPoint, p_stBdvMaxPoint);

			if (!(MTH_M_bIsNullWithEpsilon(MTH3D_M_xNorm1Vector(&stDeltaMin), SCT_PC_C_xBorderEpsilon) &&
				  MTH_M_bIsNullWithEpsilon(MTH3D_M_xNorm1Vector(&stDeltaMax), SCT_PC_C_xBorderEpsilon)))
			{
				long lMinInOut, lMaxInOut;

				lMinInOut = (MTH_M_bLessZero(stDeltaMin.xX) ? 1 : -1) + (MTH_M_bLessZero(stDeltaMin.xY) ? 1 : -1) + (MTH_M_bLessZero(stDeltaMin.xZ) ? 1 : -1);
				if ( (lMinInOut == -3) || (lMinInOut == 3) )
				{

					lMaxInOut = (MTH_M_bLessZero(stDeltaMax.xX) ? -1 : 1) + (MTH_M_bLessZero(stDeltaMax.xY) ? -1 : 1) + (MTH_M_bLessZero(stDeltaMax.xZ) ? -1 : 1);
				}
				else
				{
					lMaxInOut = 0;
				}

				if ( lMinInOut != lMaxInOut )
				{
					if (lCullingResult == GEO_C_lCullingOut)
						lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, GEO_C_lCullingOut);
				}
				else if ( lMinInOut > 0 )
				{
					lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, GEO_C_lCullingOut);
				}
			}
			if ( (lCullingResult != GEO_C_lCullingOut) || (unsigned char)((_hSprObjSector->ulFlags & HIE_C_Flag_ulCheckVisibleChildren) >> 10) )
			{

				HIE_fn_vSendStaticWorldToViewport(_p_stVpt, _hSprObjSector, _lDrawMask, lCullingResult);
			}

		}
		else
		{

			lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, GEO_C_lCullingOut);
		}
	}
	return lCullingResult;
}

void SCT_fn_vSendSectorToViewportDynamic(MTH3D_tdstVector *_p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_ *_p_stVpt, HIE_tdstSuperObject *_hSprObjSector, long _lDrawMask, long _lCullingResult)
{
    short xI, xNbLights;
    SECT_tdstSector *hSectorObject = (SECT_tdstSector *)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    struct SECT_tdstListOfSOCharacters_ *hCharacter;
    HIE_tdstSuperObject *hCharacterSO;
    long lDrawmaskOfCharacter;
    unsigned long ulCustomBits;

    if ((_lCullingResult != 0) || g_bInGameMenu)
    {
        GLI_vResetTableOfActiveLightsForChar(TRUE);
        xNbLights = 0;
        SECT_fn_vSendFogToViewport(_p_stVpt, _hSprObjSector);
        if ((_lDrawMask & 0x8000) && (_hSprObjSector->lDrawModeMask & 0x8000))
            xNbLights = SECT_fn_xSendStaticLightsToViewportForChar(_p_stVpt, _hSprObjSector, _lCullingResult);
        GEO_vSetZFar(fn_xGetSectorZFar(_hSprObjSector));
        GEO_vSetZFarTransparencyZone(0.0f);
        LST2_M_DynamicForEachElementOf(&hSectorObject->stListOfCharacters, hCharacter, xI)
        {
            hCharacterSO = hCharacter->hPointerOfCharacter;
            lDrawmaskOfCharacter = hCharacterSO->lDrawModeMask;
            ulCustomBits = fn_ulStandardGameGetCustomBitsSO(hCharacterSO);
            GEO_xReinitZFarTransparencyLevel();
            if ((!g_bInGameMenu) || (ulCustomBits & 0x100000))
                if (lDrawmaskOfCharacter & 0x200000)
                {
                    HIE_fn_vSendCharacterToViewport(_p_stVpt, hCharacterSO, lDrawmaskOfCharacter & _lDrawMask, _lCullingResult);
                    if (ulCustomBits & 0x100)
                        SHW_fn_vDrawShadow(_p_stVpt, hCharacterSO, _hSprObjSector, _lDrawMask);
                }
        }
        if (xNbLights)
            GLI_vPopLightsInViewport(_p_stVpt, xNbLights);
    }
}

void SCT_fn_vSendSectorWhereIAmToViewport(
MTH3D_tdstVector *_p_stAbsolutePositionOfCamera,
struct GLD_tdstViewportAttributes_ *_p_stVpt,
HIE_tdstSuperObject *   _hSprObjSector ,
long _lDrawMask
)
{
    ACP_tdxIndex									xI;
    SECT_tdxHandleOfSectorObject					hSectorObject;
    SECT_tdxHandleOfElementLstGraphicInteraction	hGraphicInteractionChild;
    long											*a_lCullingResultArray;

    hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

    GLI_vSetModifierIntensity(hSectorObject->lModifierMulIntensity, hSectorObject->lModifierAddIntensity);
    a_lCullingResultArray = alloca(sizeof(long) * (LST2_M_StaticGetNumberOfElements(&(hSectorObject->stListOfSectorsInGraphicInteraction)) +1 ));

    SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(_p_stVpt, _hSprObjSector);
    HIE_fn_bInitCameraMatrixStack(_p_stVpt);

    if (!g_bInGameMenu)
    {

        a_lCullingResultArray[0] = SCT_fn_lSendSectorToViewportStatic(_p_stAbsolutePositionOfCamera,_p_stVpt,_hSprObjSector,_lDrawMask);

    }

    if (!g_bInGameMenu)
    {

        LST2_M_StaticForEachElementOf(&(hSectorObject->stListOfSectorsInGraphicInteraction),hGraphicInteractionChild,xI)
        {

            if ( !( (g_stEngineStructure.cCameraMode != C_CamModeLook) && (hGraphicInteractionChild->cDisplayMode == C_SECT_ModeLookOnly) ) )
            {

                a_lCullingResultArray[xI+1] = SCT_fn_lSendSectorToViewportStatic(_p_stAbsolutePositionOfCamera,_p_stVpt,hGraphicInteractionChild->hPointerOfSectorSO,_lDrawMask);
            }
        }
    }

    SCT_fn_vSendSectorToViewportDynamic(_p_stAbsolutePositionOfCamera,_p_stVpt,_hSprObjSector,_lDrawMask,a_lCullingResultArray[0]);

    LST2_M_StaticForEachElementOf(&(hSectorObject->stListOfSectorsInGraphicInteraction),hGraphicInteractionChild,xI)
    {

        if ((g_bInGameMenu) || ( !( (g_stEngineStructure.cCameraMode != C_CamModeLook) && (hGraphicInteractionChild->cDisplayMode == C_SECT_ModeLookOnly) ) ))
        {
            SCT_fn_vSendSectorToViewportDynamic(_p_stAbsolutePositionOfCamera,
            _p_stVpt,
            hGraphicInteractionChild->hPointerOfSectorSO,
            _lDrawMask,
            a_lCullingResultArray[xI+1]);
        }
    }

    GLI_vClearListOfLightInViewport (_p_stVpt);
}
