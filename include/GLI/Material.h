#pragma once

#include "ACP/ACP_types.h"
#include "MTH/MTH_types.h"

struct GEO_tdstColor_;
struct GLI_tdstTexture_;

void __cdecl GLI_xCreateMaterial( ACP_tdxHandleOfMaterial *p_hMaterial ) ;

void __cdecl GLI_xDuplicateMaterial( ACP_tdxHandleOfMaterial *p_hDest, ACP_tdxHandleOfMaterial p_hSource ) ;

void __cdecl GLI_xSetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;
void __cdecl GLI_xGetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;

void __cdecl GLI_xSetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;
void __cdecl GLI_xGetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;

void __cdecl GLI_xSetMaterialSpecularCoef( ACP_tdxHandleOfMaterial hMaterial, long lSpecularExponent, struct GEO_tdstColor_ *p_stColor ) ;
void __cdecl GLI_xGetMaterialSpecularCoef( ACP_tdxHandleOfMaterial hMaterial, long *p_lSpecularExponent, struct GEO_tdstColor_ *p_stColor ) ;

void __cdecl GLI_xGetMaterialType( ACP_tdxHandleOfMaterial  hMaterial, unsigned long *xMType );
void __cdecl GLI_xSetMaterialType( ACP_tdxHandleOfMaterial  hMaterial, unsigned long xMType );

void __cdecl GLI_xSetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ *p_stTexture );
void __cdecl GLI_xGetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ **p_stTexture );

void __cdecl GLI_xSetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor );
void __cdecl GLI_xGetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor );

void __cdecl GLI_vSetMaterialAsChromed ( ACP_tdxHandleOfMaterial hMaterial , long bChromed );

void __cdecl GLI_xSetMaterialTextureScrollingOnOff( ACP_tdxHandleOfMaterial hMaterial,long bSwitch);
void __cdecl GLI_xSetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed ) ;
void __cdecl GLI_xSetMaterialTextureDecalage( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed ) ;
void __cdecl GLI_xGetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long *p_bSwitch , MTH_tdxReal *p_fUSpeed , MTH_tdxReal *p_fVSpeed );

long __cdecl GLI_lGetMaterialNumberOfAnimatedTexture( ACP_tdxHandleOfMaterial hMaterial );

void __cdecl GLI_vLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void __cdecl GLI_vUnLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void __cdecl GLI_vSetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial, long lTextureNumber );
long __cdecl GLI_lGetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial );

void __cdecl GLI_vRefreshAllCyclingTextures(MTH_tdxReal fCoefOfMultiplication);

void __cdecl GLI_PC_vRefreshOneCyclingTexture( ACP_tdxHandleOfMaterial hMaterial );
