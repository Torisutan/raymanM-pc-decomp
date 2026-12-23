#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"
#include "SCT/Specif/PC_Sector.h"
#include "SHW/ShwFunct.h"
#include "GLI/Material.h"
#include "GEO/color.h"
#include "GEO/Culling.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"

#include "GLI/GLD.h"
#include "SHW/ShwConst.h"

GLD_tdstDeviceAttributes    g_stDevAttrib;
ACP_tdxHandleOfMaterial     g_hShadowPolygonVisualMaterial;
GMT_tdxHandleToGameMaterial g_hShadowPolygonGameMaterial;
GMT_tdxHandleToGameMaterial g_hShadowPolygonGameMaterialInit;
short                       g_xIndexOfShadow;

ACP_tdxHandleOfObject       g_p_hHandleOfGeometricShadowObject[SHW_C_xNbMaxOfShadows];
ACP_tdxHandleOfElement      g_p_hHandleOfElementForShadow[SHW_C_xNbMaxOfShadows];

GLI_tdstTexture             *g_p_stTextureOfTextureShadow;

#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "GLI/watrplan.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "HIE/HieSpObj.h"
#include "GAM/Actions/StdGame.h"
#include "GLI/Object.h"
#include "GLI/GLI_Defn.h"
#include "GAM/PlayAnim.h"
#include "SPO/HieExt.h"
#include "COL/Inters.h"

#define SHW_C_xMinZValueForShadowedFace  MTH_M_xConstFloatToReal(0.5f)

#include "AI.h"
#include "GLI/mater_st.h"
#include "SPO/HiePick.h"

extern HIE_tdstSuperObject *p_hHandleOfShadowedSuperObject[10];

extern void FUN_00414C60(void *p_vBuffer);

void FUN_004083F0(short hDevice)
{
    long i;
    void **pp_vBuffer = (void **)g_p_hHandleOfGeometricShadowObject;

    for (i = 10; i != 0; i--, pp_vBuffer++)
    {
        if (*pp_vBuffer)
            FUN_00414C60(*pp_vBuffer);
    }
}

void SHW_fn_vInitShadowCounter(void)
{
    g_xIndexOfShadow = 0;
}

extern void FUN_00412FD0(ACP_tdxHandleOfObject hObject);
extern void FUN_00414C70(void);

void SHW_fn_vSentToViewPort(struct GLD_tdstViewportAttributes_ *_p_stVpt,
                                                    HIE_tdxHandleToSuperObject _hHandleOfCharacter,
                                                    HIE_tdxHandleToSuperObject _hSprObjSector,
                                                    long _lSectorDrawmask,
                                                    ACP_tdxHandleOfObject _hHandleOfGeometricShadowObject)
{
	register long							lAdditionnalDrawMask = 0;
	MTH_tdxReal					fGlobalAlphaTemp;
    MTH_tdxReal xTransparence;
    g_hShadowPolygonGameMaterial = fn_x3dDataGetShadowMaterialFromSO(_hHandleOfCharacter);
    GEO_vSetGameMaterialOfIndexedTriangles(_hHandleOfGeometricShadowObject, g_p_hHandleOfElementForShadow[g_xIndexOfShadow], g_hShadowPolygonGameMaterial);
    HIE_fn_bLoadIdentity();

    if (fn_ulStandardGameGetCustomBitsSO(_hHandleOfCharacter) & GAM_C_CustBitUsesTransparencyZone) {
        fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
        xTransparence = HIE_fn_fGetSuperObjectTransparenceLevel(_hHandleOfCharacter);
        GLI_vSetGlobalAlpha(GEO_xGetZFarTransparencyLevel() * xTransparence);
        _lSectorDrawmask &= ~(GLI_C_lNotForceZSorting | GLI_C_lIsNotGrided);
    } else if ((HIE_fn_lGetSuperObjectDrawMask(_hHandleOfCharacter) & GLI_C_lIsNotGrided) == 0) {
        _lSectorDrawmask &= ~(GLI_C_lNotForceZSorting | GLI_C_lIsNotGrided);
        fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
        xTransparence = HIE_fn_fGetSuperObjectTransparenceLevel(_hHandleOfCharacter);
        GLI_vSetGlobalAlpha(xTransparence);
    } else {
        fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
        GLI_vSetGlobalAlpha(255.0f);
        lAdditionnalDrawMask = - GLI_C_lNotForceZSorting - GLI_C_lIsWriteZBuffer;
    }

    FUN_00412FD0(_hHandleOfGeometricShadowObject);
    FUN_00414C70();
    GLI_xSendObjectToViewportWithLights(_p_stVpt, _hHandleOfGeometricShadowObject, lAdditionnalDrawMask | _lSectorDrawmask);
	GLI_vSetGlobalAlpha(fGlobalAlphaTemp);
    HIE_fn_vPopMatrix();
}

