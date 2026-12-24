#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include <stdio.h>

extern CUnknown0056EDA0 *g_poUnknown0076621C;

bool CUnknown005619D0::FUN_00561B10(void)
{
    clDataList oList;

    FUN_00576520("m_szAddress=%s\n", m_a129_cAddress);

    bool bOk = FUN_0056CCA0(m_a129_cAddress, m_iDBPort);

    if (bOk)
    {
        char szText[1024];

        oList.FUN_00557C50(m_a33_cUnknown144);
        oList.FUN_00557C50(m_a32_cName);
        FUN_00561CD0(2, 2, &oList);
        sprintf(szText, "Connection with database (address=%s port=%d name=%s)", m_a129_cAddress, m_iDBPort, m_a32_cName);
        g_poUnknown0076621C->FUN_0056F8F0(0, m_a32_cName, "DATABASE", "COMMENTS", szText);
        g_poUnknown0076621C->FUN_0056FD50(szText);
        m_bConnected = true;
    }
    return bOk;
}
