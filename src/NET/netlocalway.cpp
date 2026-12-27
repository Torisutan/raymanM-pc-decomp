#include "NET/netserver.hpp"

static tdstUnknown0049B360 DAT_00766204(255);

CUnknown00598750::CUnknown00598750(void) : m_poOther(NULL)
{
}

CUnknown00598750::~CUnknown00598750()
{
}

void CUnknown00598750::fv_vUnknown4(CUnknown00598678 *po_Session)
{
    m_poSession = po_Session;
    m_poSession->m_ulUnknown8 = DAT_00766204.m_ulValue;
    m_poSession->m_bUnknown10 = false;
}

void CUnknown00598750::fv_vUnknown14(void)
{
    if (!m_oData.empty())
    {
        CUnknown00544800 oBits(m_oData.begin(), m_oData.size());

        FUN_0054E4A0(DAT_00766204.m_ulValue, &oBits);
        m_oData.clear();
    }
}

void CUnknown00598750::fv_vUnknown20(CUnknown00544A40 *po_Bits)
{
    unsigned int uiNbBytes = FUN_00544DC0(po_Bits);

    if (uiNbBytes)
        m_poOther->FUN_0054F570(fn_p_ucUnknown00544A40Data(po_Bits), uiNbBytes);
}

void CUnknown00598750::fv_vUnknown28(unsigned long ulPlayer, CUnknown00544A40 *po_Bits)
{
    unsigned int uiNbBytes = FUN_00544DC0(po_Bits);

    if (uiNbBytes)
        m_poOther->FUN_0054F570(fn_p_ucUnknown00544A40Data(po_Bits), uiNbBytes);
}

void CUnknown00598750::FUN_0054F570(unsigned char *p_ucData, unsigned int uiNbBytes)
{
    m_oData.resize(uiNbBytes);
    _STL::copy(p_ucData, p_ucData + uiNbBytes, m_oData.begin());
}
