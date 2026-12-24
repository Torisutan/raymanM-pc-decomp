#include "ORB/ORB.hpp"

CUnknown00550E90 *g_poUnknown00766208;

extern "C" void FUN_0054F7D0(void)
{
    g_poUnknown00766208 = new CUnknown00550E90;
}

extern "C" void FUN_0054F800(void)
{
    if (g_poUnknown00766208)
    {
        delete g_poUnknown00766208;
        g_poUnknown00766208 = NULL;
    }
}

extern "C" void FUN_0054F820(long lId, long lBackPage)
{
    g_poUnknown00766208->FUN_00551630(lId, lBackPage);
}

extern "C" void FUN_0054F840(long lId)
{
    g_poUnknown00766208->FUN_00551730(lId);
}

extern "C" void FUN_0054F860(long lId)
{
    g_poUnknown00766208->FUN_005517C0(lId);
}

extern "C" void FUN_0054F880(long lId)
{
    g_poUnknown00766208->FUN_005518C0(lId);
}

extern "C" void FUN_0054F8A0(long lId)
{
    g_poUnknown00766208->FUN_00552190(lId);
}

extern "C" void FUN_0054F8C0(long lId)
{
    g_poUnknown00766208->FUN_005521E0(lId);
}

extern "C" void FUN_0054F8E0(long lId)
{
    g_poUnknown00766208->FUN_00552230(lId);
}

extern "C" void FUN_0054F900(long lId)
{
    g_poUnknown00766208->FUN_00552280(lId);
}

extern "C" void FUN_0054F920(long lId)
{
    g_poUnknown00766208->FUN_005522D0(lId);
}

extern "C" void FUN_0054F940(long lId)
{
    g_poUnknown00766208->FUN_00552320(lId);
}

