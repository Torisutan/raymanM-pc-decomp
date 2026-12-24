#include "SND/sndmpeg.hpp"

using namespace usnd;

usnd::CUnknown0049A660::CUnknown0049A660(void)
{
    int iMask = 1;

    m_uiOffset = 0;
    m_uiNbBitsRead = 0;
    m_uiWord = 0;
    m_p_uiBuffer = new unsigned int[4096];
    m_uiBit = 8;
    m_p_iMasks = new int[32];
    m_p_iMasks[0] = 0;
    for (int i = 1; i < 32; i++)
    {
        m_p_iMasks[i] = m_p_iMasks[i - 1] + iMask;
        iMask += iMask;
    }
}

usnd::CUnknown0049A660::~CUnknown0049A660()
{
    delete m_p_iMasks;
    delete m_p_uiBuffer;
}

unsigned int usnd::CUnknown0049A660::FUN_0049A6F0(unsigned int uiNbBits)
{
    unsigned int uiValue = 0;
    int iNbLeft = uiNbBits;
    unsigned int uiNb;
    int iPart;

    m_uiNbBitsRead += uiNbBits;
    while (iNbLeft > 0)
    {
        if (!m_uiBit)
        {
            m_uiBit = 8;
            m_uiWord++;
        }
        uiNb = ((unsigned int)iNbLeft < m_uiBit) ? iNbLeft : m_uiBit;
        iPart = m_p_uiBuffer[m_uiWord & 4095] & m_p_iMasks[m_uiBit];
        m_uiBit -= uiNb;
        iPart >>= m_uiBit;
        iNbLeft -= uiNb;
        uiValue |= iPart << iNbLeft;
    }
    return uiValue;
}

unsigned int usnd::CUnknown0049A660::FUN_0049A760(void)
{
    unsigned int uiValue;

    m_uiNbBitsRead++;
    if (!m_uiBit)
    {
        m_uiBit = 8;
        m_uiWord++;
    }
    uiValue = m_p_uiBuffer[m_uiWord & 4095] & m_p_iMasks[m_uiBit];
    m_uiBit--;
    uiValue >>= m_uiBit;
    return uiValue;
}

void usnd::CUnknown0049A660::FUN_0049A7B0(unsigned int uiValue)
{
    m_p_uiBuffer[m_uiOffset] = uiValue;
    m_uiOffset = (m_uiOffset + 1) & 4095;
}

void usnd::CUnknown0049A660::FUN_0049A7D0(unsigned int uiNbBits)
{
    m_uiNbBitsRead -= uiNbBits;
    m_uiBit += uiNbBits;
    while (m_uiBit >= 8)
    {
        m_uiBit -= 8;
        m_uiWord--;
    }
}

void usnd::CUnknown0049A660::FUN_0049A800(unsigned int uiNbBytes)
{
    m_uiNbBitsRead -= uiNbBytes << 3;
    m_uiWord -= uiNbBytes;
}
