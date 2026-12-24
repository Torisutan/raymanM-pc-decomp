#include "NET/netgamesocket.hpp"

extern int g_iConnectId;

clConnectElem::clConnectElem(int iFlags, clTCPClient *po_Client, CUnknown0056DC80 *po_Parent, int iUnknown4, unsigned char ucUnknown8, unsigned char ucUnknown9, int iUnknownC, int iIdOffset)
{
    m_iId = g_iConnectId + iIdOffset;
    g_iConnectId++;
    m_poParent = po_Parent;
    m_iUnknown4 = iUnknown4;
    m_ucUnknown8 = ucUnknown8;
    m_ucUnknown9 = ucUnknown9;
    m_iUnknownC = iUnknownC;
    m_iFlags = iFlags;
    m_ulAddress = 0;
    m_iUnknown2C = 0;
    m_iUnknown30 = 0;
    m_iUnknown34 = 0;
    m_iUnknown38 = 99999;
    m_iUnknown3C = 500;
    m_iUnknown90 = 0;
    m_poSocket = new CUnknown0056DC80(iFlags, po_Client, iUnknown4, ucUnknown8, ucUnknown9, iUnknownC);
    m_poSocket->FUN_0056E9F0(m_a132_cAddress);
    m_ulAddress = ntohl(inet_addr(m_a132_cAddress));
    m_iPort = 0;
}
