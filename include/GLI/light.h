#ifndef __GLI_LIGHT_MIRROR_H__
#define __GLI_LIGHT_MIRROR_H__

#include "GEO/color.h"
#include "POS.h"
#include "SAI/SAI_Enum.h"

#define GLI_C_lParallelLight				1
#define GLI_C_lSphericalLight				2
#define GLI_C_lHotSpotLight					3
#define GLI_C_lAmbientLight					4
#define GLI_C_lParallelLight_With_Limit		5
#define GLI_C_lFogLight						6

#define GLI_C_LightMap		0x01
#define GLI_C_LightPerso	0x02

#define GLI_C_lMaxFog			16

typedef struct tdstFogParams_
{
	MTH_tdxReal		xDepthStart;
	MTH_tdxReal		xDepthEnd;
	MTH_tdxReal		xInfinite;
	MTH_tdxReal		xBlendStart;
	MTH_tdxReal		xBlendEnd;
	GEO_tdstColor	stColor;
} tdstFogParams;

#include "acp_base.h"
#include "HDL/HDL.h"
extern char GLI_cGlobalFogIsOn;

extern MTH_tdxReal GLI_xFogNear;
extern MTH_tdxReal GLI_xFogFar;
extern MTH_tdxReal GLI_xFogInfinite;
extern MTH_tdxReal GLI_xFogBlendNear;
extern MTH_tdxReal GLI_xFogBlendFar;

extern GEO_tdstColor	GLI_stFogColor;
extern ACP_tdxBool	GLI_g_bSaveFog;

extern tdstFogParams	GLI_g_stSaveFog;
extern tdstFogParams	GLI_g_stGlobalFog;

extern tdstFogParams GLI_ga_stFogTable[ GLI_C_lMaxFog ];
extern tdstFogParams *GLI_gp_stLastFog;

struct GLI_tdstLight_;
void			GLI_xSetLightState ( struct GLI_tdstLight_ *p_stLight , long b_lOnOff ) ;
void			GLI_xGetLightState ( struct GLI_tdstLight_ *p_stLight , long *pb_lOnOff ) ;

void			GLI_xSetLightColor ( struct GLI_tdstLight_ *p_stLight , struct GEO_tdstColor_ *p_stColor ) ;

void			GLI_xSetLightMatrix ( struct GLI_tdstLight_ *p_stLight , struct MAT_tdstTransformation_ *p_stMatrix ) ;

void			GLI_vSetLightNearFar ( struct GLI_tdstLight_ *p_stLight , MTH_tdxReal xNear, MTH_tdxReal xFar ) ;
void			GLI_vGetLightNearFar ( struct GLI_tdstLight_ *p_stLight , MTH_tdxReal *p_xNear, MTH_tdxReal *p_xFar ) ;

void			GLI_vSetLightAlphas ( struct GLI_tdstLight_ *p_stLight , MTH_tdxReal xLittleAlpha, MTH_tdxReal xBigAlpha);
void			GLI_vGetLightAlphas ( struct GLI_tdstLight_ *p_stLight , MTH_tdxReal *p_xLittleAlpha, MTH_tdxReal *p_xBigAlpha);

short			GLI_lGetLightType(struct GLI_tdstLight_ *p_stLight );
void			GLI_vSetLightType (struct GLI_tdstLight_ *p_stLight ,long lNewType);

void			GLI_xGetLightBackgroundColor ( struct GLI_tdstLight_ *p_stLight , struct GEO_tdstColor_ *p_stColor ) ;

unsigned char	GLI_ucGetObjectLighted( struct GLI_tdstLight_ *p_stLight) ;
void			GLI_vSetObjectLighted( struct GLI_tdstLight_ *p_stLight , unsigned char ucObjectLighted) ;

MTH_tdxReal		GLI_fn_xFogGetNear(struct GLI_tdstLight_ *p_stLight);
MTH_tdxReal		GLI_fn_xFogGetFar(struct GLI_tdstLight_ *p_stLight);
MTH_tdxReal		GLI_fn_xFogGetInfinite(struct GLI_tdstLight_ *p_stLight);
MTH_tdxReal		GLI_fn_xFogGetBlendNear(struct GLI_tdstLight_ *p_stLight);
MTH_tdxReal		GLI_fn_xFogGetBlendFar(struct GLI_tdstLight_ *p_stLight);

void GLI_vSetFog2(MTH_tdxReal xBlendStart, MTH_tdxReal xDepthStart, MTH_tdxReal xBlendEnd, MTH_tdxReal xDepthEnd, MTH_tdxReal xInfinite, GEO_tdstColor *p_stFogColor);

void GLI_vFogOn();
void GLI_vFogOff();

#include "cpa_expt.h"
struct GLD_tdstViewportAttributes_;
extern CPA_EXPORT void GLI_vResetTableOfActiveLightsForChar(char _cValue);

void __cdecl GLI_vSetLightActivityForChar(int iNum, unsigned char ucState);
extern CPA_EXPORT void GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt , struct GLI_tdstLight_ *p_stLight );

extern CPA_EXPORT void GLI_vPopLightsInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt , unsigned long lNbLightsToPop);
extern CPA_EXPORT void GLI_vClearListOfLightInViewport (struct GLD_tdstViewportAttributes_ *p_stVpt);

ACP_tdxBool GLI_bDoesLightAffectBV( struct GLI_tdstLight_ * p_stLight, MTH3D_tdstVector * p_stCenter, MTH_tdxReal xRadius );

extern CPA_EXPORT void GLI_xSetViewportLightsOnOff(unsigned char bOnOff);

extern CPA_EXPORT void GLI_xCreateLight ( struct GLI_tdstLight_ **h_stLight , long lTypeOfThis ) ;
extern CPA_EXPORT void GLI_vCopyLight(struct GLI_tdstLight_ *p_stLightDst,struct GLI_tdstLight_ *p_stLightSrc);

extern CPA_EXPORT void GLI_vStoreLightForInit(struct GLI_tdstLight_ *p_stLight,SAI_tdeFlags eUserFlags);
extern CPA_EXPORT void GLI_vRemoveLightForInit(struct GLI_tdstLight_ *p_stLight,SAI_tdeFlags eUserFlags);

struct GLI_tdstInternalGlobalValuesFor3dEngine_;
extern CPA_EXPORT void GLI_vSendObjectToLights
							(
								struct GLI_tdstLight_ **p_stLight ,
								struct GEO_tdstGeometricObject_ *p_stObject ,
								struct GEO_tdstColor_ *p_stColorRLID ,
								struct GEO_tdstColor_ *p_stColorRLIS ,
								struct GEO_tdstColor_ *p_stColorRLIA ,
								long lNumberOfLights,
								struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobaleMT
							);

extern CPA_EXPORT void GLI_vSpecularOff();

void          __cdecl GLI_vCopyRLI2ComputeBufferISI(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals,
                                                struct ISI_tdstColor_ *d_stColor, long lIndex, long lCount);

struct GLI_tdstInternalGlobalValuesFor3dEngine_;

#endif
