#include "CPA_std.h"
#include "AGO/AGO2.h"
#include "HIE/HieSpObj.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Object.h"
#include "MTH/MTH3D.h"
#include "GLI/mater_st.h"
#include "AGO/AGO2_Mem.h"

extern unsigned int g_ulNumberOfAgos2;
extern AGO2_Part g_pAGO2Parts[300];
extern int g_AGO2_p_stViewport;
extern int GLI_vDrawWorldSpriteOpt(MTH3D_tdstVector* pPosition, struct GLI_tdstMaterial_* pMaterial, float SizeX, float SizeY, GLD_tdstViewportAttributes* p_stViewport, unsigned int AnimTime);
extern float g_fTimeDifference;
extern void GLI_v_DisplayLightning(GLD_tdstViewportAttributes*, MTH3D_tdstVector*, MTH3D_tdstVector*, int, float);
extern void AGO_Define_OrthogonalVectors(MTH3D_tdstVector* p_stDirection, MTH3D_tdstVector* p_stVector1, MTH3D_tdstVector* p_stVector2);
extern void DisplayIcePic(AGO2_Part* p, float radius, float smallRadius, MTH3D_tdstVector* Temp1, MTH3D_tdstVector* Temp2, MTH3D_tdstVector* Temp3);

void AGO2_vDestroyAllParts(void)
{
    unsigned int Source;
    unsigned int NumToSkip;
    AGO2_Part* psrc;
    AGO2_Part* pdst;
    unsigned int Limit;

    Source = 0;
    NumToSkip = 0;
    Limit = g_ulNumberOfAgos2;
    pdst = g_pAGO2Parts;
    psrc = pdst;
    while (Source < Limit)
    {
        if (psrc->ulType & 1)
        {
            if (psrc->hGroup)
            {
                AGO2_MEM_FreeFromHandle(psrc->hGroup);
            }
            NumToSkip++;
        }
        else
        {
            if (psrc != pdst)
            {
                memcpy(pdst, psrc, sizeof(AGO2_Part));
            }
            pdst++;
        }
        psrc++;
        Source++;
    }
    g_ulNumberOfAgos2 -= NumToSkip;
}

void AGO2_vProcessAllParts(void)
{
    unsigned int i;
    AGO2_Part* p;

    AGO2_vDestroyAllParts();

    for (i = 0; i < g_ulNumberOfAgos2; i++)
    {
        p = &g_pAGO2Parts[i];

        if (p->pProcessFnct)
            p->pProcessFnct(p);

        if (p->pTransparencyFunction)
            p->pTransparencyFunction(p);

        if (p->pSizingFunction)
            p->pSizingFunction(p);
    }
}

AGO2_Part* AGO2_bIsTypeAlreadyExists(unsigned int PartType)
{
    unsigned int i;
    i = 0;
    for (; i < g_ulNumberOfAgos2 && g_pAGO2Parts[i].ulBaseID != PartType; i++);
    if (i == g_ulNumberOfAgos2) return NULL;
    return &g_pAGO2Parts[i];
}

void AGO2_vClearParticlesOfThatType(unsigned int PartType)
{
    unsigned int i;
    unsigned int Offset;
    AGO2_Part * pParticle;

    for (i = 0, Offset = 0; i < g_ulNumberOfAgos2; Offset += sizeof(AGO2_Part), i++)
    {
        pParticle = (AGO2_Part * )((char * )g_pAGO2Parts + Offset);
        if (pParticle->ulBaseID == PartType)
        {
            pParticle->ulType |= 1;
        }
    }
}

void AGO2_vClearParticlesOfThatTypeWithChannel(unsigned int PartType, unsigned int Channel)
{
    unsigned int i;

    for (i = 0; i < g_ulNumberOfAgos2; i++)
    {
        if ((g_pAGO2Parts[i].ulBaseID == PartType) && (g_pAGO2Parts[i].Channel == Channel))
        {
            g_pAGO2Parts[i].ulType |= 1;
        }
    }
}

