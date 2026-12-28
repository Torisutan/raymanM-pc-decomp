#include "NET/netgame.hpp"

CMsgQueue::CMsgQueue(void)
{
    m_hMutex = CreateMutex(NULL, FALSE, NULL);
}

CMsgQueue::~CMsgQueue()
{
    CloseHandle(m_hMutex);
    for (_STL::list<CCurMessage *, ExtAlloc::Allocator<CCurMessage *> >::iterator oIt = m_oMessages.begin(); oIt != m_oMessages.end(); oIt++)
        delete *oIt;
}

CCurMessage *CMsgQueue::FUN_00564D90(unsigned char ucType)
{
    if (WaitForSingleObject(m_hMutex, INFINITE) == WAIT_OBJECT_0)
    {
        for (_STL::list<CCurMessage *, ExtAlloc::Allocator<CCurMessage *> >::iterator oIt = m_oMessages.begin(); oIt != m_oMessages.end(); ++oIt)
        {
            CCurMessage *po_Message = *oIt;

            if (po_Message->m_ucType == 0xD1)
            {
                unsigned short wLobby;

                po_Message->m_poData->FUN_00558520((short *)&wLobby, 0);
                if (wLobby == ucType)
                {
                    m_oMessages.erase(oIt);
                    ReleaseMutex(m_hMutex);
                    return po_Message;
                }
                if (wLobby == 0x26 || wLobby == 0x27)
                {
                    clDataList oAnswer;
                    unsigned short wAnswered;

                    po_Message->m_poData->FUN_00558140(&oAnswer, 1);
                    oAnswer.FUN_00558520((short *)&wAnswered, 0);
                    if (wAnswered == ucType)
                    {
                        m_oMessages.erase(oIt);
                        ReleaseMutex(m_hMutex);
                        return po_Message;
                    }
                }
            }
            if (po_Message->m_ucType == ucType)
            {
                m_oMessages.erase(oIt);
                ReleaseMutex(m_hMutex);
                return po_Message;
            }
            if (po_Message->m_ucType == 0x26 || po_Message->m_ucType == 0x27)
            {
                unsigned char ucSub;

                if (!po_Message->m_poData->FUN_00558740(&ucSub, 1, 0))
                    po_Message->m_poData->FUN_00558630((char *)&ucSub, 0);
                if (ucSub == ucType)
                {
                    m_oMessages.erase(oIt);
                    ReleaseMutex(m_hMutex);
                    return po_Message;
                }
            }
        }
        ReleaseMutex(m_hMutex);
        return NULL;
    }
    else
        return NULL;
}

unsigned char CMsgQueue::FUN_00564FD0(void)
{
    _STL::list<CCurMessage *, ExtAlloc::Allocator<CCurMessage *> >::iterator oIt;

    if (WaitForSingleObject(m_hMutex, INFINITE) == WAIT_OBJECT_0)
    {
        oIt = m_oMessages.begin();
        if (oIt != m_oMessages.end())
        {
            CCurMessage *po_Message = *oIt;

            if (po_Message->m_ucType == 0xD1)
            {
                unsigned short wType;

                po_Message->m_poData->FUN_00558520((short *)&wType, 0);
                if (wType == 0x26 || wType == 0x27)
                {
                    clDataList oList;
                    unsigned short wSubType;

                    po_Message->m_poData->FUN_00558140(&oList, 1);
                    oList.FUN_00558520((short *)&wSubType, 0);
                    ReleaseMutex(m_hMutex);
                    return (unsigned char)wSubType;
                }
                ReleaseMutex(m_hMutex);
                return (unsigned char)wType;
            }
            if (po_Message->m_ucType == 0x26 || po_Message->m_ucType == 0x27)
            {
                char ucSub;

                po_Message->m_poData->FUN_00558740(&ucSub, 1, 0);
                ReleaseMutex(m_hMutex);
                return ucSub;
            }
            ReleaseMutex(m_hMutex);
            return po_Message->m_ucType;
        }
        ReleaseMutex(m_hMutex);
    }
    return 0;
}

void CMsgQueue::FUN_005651B0(CCurMessage *po_Message)
{
    if (WaitForSingleObject(m_hMutex, INFINITE) == WAIT_OBJECT_0)
    {
        m_oMessages.push_back(po_Message);
        ReleaseMutex(m_hMutex);
    }
}
