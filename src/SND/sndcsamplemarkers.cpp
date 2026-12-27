#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown00486080::CUnknown00486080(void)
    : m_uiPos(0), m_oEnd(NULL, NULL), m_bBegin(true)
{
}

usnd::CUnknown00486080::~CUnknown00486080()
{
}

void usnd::CUnknown00486080::fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    tdoMarkers::iterator o_It;

    o_It = m_oMarkers.begin();
    if (m_oMarkers.size() != 0 && ((*o_It).first != 0 || m_uiPos != 0 || !m_bBegin || o_It == m_oMarkers.end()))
        o_It = m_oMarkers.upper_bound(m_uiPos);

    if (o_It != m_oMarkers.end() && (*o_It).first <= m_uiPos + ro_Data.f_uiUnknownGetNbSamples())
    {
        unsigned int uiPos = (*o_It).first;
        CNotifTarget *po_Target = (*o_It).second.m_poTarget;
        void *pv_Param = (*o_It).second.m_pvParam;

        m_bBegin = uiPos != 0;
        m_oReached.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, pv_Param)));
        unsigned int uiNb = uiPos - m_uiPos;
        sUnknown0047D810 st_Data = FUN_004864D0(ro_Data, uiUnknown, pi_End, uiNb, NULL);

        if (uiNb > st_Data.f_uiUnknownGetNbSamples())
        {
            ro_Data.m_uiNbSamples = st_Data.f_uiUnknownGetNbSamples();
            return;
        }
        o_It++;
        while ((*o_It).first == uiPos)
        {
            po_Target = (*o_It).second.m_poTarget;
            pv_Param = (*o_It).second.m_pvParam;
            m_oReached.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, pv_Param)));
            o_It++;
        }
        for (tdoMarkers::iterator o_Reached = m_oReached.begin(); o_Reached != m_oReached.end(); o_Reached++)
            (*o_Reached).second.m_poTarget->fv_vNotify(this, (*o_Reached).second.m_pvParam);
        m_oReached.clear();
        sUnknown0047D810 st_Rest = FUN_004864D0(ro_Data, uiUnknown, pi_End, ro_Data.f_uiUnknownGetNbSamples() - st_Data.f_uiUnknownGetNbSamples(), (unsigned char *)ro_Data.f_pvGetData() + st_Data.f_roGetFormat().m_uwNbBlockBytes * st_Data.f_uiUnknownGetNbSamples());
    }
    else
    {
        sUnknown0047D810 st_Data = FUN_004864D0(ro_Data, uiUnknown, pi_End, ro_Data.f_uiUnknownGetNbSamples(), NULL);

        m_bBegin = *pi_End == 1;
        if (m_oEnd.first && *pi_End == 1)
        {
            m_oEnd.first->fv_vNotify(this, m_oEnd.second);
            sUnknown0047D810 st_Rest = FUN_004864D0(ro_Data, uiUnknown, pi_End, ro_Data.f_uiUnknownGetNbSamples() - st_Data.f_uiUnknownGetNbSamples(), (unsigned char *)ro_Data.f_pvGetData() + st_Data.f_roGetFormat().m_uwNbBlockBytes * st_Data.f_uiUnknownGetNbSamples());
            ro_Data.m_uiNbSamples = st_Data.f_uiUnknownGetNbSamples() + st_Rest.f_uiUnknownGetNbSamples();
        }
        else
            ro_Data.m_uiNbSamples = st_Data.f_uiUnknownGetNbSamples();
    }
}

void usnd::CUnknown00486080::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknownC = uiUnknown;
}

sUnknown0047D810 usnd::CUnknown00486080::FUN_004864D0(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End, unsigned int uiNbSamples, void *pv_Data)
{
    sUnknown0047D810 st_Data;

    if (pv_Data)
    {
        st_Data.m_pvData = pv_Data;
        st_Data.m_uiNbSamples = uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        fv_vGetData(st_Data, uiUnknown, pi_End);
        return st_Data;
    }
    else
    {
        st_Data.m_pvData = ro_Data.f_pvGetData();
        st_Data.m_uiNbSamples = uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        m_poSource->fv_vGetData(st_Data, m_uiUnknownC, pi_End);
        m_uiPos += st_Data.f_uiUnknownGetNbSamples();
        return st_Data;
    }
}

void usnd::CUnknown00486080::FUN_00486590(unsigned int uiPos, CNotifTarget *po_Target, void *pv_Param)
{
    m_oMarkers.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, pv_Param)));
}

void usnd::CUnknown00486080::FUN_00486720(CNotifTarget *po_Target, void *pv_Param)
{
    m_oEnd.first = po_Target;
    m_oEnd.second = pv_Param;
}

void usnd::CUnknown00486080::FUN_00486740(tdoMarkers o_Markers)
{
    m_oMarkers = o_Markers;
}

void usnd::CUnknown00486080::FUN_00486880(void)
{
    m_oMarkers.clear();
}

void usnd::CUnknown00486080::FUN_004A6360(unsigned int uiPos)
{
    m_uiPos = uiPos;
}

unsigned int usnd::CUnknown00486080::f_uiGetPos(void)
{
    return m_uiPos;
}
