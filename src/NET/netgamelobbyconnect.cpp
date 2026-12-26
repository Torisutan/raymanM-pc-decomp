#include "NET/netgamelobby.hpp"
#include <string.h>

extern CUnknown00567BE0 *g_poUnknown00766240;

bool CUnknown005684D0::FUN_005684D0(const char *szAddress, int iPort)
{
    strcpy(m_a132_cServer, szAddress);
    m_iServerPort = iPort;
    return FUN_0056CCA0(m_a132_cServer, m_iServerPort);
}

bool CUnknown005684D0::FUN_00568510(unsigned char ucType, clDataList *po_Data)
{
    clGSMessage *po_Message = new clGSMessage(ucType, 0, 9, 2, po_Data);

    if (g_poUnknown00766240->m_poLog)
        g_poUnknown00766240->m_poLog->FUN_0056EEA0(5, "ARENA", "DEBUG", "SEND", po_Message);
    FUN_0056CE50(po_Message);
    delete po_Message;
    return true;
}
