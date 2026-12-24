#include "NET/netgame.hpp"

CCurMessage::CCurMessage(unsigned char ucType, const clDataList *po_Data)
{
    m_ucType = ucType;
    m_poData = new clDataList(po_Data);
    m_iUnknownC = 0;
    m_iUnknown10 = 0;
    m_iUnknown14 = 0;
}

CCurMessage::~CCurMessage()
{
    delete m_poData;
}
