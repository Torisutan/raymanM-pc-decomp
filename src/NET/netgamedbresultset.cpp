#include "NET/netgamedb.hpp"

clSimpleResultSet::clSimpleResultSet(int iId, const CUnknown00562C40 *po_Result)
{
    m_iId = iId;
    m_poResult = new CUnknown00562C40(po_Result);
}

clSimpleResultSet::~clSimpleResultSet()
{
    delete m_poResult;
}
