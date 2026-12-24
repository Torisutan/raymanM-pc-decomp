#include "ORB/ORB.hpp"

CUnknown00553C10::CUnknown00553C10(long lId, long lDisc)
{
    m_lId = lId;
    m_lDisc = lDisc;
    m_xAngle = 0.0f;
    m_xStartAngle = 0.0f;
    m_lUnknown14 = 0;
    m_hSeparator = NULL;
}

CUnknown00553C10::~CUnknown00553C10()
{
    CUnknownList<CUnknown00554000 *>::iterator oIt;

    for (oIt = m_oButtons.begin(); oIt != m_oButtons.end(); ++oIt)
        delete *oIt;
}

CUnknown00554000 *CUnknown00553C10::FUN_00553D90(long lId)
{
    CUnknownList<CUnknown00554000 *>::iterator oEnd = m_oButtons.end();
    CUnknownList<CUnknown00554000 *>::iterator oIt = _STL::find_if(m_oButtons.begin(), oEnd, CUnknownOrbId(lId));

    CUnknown00554000 *po_New;

    if (oIt == oEnd)
    {
        po_New = new CUnknown00554000(lId, m_lId);
        m_oButtons.push_back(po_New);
        return po_New;
    }
    return NULL;
}

bool CUnknown00553C10::FUN_00553EA0(long lId)
{
    CUnknownList<CUnknown00554000 *>::iterator oEnd = m_oButtons.end();
    CUnknownList<CUnknown00554000 *>::iterator oIt = _STL::find_if(m_oButtons.begin(), oEnd, CUnknownOrbId(lId));

    if (oIt != oEnd)
    {
        if (*oIt)
            delete *oIt;
        m_oButtons.erase(oIt);
        return true;
    }
    return false;
}

CUnknown00554000 *CUnknown00553C10::FUN_00553F50(void)
{
    m_oIt = m_oButtons.begin();
    if (m_oIt == m_oButtons.end())
        return NULL;
    return *m_oIt;
}

CUnknown00554000 *CUnknown00553C10::FUN_00553F70(void)
{
    CUnknownList<CUnknown00554000 *>::iterator oEnd = m_oButtons.end();

    if (m_oIt == oEnd)
        return NULL;
    ++m_oIt;
    if (m_oIt == oEnd)
        return NULL;
    return *m_oIt;
}

CUnknown00554000 *CUnknown00553C10::FUN_00553FA0(void)
{
    if (m_oIt == m_oButtons.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

CUnknown00554000 *CUnknown00553C10::FUN_00553FC0(void)
{
    if (m_oIt == m_oButtons.end())
        return NULL;
    return *m_oIt;
}

CUnknown00554000 *CUnknown00553C10::FUN_00553FE0(void)
{
    m_oIt = m_oButtons.end();
    if (m_oIt == m_oButtons.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}
