#include "ORB/ORB.hpp"

CUnknown005540F0::CUnknown005540F0(long lId, long lBackPage)
{
    m_lId = lId;
    m_lBackPage = lBackPage;
    m_lUnknown10 = 0;
    m_poOrbit = NULL;
    m_szName = NULL;
}

CUnknown005540F0::~CUnknown005540F0()
{
    if (m_poOrbit)
        delete m_poOrbit;
}

CUnknown00552FD0 *CUnknown005540F0::FUN_00554170(long lId)
{
    if (m_poOrbit == NULL)
    {
        m_poOrbit = new CUnknown00552FD0(lId, m_lId);
        return m_poOrbit;
    }
    return NULL;
}

bool CUnknown005540F0::FUN_00554200(long lId)
{
    if (m_poOrbit)
    {
        delete m_poOrbit;
        m_poOrbit = NULL;
        return true;
    }
    return false;
}

void CUnknown005540F0::FUN_00554230(void)
{
    if (m_poOrbit)
        m_poOrbit->FUN_005533B0();
}
