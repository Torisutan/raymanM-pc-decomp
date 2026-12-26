#include "SND/sndsampledata.hpp"

using namespace usnd;

void usnd::CUnknown0047D7E0::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown8 = uiUnknown;
}

void usnd::CUnknown0047D7E0::fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiNbSamples = ro_Data.f_uiUnknownGetNbSamples();
    unsigned char *p_ucData = (unsigned char *)ro_Data.f_pvGetData();

    while (uiNbSamples > m_uiNbSamples)
    {
        sUnknown0047D810 st_Data;

        st_Data.m_pvData = p_ucData;
        st_Data.m_uiNbSamples = m_uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        m_poSource->fv_vGetData(st_Data, m_uiUnknown8, pi_End);
        if (st_Data.f_uiUnknownGetNbSamples() != m_uiNbSamples)
        {
            ro_Data.m_uiNbSamples += st_Data.f_uiUnknownGetNbSamples() - uiNbSamples;
            return;
        }
        uiNbSamples -= m_uiNbSamples;
        p_ucData += m_uiNbSamples * ro_Data.f_roGetFormat().m_uwNbBlockBytes;
    }

    sUnknown0047D810 st_Data;

    st_Data.m_pvData = p_ucData;
    st_Data.m_uiNbSamples = uiNbSamples;
    st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
    m_poSource->fv_vGetData(st_Data, m_uiUnknown8, pi_End);
    if (st_Data.f_uiUnknownGetNbSamples() != uiNbSamples)
        ro_Data.m_uiNbSamples += st_Data.f_uiUnknownGetNbSamples() - uiNbSamples;
}

void usnd::CUnknown00487250::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown8 = uiUnknown;
}
