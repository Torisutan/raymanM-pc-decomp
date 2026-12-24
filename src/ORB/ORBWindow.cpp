#include "ORB/ORB.hpp"

CUnknown00552F40::CUnknown00552F40(long lId)
{
    m_lId = lId;
    m_szName = NULL;
    m_ucStatus = 0;
}

CUnknown00552F40::~CUnknown00552F40()
{
}

void CUnknown00552F40::FUN_00552FA0(unsigned char ucFlag)
{
    m_ucStatus |= ucFlag;
}

void CUnknown00552F40::FUN_00552FB0(unsigned char ucFlag)
{
    m_ucStatus &= ~ucFlag;
}
