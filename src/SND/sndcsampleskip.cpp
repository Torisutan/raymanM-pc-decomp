#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown00487250::~CUnknown00487250()
{
}

void usnd::CUnknown00487250::fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    if (!m_bDone)
    {
        void *pv_Data = usnd_malloc(ro_Data.f_roGetFormat().m_uwNbBlockBytes * m_uiNbSamples);
        sUnknown0047D810 st_Data;

        st_Data.m_pvData = pv_Data;
        st_Data.m_uiNbSamples = m_uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        m_poSource->fv_vGetData(st_Data, m_uiUnknown8, pi_End);
        usnd_free(pv_Data);
        m_bDone = true;
    }
    m_poSource->fv_vGetData(ro_Data, m_uiUnknown8, pi_End);
}
