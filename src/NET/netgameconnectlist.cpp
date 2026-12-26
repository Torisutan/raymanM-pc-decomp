#include "NET/netgamesocket.hpp"
#include <iostream>

clConnectList::clConnectList(int iFlags, int iUnknown18, unsigned char ucUnknown1C, unsigned char ucUnknown1D, int iUnknown20)
{
    iFlags |= 0x10;
    m_iUnknown18 = iUnknown18;
    m_ucUnknown1C = ucUnknown1C;
    m_ucUnknown1D = ucUnknown1D;
    m_iUnknown20 = iUnknown20;
    m_iFlags = iFlags;
    m_poSocket = new CUnknown0056DC80(iFlags, iUnknown18, ucUnknown1C, ucUnknown1D, iUnknown20);
}

clConnectList::~clConnectList()
{
    delete m_poSocket;
}

int clConnectList::FUN_0056D410(unsigned short uwPort, int iMode)
{
    return m_poSocket->FUN_0056E2A0(uwPort, iMode);
}

int clConnectList::FUN_0056D420(int iIdOffset)
{
    clTCPClient   *po_Client;
    clConnectElem *po_Elem;

    po_Client = m_poSocket->FUN_0056E3D0();
    if (po_Client)
    {
        po_Elem = new clConnectElem(2, po_Client, m_poSocket, m_iUnknown18, m_ucUnknown1C, m_ucUnknown1D, m_iUnknown20, iIdOffset);
        insert(value_type(po_Elem->m_iId, po_Elem));
        return po_Elem->m_iId;
    }
    return 0;
}

int clConnectList::FUN_0056D5F0(void)
{
    int iId;

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (!(*oIt).second->FUN_0056CD00())
        {
            iId = (*oIt).first;
            erase(oIt);
            return iId;
        }
    }
    return 0;
}

bool clConnectList::FUN_0056D660(int iId)
{
    iterator oIt = find(iId);

    if (oIt != end())
    {
        erase(oIt);
        return true;
    }
    return false;
}

bool clConnectList::FUN_0056D6C0(int iId, char *szAddress)
{
    iterator oIt = find(iId);

    if (oIt != end())
    {
        if (m_iFlags & 2)
            strcpy(szAddress, (*oIt).second->m_a132_cAddress);
        else
            strcpy(szAddress, "");
        return true;
    }
    return false;
}

clMessage *clConnectList::FUN_0056D740(int *p_iId)
{
    clMessage *po_Message;

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        po_Message = (*oIt).second->FUN_0056D0B0();
        if (po_Message)
        {
            *p_iId = (*oIt).second->m_iId;
            return po_Message;
        }
    }
    return NULL;
}

clMessage *clConnectList::FUN_0056D7A0(int *p_iId)
{
    unsigned long  ulAddress = 0;
    unsigned short uwPort = 0;
    int            iUnknown0;
    int            iUnknown1;
    clConnectElem *po_Elem;
    clMessage     *po_Message;

    po_Message = m_poSocket->FUN_0056E5C0(&iUnknown0, &iUnknown1, &ulAddress, &uwPort);
    if (po_Message)
    {
        po_Elem = FUN_0056D8F0(ulAddress, uwPort);
        if (po_Elem)
        {
            po_Elem->FUN_0056D140(iUnknown1, iUnknown0);
            *p_iId = po_Elem->m_iId;
            return po_Message;
        }
        delete po_Message;
    }
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        po_Message = (*oIt).second->FUN_0056D0C0();
        if (po_Message)
        {
            *p_iId = (*oIt).second->m_iId;
            return po_Message;
        }
    }
    return NULL;
}

clMessage *clConnectList::FUN_0056D880(int *p_iId, unsigned char *p_ucUnknown)
{
    clMessage *po_Message;

    po_Message = FUN_0056D740(p_iId);
    *p_ucUnknown = 2;
    if (po_Message == NULL)
    {
        *p_ucUnknown = 8;
        po_Message = FUN_0056D7A0(p_iId);
    }
    return po_Message;
}

bool clConnectList::FUN_0056D8B0(int iId, clGameMessage *po_Message)
{
    iterator oIt = find(iId);

    if (oIt != end())
    {
        if (po_Message->m_ucUnknownA & 0x20)
            (*oIt).second->FUN_0056CF50(po_Message);
        else
            (*oIt).second->FUN_0056CF50(po_Message);
        return true;
    }
    return false;
}

clConnectElem *clConnectList::FUN_0056D8F0(unsigned long ulAddress, unsigned short uwPort)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt).second->m_ulAddress == ulAddress)
        {
            if ((*oIt).second->m_iPort == uwPort)
                return (*oIt).second;
            if ((*oIt).second->m_iPort == 0)
            {
                (*oIt).second->m_iPort = uwPort;
                return (*oIt).second;
            }
        }
    }
    return NULL;
}
