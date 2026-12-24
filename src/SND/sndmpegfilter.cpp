#include "SND/sndmpeg.hpp"

using namespace usnd;

usnd::CUnknown00497730::CUnknown00497730(unsigned int uiChannel, float fScale)
{
    m_uiChannel = uiChannel;
    m_fScale = fScale;
    FUN_00497760();
}

void usnd::CUnknown00497730::FUN_00497760(void)
{
    float *p_f1;
    float *p_f2;

    for (p_f1 = m_a512_fV1 + 512, p_f2 = m_a512_fV2 + 512; p_f1 > m_a512_fV1;)
        *--p_f1 = *--p_f2 = 0.0f;
    for (p_f1 = m_a32_fSamples + 32; p_f1 > m_a32_fSamples;)
        *--p_f1 = 0.0f;
    m_p_fV = m_a512_fV1;
    m_uiPos = 15;
}

void usnd::CUnknown00497730::FUN_00499280(CUnknown004975B0 *po_Buffer)
{
    FUN_004977C0();
    FUN_00498620(po_Buffer);
    m_uiPos = (m_uiPos + 1) & 0xF;
    m_p_fV = (m_p_fV == m_a512_fV1) ? m_a512_fV2 : m_a512_fV1;
    for (float *p_f = m_a32_fSamples + 32; p_f > m_a32_fSamples;)
        *--p_f = 0.0f;
}
