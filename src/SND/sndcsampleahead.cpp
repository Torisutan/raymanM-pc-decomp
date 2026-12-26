#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown0048E7B0::CUnknown0048E7B0(void) : m_bEnd(false), m_bUnknown55(false)
{
}

usnd::CUnknown0048E7B0::~CUnknown0048E7B0()
{
}

void usnd::CUnknown0048E7B0::fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    if (!ro_Data.f_uiUnknownGetNbSamples())
    {
        if (pi_End)
            *pi_End = m_oRing.m_bEmpty && m_bEnd ? 1 : 0;
        return;
    }

    unsigned int uiSize = ro_Data.f_roGetFormat().m_uwNbBlockBytes * ro_Data.f_uiUnknownGetNbSamples();
    unsigned char *p_ucData = (unsigned char *)ro_Data.f_pvGetData();
    unsigned int uiDone = 0;

    while (uiSize > 0)
    {
        void *pv_Data;
        unsigned int uiReady = m_oRing.FUN_0048E6D0(&pv_Data);

        if (uiReady <= 0)
            break;

        unsigned int uiPart = uiReady < uiSize ? uiReady : uiSize;

        FUN_00468070(p_ucData, pv_Data, uiPart);
        p_ucData += uiPart;
        uiDone += uiPart;
        uiSize -= uiPart;
        m_oRing.FUN_0048E740(uiPart);
    }
    ro_Data.m_uiNbSamples = uiDone / ro_Data.f_roGetFormat().m_uwNbBlockBytes;
    if (pi_End)
        *pi_End = m_oRing.m_bEmpty && m_bEnd ? 1 : 0;
    FUN_0048EA10();
    FUN_0048EA10();
}

void usnd::CUnknown0048E7B0::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown50 = uiUnknown;
}

void usnd::CUnknown0048E7B0::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    FUN_0048EA50();
    if (FUN_0048EAD0())
    {
        m_oTimer.f_vKill();
        if (m_poTarget)
        {
            m_poTarget->fv_vNotify(this, NULL);
            m_poTarget = NULL;
        }
    }
}

void usnd::CUnknown0048E7B0::FUN_0048EA10(void)
{
    if (!m_oTimer.m_p_stTimer)
    {
        if (FUN_0048EAD0())
        {
            if (m_poTarget)
            {
                m_poTarget->fv_vNotify(this, NULL);
                m_poTarget = NULL;
            }
        }
        else
            m_oTimer.f_bSet(10, 10, this, NULL, true);
    }
}

void usnd::CUnknown0048E7B0::FUN_0048EA50(void)
{
    void *pv_Data;
    int iEnd;
    unsigned int uiSize = m_oRing.FUN_0048E630(&pv_Data);
    sUnknown0047D810 st_Data;

    st_Data.m_pvData = pv_Data;
    st_Data.m_uiNbSamples = uiSize / m_oFormat.m_uwNbBlockBytes;
    st_Data.m_p_stFormat = &m_oFormat;
    m_poSource->fv_vGetData(st_Data, m_uiUnknown50, &iEnd);
    if (iEnd == 1)
        m_bEnd = true;
    m_oRing.FUN_0048E680(st_Data.f_roGetFormat().m_uwNbBlockBytes * st_Data.f_uiUnknownGetNbSamples());
}

bool usnd::CUnknown0048E7B0::FUN_0048EAD0(void)
{
    return m_bEnd || m_oRing.FUN_0048E790();
}

void usnd::CUnknown0048E7B0::FUN_0048EAF0(void)
{
    if (m_oTimer.m_p_stTimer)
        m_oTimer.f_vKill();
    m_bUnknown55 = true;
}