void AGO2_DisplayOrdinarySprite(AGO2_Part* p)
{
    GLI_vSetGlobalAlpha(p->xTransparency);
    if (GLI_vDrawWorldSpriteOpt((MTH3D_tdstVector*)&p->Position, (struct GLI_tdstMaterial_*)p->pMaterial1, p->xSize[0], p->xSize[1], (GLD_tdstViewportAttributes*)g_AGO2_p_stViewport, p->AnimTime))

        p->ulType |= 1;
}

void AGO2_FadeNormal(AGO2_Part* p)
{
    p->xTransparency -= g_fTimeDifference * p->xTransparencySpeed;
    if (p->xTransparency < 0.0f)
    {
        p->xTransparency = 0.0f;
        p->ulType |= 1;
    }
    else if (p->xTransparency >= 255.0f)

        p->xTransparency = 255.0f;
}

void AGO2_ShrinkNormal(AGO2_Part* p)
{
    p->xSize[0] -= g_fTimeDifference * p->xShrinkingSpeed;
    p->xSize[1] -= g_fTimeDifference * p->xShrinkingSpeed;
    if (p->xSize[0] <= 0.0f || p->xSize[1] <= 0.0f)

        p->ulType |= 1;
}

unsigned char AGO2_CreateLightning(unsigned int _unused, AGO2_Part* p)
{
    p->xTransparencySpeed = 0.0f;
    p->xSize[0] = 2.5f;
    p->xSize[1] = 2.0f;
    p->xShrinkingSpeed = 0.0f;
    p->xTransparency = 255.0f;
    return 1;
}

void AGO2_DisplayLightning(AGO2_Part* p)
{
    AGO2_Part* pPart;

    pPart = p;
    GLI_v_DisplayLightning((GLD_tdstViewportAttributes*)g_AGO2_p_stViewport,
                            (MTH3D_tdstVector*)&pPart->Position,
                            (MTH3D_tdstVector*)&pPart->Direction,
                            pPart->pMaterial1, pPart->xSize[0]);
    pPart->ulType |= 1;
}

void AGO2_ShrinkFire(AGO2_Part* p)
{
    float Value;

    Value = 1.0f - g_fTimeDifference * p->xShrinkingSpeed;

    p->xSize[0] *= Value;
    p->xSize[1] *= Value;

    if (p->xSize[0] < 0.01f)

        p->ulType |= 1;
}

void AGO2_DisplayIce(AGO2_Part* p)
{
    float radius;
    float smallRadius;
    MTH3D_tdstVector Temp1;
    MTH3D_tdstVector Temp2;
    MTH3D_tdstVector Temp3;

    radius = 1.5f * p->Vector1.xX;
    smallRadius = 0.25f * radius;

    MTH3D_M_vSetVectorElements(&Temp1, 0.0f, 0.0f, 1.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, 1.0f, 0.0f, 0.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, -1.0f, 0.0f, 0.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, 0.0f, 1.0f, 0.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, 0.0f, -1.0f, 0.0f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    radius = 0.9f * p->Vector1.xX;

    MTH3D_M_vSetVectorElements(&Temp1, 0.707f, 0.707f, 0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, -0.707f, 0.707f, 0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, 0.707f, -0.707f, 0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, -0.707f, -0.707f, 0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    radius = 1.2f * p->Vector1.xX;

    MTH3D_M_vSetVectorElements(&Temp1, 0.707f, 0.707f, -0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);

    MTH3D_M_vSetVectorElements(&Temp1, -0.707f, -0.707f, -0.707f);
    AGO_Define_OrthogonalVectors(&Temp1, &Temp2, &Temp3);
    DisplayIcePic(p, radius, smallRadius, &Temp1, &Temp2, &Temp3);
}

void AGO2_ProcessDieAtOnce(AGO2_Part* p)
{
    p->ulType |= 1;
}
