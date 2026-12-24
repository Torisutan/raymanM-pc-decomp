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

void CMsgQueue::FUN_005651B0(CCurMessage *po_Message)
{
    if (WaitForSingleObject(m_hMutex, INFINITE) == WAIT_OBJECT_0)
    {
        m_oMessages.push_back(po_Message);
        ReleaseMutex(m_hMutex);
    }
}
