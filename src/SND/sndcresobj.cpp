#include "SND/sndresdata.hpp"

using namespace usnd;

/* 0x0046D370 */
usnd::CResObj::CResObj(CResData &ro_ResData, CResType &ro_ResType) : m_roResType(ro_ResType), m_roResData(ro_ResData)
{
}

/* 0x0046D3B0 */
usnd::CResObj::~CResObj()
{
}

/* 0x0046D3C0 */
CResData &usnd::CResObj::f_roGetResData(void)
{
    return m_roResData;
}
