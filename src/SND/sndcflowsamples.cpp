#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown0047D990::CUnknown0047D990(CSrcFlow *po_Flow) : m_poFlow(po_Flow)
{
}

usnd::CUnknown0047D990::~CUnknown0047D990()
{
}

static inline unsigned int fs_uiRead(CSrcFlow *po_Flow, void *pv_Data, unsigned short uwNbBlockBytes, unsigned int uiNbBlocks)
{
    return po_Flow->fv_uiRead(pv_Data, uwNbBlockBytes, uiNbBlocks);
}

void usnd::CUnknown0047D990::fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    unsigned int uiNbRead = fs_uiRead(m_poFlow, ro_Data.f_pvGetData(), ro_Data.f_roGetFormat().m_uwNbBlockBytes, ro_Data.f_uiUnknownGetNbSamples());

    if (pi_End)
        *pi_End = m_poFlow->fv_bIsEnd() ? 1 : 0;
    if (uiNbRead != ro_Data.f_uiUnknownGetNbSamples())
        ro_Data.m_uiNbSamples = uiNbRead;
}
