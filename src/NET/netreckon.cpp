#include "NET/netshared.hpp"

void CUnknown004A3520::FUN_004A3520(CUnknown004A3520 oVector)
{
    m_fX = oVector.m_fX;
    m_fY = oVector.m_fY;
    m_fZ = oVector.m_fZ;
}

CUnknown004A3540::CUnknown004A3540(void) : m_iUnknown2C(0)
{
}

int CUnknown004A3540::FUN_004A3570(void)
{
    return m_iUnknown2C;
}

void CUnknown004A3540::FUN_004A3580(void)
{
    m_iUnknown2C = 0;
}

void CUnknown004A3540::FUN_004A3600(void)
{
    double dTime = m_ulTo > m_ulFrom ? (m_ulTo - m_ulFrom) * 0.001 : 0.0;

    m_oPosition.m_fX += m_oSpeed.m_fX * dTime;
    m_oPosition.m_fY += m_oSpeed.m_fY * dTime;
    m_oPosition.m_fZ += m_oSpeed.m_fZ * dTime;
}

void CUnknown004A3660::FUN_004A36E0(CUnknown004A36E0 oPosition, CUnknown004A36E0 oSpeed, CUnknown004A36E0 oUnknown, unsigned long ulFrom, unsigned long ulTo)
{
    m_oUnknown4.FUN_004A3590(oPosition, oSpeed, oUnknown, ulFrom, ulTo);
    FUN_004A3760();
}

void CUnknown004A3660::FUN_004A3740(unsigned char ucMode)
{
    if (ucMode < 4)
        m_iMode = ucMode;
}

void CUnknown004A3660::FUN_004A3760(void)
{
    m_oUnknown4.FUN_004A3600();
}

void CUnknown004A3660::FUN_004A3770(unsigned long ulTime)
{
    switch (m_iMode)
    {
    case 0:
        FUN_004A37B0(ulTime);
        break;
    case 1:
        FUN_004A3810(ulTime);
        break;
    case 2:
        FUN_0056FD50(ulTime);
        break;
    case 3:
        fn_vUnknownMode3(ulTime);
        break;
    }
}

void CUnknown004A3660::FUN_004A37B0(unsigned long ulTime)
{
    if (m_oUnknown4.FUN_004A3570())
    {
        m_oUnknown34.FUN_004A3520(m_oUnknown4.m_oPosition);
        m_oUnknown40.FUN_004A3520(m_oUnknown4.m_oUnknown18);
        m_oUnknown4.FUN_004A3580();
    }
}

void CUnknown004A3660::FUN_004A3810(unsigned long ulTime)
{
    if (m_oUnknown4.FUN_004A3570())
    {
        m_oUnknown34.FUN_004A3520(m_oUnknown4.m_oPosition);
        m_oUnknown40.FUN_004A3520(m_oUnknown4.m_oUnknown18);
        m_oUnknown4.FUN_004A3580();
    }
    else
    {
        double dTime = ((double)ulTime - (double)m_oUnknown4.m_ulTo) * 0.001;

        m_oUnknown34.m_fX = m_oUnknown4.m_oSpeed.m_fX * dTime + m_oUnknown4.m_oPosition.m_fX;
        m_oUnknown34.m_fY = m_oUnknown4.m_oSpeed.m_fY * dTime + m_oUnknown4.m_oPosition.m_fY;
        m_oUnknown34.m_fZ = m_oUnknown4.m_oSpeed.m_fZ * dTime + m_oUnknown4.m_oPosition.m_fZ;
    }
}
