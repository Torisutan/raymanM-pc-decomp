#include "SND/sndsampledata.hpp"

using namespace usnd;

void FUN_00494B70(void);

usnd::CUnknown0048E5A0::CUnknown0048E5A0(void) : m_pcBuffer(NULL), m_pcRead(NULL), m_pcWrite(NULL), m_bEmpty(true), m_pcEnd(NULL)
{
}

usnd::CUnknown0048E5A0::~CUnknown0048E5A0()
{
    if (m_pcBuffer)
    {
        if (!VirtualFree(m_pcBuffer, 0, MEM_DECOMMIT))
            FUN_00494B70();
        m_pcBuffer = NULL;
    }
}

unsigned int usnd::CUnknown0048E5A0::FUN_0048E630(void **p_pvData)
{
    CCritSectUser o_User(m_oCritSect);
    unsigned int uiSize;

    *p_pvData = m_pcWrite;
    if (m_pcWrite < m_pcRead)
        uiSize = m_pcRead - m_pcWrite;
    else
        uiSize = m_pcEnd - m_pcWrite;
    return uiSize;
}

void usnd::CUnknown0048E5A0::FUN_0048E680(unsigned int uiSize)
{
    CCritSectUser o_User(m_oCritSect);

    m_pcWrite += uiSize;
    if (m_pcWrite == m_pcEnd)
        m_pcWrite = m_pcBuffer;
    if (uiSize > 0)
        m_bEmpty = false;
}

unsigned int usnd::CUnknown0048E5A0::FUN_0048E6D0(void **p_pvData)
{
    CCritSectUser o_User(m_oCritSect);
    unsigned int uiSize;

    *p_pvData = m_pcRead;
    if (m_pcRead < m_pcWrite)
        uiSize = m_pcWrite - m_pcRead;
    else
    {
        if (m_bEmpty)
            return 0;
        uiSize = m_pcEnd - m_pcRead;
    }
    return uiSize;
}

void usnd::CUnknown0048E5A0::FUN_0048E740(unsigned int uiSize)
{
    CCritSectUser o_User(m_oCritSect);

    m_pcRead += uiSize;
    if (m_pcRead == m_pcEnd)
        m_pcRead = m_pcBuffer;
    if (m_pcRead == m_pcWrite)
        m_bEmpty = true;
}

bool usnd::CUnknown0048E5A0::FUN_0048E790(void)
{
    return !m_bEmpty && m_pcWrite == m_pcRead;
}
