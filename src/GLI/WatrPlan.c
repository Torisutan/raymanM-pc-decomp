#include "GAM/Actions/StdGame.h"
#include "PO/POStruc.h"
#include "PO/POProto.h"
#include "GLI/watrplan.h"
#include "GLI/Specif/PC_WatrPlan.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/GLI_BigGlobals.h"

#include <math.h>

long				a3_lSinEffectFreqSaved[3];
MTH3D_tdstVector	stSinEffectAmpSaved;
char				g_cSinusEffectStateSaved;
char				g_cSinusEffectFlagSaved;
long  a3_lSinEffectFreq[3];
MTH3D_tdstVector stSinEffectAmp;

char g_cSinusEffectState;

char g_cSinusEffectFlag;
MTH_tdxReal a3_lSinRLIBase[3];
MTH_tdxReal a3_lSinRLIAmp[3];

MTH_tdxReal			a3_xSinEffectBaseSaved[3];
MTH_tdxReal			a3_xSinEffectBase[3];
MTH3D_tdstVector	stSinEffectVector;
MTH3D_tdstVector	stSinEffectVectorSaved;
long				xSinusEffectDepthStart;
long				xSinusEffectDepthStartSaved;

MTH_tdxReal gs_xFactor;

MTH_tdxReal          GLI_fSinEffectBase = 0.0f;
float                GLI_PC_g_xFloatToIntMagic = 0.0f;
static MTH_tdxReal   GLI_PC_s_xWaterUnusedCoef1 = 0.6f;
static MTH_tdxReal   GLI_PC_s_xWaterUnusedCoef2 = 2.0f;
static MTH_tdxReal   GLI_PC_s_xWaterUnusedCoef3 = -1.0f;
MTH_tdxReal          GLI_gsfWaterPlaneFogStart = 2.0f;
static unsigned char GLI_PC_s_bCosTableNotInit = 1;

static long gs_lXBase;
static long gs_lYBase;
#include "GLI.h"

GLI_tdstColor GLI_gsfWaterPlaneFogColor;

long          bWaterPlaneState;

MTH3D_tdstVector stWaterPlaneNormale;

MTH_tdxReal      fWaterPlaneDistance;

float a64_fSinTable[64];

/* 0x00415E30 */
void __cdecl GLI_fn_SinusEffect_vSetFreq(long _lXFreq, long _lYFreq, long _lZFreq)
{
    a3_lSinEffectFreq[0] = _lXFreq;
    a3_lSinEffectFreq[1] = _lYFreq;
    a3_lSinEffectFreq[2] = _lZFreq;
}
#include "MTH/MTH3D.h"

/* 0x00415E70 */
void __cdecl GLI_fn_SinusEffect_vSetAmplitude(MTH3D_tdstVector *_p_stAmpVector)
{
    MTH3D_M_vCopyVector(&stSinEffectAmp, _p_stAmpVector);
}

#include "GLI/Object.h"
#include "GEO/GeoObj.h"

static float GLI_PC_xSinusPhaseScale = 1.0f;

/* 0x00416080 */
void __cdecl GLI_vSetSinusEffectOnRLIAmp(MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue)
{
    a3_lSinRLIAmp[0] = xRed;
    a3_lSinRLIAmp[1] = xGreen;
    a3_lSinRLIAmp[2] = xBlue;
}
