#include "ORB/ORB.hpp"

CUnknown00550E90::CUnknown00550E90(void)
{
    m_poPage = NULL;
    m_poOrbit = NULL;
    m_poDisc = NULL;
    m_poButtonSet = NULL;
    m_poButton = NULL;
    m_poWindow = NULL;
    m_hUnknown68 = NULL;
    m_hUnknown6C = NULL;
    m_hUnknown70 = NULL;
    m_lUnknown8C = 0;
    m_lUnknown90 = 0;
    m_ulFrame = 22;
}

CUnknown00550E90::~CUnknown00550E90()
{
    CUnknownMap<long, CUnknown005540F0 *>::iterator oPage;
    CUnknownMap<long, CUnknown005540F0 *>::iterator oPageEnd = m_oPages.end();

    for (oPage = m_oPages.begin(); oPage != oPageEnd; ++oPage)
        delete (*oPage).second;

    CUnknownMap<long, CUnknown00552F40 *>::iterator oWindow;
    CUnknownMap<long, CUnknown00552F40 *>::iterator oWindowEnd = m_oWindows.end();

    for (oWindow = m_oWindows.begin(); oWindow != oWindowEnd; ++oWindow)
        delete (*oWindow).second;
}

bool CUnknown00550E90::FUN_00551630(long lId, long lBackPage)
{
    CUnknownMap<long, CUnknown005540F0 *>::iterator oIt = m_oPages.find(lId);

    if (oIt != m_oPages.end())
        return false;

    CUnknown005540F0 *po_Page = new CUnknown005540F0(lId, lBackPage);

    m_poPage = po_Page;
    m_oPages[lId] = po_Page;
    return true;
}

