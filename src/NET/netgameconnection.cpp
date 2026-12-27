#include <winsock2.h>
#include "NET/netgame.hpp"

CCurMessage::CCurMessage(unsigned char ucType, const clDataList *po_Data)
{
    m_ucType = ucType;
    m_poData = new clDataList(po_Data);
    m_iUnknownC = 0;
    m_iUnknown10 = 0;
    m_iUnknown14 = 0;
}

CCurMessage::CCurMessage(const CCurMessage &r_oMessage)
{
    m_ucType = r_oMessage.m_ucType;
    m_poData = new clDataList(r_oMessage.m_poData);
    m_iUnknownC = r_oMessage.m_iUnknownC;
    m_iUnknown10 = r_oMessage.m_iUnknown10;
    m_iUnknown14 = r_oMessage.m_iUnknown14;
}

CCurMessage::~CCurMessage()
{
    delete m_poData;
}

CConnection::CConnection(void)
{
    m_poUnknown4 = NULL;
    strcpy(m_a132_cAddress, "");
    m_iPort = 0;
    m_iUnknown8 = 0;
    m_iUnknownC = 0;
}

CConnection::~CConnection()
{
    delete m_poUnknown4;
    m_poUnknown4 = NULL;
}

bool CConnection::FUN_005653C0(const char *szAddress, unsigned short uwPort, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5)
{
    if (m_poUnknown4)
    {
        delete m_poUnknown4;
        m_poUnknown4 = NULL;
    }
    m_poUnknown4 = new clConnectElem(0x22, iUnknown3, 4, iUnknown2, 180);

    bool bOk = m_poUnknown4->FUN_0056CCA0(szAddress, uwPort) == true;

    strcpy(m_a132_cAddress, szAddress);
    m_iPort = uwPort;
    m_iUnknown8 = iUnknown4;
    m_iUnknownC = iUnknown5;
    return bOk;
}

bool CConnection::FUN_00565490(void)
{
    if (m_poUnknown4)
    {
        delete m_poUnknown4;
        m_poUnknown4 = NULL;
    }
    return true;
}

bool CConnection::FUN_005654C0(void)
{
    if (m_poUnknown4)
        return (m_poUnknown4->FUN_0056CD00() == 1) ? true : false;
    return false;
}

bool CConnection::FUN_005654E0(unsigned char ucType, unsigned char ucUnknown1, clDataList *po_Data)
{
    if (m_poUnknown4)
    {
        clGSMessage *po_Message = new clGSMessage(ucType, 0, 4, ucUnknown1, po_Data);

        m_poUnknown4->FUN_0056CE50(po_Message);
        delete po_Message;
        return true;
    }
    return false;
}

CCurMessage *CConnection::FUN_00565580(void)
{
    if (m_poUnknown4)
    {
        clGSMessage *po_Message = (clGSMessage *)m_poUnknown4->FUN_0056D0B0();

        if (po_Message)
        {
            CCurMessage *po_CurMessage = new CCurMessage(po_Message->m_ucType, po_Message->m_poData);

            delete po_Message;
            return po_CurMessage;
        }
    }
    return NULL;
}

CConnectionList::~CConnectionList()
{
    strcpy(m_a132_cName, "");
    clear();
}

CConnectionList::CConnectionList(void)
{
}

bool CConnectionList::FUN_00565840(char *szAddress, unsigned short uwPort, int iUnknown2, int iUnknown3, int iId, int iUnknown5)
{
    CConnection *po_Connection = FUN_00565AC0(iId);

    if (!po_Connection)
    {
        po_Connection = new CConnection;
        if (po_Connection->FUN_005653C0(szAddress, uwPort, iUnknown2, iUnknown3, iId, iUnknown5))
        {
            iterator oIt;

            for (oIt = begin(); oIt != end() && iId >= (*oIt)->m_iUnknown8; oIt++)
                ;
            insert(oIt, po_Connection);
            return true;
        }
        delete po_Connection;
    }
    return false;
}

bool CConnectionList::FUN_00565910(int iId)
{
    iterator oIt;

    for (oIt = begin(); oIt != end(); oIt++)
    {
        if ((*oIt)->m_iUnknown8 == iId)
            break;
        if ((*oIt)->m_iUnknown8 > iId)
            return false;
    }
    if (oIt == end())
        return false;
    erase(oIt);
    return true;
}

int CConnectionList::FUN_00565960(void)
{
    for (iterator oIt = begin(); oIt != end(); oIt++)
    {
        if (!(*oIt)->FUN_005654C0())
            return (*oIt)->m_iUnknown8;
    }
    return 0;
}

bool CConnectionList::FUN_00565990(int iId, unsigned char ucType, unsigned char ucUnknown2, clDataList *po_Data)
{
    CConnection *po_Connection = FUN_00565AC0(iId);

    if (po_Connection)
        return po_Connection->FUN_005654E0(ucType, ucUnknown2, po_Data);
    return false;
}

CCurMessage *CConnectionList::FUN_005659C0(void)
{
    CCurMessage *po_Message;

    for (iterator oIt = begin(); oIt != end(); oIt++)
    {
        po_Message = (*oIt)->FUN_00565580();

        if (po_Message)
            m_oMessages.push_back(po_Message);
    }
    if (m_oMessages.size() > 0)
    {
        po_Message = new CCurMessage(**m_oMessages.begin());
        m_oMessages.pop_front();
        return po_Message;
    }
    return NULL;
}

CConnection *CConnectionList::FUN_00565AC0(int iId)
{
    for (iterator oIt = begin(); oIt != end(); oIt++)
    {
        if ((*oIt)->m_iUnknown8 == iId)
            return *oIt;
        if ((*oIt)->m_iUnknown8 > iId)
            break;
    }
    return NULL;
}
