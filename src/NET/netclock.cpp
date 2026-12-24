#include "NET/netsession.hpp"
#include <windows.h>
#include <mmsystem.h>

unsigned long FUN_005426A0(void)
{
    return timeGetTime();
}

double CUnknown005426B0::FUN_005426B0(void)
{
    if (!m_ulLastRead)
        m_ulLastRead = FUN_005426A0();

    unsigned long ulTime = FUN_005426A0();

    if (ulTime != m_ulStart && ulTime - m_ulLastRead > 300)
    {
        m_ulLastRead = ulTime;
        m_dRate = m_ulNbUnknown50 * (1000.0 / 8192.0) / (ulTime - m_ulStart);
    }

    double dRate = m_dRate;

    if (ulTime - m_ulStart > 10000)
    {
        m_ulStart = 0;
        m_ulNbUnknown50 = 0;
        m_ulNbUnknown54 = 0;
    }
    return dRate;
}

double CUnknown005426B0::FUN_00542730(void)
{
    double dNb = m_ulNbUnknown50;

    if (dNb != 0.0)
        return m_ulNbUnknown54 / dNb * 100.0;
    return 0.0;
}

double CUnknown005426B0::FUN_00542780(void)
{
    if (!m_ulLastRead2)
        m_ulLastRead2 = FUN_005426A0();

    unsigned long ulTime = FUN_005426A0();

    if (ulTime != m_ulStart2 && ulTime - m_ulLastRead2 > 300)
    {
        m_ulLastRead2 = ulTime;
        m_dRate2 = m_ulNbUnknown70 * (1000.0 / 8192.0) / (ulTime - m_ulStart2);
    }

    double dRate = m_dRate2;

    if (ulTime - m_ulStart2 > 10000)
    {
        m_ulStart2 = 0;
        m_ulNbUnknown70 = 0;
    }
    return dRate;
}
