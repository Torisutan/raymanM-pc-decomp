#include <winsock2.h>
#include "NET/netgamedb.hpp"
#include <stdio.h>
#include <string.h>

clBaseList::clBaseList(void)
{
    strcpy(m_a33_cName, "");
    m_ucMode = 3;
    m_poMain = NULL;
    m_poBackup = NULL;
    m_iDelay = 10;
}

CUnknown00563BA0::CUnknown00563BA0(const char *szPlayer, clFieldList *po_Fields)
{
    if (strcmp(po_Fields->m_a30_cSetProc, "") != 0)
    {
        char szText[1024];

        m_ucMode = 2;
        sprintf(szText, "{call %s(", po_Fields->m_a30_cSetProc);
        FUN_00562FD0(szText);
        FUN_00562FD0("?", szPlayer, 1, 1, strlen(szPlayer), 16);
        for (clFieldList::iterator oIt = po_Fields->begin(); oIt != po_Fields->end(); ++oIt)
        {
            switch ((*oIt)->m_iType)
            {
            case 1:
                FUN_00562FD0(", ?", (*oIt)->m_p_cData, 4, 4, 4, 0);
                break;
            case 2:
                FUN_00562FD0(", ?", (*oIt)->m_p_cData, 7, 6, 4, 0);
                break;
            case 3:
                FUN_00562FD0(", ?", (*oIt)->m_p_cData, 1, 12, strlen((*oIt)->m_p_cData), (*oIt)->m_iSize);
                break;
            case 4:
                FUN_00562FD0(", ?", (*oIt)->m_p_cData, -2, -3, (*oIt)->m_iSize, (*oIt)->m_iSize);
                break;
            }
        }
        FUN_00562FD0(")}");
    }
}

CUnknown00563D40::CUnknown00563D40(int iPlayer, const char *szPlayer, clFieldList *po_Fields)
{
    if (strcmp(po_Fields->m_a30_cGetProc, "") != 0)
    {
        char szText[1024];

        m_iPlayer = iPlayer;
        m_ucMode = 1;
        sprintf(szText, "{call %s(?)}", po_Fields->m_a30_cGetProc);
        FUN_00562FD0(szText, szPlayer, 1, 1, strlen(szPlayer), 16);
    }
}
