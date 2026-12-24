#include <stdio.h>
#include "SND/sndsampledata.hpp"

using namespace usnd;

usnd::CUnknown0047D660::CUnknown0047D660(CSrcFlow *po_Flow, const sUnknown0047DA30 &ro_Format, unsigned int uiNbSamples, unsigned int uiOffset)
    : m_oBuffer(ro_Format, 1152, 2), m_oSkip(uiOffset), m_oBlocks(1152), m_oMpeg(po_Flow, ro_Format, uiNbSamples + uiOffset)
{
    char a256_cText[256];

    sprintf(a256_cText, "Offset = %i, Size = %i\n", uiOffset, uiNbSamples);
    m_oBlocks.f_vConnect(&m_oSkip);
    m_oSkip.f_vConnect(&m_oBuffer);
    m_oBuffer.f_vConnect(&m_oMpeg);
}

usnd::CUnknown0047D660::~CUnknown0047D660()
{
}

static inline void fs_vGetData(CUnknown0058476C *po_Source, sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    po_Source->fv_vGetData(ro_Data, uiUnknown, pi_End);
}

void usnd::CUnknown0047D660::fv_vGetData(sUnknown0047D810 &ro_Data, unsigned int uiUnknown, int *pi_End)
{
    fs_vGetData(&m_oBlocks, ro_Data, uiUnknown, pi_End);
}
