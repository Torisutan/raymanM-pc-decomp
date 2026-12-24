#include "NET/netgamesocket.hpp"

clMemoryElement::clMemoryElement(void)
{
    m_p_cBuffer = (char *)FUN_0049CB30(C_iSize);
    m_iRead = 0;
    m_iWrite = 0;
    m_bError = m_p_cBuffer == NULL;
}

clMemoryElement::~clMemoryElement()
{
    if (m_p_cBuffer)
        FUN_0049CB70(m_p_cBuffer);
}

bool clMemoryElement::FUN_00576590(const char *p_cData, int *p_iSize)
{
    int iNb;

    if (m_bError)
        return false;
    iNb = C_iSize - m_iWrite;
    if (iNb > *p_iSize)
        iNb = *p_iSize;
    memcpy(m_p_cBuffer + m_iWrite, p_cData, iNb);
    *p_iSize -= iNb;
    m_iWrite += iNb;
    return true;
}

bool clMemoryElement::FUN_005765F0(int *p_iSize, char *p_cData)
{
    int iNb;

    if (m_bError)
        return false;
    iNb = m_iWrite - m_iRead;
    if (iNb > *p_iSize)
        iNb = *p_iSize;
    memcpy(p_cData, m_p_cBuffer + m_iRead, iNb);
    *p_iSize -= iNb;
    return true;
}

bool clMemoryElement::FUN_00576640(int *p_iSize, char *p_cData)
{
    int iNb;

    if (m_bError)
        return false;
    iNb = m_iWrite - m_iRead;
    if (iNb > *p_iSize)
        iNb = *p_iSize;
    memcpy(p_cData, m_p_cBuffer + m_iRead, iNb);
    *p_iSize -= iNb;
    m_iRead += iNb;
    return true;
}

bool clMemoryElement::FUN_005766A0(void)
{
    return m_iRead == m_iWrite ? true : false;
}

clFifo::clFifo(void)
{
    m_iSize = 0;
}

bool clFifo::FUN_00576720(const char *p_cData, int iSize)
{
    int iLeft = iSize;

    while (iLeft)
    {
        if (!empty())
            (*rbegin())->FUN_00576590(p_cData + iSize - iLeft, &iLeft);
        if (iLeft)
            push_back(new clMemoryElement);
    }
    m_iSize += iSize;
    return true;
}

bool clFifo::FUN_005767D0(int iSize, char *p_cData)
{
    int iLeft;

    if (iSize <= m_iSize)
    {
        iLeft = iSize;
        while (iLeft && !empty())
        {
            front()->FUN_00576640(&iLeft, p_cData + iSize - iLeft);
            if (front()->FUN_005766A0())
                erase(begin());
        }
        m_iSize += iLeft - iSize;
        return true;
    }
    return false;
}

bool clFifo::FUN_00576860(int iSize, char *p_cData)
{
    int iLeft = iSize;

    for (iterator oIt = begin(); oIt != end() && iLeft; ++oIt)
        (*oIt)->FUN_005765F0(&iLeft, p_cData + iSize - iLeft);
    if (iLeft == 0)
        return true;
    return false;
}

bool clFifo::FUN_005768C0(void)
{
    iterator oIt = begin();

    while (oIt != end())
        oIt = erase(oIt);
    m_iSize = 0;
    return true;
}
