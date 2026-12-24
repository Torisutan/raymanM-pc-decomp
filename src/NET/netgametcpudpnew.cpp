#include "NET/netgamesocket.hpp"

CUnknown0056DC80::CUnknown0056DC80(int iFlags, clTCPClient *po_Client, int iUnknown34, unsigned char ucUnknown38, unsigned char ucUnknown39, int iTimeout)
{
    m_iFlags = iFlags;
    m_bUnknown40 = iUnknown34 > 0 ? true : false;
    m_iTime = time(NULL);
    m_iUnknown34 = iUnknown34;
    m_ucUnknown38 = ucUnknown38;
    m_ucUnknown39 = ucUnknown39;
    m_poProtocol = po_Client;
    m_poUDP = NULL;
    m_poProtocol->FUN_005759A0(iTimeout);
}
