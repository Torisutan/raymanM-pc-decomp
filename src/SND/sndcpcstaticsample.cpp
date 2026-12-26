#include "SND/sndcwavresdata.hpp"

using namespace usnd;

void usnd::CUnknown0047DA30::FUN_0047E610(void)
{
    m_bUnknown1C = true;
}

void usnd::CUnknown0047DA30::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown14 = uiUnknown;
}

bool usnd::CUnknown0047DA30::fv_bUnknown14(void *pv_Handle)
{
    CUnknown0047DEA0 *po_Sound = (CUnknown0047DEA0 *)pv_Handle;

    po_Sound->m_bUnknown2C = m_bUnknown1C;
    return po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown005843B0, CUnknown0047DEA0::ms_iUnknown0058439C);
}

bool usnd::CUnknown0047DA30::fv_bUnknown10(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    CUnknown0047DEA0 *po_Sound = (CUnknown0047DEA0 *)pv_Handle;

    po_Sound->m_pvUser = pv_User;
    po_Sound->m_pfn_vProc = pfn_vProc;
    return true;
}

void usnd::CUnknown0047DA30::fv_vUnknown18(void *pv_Handle)
{
    CUnknown0047DEA0 *po_Sound = (CUnknown0047DEA0 *)pv_Handle;

    po_Sound->f_vStop();
}

void usnd::CUnknown0047DA30::fv_vUnknown1C(void *pv_Handle)
{
    CUnknown0047DEA0 *po_Sound = (CUnknown0047DEA0 *)pv_Handle;

    if (!po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown005843A0, CUnknown0047DEA0::ms_iUnknown005843A4))
        po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown0058439C, CUnknown0047DEA0::ms_iUnknown005843A8);
}

void usnd::CUnknown0047DA30::fv_vUnknown20(void *pv_Handle)
{
    CUnknown0047DEA0 *po_Sound = (CUnknown0047DEA0 *)pv_Handle;

    if (!po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown005843A8, CUnknown0047DEA0::ms_iUnknown0058439C))
        po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown005843A4, CUnknown0047DEA0::ms_iUnknown005843A0);
}

bool usnd::CUnknown0047DA30::fv_bUnknown24(void *pv_Handle)
{
    return InterlockedExchangeAdd(&((CUnknown0047DEA0 *)pv_Handle)->m_lState, 0) != CUnknown0047DEA0::ms_iUnknown005843B0 ? true : false;
}

void usnd::CUnknown0047DA30::fv_vUnknown28(float f_Volume, void *pv_Handle)
{
    ((CUnknown0047DEA0 *)pv_Handle)->m_fVolume = f_Volume;
}

void usnd::CUnknown0047DA30::fv_vUnknown30(float f_Pitch, void *pv_Handle)
{
    ((CUnknown0047DEA0 *)pv_Handle)->m_fPitch = f_Pitch;
}

void usnd::CUnknown0047DA30::fv_vUnknown38(float f_Pan, void *pv_Handle)
{
    ((CUnknown0047DEA0 *)pv_Handle)->m_fPan = f_Pan;
}

float usnd::CUnknown0047DA30::fv_fUnknown2C(void *pv_Handle)
{
    return ((CUnknown0047DEA0 *)pv_Handle)->m_fVolume;
}

float usnd::CUnknown0047DA30::fv_fUnknown34(void *pv_Handle)
{
    return ((CUnknown0047DEA0 *)pv_Handle)->m_fPitch;
}

float usnd::CUnknown0047DA30::fv_fUnknown3C(void *pv_Handle)
{
    return ((CUnknown0047DEA0 *)pv_Handle)->m_fPan;
}

usnd::CUnknown0047DA30::~CUnknown0047DA30()
{
    while (!m_oSounds.empty())
    {
        CUnknown0047DEA0 *po_Sound = f_poGetSound();

        po_Sound->f_vStop();
        po_Sound->m_bUnknown20 = true;
    }
    if (m_poSamples)
        m_poSamples->f_vRemoveUser();
}

usnd::CUnknown0047DA30::CUnknown0047DA30(unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format)
    : m_oFormat(ro_Format), m_uiUnknown14(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_bUnknown1C(false), m_oSounds(0), m_poSource(NULL), m_poSamples(NULL)
{
}

bool usnd::CUnknown0047DA30::fv_bUnknown48(void)
{
    void *pv_Data = usnd_malloc(m_oFormat.m_uwNbBlockBytes * m_uiNbSamples);
    sUnknown0047D810 st_Data;

    st_Data.m_pvData = pv_Data;
    st_Data.m_uiNbSamples = m_uiNbSamples;
    st_Data.m_p_stFormat = &m_oFormat;

    int iEnd = 0;

    m_poSource->fv_vGetData(st_Data, m_uiUnknown14, &iEnd);
    m_uiNbSamples = st_Data.f_uiUnknownGetNbSamples();
    if (!m_uiNbSamples)
    {
        usnd_free(pv_Data);
        return false;
    }
    m_poSamples = new CUnknown0047DC80(st_Data.f_pvGetData(), m_uiNbSamples, m_oFormat);
    return true;
}

void *usnd::CUnknown0047DA30::fv_pvUnknown8(void)
{
    CUnknown0047DEA0 *po_Sound = new CUnknown0047DEA0(m_poSamples);

    m_oSounds.push_front(po_Sound);
    return po_Sound;
}

void usnd::CUnknown0047DA30::fv_vUnknownC(void *pv_Handle)
{
    CUnknown0047DEA0 *po_Sound = (CUnknown0047DEA0 *)pv_Handle;

    m_oSounds.remove(po_Sound);
    po_Sound->f_vStop();
    po_Sound->m_bUnknown20 = true;
}
