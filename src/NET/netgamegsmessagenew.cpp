#include "NET/netgamesocket.hpp"

clGSMessage::clGSMessage(unsigned char ucType, unsigned char ucUnknownA, unsigned char ucUnknownC, unsigned char ucUnknownD, const clDataList *po_Data)
{
    m_ucUnknown8 = 0;
    m_ucType = ucType;
    m_ucUnknownA = ucUnknownA;
    m_ucUnknownC = ucUnknownC;
    m_ucUnknownD = ucUnknownD;
    if (po_Data)
        m_poData = new clDataList(po_Data);
    else
        m_poData = new clDataList;
}
