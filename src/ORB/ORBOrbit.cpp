#include "ORB/ORB.hpp"

CUnknown00552FD0::CUnknown00552FD0(long lId, long lPage)
{
    m_lId = lId;
    m_lPage = lPage;
    m_lUnknownC = 0;
    m_xUnknown10 = 0.0f;
    m_oIt = m_oDiscs.begin();
}

CUnknown00552FD0::~CUnknown00552FD0()
{
    CUnknownList<CUnknown005533E0 *>::iterator oIt;

    for (oIt = m_oDiscs.begin(); oIt != m_oDiscs.end(); ++oIt)
        delete *oIt;
}

CUnknown005533E0 *CUnknown00552FD0::FUN_00553140(long lId)
{
    CUnknownList<CUnknown005533E0 *>::iterator oEnd = m_oDiscs.end();
    CUnknownList<CUnknown005533E0 *>::iterator oIt = _STL::find_if(m_oDiscs.begin(), oEnd, CUnknownOrbId(lId));

    CUnknown005533E0 *po_New;

    if (oIt == oEnd)
    {
        po_New = new CUnknown005533E0(lId, m_lId);
        m_oDiscs.push_back(po_New);
        return po_New;
    }
    return NULL;
}

bool CUnknown00552FD0::FUN_00553250(long lId)
{
    CUnknownList<CUnknown005533E0 *>::iterator oEnd = m_oDiscs.end();
    CUnknownList<CUnknown005533E0 *>::iterator oIt = _STL::find_if(m_oDiscs.begin(), oEnd, CUnknownOrbId(lId));

    if (oIt != oEnd)
    {
        if (*oIt)
            delete *oIt;
        m_oDiscs.erase(oIt);
        return true;
    }
    return false;
}

CUnknown005533E0 *CUnknown00552FD0::FUN_00553300(void)
{
    m_oIt = m_oDiscs.begin();
    if (m_oIt == m_oDiscs.end())
        return NULL;
    return *m_oIt;
}

CUnknown005533E0 *CUnknown00552FD0::FUN_00553320(void)
{
    CUnknownList<CUnknown005533E0 *>::iterator oEnd = m_oDiscs.end();

    if (m_oIt == oEnd)
        return NULL;
    ++m_oIt;
    if (m_oIt == oEnd)
        return NULL;
    return *m_oIt;
}

CUnknown005533E0 *CUnknown00552FD0::FUN_00553350(void)
{
    if (m_oIt == m_oDiscs.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

CUnknown005533E0 *CUnknown00552FD0::FUN_00553370(void)
{
    if (m_oIt == m_oDiscs.end())
        return NULL;
    return *m_oIt;
}

CUnknown005533E0 *CUnknown00552FD0::FUN_00553390(void)
{
    m_oIt = m_oDiscs.end();
    if (m_oIt == m_oDiscs.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

void CUnknown00552FD0::FUN_005533B0(void)
{
    for (CUnknownList<CUnknown005533E0 *>::iterator oIt = m_oDiscs.begin(); oIt != m_oDiscs.end(); ++oIt)
        (*oIt)->FUN_00553800();
}