/* 0x00408520 */
MTH_tdxReal SHW_fn_vComputeZofShadowPoint (MTH3D_tdstVector	*_p_stPickedPoint,
										   MTH3D_tdstVector	*_p_stGlobalNormalOfPickedFace,
										   MTH_tdxReal		_xInvGlobalNormalxZ,
										   MTH_tdxReal		_xOffsetX,
										   MTH_tdxReal		_xOffsetY)
{
	return (MTH_M_xSub (_p_stPickedPoint->xZ,
		MTH_M_xMul(_xInvGlobalNormalxZ,
			   MTH_M_xAdd(
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xX, MTH_M_xSub(_xOffsetX, _p_stPickedPoint->xX)),
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xY, MTH_M_xSub(_xOffsetY, _p_stPickedPoint->xY))
											 )
								  )
						)
		   );
}

extern unsigned long g_ulSpoMask;

/* 0x00408550 */
unsigned char SHW_bDidCharacterHaveAShadowLastFrame(HIE_tdstSuperObject* _hHandleOfCharacter)
{
    int i;
    i = 0;
    while (i < g_xIndexOfShadow) {
        if ((HIE_tdstSuperObject*)p_hHandleOfShadowedSuperObject[i] == _hHandleOfCharacter) {
            return 1;
        }
        i++;
    }
    return 0;
}

extern unsigned char SHW_g_bCurrentlyDrawingShadow;
extern void MAT_fn_vGetRotationVectors(MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *_p_stI, MTH3D_tdstVector *_p_stJ, MTH3D_tdstVector *_p_stK);

