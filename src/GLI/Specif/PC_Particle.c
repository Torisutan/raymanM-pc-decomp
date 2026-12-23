#undef _DLL
#include "GLI.h"
#include "HMU.h"
#include <stdlib.h>

#define GLI_C_lNbNoiseValues 2052

typedef struct GLI_tdstParticle_
{
    MTH3D_tdstVector stPosition;
    unsigned char    a20_ucUnknownC[20];
    unsigned char    ucState;
    unsigned char    a19_ucUnknown21[19];
} GLI_tdstParticle;

float *GLI_g_d_xNoise;

float FUN_00429C70(float xValue);
long FUN_00429C90(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB);

void FUN_00429B90(void)
{
    long i;

    GLI_g_d_xNoise = (float *)HMU_fn_p_vMalloc(GLI_C_lNbNoiseValues * sizeof(float), 1);
    for (i = 0; i < GLI_C_lNbNoiseValues; i++)
        GLI_g_d_xNoise[i] = (float)rand() * (10.0f / 32767.0f) - 5.0f;
}

long FUN_00429BE0(float xA, float xB)
{
    return (long)((xA * 1.5f + xB * 3.0f) * 1024.0f) & 0x7FF;
}

unsigned char FUN_00429C10(float xValue, float *p_xA, float *p_xB)
{
    if (xValue == *p_xA && xValue == *p_xB)
        return 0;
    if ((xValue >= *p_xA && xValue <= *p_xB) || (xValue >= *p_xB && xValue <= *p_xA))
        return 1;
    return 0;
}

float FUN_00429C70(float xValue)
{
    if (xValue < 0.0f)
        return -xValue;
    return xValue;
}

long FUN_00429C90(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB)
{
    if (FUN_00429C70(p_stA->xX - p_stB->xX) < 0.0000001f && FUN_00429C70(p_stA->xY - p_stB->xY) < 0.0000001f && FUN_00429C70(p_stA->xZ - p_stB->xZ) < 0.0000001f)
        return 1;
    return 0;
}

void FUN_00429D00(GLI_tdstParticle *d_stParticle, unsigned long ulNbParticles)
{
    unsigned long i, j;

    for (i = 0; i < ulNbParticles; i++)
    {
        if (d_stParticle[i].ucState == 1)
        {
            for (j = i + 1; j < ulNbParticles; j++)
            {
                if (d_stParticle[j].ucState == 1 && FUN_00429C90(&d_stParticle[j].stPosition, &d_stParticle[i].stPosition))
                    d_stParticle[j].ucState = 2;
            }
        }
    }
}
