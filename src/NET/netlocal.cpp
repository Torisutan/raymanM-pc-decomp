#include "NET/netserver.hpp"

CUnknown005985C0::CUnknown005985C0(CUnknown0059852C *po_Way) : CUnknown005986F0(po_Way), m_oSession(new CUnknown00598750)
{
    CUnknown00598750 *po_Other = (CUnknown00598750 *)m_oSession.m_poWay;

    po_Other->fn_vUnknownInlinedOther(&m_oWay);
    po_Other->fn_vUnknownInlinedName(fn_poUnknownInlinedSessionWay()->m_oName.c_str());
    m_oWay.fn_vUnknownInlinedName(fn_poUnknownInlinedSessionWay()->m_oName.c_str());
    m_oWay.fn_vUnknownInlinedOther(po_Other);
    m_oWay.fv_vUnknown4(this);
}

long CUnknown005986F0::fv_lUnknown38(void)
{
    return FUN_005426A0();
}

CUnknown005985C0::~CUnknown005985C0()
{
}

void CUnknown005985C0::fv_vUnknown3C(unsigned long ulPlayer, const char *szName)
{
    CUnknown005986F0::fv_vUnknown3C(ulPlayer, szName);
    fn_poUnknownInlinedSession()->fv_vUnknown3C(ulPlayer, szName);
}

long CUnknown005985C0::fv_lUnknown4(unsigned long ulPlayer)
{
    return fn_poUnknownInlinedSession()->fv_lUnknown4(ulPlayer);
}

CUnknown005984E0 *CUnknown005985C0::fv_poUnknown8(unsigned long ulPlayer)
{
    return fn_poUnknownInlinedSession()->fv_poUnknown8(ulPlayer);
}

bool CUnknown005985C0::fv_bUnknownC(unsigned long ulPlayer)
{
    return fn_poUnknownInlinedSession()->fv_bUnknownC(ulPlayer);
}

long CUnknown005985C0::fv_lUnknown10(void)
{
    return fn_poUnknownInlinedSession()->fv_lUnknown10();
}

long CUnknown005985C0::fv_lUnknown14(void)
{
    return fn_poUnknownInlinedSession()->fv_lUnknown14();
}

void CUnknown005985C0::fv_vUnknown18(unsigned long ulUnknown)
{
    CUnknown005986F0::fv_vUnknown18(ulUnknown);
    fn_poUnknownInlinedSession()->fv_vUnknown18(ulUnknown);
}

long CUnknown005985C0::fv_lUnknown1C(unsigned long ulPlayer)
{
    return fn_poUnknownInlinedSession()->fv_lUnknown1C(ulPlayer);
}

long CUnknown005985C0::fv_lUnknown20(unsigned long ulUnknown)
{
    return fn_poUnknownInlinedSession()->fv_lUnknown20(ulUnknown);
}

bool CUnknown005985C0::fv_bUnknown24(void)
{
    return fn_poUnknownInlinedSession()->fv_bUnknown24();
}

long CUnknown005985C0::fv_lUnknown28(void)
{
    return m_oSession.m_ulUnknown34;
}

int CUnknown005985C0::fv_iUnknown2C(void)
{
    int iState = CUnknown005986F0::fv_iUnknown2C();

    if (iState == 0 && m_oPlayers.size() == 0)
    {
        CUnknown005986F0::fv_vUnknown3C(DAT_007661F0, m_poWay->m_oName.c_str());
        CUnknown005986F0::fv_vUnknown18(1);
    }
    return iState;
}

bool CUnknown005985C0::fv_bUnknown30(void)
{
    return CUnknown005986F0::fv_bUnknown30() && fn_poUnknownInlinedSession()->fv_bUnknown30();
}

void CUnknown005985C0::fv_vUnknown34(unsigned long ulTime, bool bUnknown)
{
    CUnknown005986F0::fv_vUnknown34(ulTime, bUnknown);
    fn_poUnknownInlinedWay()->fv_vUnknown14();
    fn_poUnknownInlinedSession()->fv_vUnknown34(ulTime, bUnknown);
}

void CUnknown005985C0::FUN_0054CDC0(unsigned long ulType, CUnknown005956C0 *po_Handler, CUnknown00598460 *po_Message)
{
    FUN_0054ECC0(ulType, po_Handler);
    m_oSession.FUN_00547E40(ulType, po_Message);
}

CUnknown005984E0 *CUnknown005985C0::fv_poUnknown40(unsigned long ulPlayer, const char *szName)
{
    return new CUnknown005986D8(ulPlayer, szName, this, ulPlayer != DAT_007661F0 ? m_poWay : &m_oWay);
}

CUnknown00598750::CUnknown00598750(void) : m_poOther(NULL)
{
}

CUnknown00598750::~CUnknown00598750()
{
}

void CUnknown00598750::fv_vUnknown4(CUnknown00598678 *po_Session)
{
    m_poSession = po_Session;
    m_poSession->m_ulUnknown8 = DAT_00766204;
    m_poSession->m_bUnknown10 = false;
}

void CUnknown00598750::fv_vUnknown14(void)
{
    if (!m_oData.empty())
    {
        CUnknown00544800 oBits(m_oData.begin(), m_oData.size());

        FUN_0054E4A0(DAT_00766204, &oBits);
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
