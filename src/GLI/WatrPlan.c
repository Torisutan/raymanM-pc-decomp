#include "GLI/watrplan.h"
#include "GLI/GLI_globals.h"
#include <math.h>
#include "GLI/misc_trivial.h"
#include "MTH/MTH3D.h"

/* 0x00415E30 */
void __cdecl GLI_fn_SinusEffect_vSetFreq(long _lXFreq, long _lYFreq, long _lZFreq)
{
    GLI_M_a3_lSinEffectFreq[0] = _lXFreq;
    GLI_M_a3_lSinEffectFreq[1] = _lYFreq;
    GLI_M_a3_lSinEffectFreq[2] = _lZFreq;
}

/* 0x00415E70 */
void __cdecl GLI_fn_SinusEffect_vSetAmplitude(MTH3D_tdstVector *_p_stAmpVector)
{
    MTH3D_M_vCopyVector(&GLI_M_stSinEffectAmp, _p_stAmpVector);
}
