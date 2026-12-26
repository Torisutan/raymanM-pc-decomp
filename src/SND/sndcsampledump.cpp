#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown0048E4E0::CUnknown0048E4E0(void) : m_bWrite(false)
{
}

usnd::CUnknown0048E4E0::~CUnknown0048E4E0()
{
}

void usnd::CUnknown0048E4E0::fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    m_poSource->fv_vGetData(ro_Data, m_uiUnknown24, pi_End);
    if (m_bWrite)
        m_oFile.fv_uiWrite(ro_Data.f_pvGetData(), ro_Data.f_roGetFormat().m_uwNbBlockBytes, ro_Data.f_uiUnknownGetNbSamples());
}

void usnd::CUnknown0048E4E0::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown24 = uiUnknown;
}
