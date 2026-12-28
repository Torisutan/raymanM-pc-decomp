#include "NET/netlanway.hpp"
#include <fstream>

static CUnknown005984E8 *DAT_007661E8;

void FUN_00548500(int iError)
{
    throw iError;
}

CUnknown005984E8::CUnknown005984E8(const char *szAddress, unsigned long ulPort, const char *szName) : m_ulOwn(0), m_ulPort(ulPort)
{
    DAT_007661E8 = this;
    m_oAddress = szAddress;
    m_oName = szName;
}

CUnknown005984E8::~CUnknown005984E8()
{
    DAT_007661E8 = NULL;
}

void __stdcall FUN_005488A0(unsigned short uwPlayer, unsigned char ucUnknown, bool bUnknown)
{
    DAT_007661E8->fv_vUnknown30(uwPlayer, ucUnknown, bUnknown);
}

void __stdcall FUN_005488D0(unsigned short uwPlayer, const char *szName)
{
    DAT_007661E8->fv_vUnknown34(uwPlayer, szName);
}

void __stdcall FUN_005488F0(unsigned short uwPlayer)
{
    DAT_007661E8->fv_vUnknown38(uwPlayer);
}

void __stdcall FUN_00548910(void)
{
    DAT_007661E8->fv_vUnknown3C();
}

void __stdcall FUN_00548920(unsigned short uwPlayer, unsigned char *p_ucData, unsigned long ulNbBytes)
{
    DAT_007661E8->fv_vUnknown40(uwPlayer, p_ucData, ulNbBytes);
}

void CUnknown005984E8::fv_vUnknown4(CUnknown00598678 *po_Session)
{
    CUnknown0059852C::fv_vUnknown4(po_Session);
    if (FUN_0055A020() != 1)
        FUN_00548500(6);
    if (FUN_0055A200((tdfnConnected)FUN_005488A0) != 1 || FUN_0055A210(FUN_005488D0) != 1 || FUN_0055A220(FUN_005488F0) != 1 || FUN_0055A230(FUN_00548910) != 1 || FUN_0055A240((tdfnData)FUN_00548920, 1) != 1)
        FUN_00548500(6);
}

void CUnknown005984E8::fv_vUnknown8(void)
{
    FUN_0055A0C0();
    CUnknown0059852C::fv_vUnknown8();
}

void CUnknown005984E8::fv_vUnknown14(void)
{
    FUN_0055A110();
}

void CUnknown005984E8::fv_vUnknown18(void)
{
    FUN_0055A280();
    FUN_0055A260(1);
    FUN_0055A100();
}

void CUnknown005984E8::fv_vUnknown30(unsigned short uwPlayer, unsigned char ucUnknown, bool bUnknown)
{
    m_poSession->m_ulUnknown8 = uwPlayer;
    m_poSession->m_bUnknown10 = bUnknown;
}

void CUnknown005984E8::fv_vUnknown34(unsigned short uwPlayer, const char *szName)
{
    if (strcmp(szName, "ADMIN") != 0)
        m_poSession->fv_vUnknown3C(uwPlayer, szName);
    else
        m_ulOwn = uwPlayer;
}

void CUnknown005984E8::fv_vUnknown38(unsigned short uwPlayer)
{
    if (uwPlayer != m_ulOwn)
        m_poSession->fv_vUnknown44(uwPlayer);
}

void CUnknown005984E8::fv_vUnknown3C(void)
{
    m_poSession->m_iState = 0;
    m_poSession->fv_vUnknown48();
}

void CUnknown005984E8::fv_vUnknown40(unsigned short uwPlayer, unsigned char *p_ucData, unsigned long ulNbBytes)
{
    CUnknown00544800 oBits(p_ucData, ulNbBytes);

    FUN_0054E4A0(uwPlayer, &oBits);
}

bool CUnknown005984E8::fv_bUnknown10(void)
{
    int iResult = FUN_0055A0F0(m_oAddress.c_str(), (unsigned short)m_ulPort);

    if (iResult != -6)
    {
        if (iResult != 1)
            FUN_00548500(7);
        iResult = FUN_0055A120(m_oName.c_str(), 0);
        FUN_0055A110();
        while (iResult == -6)
        {
            iResult = FUN_0055A120(m_oName.c_str(), 0);
            FUN_0055A110();
        }
        if (iResult != 1)
        {
            FUN_0055A100();
            FUN_00548500(7);
        }
        return true;
    }
    return false;
}

void CUnknown005984E8::fv_vUnknown20(CUnknown00544A40 *po_Bits)
{
    unsigned char *p_ucData = fn_p_ucUnknown00544A40Data(po_Bits);

    FUN_0055A140(1, 4, p_ucData, FUN_00544DC0(po_Bits));
}

void CUnknown005984E8::fv_vUnknown24(CUnknown00544A40 *po_Bits)
{
    unsigned char *p_ucData = fn_p_ucUnknown00544A40Data(po_Bits);

    FUN_0055A140(1, 1, p_ucData, FUN_00544DC0(po_Bits));
}
