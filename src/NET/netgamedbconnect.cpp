#include "NET/netgamedb.hpp"
#include <string.h>

static bool gs_bConnect = true;

CUnknown005619D0::CUnknown005619D0(const char *szName, const char *szAddress, int iPort, int iType, const char *szUnknown144) : clConnectElem(2, 45, 1, 6, 90)
{
    strncpy(m_a32_cName, szName, sizeof(m_a32_cName));
    strncpy(m_a129_cAddress, szAddress, sizeof(m_a129_cAddress));
    strncpy(m_a33_cUnknown144, szUnknown144, sizeof(m_a33_cUnknown144));
    m_iDBPort = iPort;
    m_bConnected = false;
    if (gs_bConnect)
        FUN_00561B10();
    m_iDBPort = iPort;
}
