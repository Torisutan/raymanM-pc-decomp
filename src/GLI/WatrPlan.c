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
#include "GLI/VisuSet.h"
#include "GLI/VisuS_st.h"

GLI_tdstColor GLI_gsfWaterPlaneFogColor;

long          bWaterPlaneState;

MTH3D_tdstVector stWaterPlaneNormale;

MTH_tdxReal      fWaterPlaneDistance;

float a64_fSinTable[64];

int a3_lSinEffectFreqRLI[3];

/* 0x00415DE0 */
void GLI_fn_SinusEffect_vSetState(char _cState)
{
    g_cSinusEffectState = _cState;
}

/* 0x00415DF0 */
char GLI_fn_SinusEffect_vGetState(void)
{
    return g_cSinusEffectState;
}

/* 0x00415E00 */
void GLI_fn_SinusEffect_vSetFlag(char _cFlag)
{
    g_cSinusEffectFlag = _cFlag;
}

/* 0x00415E10 */
char GLI_fn_SinusEffect_vGetFlag(void)
{
    return g_cSinusEffectFlag;
}

/* 0x00415E20 */
char GLI_fn_SinusEffect_cIsSecondViewportAffected(void)
{
    return g_cSinusEffectFlag & 1;
}

/* 0x00415E30 */
void __cdecl GLI_fn_SinusEffect_vSetFreq(long _lXFreq, long _lYFreq, long _lZFreq)
{
    a3_lSinEffectFreq[0] = _lXFreq;
    a3_lSinEffectFreq[1] = _lYFreq;
    a3_lSinEffectFreq[2] = _lZFreq;
}
#include "MTH/MTH3D.h"

/* 0x00415E50 */
void GLI_fn_SinusEffect_vSetFreqRLI(int _lXFreq, int _lYFreq, int _lZFreq)
{
    a3_lSinEffectFreqRLI[0] = _lXFreq;
    a3_lSinEffectFreqRLI[1] = _lYFreq;
    a3_lSinEffectFreqRLI[2] = _lZFreq;
}

/* 0x00415E70 */
void __cdecl GLI_fn_SinusEffect_vSetAmplitude(MTH3D_tdstVector *_p_stAmpVector)
{
    MTH3D_M_vCopyVector(&stSinEffectAmp, _p_stAmpVector);
}

#include "GLI/Object.h"
#include "GEO/GeoObj.h"

static float GLI_PC_xSinusPhaseScale = 1.0f;

/* 0x00415E90 */
void GLI_vSetSinEffetBase(float xBase)
{
    GLI_fSinEffectBase = xBase;
}

extern long a3_lSinEffectFreq[3];

float g_xSinusSizeMulx = 1.0f;
float g_xSinusSizeMuly = 1.0f;
float g_xSinusSizeMulz = 1.0f;
int   a3_lSinEffectFreqRLISaved[3];
float a3_xSinEffectBaseRLI[3];
float a3_xSinEffectBaseRLISaved[3];

void GLI_vSaveSinusContext(void)
{
    a3_lSinEffectFreqRLISaved[0] = a3_lSinEffectFreqRLI[0];
    a3_lSinEffectFreqRLISaved[1] = a3_lSinEffectFreqRLI[1];
    a3_lSinEffectFreqRLISaved[2] = a3_lSinEffectFreqRLI[2];
    a3_xSinEffectBaseRLISaved[0] = a3_xSinEffectBaseRLI[0];
    a3_xSinEffectBaseRLISaved[1] = a3_xSinEffectBaseRLI[1];
    a3_xSinEffectBaseRLISaved[2] = a3_xSinEffectBaseRLI[2];
    a3_lSinEffectFreqSaved[0] = a3_lSinEffectFreq[0];
    a3_lSinEffectFreqSaved[1] = a3_lSinEffectFreq[1];
    a3_lSinEffectFreqSaved[2] = a3_lSinEffectFreq[2];
    a3_xSinEffectBaseSaved[0] = a3_xSinEffectBase[0];
    a3_xSinEffectBaseSaved[1] = a3_xSinEffectBase[1];
    a3_xSinEffectBaseSaved[2] = a3_xSinEffectBase[2];
    stSinEffectAmpSaved = stSinEffectAmp;
    stSinEffectVectorSaved = stSinEffectVector;
    xSinusEffectDepthStartSaved = xSinusEffectDepthStart;
    g_cSinusEffectStateSaved = g_cSinusEffectState;
    g_cSinusEffectFlagSaved = g_cSinusEffectFlag;
}

void GLI_vRestoreSinusContext(void)
{
    a3_lSinEffectFreqRLI[0] = a3_lSinEffectFreqRLISaved[0];
    a3_lSinEffectFreqRLI[1] = a3_lSinEffectFreqRLISaved[1];
    a3_lSinEffectFreqRLI[2] = a3_lSinEffectFreqRLISaved[2];
    a3_xSinEffectBaseRLI[0] = a3_xSinEffectBaseRLISaved[0];
    a3_xSinEffectBaseRLI[1] = a3_xSinEffectBaseRLISaved[1];
    a3_xSinEffectBaseRLI[2] = a3_xSinEffectBaseRLISaved[2];
    a3_lSinEffectFreq[0] = a3_lSinEffectFreqSaved[0];
    a3_lSinEffectFreq[1] = a3_lSinEffectFreqSaved[1];
    a3_lSinEffectFreq[2] = a3_lSinEffectFreqSaved[2];
    a3_xSinEffectBase[0] = a3_xSinEffectBaseSaved[0];
    a3_xSinEffectBase[1] = a3_xSinEffectBaseSaved[1];
    a3_xSinEffectBase[2] = a3_xSinEffectBaseSaved[2];
    stSinEffectAmp = stSinEffectAmpSaved;
    stSinEffectVector = stSinEffectVectorSaved;
    xSinusEffectDepthStart = xSinusEffectDepthStartSaved;
    g_cSinusEffectState = g_cSinusEffectStateSaved;
    g_cSinusEffectFlag = g_cSinusEffectFlagSaved;
}

