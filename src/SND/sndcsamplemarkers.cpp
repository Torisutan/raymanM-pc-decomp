#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown00486080::~CUnknown00486080()
{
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
        st_Data.m_pvData = ro_Data.m_pvData;
        st_Data.m_uiNbSamples = uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        m_poSource->fv_vGetData(st_Data, m_uiUnknownC, pi_End);
        m_uiPos += st_Data.m_uiNbSamples;
        return st_Data;
    }
}

void usnd::CUnknown00486080::FUN_00486590(unsigned int uiPos, CNotifTarget *po_Target, void *pv_Param)
{
    m_oMarkers.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, pv_Param)));
}

void usnd::CUnknown00486080::FUN_00486720(CNotifTarget *po_Target, void *pv_Param)
{
    m_poTarget = po_Target;
    m_pvParam = pv_Param;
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
