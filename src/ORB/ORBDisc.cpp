#include "ORB/ORB.hpp"

CUnknown005533E0::CUnknown005533E0(long lId, long lOrbit)
{
    m_lId = lId;
    m_lOrbit = lOrbit;
    m_lUnknownC = 0;
    m_xStartAngle = 0.0f;
    m_hSkin = NULL;
    m_szName = NULL;
    m_poCenter = new CUnknown00554000(0, 0);
    m_poCenter->m_ucUnknownC = 1;
    m_poCenter->m_ucStatus = 1;
}

CUnknown005533E0::~CUnknown005533E0()
{
    CUnknownList<CUnknown00553C10 *>::iterator oIt;

    delete m_poCenter;
    for (oIt = m_oButtonSets.begin(); oIt != m_oButtonSets.end(); ++oIt)
        delete *oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_00553590(long lId)
{
    CUnknownList<CUnknown00553C10 *>::iterator oEnd = m_oButtonSets.end();
    CUnknownList<CUnknown00553C10 *>::iterator oIt = _STL::find_if(m_oButtonSets.begin(), oEnd, CUnknownOrbId(lId));

    CUnknown00553C10 *po_New;

    if (oIt == oEnd)
    {
        po_New = new CUnknown00553C10(lId, m_lId);
        m_oButtonSets.push_back(po_New);
        return po_New;
    }
    return NULL;
}

bool CUnknown005533E0::FUN_005536A0(long lId)
{
    CUnknownList<CUnknown00553C10 *>::iterator oEnd = m_oButtonSets.end();
    CUnknownList<CUnknown00553C10 *>::iterator oIt = _STL::find_if(m_oButtonSets.begin(), oEnd, CUnknownOrbId(lId));

    if (oIt != oEnd)
    {
        if (*oIt)
            delete *oIt;
        m_oButtonSets.erase(oIt);
        return true;
    }
    return false;
}

CUnknown00553C10 *CUnknown005533E0::FUN_00553750(void)
{
    m_oIt = m_oButtonSets.begin();
    if (m_oIt == m_oButtonSets.end())
        return NULL;
    return *m_oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_00553770(void)
{
    CUnknownList<CUnknown00553C10 *>::iterator oEnd = m_oButtonSets.end();

    if (m_oIt == oEnd)
        return NULL;
    ++m_oIt;
    if (m_oIt == oEnd)
        return NULL;
    return *m_oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_005537A0(void)
{
    if (m_oIt == m_oButtonSets.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_005537C0(void)
{
    if (m_oIt == m_oButtonSets.end())
        return NULL;
    return *m_oIt;
}

CUnknown00553C10 *CUnknown005533E0::FUN_005537E0(void)
{
    m_oIt = m_oButtonSets.end();
    if (m_oIt == m_oButtonSets.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}
