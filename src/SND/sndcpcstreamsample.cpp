#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknown0048EB10::CUnknown0048EB10(unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format)
    : m_oFormat(ro_Format), m_uiUnknown14(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_poSound(NULL), m_poSamples(NULL)
{
}

usnd::CUnknown0048EB10::~CUnknown0048EB10()
{
    if (m_poSound)
        fv_vUnknownC(m_poSound);
}

void usnd::CUnknown0048EB10::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown14 = uiUnknown;
}

void *usnd::CUnknown0048EB10::fv_pvUnknown8(void)
{
    m_poSamples = new CUnknown0047DC80(m_uiNbSamples, m_oFormat);
    m_poSound = new CUnknown0048EE80(m_poSamples);
    return m_poSound;
}

bool usnd::CUnknown0048EE80::FUN_0048F2E0(unsigned int uiSize)
{
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();

    m_bSecondHalf = !m_bSecondHalf;
    m_oCritSect.f_vEnter();
    if (m_bSilent)
    {
        m_iNbBytes += uiSize;
        usnd_memset(p_ucData, 0, uiSize);
    }
    else if (m_poStream)
        m_iNbBytes += m_poStream->FUN_0048EBD0(p_ucData);
    else
        usnd_memset(p_ucData, 0, uiSize);
    m_oCritSect.f_vLeave();
    return FUN_0046E720(m_p_stBuffer, m_bSecondHalf ? uiSize : 0, p_ucData, uiSize);
}

void usnd::CUnknown0048EB10::fv_vUnknownC(void *pv_Handle)
{
    fv_vUnknown18(pv_Handle);
    m_poSound->m_bUnknown20 = true;
    m_poSamples->f_vRemoveUser();
    m_poSound = NULL;
}

bool usnd::CUnknown0048EB10::fv_bUnknown14(void *pv_Handle)
{
    return m_poSound->f_bStart(this);
}

bool usnd::CUnknown0048EB10::fv_bUnknown10(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    m_poSound->f_vSetProc(pfn_vProc, pv_User);
    return true;
}

void usnd::CUnknown0048EB10::fv_vUnknown18(void *pv_Handle)
{
    CUnknown0048EE80 *po_Sound = m_poSound;

    po_Sound->f_vSetStream(NULL);
    po_Sound->f_vStop();
}

void usnd::CUnknown0048EB10::fv_vUnknown1C(void *pv_Handle)
{
    m_poSound->f_vSetSilent(true);
}

void usnd::CUnknown0048EB10::fv_vUnknown20(void *pv_Handle)
{
    m_poSound->f_vSetSilent(false);
}

bool usnd::CUnknown0048EB10::fv_bUnknown24(void *pv_Handle)
{
    return m_poSound->f_bIsRunning();
}

void usnd::CUnknown0048EB10::fv_vUnknown28(float f_Volume, void *pv_Handle)
{
    m_poSound->m_fVolume = f_Volume;
}

float usnd::CUnknown0048EB10::fv_fUnknown2C(void *pv_Handle)
{
    return m_poSound->m_fVolume;
}

void usnd::CUnknown0048EB10::fv_vUnknown30(float f_Pitch, void *pv_Handle)
{
    m_poSound->m_fPitch = f_Pitch;
}

float usnd::CUnknown0048EB10::fv_fUnknown34(void *pv_Handle)
{
    return m_poSound->m_fPitch;
}

void usnd::CUnknown0048EB10::fv_vUnknown38(float f_Pan, void *pv_Handle)
{
    m_poSound->m_fPan = f_Pan;
}

float usnd::CUnknown0048EB10::fv_fUnknown3C(void *pv_Handle)
{
    return m_poSound->m_fPan;
}

bool usnd::CUnknown0048EE80::fv_bUnknown4(void)
{
    unsigned int uiSize = m_poSamples->m_uiSize;
    DSBPOSITIONNOTIFY a2_stNotify[2];

    a2_stNotify[0].dwOffset = uiSize - 1;
    a2_stNotify[0].hEventNotify = m_hEvent;
    a2_stNotify[1].dwOffset = 2 * uiSize - 1;
    a2_stNotify[1].hEventNotify = m_hEvent;
    m_p_stBuffer = m_poSamples->f_p_stGetBuffer();
    if (m_p_stBuffer && !fn_bSetPos(m_p_stBuffer, 0))
        return false;
    if (!m_p_stBuffer)
    {
        WAVEFORMATEX *p_stFormat = &m_poSamples->m_stFormat;

        m_p_stBuffer = FUN_0046E630(p_stFormat, fv_uiUnknownC(), 2 * uiSize);
    }
    if (m_p_stBuffer && fs_bSetNotify(m_p_stBuffer, a2_stNotify, 2) && fv_bUnknown8(true) && fn_bPlay(m_p_stBuffer, true))
        return true;
    return false;
}

unsigned int usnd::CUnknown0048EE80::fv_uiUnknownC(void)
{
    return DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY;
}