void SHW_fn_vDrawShadow (	struct GLD_tdstViewportAttributes_ *_p_stVpt,
							HIE_tdxHandleToSuperObject			_hHandleOfCharacter,
							HIE_tdxHandleToSuperObject			_hSprObjSector,
							long								_lSectorDrawmask)
{
	MTH3D_tdstVector                stGlobalNormalOfPickedFace,stStartPicking,stVertexAB,stPickedPoint;
	GEO_tdxHandleToMatrix           hGlobalMatrixOfCharacter;
	MTH_tdxReal                     xCoefAltitude;
	MTH_tdxReal                     xScaleX;
	MTH_tdxReal                     xScaleY;
	ACP_tdxHandleOfObject			hHandleOfGeometricShadowObject;
	HIE_tdxHandleToSuperObject		hTest = NULL;
	long							lShadow;

	if (fn_x3dDataGetShadowMaterialFromSO(_hHandleOfCharacter) == 0)
		return;

	for (lShadow = 0; lShadow < g_xIndexOfShadow; lShadow++)
	{
		if (p_hHandleOfShadowedSuperObject[lShadow] == _hHandleOfCharacter)
		{
			SHW_g_bCurrentlyDrawingShadow = 1;
			SHW_fn_vSentToViewPort(_p_stVpt, _hHandleOfCharacter, _hSprObjSector, _lSectorDrawmask, g_p_hHandleOfGeometricShadowObject[lShadow]);
			SHW_g_bCurrentlyDrawingShadow = 0;
			return;
		}
	}

	if( HIE_fn_SO_bIsSuperimposed(_hHandleOfCharacter) ||
		!fn_bf1StandardGameGetIsActive(M_GetMSHandle(_hHandleOfCharacter,StandardGame)))
		return;

	if( ( fn_ulStandardGameGetCustomBitsSO(_hHandleOfCharacter) & GAM_C_CustBitUsesTransparencyZone )
	    && ( GEO_xGetZFarTransparencyLevel() == MTH_C_ZERO ) )
		return;

	if ((fn_x3dDataGetShadowQualityFromSO(_hHandleOfCharacter) == 0) || (fn_x3dDataGetShadowQualityFromSO(_hHandleOfCharacter) == 3))
		return;

	SHW_g_bCurrentlyDrawingShadow = 1;
	if (g_xIndexOfShadow < SHW_C_xNbMaxOfShadows)
	{
		HIE_tdxHandleToSuperObject						hCurrentPerso,hHandleOfFather;
		SECT_tdxHandleOfElementLstCharacter				hCharacterList;
		SECT_tdxHandleOfElementLstCollisionInteraction	hCollisionElement;
		SECT_tdxHandleOfElementLstActivityInteraction	hInteractionElement;
		long											i,j;
		int												bFound = FALSE;

		hGlobalMatrixOfCharacter=HIE_fn_hGetSuperObjectGlobalMatrix(_hHandleOfCharacter);
		MTH3D_M_vNullVector(&stGlobalNormalOfPickedFace);
		MTH3D_M_vNullVector(&stPickedPoint);
		MTH3D_M_vCopyVector(&stStartPicking, (MTH3D_tdstVector *)&hGlobalMatrixOfCharacter->stTransformMatrix.stCol_3);
		hHandleOfGeometricShadowObject = g_p_hHandleOfGeometricShadowObject[g_xIndexOfShadow];
		p_hHandleOfShadowedSuperObject[g_xIndexOfShadow] = _hHandleOfCharacter;
		xScaleX = MTH_M_xAbs(fn_x3dDataGetShadowScaleXFromSO(_hHandleOfCharacter));
		xScaleY = MTH_M_xAbs(fn_x3dDataGetShadowScaleYFromSO(_hHandleOfCharacter));

		stStartPicking.xZ = MTH_M_xAdd(stStartPicking.xZ, MTH_M_xConstFloatToReal(0.3f));
		MTH3D_M_vSetVectorElements(&stVertexAB, MTH_C_ZERO, MTH_C_ZERO, MTH_M_xConstFloatToReal(-30.0f));

		g_ulSpoMask = 0;

		hHandleOfFather = HIE_fn_hGetSuperObjectFather(_hHandleOfCharacter);
		if (HIE_fn_ulGetSuperObjectType(hHandleOfFather) & HIE_C_ulActor)
		{
			if ( (fn_ulStandardGameGetCustomBitsSO(hHandleOfFather) & GAM_C_CustBitShadowOnMe) &&
				(fn_bf1StandardGameGetIsActive(M_GetMSHandle(hHandleOfFather,StandardGame))) )
			{
				if (HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking,&stVertexAB,hHandleOfFather,&stPickedPoint,&stGlobalNormalOfPickedFace,&hTest, NULL))
				{
					bFound |= MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace);
				}
			}
		}
		else
		{
			SECT_M_ForEachCharListInSector(_hSprObjSector,hCharacterList,i)
			{
				hCurrentPerso = SECT_GetCharacterInList(hCharacterList);
				if (hCurrentPerso != _hHandleOfCharacter)
				{
					if ( (fn_ulStandardGameGetCustomBitsSO(hCurrentPerso) & GAM_C_CustBitShadowOnMe) &&
						(fn_bf1StandardGameGetIsActive(M_GetMSHandle(hCurrentPerso,StandardGame))) )
					{
						if (HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking,&stVertexAB,hCurrentPerso,&stPickedPoint,&stGlobalNormalOfPickedFace,&hTest, NULL))
						{
							bFound |= MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace);
						}
					}
				}
			}

			g_ulSpoMask = HIE_C_Flag_ulNoShadowOnMe;

			if (HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking,&stVertexAB,_hSprObjSector,&stPickedPoint,&stGlobalNormalOfPickedFace,&hTest, NULL))
			{
				bFound |= (MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace));
			}

			g_ulSpoMask = 0;

			SECT_M_ForEachActivityNodeInActivityInteractionList(_hSprObjSector,hInteractionElement,i)
			{
				MTH3D_tdstVector				stMin, stMax;
				HIE_tdxHandleToSuperObject		hSector;
				SECT_tdxHandleOfSectorObject	hSectorObject;

				hSector = SECT_GetSectorInActivityList(hInteractionElement);
				hSectorObject = (SECT_tdxHandleOfSectorObject) HIE_fn_hGetSuperObjectObject(hSector);

				SECT_fn_vGetMinPointInBorder(hSectorObject, &stMin);
				SECT_fn_vGetMaxPointInBorder(hSectorObject, &stMax);
				if (INT_fn_bDetectIntersectSegmentWithBox (&stStartPicking, &stVertexAB, &stMin, &stMax, 0))
				{
					SECT_M_ForEachCharListInSector(hSector,hCharacterList,j)
					{
						hCurrentPerso = SECT_GetCharacterInList(hCharacterList);
						if ((fn_ulStandardGameGetCustomBitsSO(hCurrentPerso) & GAM_C_CustBitShadowOnMe) &&
							(fn_bf1StandardGameGetIsActive(M_GetMSHandle(hCurrentPerso,StandardGame))))
						{
							if( HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking,&stVertexAB,hCurrentPerso,&stPickedPoint,&stGlobalNormalOfPickedFace,&hTest, NULL) )
							{
								bFound |= MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace);
							}
						}
					}
				}
			}

			g_ulSpoMask = HIE_C_Flag_ulNoShadowOnMe;
			SECT_M_ForEachCollisionNodeInCollisionInteractionList(_hSprObjSector,hCollisionElement,i)
			{
				HIE_tdxHandleToSuperObject hSector;
				hSector = SECT_GetSectorInCollisionList(hCollisionElement);
				if (HIE_bIntersectSegmentWithFirstSuperObject(&stStartPicking, &stVertexAB, hSector, &stPickedPoint, &stGlobalNormalOfPickedFace, &hTest, NULL))
				{
					bFound |= MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace);
				}
			}
		}

		if (bFound && MTH_M_bGreater(stGlobalNormalOfPickedFace.xZ, SHW_C_xMinZValueForShadowedFace) )
		{
			MTH3D_tdstVector		stPointOfShadowRectangle;
			MTH3D_tdstVector		stCharacterRotation;
			MTH3D_tdstVector		stDblPicked;
			ACP_tdst2DUVValues		stUV;
			GEO_tdstElementIndexedTriangles	*p_stElement;
			MTH_tdxReal				xAX, xBX, xAY, xBY;
			MTH_tdxReal xInvGlobalNormalxZ = MTH_M_xInv(stGlobalNormalOfPickedFace.xZ);

			MAT_fn_vGetRotationVectors(hGlobalMatrixOfCharacter ,&stCharacterRotation, &stPointOfShadowRectangle,&stPointOfShadowRectangle) ;

			stCharacterRotation.xZ = MTH_C_ZERO;
			if (MTH_M_bLess(MTH_M_xAbs(stCharacterRotation.xX), MTH_M_xConstFloatToReal(0.1f)) &&
				MTH_M_bLess(MTH_M_xAbs(stCharacterRotation.xY), MTH_M_xConstFloatToReal(0.1f)))
			{
				stCharacterRotation.xX = MTH_M_xConstFloatToReal(0.70710677f);
				stCharacterRotation.xY = MTH_M_xConstFloatToReal(0.70710677f);
			}
			MTH3D_M_vNormalizeVector(&stCharacterRotation, &stCharacterRotation);

			xCoefAltitude = MTH_M_xInv(MTH_M_xAdd(MTH_C_ONE, MTH_M_xMul(MTH_M_xConstFloatToReal(0.3f), MTH_M_xSub(stStartPicking.xZ, stPickedPoint.xZ))));
			xScaleX = MTH_M_xMul(xScaleX, xCoefAltitude);
			xScaleY = MTH_M_xMul(xScaleY, xCoefAltitude);

			xAX = MTH_M_xMul(stCharacterRotation.xX, xScaleX);
			xBX = MTH_M_xMul(stCharacterRotation.xX, xScaleY);
			xAY = MTH_M_xMul(stCharacterRotation.xY, xScaleX);
			xBY = MTH_M_xMul(stCharacterRotation.xY, xScaleY);

			if (((g_cSinusEffectState == 1) && ((HIE_fn_lGetSuperObjectDrawMask(hTest) & GLI_C_lHasNotSinusEffect) == 0)) ||
				((g_cSinusEffectState == 2) && ((HIE_fn_lGetSuperObjectDrawMask(hTest) & GLI_C_lHasNotSinusEffect) != 0)) ||
				(g_cSinusEffectState == 3))
			{
				stPickedPoint.xZ = MTH_M_xAdd(stPickedPoint.xZ, SCT_PC_g_xMirrorHeightOffset);
				if ((stStartPicking.xZ - stPickedPoint.xZ) < MTH_M_xConstFloatToReal(0.3f))
					stPickedPoint.xZ = MTH_M_xSub(stStartPicking.xZ, MTH_M_xConstFloatToReal(0.3f));
			}
			stPickedPoint.xZ = MTH_M_xAdd(stPickedPoint.xZ, MTH_M_xConstFloatToReal(0.06f));

			stPointOfShadowRectangle.xX = MTH_M_xAdd(stPickedPoint.xX, MTH_M_xSub(xAX, xBY));
			stPointOfShadowRectangle.xY = MTH_M_xAdd(stPickedPoint.xY, MTH_M_xAdd(xAY, xBX));
			stPointOfShadowRectangle.xZ = SHW_fn_vComputeZofShadowPoint(&stPickedPoint, &stGlobalNormalOfPickedFace, xInvGlobalNormalxZ, stPointOfShadowRectangle.xX, stPointOfShadowRectangle.xY);
			GEO_vSetPointOfObject(hHandleOfGeometricShadowObject, &stPointOfShadowRectangle, 0);
			stUV.xU = MTH_C_ZERO;
			stUV.xV = MTH_C_ZERO;
			GEO_vSetUVOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 0, &stUV);

			MTH3D_M_vMulScalarVector(&stDblPicked,MTH_M_xConstFloatToReal(2.0f),&stPickedPoint);
			stPointOfShadowRectangle.xX = MTH_M_xSub(stDblPicked.xX,stPointOfShadowRectangle.xX);
			stPointOfShadowRectangle.xY = MTH_M_xSub(stDblPicked.xY,stPointOfShadowRectangle.xY);
			stPointOfShadowRectangle.xZ = MTH_M_xSub(stDblPicked.xZ,stPointOfShadowRectangle.xZ);
			GEO_vSetPointOfObject(hHandleOfGeometricShadowObject, &stPointOfShadowRectangle, 2);
			stUV.xU = MTH_C_ONE;
			stUV.xV = MTH_C_ONE;
			GEO_vSetUVOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 2, &stUV);

			stPointOfShadowRectangle.xX = MTH_M_xAdd(stPickedPoint.xX, MTH_M_xAdd(xAX, xBY));
			stPointOfShadowRectangle.xY = MTH_M_xAdd(stPickedPoint.xY, MTH_M_xSub(xAY, xBX));
			stPointOfShadowRectangle.xZ = SHW_fn_vComputeZofShadowPoint(&stPickedPoint, &stGlobalNormalOfPickedFace, xInvGlobalNormalxZ, stPointOfShadowRectangle.xX, stPointOfShadowRectangle.xY);
			GEO_vSetPointOfObject(hHandleOfGeometricShadowObject, &stPointOfShadowRectangle, 1);
			stUV.xU = MTH_C_ONE;
			stUV.xV = MTH_C_ZERO;
			GEO_vSetUVOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 1, &stUV);

			stPointOfShadowRectangle.xX = MTH_M_xSub(stDblPicked.xX, stPointOfShadowRectangle.xX);
			stPointOfShadowRectangle.xY = MTH_M_xSub(stDblPicked.xY, stPointOfShadowRectangle.xY);
			stPointOfShadowRectangle.xZ = MTH_M_xSub(stDblPicked.xZ, stPointOfShadowRectangle.xZ);
			GEO_vSetPointOfObject(hHandleOfGeometricShadowObject, &stPointOfShadowRectangle, 3);
			stUV.xU = MTH_C_ZERO;
			stUV.xV = MTH_C_ONE;
			GEO_vSetUVOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 3, &stUV);

			GEO_vSetFaceOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 0, 0, 3, 1);
			GEO_vSetIndexedUVOfFaceOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 0, 0, 3, 1);
			GEO_vSetFaceOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 1, 1, 3, 2);
			GEO_vSetIndexedUVOfFaceOfIndexedTriangles(hHandleOfGeometricShadowObject, 0, 1, 1, 3, 2);

			hHandleOfGeometricShadowObject->xNbPoints = 4;
			p_stElement = (GEO_tdstElementIndexedTriangles *)(hHandleOfGeometricShadowObject->d_stListOfElements[0]);
			p_stElement->xNbFaces = 2;

			SHW_fn_vSentToViewPort(_p_stVpt, _hHandleOfCharacter, _hSprObjSector, _lSectorDrawmask, hHandleOfGeometricShadowObject);
			g_xIndexOfShadow++;
		}
	}
	SHW_g_bCurrentlyDrawingShadow = 0;
}
