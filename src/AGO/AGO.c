#include <stdlib.h>
#include <math.h>
#include "AGO/AGO.h"
#include "GAM/GAM_types.h"
#include "GAM/GAM_globals.h"
#include "AGO/AGO_globals.h"
#include "GLI/u_Draw.h"
#include "GLI/Object.h"
#include "AGO/AGO_pub.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Material.h"

float AGO_g_LogoPosition[4];

/* 0x00519810 */
void AGO_vActivateLogoDisplay(MTH3D_tdstVector *pPosition, MTH3D_tdstVector *pDirection, MTH_tdxReal parameter)
{
    AGO_g_LogoPosition[0] = pPosition->xX;
    AGO_g_LogoPosition[1] = pPosition->xY;
    AGO_g_LogoPosition[2] = pDirection->xX;
    AGO_g_LogoPosition[3] = pDirection->xY;
    AGO_g_xLogoTransparency = parameter;
}

AGO_Triangles AGO_g_pAGO_Triangles[AGO_MAX_TRIANGLES];

/* 0x005199C0 */
void AGO_vCreateTriangle(float c1[3], float c2[3], float c3[3], void *VisualMat,
                         float U1, float V1, float U2, float V2, float U3, float V3,
                         float DelayTime, unsigned long Parameter)
{
    AGO_Triangles *p;
    int            i;

    if (AGO_g_NbAGO_Triangles == AGO_MAX_TRIANGLES)
    {
        unsigned long Least = AGO_g_pAGO_Triangles[0].CreationTime;
        int           LeastIndex = 0;
        for (i = 0; i < AGO_MAX_TRIANGLES; i++)
            if (AGO_g_pAGO_Triangles[i].CreationTime < Least)
            {
                Least = AGO_g_pAGO_Triangles[i].CreationTime;
                LeastIndex = i;
            }
        p = &AGO_g_pAGO_Triangles[LeastIndex];
    }
    else
    {
        p = &AGO_g_pAGO_Triangles[AGO_g_NbAGO_Triangles++];
    }

    p->CreationTime = AGO_g_NbEngineFramesSinceStart;
    for (i = 0; i < 3; i++)
    {
        p->c[0][i] = c1[i];
        p->c[1][i] = c2[i];
        p->c[2][i] = c3[i];
    }
    p->uv[0][0] = U1; p->uv[0][1] = V1;
    p->uv[1][0] = U2; p->uv[1][1] = V2;
    p->uv[2][0] = U3; p->uv[2][1] = V3;
    p->fTransparency  = 255.0f;
    p->VisualMaterial = VisualMat;
    p->DelayTime      = (unsigned long)DelayTime;
    p->type           = 0;
    if (Parameter & 0x02)
        p->type |= AGO_TRI_FADE;
}