void GLI_fn_vSetSinusPreMultiplier(float X, float Y, float Z)
{
    g_xSinusSizeMulx = X;
    g_xSinusSizeMuly = Y;
    g_xSinusSizeMulz = Z;
}

void GLI_vUpdateEffectData(unsigned long _ulDeltaT)
{
    float xFactor;

    xFactor = 0.0128f * (float)_ulDeltaT;
    a3_xSinEffectBase[0] += a3_lSinEffectFreq[0] * xFactor;
    a3_xSinEffectBase[1] += a3_lSinEffectFreq[1] * xFactor;
    a3_xSinEffectBase[2] += a3_lSinEffectFreq[2] * xFactor;
    a3_xSinEffectBaseRLI[0] += a3_lSinEffectFreqRLI[0] * xFactor;
    a3_xSinEffectBaseRLI[1] += a3_lSinEffectFreqRLI[1] * xFactor;
    a3_xSinEffectBaseRLI[2] += a3_lSinEffectFreqRLI[2] * xFactor;
}

void __cdecl GLI_vSinusEffetOn3DVertex(float *p_xPoint)
{
    MTH_tdxReal xBase;
    MTH_tdxReal xNewX, xNewY, xNewZ;
    MTH_tdxReal xIndex;

    if (GLI_BIG_GLOBALS->lDisplayMenuIsDetected != 0)
        xBase = GLI_fSinEffectBase;
    else
        xBase = GLI_PC_g_xFloatToIntMagic;
    xIndex = a3_xSinEffectBase[0] + (p_xPoint[1] * g_xSinusSizeMuly + p_xPoint[2] * g_xSinusSizeMulz) + xBase;
    xNewX = p_xPoint[0] + stSinEffectAmp.xX * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    xIndex = a3_xSinEffectBase[1] + (p_xPoint[2] * g_xSinusSizeMulz + p_xPoint[0] * g_xSinusSizeMulx) + xBase;
    xNewY = p_xPoint[1] + stSinEffectAmp.xY * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    xIndex = a3_xSinEffectBase[2] + (p_xPoint[1] * g_xSinusSizeMuly + p_xPoint[0] * g_xSinusSizeMulx) + xBase;
    xNewZ = p_xPoint[2] + stSinEffectAmp.xZ * a64_fSinTable[(*(unsigned long *)&xIndex) & 0x3f];
    p_xPoint[0] = xNewX;
    p_xPoint[1] = xNewY;
    p_xPoint[2] = xNewZ;
}

void __cdecl GLI_vInitWaterplaneModule(void)
{
    long lCounter;

    GLI_PC_g_xFloatToIntMagic = (float)(pow(2.0, 23.0) * 3.0);
    if (GLI_PC_s_bCosTableNotInit)
    {
        for (lCounter = 0; lCounter < 64; lCounter++)
            a64_fSinTable[lCounter] = (float)(2.0 * cos((double)(3.1415927f / 32.0f) * lCounter));
    }
    GLI_PC_s_bCosTableNotInit = 0;
    stSinEffectAmp.xX = 1.0f;
    stSinEffectAmp.xY = 0.0f;
    stSinEffectAmp.xZ = 0.0f;
    g_xSinusSizeMulx = 1.0f;
    g_xSinusSizeMuly = 1.0f;
    g_xSinusSizeMulz = 1.0f;
    a3_lSinEffectFreq[0] = 1;
    a3_lSinEffectFreq[1] = 0;
    a3_lSinEffectFreq[2] = 0;
    a3_xSinEffectBase[0] = 0.0f;
    a3_xSinEffectBase[1] = 0.0f;
    a3_xSinEffectBase[2] = 0.0f;
    a3_lSinEffectFreqRLI[0] = 1;
    a3_lSinEffectFreqRLI[1] = 0;
    a3_lSinEffectFreqRLI[2] = 0;
    a3_xSinEffectBaseRLI[0] = 0.0f;
    a3_xSinEffectBaseRLI[1] = 0.0f;
    a3_xSinEffectBaseRLI[2] = 0.0f;
    xSinusEffectDepthStart = 0x41200000;
    g_cSinusEffectState = 0;
    g_cSinusEffectFlag = 0;
}

void GLI_vSetSinusEffectOnRLIAmp(MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue)
{
}

void GLI_vSetSinusEffectOnRLIBase(MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue)
{
}

void GLI_vSetWaterplane(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stNormale, MTH_tdxReal xDistance)
{
}

void GLI_vSetWaterplaneOn()
{
}

void GLI_vSetWaterplaneOff()
{
}

void GLI_vWaterplaneDisable2DSinus()
{
}
