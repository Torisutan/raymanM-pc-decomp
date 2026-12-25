#include "GLI.h"
#include "GLI/VisuSet.h"
#include "GLI/watrplan.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "FIL/FIL_Pub.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "MMG/Specif/PC_SNAReloc.h"
#include "TEX.H"
#include "GLI/Init_Gli.h"
#include "MTH/MTH3D.h"
#include "GAM.h"
#include "GLI/Specif/PC_Globals.h"
#include "POS.h"
#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/Specif/PC_Proj.h"
#include "GLI/sprite.h"

tdstLensFlareTab g_stLensFlare;

static void *gp_vLensFlareRef;

char g_GLI_bForceAAAColor=0;
unsigned char g_GLI_ForcedAAAColor[3];

#include "ISI/ISI_Ext.h"
#include "GLI/Cache.h"
#include "ERM/CpaError.h"

#include "GLI/GLI_BigGlobals.h"

#pragma intrinsic(memcpy)

#include "GLI/VisuS_st.h"

#include "GAM/GamOpt.h"

#include <string.h>
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Vpt3D.h"
#include "GLI/mater_st.h"
#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/u_Draw.h"
#include "MTH/MTH3D.h"
#include "GLD/GLD_Pub.h"

#include "GLI/Object.h"
#include "GLI/mater_st.h"

#include "GLI/Material.h"
#include "GEO/color.h"
#include "GLI/GLI_Defn.h"

#include "GEO/GeoSprit.h"
#include "GMT/GmtFunct.h"

#include "GLD/GLD_Pub.h"

#include "GLI/Vpt3D.h"

MTH_tdxReal GLI_g_fZValueForSprite = MTH_C_ONE;
#define GLI_SPRITE_MATERIAL_MASK   (GLI_C_lAllIsEnable - GLI_C_lIsTestingBackface - GLI_C_lIsNotGrided)

#include "GAM/Actions/3dData.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DeviceState.h"

extern unsigned char g_bHasTextureAnimationFinished;
extern unsigned char g_bTakeCareOfAnimationCoordination;
extern unsigned char g_bOneShotAnim;
extern float g_BaseTimeForParticleAnimation;

extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial;

extern void FUN_004159E0(MTH_tdxReal xAlpha);

extern MTH_tdxReal FUN_00415A60(void);

/* 0x0041CCF0 */
void GLI_vDisplayFrame(MTH3D_tdstVector *pPosition,
                       MTH3D_tdstVector *pDirection,
                       MTH_tdxReal Transparency,
                       GLD_tdstViewportAttributes *_p_stViewport)
{
    MTH_tdxReal xSavedAlpha;

    xSavedAlpha = FUN_00415A60();
    GLI_vSetGlobalAlpha(Transparency);

    gs_hDefaultMaterial->stAmbient.xB = 0.0f;
    gs_hDefaultMaterial->stAmbient.xG = 0.0f;
    gs_hDefaultMaterial->stAmbient.xR = 0.0f;

    GLI_vDraw2DSpriteWithPercent(
        _p_stViewport,
        pPosition->xX,  pPosition->xY,
        pDirection->xX, pDirection->xY,
        gs_hDefaultMaterial);

    FUN_004159E0(xSavedAlpha);
}

#include "SCT/Sector.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "HIE/HieSpObj.h"
#include "GLI/Specif/PC_UDraw.h"

struct tdstFogParams_;
extern void FUN_0041D0D0(struct tdstFogParams_ *p_stFog);

void FUN_0041D380(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stBig = GLI_BIG_GLOBALS;

    if (p_stBig->xFogIsOn && p_stBig->p_stLastComputedFog != p_stBig->p_stActiveFog)
    {
        FUN_0041D0D0(p_stBig->p_stActiveFog);
        p_stBig->p_stLastComputedFog = p_stBig->p_stActiveFog;
    }
}

extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
extern unsigned char GLI_g_ucUnknown5AE861;

void FUN_0041D3C0(void);

long FUN_0041D3F0(void)
{
    FUN_0041D3C0();
    return 1;
}

void FUN_0041D3C0(void)
{
    if (GLI_g_stRenderStates.lZWriteEnable != 1)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, 14, 1);
        GLI_g_stRenderStates.lZWriteEnable = 1;
    }
    GLI_g_ucUnknown5AE861 = 0xFF;
}
