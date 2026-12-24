#include "NET/netgamedb.hpp"
#include <time.h>

clDBMessage::clDBMessage(int iId, unsigned char ucType, const clDataList *po_Data)
{
    m_iId = iId;
    m_ucType = ucType;
    m_poData = new clDataList(po_Data);
    m_iTime = time(NULL) + 30;
}

clDBMessage::~clDBMessage()
{
    delete m_poData;
}
