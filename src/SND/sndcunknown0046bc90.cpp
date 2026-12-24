#define _CRTIMP
#include <string.h>
#include "SND/sndcunknown0046bc90.hpp"

using namespace usnd;

usnd::CUnknown0046BC90::CUnknown0046BC90(const char *szFileName) : CUnknown00460530(szFileName)
{
    m_p_cBlock1 = m_a_cBlocks;
    m_p_cBlock2 = m_a_cBlocks + E_BlockSize;
    m_p_cEnd = m_a_cBlocks + 2 * E_BlockSize;
    m_p_cPos = m_p_cBlock1;
    m_uiPos = 0;
    if (f_bFillBlock1())
        f_bFillBlock2();
}

bool usnd::CUnknown0046BC90::FUN_0046BD50(char *p_cBlock)
{
    bool bFull = false;

    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        DWORD ulNbRead;

        ReadFile(m_hFile, p_cBlock, E_BlockSize, &ulNbRead, NULL);
        bFull = ulNbRead == E_BlockSize;
    }
    return bFull;
}

char *usnd::CUnknown0046BC90::FUN_0046BD80(void)
{
    char *p_cLf = strchr(m_p_cPos, '\n');
    char *p_cCr = strchr(m_p_cPos, '\r');
    char *p_cFound = NULL;

    if (p_cLf != m_p_cPos && p_cCr != m_p_cPos)
    {
        if (!p_cLf)
        {
            if (!p_cCr)
                p_cCr = m_p_cEnd;
        }
        else if (!p_cCr || p_cLf < p_cCr)
            p_cCr = p_cLf;
        p_cFound = p_cCr < m_p_cEnd ? p_cCr : m_p_cEnd;
    }
    return p_cFound;
}