bool CUnknown00550E90::FUN_00551730(long lId)
{
    CUnknownMap<long, CUnknown005540F0 *>::iterator oIt = m_oPages.find(lId);

    if (oIt != m_oPages.end())
    {
        CUnknown005540F0 *po_Page = (*oIt).second;

        if (po_Page->m_poOrbit)
            FUN_00551A10(po_Page->m_poOrbit->m_lId);
        if (po_Page == m_poPage)
            m_poPage = NULL;
        m_oPages.erase(oIt);
        delete po_Page;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_005517C0(long lId)
{
    CUnknownMap<long, CUnknown00552F40 *>::iterator oIt = m_oWindows.find(lId);

    if (oIt == m_oWindows.end())
    {
        CUnknown00552F40 *po_New = new CUnknown00552F40(lId);

        m_poWindow = po_New;
        m_oWindows[lId] = po_New;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_005518C0(long lId)
{
    CUnknownMap<long, CUnknown00552F40 *>::iterator oIt = m_oWindows.find(lId);

    if (oIt != m_oWindows.end())
    {
        CUnknown00552F40 *po_Window = (*oIt).second;

        if (po_Window == m_poWindow)
            m_poWindow = NULL;
        m_oWindows.erase(oIt);
        if (po_Window)
            delete po_Window;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_00551940(long lId)
{
    CUnknownMap<long, CUnknown00552FD0 *>::iterator oIt = m_oOrbits.find(lId);

    if (oIt == m_oOrbits.end())
    {
        CUnknown00552FD0 *po_New = m_poPage->FUN_00554170(lId);

        if (po_New)
        {
            m_poOrbit = po_New;
            m_oOrbits[lId] = po_New;
            return true;
        }
    }
    return false;
}

bool CUnknown00550E90::FUN_00551A10(long lId)
{
    CUnknownMap<long, CUnknown00552FD0 *>::iterator oIt = m_oOrbits.find(lId);

    if (oIt != m_oOrbits.end())
    {
        CUnknown00552FD0 *po_Element = (*oIt).second;
        CUnknown005533E0 *po_First;

        while ((po_First = po_Element->FUN_00553300()) != NULL)
            FUN_00551BB0(po_First->m_lId);

        CUnknownMap<long, CUnknown005540F0 *>::iterator oParent = m_oPages.find(po_Element->m_lPage);

        if (oParent != m_oPages.end() && (*oParent).second->FUN_00554200(lId))
        {
            if (po_Element == m_poOrbit)
                m_poOrbit = NULL;
            m_oOrbits.erase(oIt);
            return true;
        }
    }
    return false;
}

bool CUnknown00550E90::FUN_00551AE0(long lId)
{
    CUnknownMap<long, CUnknown005533E0 *>::iterator oIt = m_oDiscs.find(lId);

    if (oIt == m_oDiscs.end())
    {
        CUnknown005533E0 *po_New = m_poOrbit->FUN_00553140(lId);

        if (po_New)
        {
            m_poDisc = po_New;
            m_oDiscs[lId] = po_New;
            return true;
        }
    }
    return false;
}

bool CUnknown00550E90::FUN_00551BB0(long lId)
{
    CUnknownMap<long, CUnknown005533E0 *>::iterator oIt = m_oDiscs.find(lId);

    if (oIt != m_oDiscs.end())
    {
        CUnknown005533E0 *po_Element = (*oIt).second;
        CUnknown00553C10 *po_First;

        while ((po_First = po_Element->FUN_00553750()) != NULL)
            FUN_00551DA0(po_First->m_lId);
        FUN_00552100(po_Element->m_poCenter->m_lId);
        if (po_Element->m_hSkin)
            m_oKilled.push_back(po_Element->m_hSkin);

        CUnknownMap<long, CUnknown00552FD0 *>::iterator oParent = m_oOrbits.find(po_Element->m_lOrbit);

        if (oParent != m_oOrbits.end() && (*oParent).second->FUN_00553250(lId))
        {
            if (po_Element == m_poDisc)
                m_poDisc = NULL;
            m_oDiscs.erase(oIt);
            return true;
        }
    }
    return false;
}

bool CUnknown00550E90::FUN_00551CD0(long lId)
{
    CUnknownMap<long, CUnknown00553C10 *>::iterator oIt = m_oButtonSets.find(lId);

    if (oIt == m_oButtonSets.end())
    {
        CUnknown00553C10 *po_New = m_poDisc->FUN_00553590(lId);

        if (po_New)
        {
            m_poButtonSet = po_New;
            m_oButtonSets[lId] = po_New;
            return true;
        }
    }
    return false;
}

bool CUnknown00550E90::FUN_00551DA0(long lId)
{
    CUnknownMap<long, CUnknown00553C10 *>::iterator oIt = m_oButtonSets.find(lId);

    if (oIt != m_oButtonSets.end())
    {
        CUnknown00553C10 *po_Element = (*oIt).second;
        CUnknown00554000 *po_First;

        while ((po_First = po_Element->FUN_00553F50()) != NULL)
            FUN_00551F80(po_First->m_lId);
        if (po_Element->m_hSeparator)
            m_oKilled.push_back(po_Element->m_hSeparator);

        CUnknownMap<long, CUnknown005533E0 *>::iterator oParent = m_oDiscs.find(po_Element->m_lDisc);

        if (oParent != m_oDiscs.end() && (*oParent).second->FUN_005536A0(lId))
        {
            if (po_Element == m_poButtonSet)
                m_poButtonSet = NULL;
            m_oButtonSets.erase(oIt);
            return true;
        }
    }
    return false;
}

bool CUnknown00550E90::FUN_00551EB0(long lId)
{
    CUnknownMap<long, CUnknown00554000 *>::iterator oIt = m_oButtons.find(lId);

    if (oIt == m_oButtons.end())
    {
        CUnknown00554000 *po_New = m_poButtonSet->FUN_00553D90(lId);

        if (po_New)
        {
            m_poButton = po_New;
            m_oButtons[lId] = po_New;
            return true;
        }
    }
    return false;
}

bool CUnknown00550E90::FUN_00551F80(long lId)
{
    CUnknownMap<long, CUnknown00554000 *>::iterator oIt = m_oButtons.find(lId);

    if (oIt != m_oButtons.end())
    {
        CUnknown00554000 *po_Element = (*oIt).second;

        CUnknownMap<long, CUnknown00553C10 *>::iterator oParent = m_oButtonSets.find(po_Element->m_lButtonSet);

        if (oParent != m_oButtonSets.end() && (*oParent).second->FUN_00553EA0(lId))
        {
            if (po_Element == m_poButton)
                m_poButton = NULL;
            m_oButtons.erase(oIt);
            return true;
        }
    }
    return false;
}

bool CUnknown00550E90::FUN_00552030(long lId)
{
    CUnknown00554000 *po_Button = m_poDisc->m_poCenter;

    if (m_oButtons.find(lId) == m_oButtons.end())
    {
        m_oButtons[lId] = po_Button;
        po_Button->m_lId = lId;
        po_Button->m_lButtonSet = m_poDisc->m_lId;
        po_Button->m_ucStatus = 0;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_00552100(long lId)
{
    CUnknownMap<long, CUnknown00554000 *>::iterator oIt = m_oButtons.find(lId);

    if (oIt != m_oButtons.end())
    {
        CUnknown00554000 *po_Button = (*oIt).second;

        if (po_Button == m_poButton)
            m_poButton = NULL;
        m_oButtons.erase(oIt);
        po_Button->m_lId = 0;
        po_Button->m_lButtonSet = 0;
        po_Button->m_ucStatus = 1;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_00552190(long lId)
{
    CUnknownMap<long, CUnknown005540F0 *>::iterator oIt = m_oPages.find(lId);

    if (oIt != m_oPages.end())
    {
        m_poPage = (*oIt).second;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_005521E0(long lId)
{
    CUnknownMap<long, CUnknown00552F40 *>::iterator oIt = m_oWindows.find(lId);

    if (oIt != m_oWindows.end())
    {
        m_poWindow = (*oIt).second;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_00552230(long lId)
{
    CUnknownMap<long, CUnknown00552FD0 *>::iterator oIt = m_oOrbits.find(lId);

    if (oIt != m_oOrbits.end())
    {
        m_poOrbit = (*oIt).second;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_00552280(long lId)
{
    CUnknownMap<long, CUnknown005533E0 *>::iterator oIt = m_oDiscs.find(lId);

    if (oIt != m_oDiscs.end())
    {
        m_poDisc = (*oIt).second;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_005522D0(long lId)
{
    CUnknownMap<long, CUnknown00553C10 *>::iterator oIt = m_oButtonSets.find(lId);

    if (oIt != m_oButtonSets.end())
    {
        m_poButtonSet = (*oIt).second;
        return true;
    }
    return false;
}

bool CUnknown00550E90::FUN_00552320(long lId)
{
    CUnknownMap<long, CUnknown00554000 *>::iterator oIt = m_oButtons.find(lId);

    if (oIt != m_oButtons.end())
    {
        m_poButton = (*oIt).second;
        return true;
    }
    return false;
}

HIE_tdxHandleToSuperObject CUnknown00550E90::FUN_00552370(void)
{
    HIE_tdxHandleToSuperObject                         hSuperObject = NULL;
    CUnknownList<HIE_tdxHandleToSuperObject>::iterator oIt = m_oKilled.begin();

    if (oIt != m_oKilled.end())
    {
        hSuperObject = *oIt;
        m_oKilled.erase(oIt);
    }
    return hSuperObject;
}

CUnknown00552F40 *CUnknown00550E90::FUN_005523B0(void)
{
    CUnknownMap<long, CUnknown00552F40 *>::iterator oIt = m_oWindows.begin();

    if (oIt != m_oWindows.end())
        return m_poWindow = (*oIt).second;
    return NULL;
}

CUnknown00552F40 *CUnknown00550E90::FUN_005523D0(void)
{
    CUnknownMap<long, CUnknown00552F40 *>::iterator oIt = m_oWindows.find(m_poWindow->m_lId);

    if (oIt != m_oWindows.end())
    {
        ++oIt;
        if (oIt != m_oWindows.end())
            return m_poWindow = (*oIt).second;
    }
    return NULL;
}

CUnknown00552F40 *CUnknown00550E90::FUN_00552420(void)
{
    CUnknownMap<long, CUnknown00552F40 *>::iterator oIt = m_oWindows.find(m_poWindow->m_lId);

    if (oIt != m_oWindows.end() && oIt != m_oWindows.begin())
        return m_poWindow = (*--oIt).second;
    return NULL;
}

CUnknown00552F40 *CUnknown00550E90::FUN_00552470(void)
{
    CUnknownMap<long, CUnknown00552F40 *>::iterator oIt = m_oWindows.end();

    if (oIt != m_oWindows.begin())
        return m_poWindow = (*--oIt).second;
    return NULL;
}
