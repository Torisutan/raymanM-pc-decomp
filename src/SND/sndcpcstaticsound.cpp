#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknown0047DC80::~CUnknown0047DC80()
{
    if (m_p_ucData)
        usnd_free(m_p_ucData);
    while (!m_oBuffers.empty())
    {
        if (m_oBuffers.front())
            m_oBuffers.front()->Release();
        m_oBuffers.pop_front();
    }
}

bool usnd::CUnknown0047DFF0::fv_bUnknown4(void)
{
    WAVEFORMATEX *p_stFormat = &m_poSamples->m_stFormat;
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    unsigned int uiSize = m_poSamples->m_uiSize;

    m_p_stBuffer = m_poSamples->f_p_stGetBuffer();
    if (m_p_stBuffer && !fn_bSetPos(m_p_stBuffer, m_uiPos))
        return false;
    if (!m_p_stBuffer)
    {
        m_p_stBuffer = FUN_0046E630(p_stFormat, fv_uiUnknownC(), uiSize);
        if (m_p_stBuffer && !FUN_0046E720(m_p_stBuffer, 0, p_ucData, uiSize))
            return false;
    }
    if (m_p_stBuffer && fv_bUnknown8(true) && fn_bPlay(m_p_stBuffer, m_bUnknown2C))
        return true;
    return false;
}

bool usnd::CUnknown0047DFF0::fv_bUnknown8(bool bUnknown)
{
    if (f_bUpdate())
        return true;
    return false;
}

unsigned int usnd::CUnknown0047DFF0::fv_uiUnknownC(void)
{
    return DSBCAPS_GLOBALFOCUS | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY;
}

bool usnd::CUnknown0047DEA0::fv_bUnknown8(bool bUnknown)
{
    if (!bUnknown && !fn_bIsPlaying(m_p_stBuffer))
        return false;
    if (fn_bSetPan(m_p_stBuffer, m_fPan) && f_bUpdate())
        return true;
    return false;
}

unsigned int usnd::CUnknown0047DEA0::fv_uiUnknownC(void)
{
    return DSBCAPS_GLOBALFOCUS | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY;
}