extern "C" long FUN_0054F960(void)
{
    CUnknown005540F0 *po_Element = g_poUnknown00766208->m_poPage;

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054F980(void)
{
    CUnknown00552F40 *po_Element = g_poUnknown00766208->m_poWindow;

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054F9A0(void)
{
    CUnknown00552FD0 *po_Element = g_poUnknown00766208->m_poOrbit;

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054F9C0(void)
{
    CUnknown005533E0 *po_Element = g_poUnknown00766208->m_poDisc;

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054F9E0(void)
{
    CUnknown00553C10 *po_Element = g_poUnknown00766208->m_poButtonSet;

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FA00(void)
{
    CUnknown00554000 *po_Element = g_poUnknown00766208->m_poButton;

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FA20(void)
{
    CUnknown00552F40 *po_Element = g_poUnknown00766208->FUN_005523B0();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FA40(void)
{
    CUnknown00552F40 *po_Element = g_poUnknown00766208->FUN_005523D0();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FA60(void)
{
    CUnknown00552F40 *po_Element = g_poUnknown00766208->FUN_00552420();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FA80(void)
{
    CUnknown00552F40 *po_Element = g_poUnknown00766208->FUN_00552470();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FAA0(void)
{
    return g_poUnknown00766208->m_oWindows.size();
}

extern "C" void FUN_0054FAB0(long lId)
{
    g_poUnknown00766208->FUN_00551940(lId);
}

extern "C" void FUN_0054FAD0(long lId)
{
    g_poUnknown00766208->FUN_00551A10(lId);
}

extern "C" long FUN_0054FAF0(void)
{
    CUnknown00552FD0 *po_Element = g_poUnknown00766208->m_poPage->m_poOrbit;

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FB10(void)
{
    return g_poUnknown00766208->m_poPage->m_lBackPage;
}

extern "C" void FUN_0054FB20(unsigned char ucFlag)
{
    g_poUnknown00766208->m_poWindow->FUN_00552FA0(ucFlag);
}

extern "C" void FUN_0054FB40(unsigned char ucFlag)
{
    g_poUnknown00766208->m_poWindow->FUN_00552FB0(ucFlag);
}

extern "C" long FUN_0054FB60(void)
{
    return g_poUnknown00766208->m_poWindow->m_ucStatus;
}

extern "C" void FUN_0054FB70(long lId)
{
    g_poUnknown00766208->FUN_00551AE0(lId);
}

extern "C" void FUN_0054FB90(long lId)
{
    g_poUnknown00766208->FUN_00551BB0(lId);
}

extern "C" long FUN_0054FBB0(void)
{
    CUnknown005533E0 *po_Element = g_poUnknown00766208->m_poOrbit->FUN_00553300();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FBD0(void)
{
    CUnknown005533E0 *po_Element = g_poUnknown00766208->m_poOrbit->FUN_00553320();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FBF0(void)
{
    CUnknown005533E0 *po_Element = g_poUnknown00766208->m_poOrbit->FUN_00553350();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FC10(void)
{
    CUnknown005533E0 *po_Element = g_poUnknown00766208->m_poOrbit->FUN_00553390();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FC30(void)
{
    CUnknown005533E0 *po_Element = g_poUnknown00766208->m_poOrbit->FUN_00553370();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FC50(void)
{
    CUnknown00552FD0 *po_Orbit = g_poUnknown00766208->m_poOrbit;

    return po_Orbit ? po_Orbit->m_oDiscs.size() : 0;
}

extern "C" void FUN_0054FC70(long lId)
{
    g_poUnknown00766208->FUN_00551CD0(lId);
}

extern "C" void FUN_0054FC90(long lId)
{
    g_poUnknown00766208->FUN_00551DA0(lId);
}

extern "C" long FUN_0054FCB0(void)
{
    CUnknown00553C10 *po_Element = g_poUnknown00766208->m_poDisc->FUN_00553750();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FCD0(void)
{
    CUnknown00553C10 *po_Element = g_poUnknown00766208->m_poDisc->FUN_00553770();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FCF0(void)
{
    CUnknown00553C10 *po_Element = g_poUnknown00766208->m_poDisc->FUN_005537A0();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FD10(void)
{
    CUnknown00553C10 *po_Element = g_poUnknown00766208->m_poDisc->FUN_005537E0();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FD30(void)
{
    CUnknown00553C10 *po_Element = g_poUnknown00766208->m_poDisc->FUN_005537C0();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FD50(void)
{
    return g_poUnknown00766208->m_poDisc->m_oButtonSets.size();
}

extern "C" bool FUN_0054FD70(long lId)
{
    return g_poUnknown00766208->FUN_00551EB0(lId);
}

extern "C" void FUN_0054FD90(long lId)
{
    g_poUnknown00766208->FUN_00551F80(lId);
}

extern "C" long FUN_0054FDB0(void)
{
    CUnknown00554000 *po_Element = g_poUnknown00766208->m_poButtonSet->FUN_00553F50();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FDD0(void)
{
    CUnknown00554000 *po_Element = g_poUnknown00766208->m_poButtonSet->FUN_00553F70();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FDF0(void)
{
    CUnknown00554000 *po_Element = g_poUnknown00766208->m_poButtonSet->FUN_00553FA0();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FE10(void)
{
    CUnknown00554000 *po_Element = g_poUnknown00766208->m_poButtonSet->FUN_00553FE0();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FE30(void)
{
    CUnknown00554000 *po_Element = g_poUnknown00766208->m_poButtonSet->FUN_00553FC0();

    return po_Element ? po_Element->m_lId : 0;
}

extern "C" long FUN_0054FE50(void)
{
    return g_poUnknown00766208->m_poButtonSet->m_oButtons.size();
}

extern "C" void FUN_0054FE70(unsigned char ucFlag)
{
    g_poUnknown00766208->m_poButton->FUN_005540A0(ucFlag);
}

extern "C" void FUN_0054FE90(unsigned char ucFlag)
{
    g_poUnknown00766208->m_poButton->FUN_005540B0(ucFlag);
}

extern "C" void FUN_0054FEB0(char *szName, void *hCamera, void *hTarget, void *hCenter, void *hSide)
{
    g_poUnknown00766208->m_poPage->m_szName = szName;
    g_poUnknown00766208->m_poPage->m_hCamera = hCamera;
    g_poUnknown00766208->m_poPage->m_hTarget = hTarget;
    g_poUnknown00766208->m_poPage->m_hCenter = hCenter;
    g_poUnknown00766208->m_poPage->m_hSide = hSide;
}

extern "C" void FUN_0054FF00(long lUnknownC, float xUnknown10)
{
    g_poUnknown00766208->m_poOrbit->m_lUnknownC = lUnknownC;
    g_poUnknown00766208->m_poOrbit->m_xUnknown10 = xUnknown10;
}

extern "C" void FUN_0054FF20(char *szName, HIE_tdxHandleToSuperObject hSkin, float xStartAngle)
{
    float xAngle = xStartAngle * MTH_C_Pi / 180.0f;

    g_poUnknown00766208->m_poDisc->m_szName = szName;
    g_poUnknown00766208->m_poDisc->m_hSkin = hSkin;
    while (xAngle < 0.0f)
        xAngle += 2.0f * MTH_C_Pi;
    while (xAngle >= 2.0f * MTH_C_Pi)
        xAngle -= 2.0f * MTH_C_Pi;
    g_poUnknown00766208->m_poDisc->m_xStartAngle = xAngle;
}

extern "C" bool FUN_0054FFA0(long lId, char *szName, char *szDescription, long lType, long lData, void *hUnknown48, void *hUnknown4C, float xUnknown1C)
{
    if (g_poUnknown00766208->FUN_00552030(lId))
    {
        g_poUnknown00766208->m_poDisc->m_poCenter->m_szName = szName;
        g_poUnknown00766208->m_poDisc->m_poCenter->m_szDescription = szDescription;
        g_poUnknown00766208->m_poDisc->m_poCenter->m_lType = lType;
        g_poUnknown00766208->m_poDisc->m_poCenter->m_lData = lData;
        g_poUnknown00766208->m_poDisc->m_poCenter->m_hUnknown48 = hUnknown48;
        g_poUnknown00766208->m_poDisc->m_poCenter->m_hUnknown4C = hUnknown4C;
        g_poUnknown00766208->m_poDisc->m_poCenter->m_xUnknown1C = xUnknown1C;
        return true;
    }
    return false;
}

extern "C" void FUN_00550050(char *szName, char *szDescription, long lType, float xUnknown10, long lData)
{
    g_poUnknown00766208->m_poButton->m_szName = szName;
    g_poUnknown00766208->m_poButton->m_szDescription = szDescription;
    g_poUnknown00766208->m_poButton->m_lType = lType;
    g_poUnknown00766208->m_poButton->m_xUnknown10 = xUnknown10;
    g_poUnknown00766208->m_poButton->m_lData = lData;
}

extern "C" void FUN_005500A0(void *hUnknown48, void *hUnknown4C, float xUnknown1C, float xUnknown20)
{
    g_poUnknown00766208->m_poButton->m_hUnknown48 = hUnknown48;
    g_poUnknown00766208->m_poButton->m_hUnknown4C = hUnknown4C;
    g_poUnknown00766208->m_poButton->m_xUnknown1C = xUnknown1C;
    g_poUnknown00766208->m_poButton->m_xUnknown20 = xUnknown20;
}

extern "C" void FUN_005500E0(char *szName, MTH3D_tdstVector *p_stTopLeft, MTH3D_tdstVector *p_stBottomRight)
{
    g_poUnknown00766208->m_poWindow->m_szName = szName;
    g_poUnknown00766208->m_poWindow->m_stTopLeft.xX = p_stTopLeft->xX;
    g_poUnknown00766208->m_poWindow->m_stTopLeft.xY = p_stTopLeft->xY;
    g_poUnknown00766208->m_poWindow->m_stTopLeft.xZ = p_stTopLeft->xZ;
    g_poUnknown00766208->m_poWindow->m_stBottomRight.xX = p_stBottomRight->xX;
    g_poUnknown00766208->m_poWindow->m_stBottomRight.xY = p_stBottomRight->xY;
    g_poUnknown00766208->m_poWindow->m_stBottomRight.xZ = p_stBottomRight->xZ;
}

extern "C" char *FUN_00550150(void)
{
    return g_poUnknown00766208->m_poPage->m_szName;
}

extern "C" char *FUN_00550160(void)
{
    return g_poUnknown00766208->m_poWindow->m_szName;
}

extern "C" char *FUN_00550170(void)
{
    return g_poUnknown00766208->m_poDisc->m_szName;
}

extern "C" char *FUN_00550180(void)
{
    return g_poUnknown00766208->m_poButton->m_szName;
}

extern "C" char *FUN_00550190(void)
{
    return g_poUnknown00766208->m_poButton->m_szDescription;
}

extern "C" void *FUN_005501A0(void)
{
    return g_poUnknown00766208->m_poPage->m_hCamera;
}

extern "C" void *FUN_005501B0(void)
{
    return g_poUnknown00766208->m_poPage->m_hTarget;
}

extern "C" void *FUN_005501C0(void)
{
    return g_poUnknown00766208->m_poPage->m_hCenter;
}

extern "C" void *FUN_005501D0(void)
{
    return g_poUnknown00766208->m_poPage->m_hSide;
}

extern "C" HIE_tdxHandleToSuperObject FUN_005501E0(void)
{
    return g_poUnknown00766208->FUN_00552370();
}

extern "C" HIE_tdxHandleToSuperObject FUN_005501F0(void)
{
    return g_poUnknown00766208->m_poDisc->m_hSkin;
}

extern "C" HIE_tdxHandleToSuperObject FUN_00550200(void)
{
    return g_poUnknown00766208->m_poButtonSet->m_hSeparator;
}

extern "C" void FUN_00550210(void)
{
    g_poUnknown00766208->m_poPage->FUN_00554230();
}

void *FUN_00550220(CUnknown00554000 *po_Button)
{
    void *a4_hMaterial[4];
    long  lNb;

    if (po_Button->m_ucStatus == 0x20 || po_Button->m_ucStatus == 0x21)
        return g_poUnknown00766208->m_hUnknown68;
    if (po_Button->m_ucStatus == 0x02)
        return g_poUnknown00766208->m_hUnknown6C;
    if (po_Button->m_ucStatus == 0x22)
        return g_poUnknown00766208->m_hUnknown70;
    if (po_Button->m_ucStatus == 0x04)
        return g_poUnknown00766208->m_hUnknown74;
    if (po_Button->m_ucStatus == 0x24)
        return g_poUnknown00766208->m_hUnknown78;
    if (po_Button->m_ucStatus == 0x08)
        return g_poUnknown00766208->m_hUnknown7C;
    if (po_Button->m_ucStatus == 0x28)
        return g_poUnknown00766208->m_hUnknown80;
    if (po_Button->m_ucStatus == 0x10)
        return g_poUnknown00766208->m_hUnknown84;
    if (po_Button->m_ucStatus == 0x30)
        return g_poUnknown00766208->m_hUnknown88;
    lNb = 0;
    if (po_Button->FUN_005540D0(0x02))
    {
        if (po_Button->FUN_005540D0(0x20))
            a4_hMaterial[lNb] = g_poUnknown00766208->m_hUnknown70;
        else
            a4_hMaterial[lNb] = g_poUnknown00766208->m_hUnknown6C;
        lNb++;
    }
    if (po_Button->FUN_005540D0(0x04))
    {
        if (po_Button->FUN_005540D0(0x20))
            a4_hMaterial[lNb] = g_poUnknown00766208->m_hUnknown78;
        else
            a4_hMaterial[lNb] = g_poUnknown00766208->m_hUnknown74;
        lNb++;
    }
    if (po_Button->FUN_005540D0(0x08))
    {
        if (po_Button->FUN_005540D0(0x20))
            a4_hMaterial[lNb] = g_poUnknown00766208->m_hUnknown80;
        else
            a4_hMaterial[lNb] = g_poUnknown00766208->m_hUnknown7C;
        lNb++;
    }
    if (po_Button->FUN_005540D0(0x10))
    {
        if (po_Button->FUN_005540D0(0x20))
            a4_hMaterial[lNb] = g_poUnknown00766208->m_hUnknown88;
        else
            a4_hMaterial[lNb] = g_poUnknown00766208->m_hUnknown84;
        lNb++;
    }
    if (lNb > 0)
        return a4_hMaterial[(g_poUnknown00766208->m_ulFrame >> 4) % lNb];
    return g_poUnknown00766208->m_hUnknown68;
}

CUnknown00554000 *FUN_00550AB0(long lX, long lY)
{
    CUnknown005533E0 *po_Disc = g_poUnknown00766208->m_poDisc;
    float             xAngle;

    if (lX * lX + lY * lY < 1600)
        return po_Disc->m_poCenter;
    if (lY < 0)
    {
        xAngle = (float)atan(-((float)lX / lY));
        if (xAngle < 0.0f)
            xAngle += 2.0f * MTH_C_Pi;
    }
    else if (lY == 0)
    {
        if (lX > 0)
            xAngle = MTH_C_Pi / 2.0f;
        else
            xAngle = 3.0f * MTH_C_Pi / 2.0f;
    }
    else
        xAngle = (float)atan(-((float)lX / lY)) + MTH_C_Pi;
    while (xAngle < po_Disc->m_xStartAngle)
        xAngle += 2.0f * MTH_C_Pi;
    for (CUnknownList<CUnknown00553C10 *>::iterator oSet = po_Disc->m_oButtonSets.begin(); oSet != po_Disc->m_oButtonSets.end(); ++oSet)
    {
        for (CUnknownList<CUnknown00554000 *>::iterator oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            if (xAngle >= (*oIt)->m_xStartAngle && xAngle < (*oIt)->m_xAngle + (*oIt)->m_xStartAngle)
                return *oIt;
        }
    }
    return NULL;
}

void FUN_00550BB0(CUnknown00554000 *po_Button, unsigned char ucFlag)
{
    CUnknown005533E0 *po_Disc = g_poUnknown00766208->m_poDisc;

    if (po_Disc->m_poCenter != po_Button)
        po_Disc->m_poCenter->FUN_005540B0(ucFlag);
    for (CUnknownList<CUnknown00553C10 *>::iterator oSet = po_Disc->m_oButtonSets.begin(); oSet != po_Disc->m_oButtonSets.end(); ++oSet)
    {
        for (CUnknownList<CUnknown00554000 *>::iterator oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            if (*oIt != po_Button)
                (*oIt)->FUN_005540B0(ucFlag);
        }
    }
}

extern "C" void FUN_00550C10(long lX, long lY, unsigned char ucFlags)
{
    CUnknown00554000 *po_Button = FUN_00550AB0(lX, lY);

    if (po_Button == NULL)
        po_Button = g_poUnknown00766208->m_poDisc->m_poCenter;
    g_poUnknown00766208->m_poButton = po_Button;
    if (ucFlags == 0x20)
    {
        po_Button->FUN_005540A0(0x20);
        return;
    }
    if (ucFlags & 0x02)
    {
        if (po_Button->FUN_005540D0(0x02))
            po_Button->FUN_005540A0(ucFlags);
        else
        {
            po_Button->FUN_005540A0(ucFlags);
            FUN_00550BB0(po_Button, 0x02);
        }
    }
    if (ucFlags & 0x04)
    {
        if (po_Button->FUN_005540D0(0x04))
            po_Button->FUN_005540A0(ucFlags);
        else
        {
            po_Button->FUN_005540A0(ucFlags);
            FUN_00550BB0(po_Button, 0x04);
        }
    }
    if (ucFlags & 0x08)
    {
        if (po_Button->FUN_005540D0(0x08))
            po_Button->FUN_005540A0(ucFlags);
        else
        {
            po_Button->FUN_005540A0(ucFlags);
            FUN_00550BB0(po_Button, 0x08);
        }
    }
    if (ucFlags & 0x10)
    {
        if (po_Button->FUN_005540D0(0x10))
            po_Button->FUN_005540A0(ucFlags);
        else
        {
            po_Button->FUN_005540A0(ucFlags);
            FUN_00550BB0(po_Button, 0x10);
        }
    }
}

extern "C" void FUN_00550D10(void *hUnknown68, void *hUnknown6C, void *hUnknown70, long lUnknown8C, long lUnknown90)
{
    g_poUnknown00766208->m_hUnknown68 = hUnknown68;
    g_poUnknown00766208->m_hUnknown6C = hUnknown6C;
    g_poUnknown00766208->m_hUnknown70 = hUnknown70;
    g_poUnknown00766208->m_lUnknown8C = lUnknown8C;
    g_poUnknown00766208->m_lUnknown90 = lUnknown90;
}

extern "C" void FUN_00550D60(void *hUnknown74, void *hUnknown78, void *hUnknown7C, void *hUnknown80, void *hUnknown84, void *hUnknown88)
{
    g_poUnknown00766208->m_hUnknown74 = hUnknown74;
    g_poUnknown00766208->m_hUnknown78 = hUnknown78;
    g_poUnknown00766208->m_hUnknown7C = hUnknown7C;
    g_poUnknown00766208->m_hUnknown80 = hUnknown80;
    g_poUnknown00766208->m_hUnknown84 = hUnknown84;
    g_poUnknown00766208->m_hUnknown88 = hUnknown88;
}

extern "C" void FUN_00550DC0(HIE_tdxHandleToSuperObject hSeparator)
{
    (*g_poUnknown00766208->m_poDisc->m_oIt)->m_hSeparator = hSeparator;
}

extern "C" float FUN_00550DE0(void)
{
    return g_poUnknown00766208->m_poButtonSet->m_xStartAngle * (180.0f / MTH_C_Pi);
}

extern "C" long FUN_00550E00(void)
{
    return g_poUnknown00766208->m_poButton->m_ucStatus;
}

extern "C" long FUN_00550E10(void)
{
    return g_poUnknown00766208->m_poButton->m_lType;
}

extern "C" long FUN_00550E20(void)
{
    return g_poUnknown00766208->m_poButton->m_lButtonSet;
}

extern "C" long FUN_00550E30(void)
{
    return g_poUnknown00766208->m_poButton->m_lData;
}

extern "C" MTH3D_tdstVector *FUN_00550E40(void)
{
    return &g_poUnknown00766208->m_poButton->m_stIconBasePoint;
}

extern "C" long FUN_00550E50(unsigned char ucFlag)
{
    return (g_poUnknown00766208->m_poButton->m_ucStatus & ucFlag) != 0;
}

extern "C" MTH3D_tdstVector *FUN_00550E70(void)
{
    return &g_poUnknown00766208->m_poWindow->m_stTopLeft;
}

extern "C" MTH3D_tdstVector *FUN_00550E80(void)
{
    return &g_poUnknown00766208->m_poWindow->m_stBottomRight;
}
