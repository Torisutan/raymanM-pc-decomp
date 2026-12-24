#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknown00486E80::CUnknown00486E80(const sUnknown0047DA30 &ro_Format) : m_pvHandle(NULL), m_bWaiting(false), m_poStream(NULL)
{
    m_poStream = new CUnknown0048EB10(4096, ro_Format);
    m_poStream->f_vConnect(&m_oMarkers);
}

usnd::CUnknown00486E80::~CUnknown00486E80()
{
    if (m_pvHandle)
    {
        m_poStream->fv_vUnknown18(m_pvHandle);
        m_poStream->fv_vUnknownC(m_pvHandle);
        m_pvHandle = NULL;
    }
    delete m_poStream;
    m_poStream = NULL;
}

void *usnd::CUnknown00486E80::fv_pvUnknown8(void)
{
    return m_poStream->fv_pvUnknown8();
}

void usnd::CUnknown00486E80::fv_vUnknownC(void *pv_Handle)
{
    if (m_pvHandle)
    {
        m_poStream->fv_vUnknownC(m_pvHandle);
        m_pvHandle = NULL;
    }
}

bool usnd::CUnknown00486E80::fv_bUnknown10(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    return m_poStream->fv_bUnknown10(pv_Handle, pfn_vProc, pv_User);
}

void usnd::CUnknown00486E80::fv_vUnknown1C(void *pv_Handle)
{
    m_poStream->fv_vUnknown1C(pv_Handle);
}

void usnd::CUnknown00486E80::fv_vUnknown20(void *pv_Handle)
{
    m_poStream->fv_vUnknown20(pv_Handle);
}

void usnd::CUnknown00486E80::fv_vUnknown28(float f_Volume, void *pv_Handle)
{
    m_poStream->fv_vUnknown28(f_Volume, pv_Handle);
}

float usnd::CUnknown00486E80::fv_fUnknown2C(void *pv_Handle)
{
    return m_poStream->fv_fUnknown2C(pv_Handle);
}

void usnd::CUnknown00486E80::fv_vUnknown30(float f_Pitch, void *pv_Handle)
{
    m_poStream->fv_vUnknown30(f_Pitch, pv_Handle);
}

float usnd::CUnknown00486E80::fv_fUnknown34(void *pv_Handle)
{
    return m_poStream->fv_fUnknown34(pv_Handle);
}

void usnd::CUnknown00486E80::fv_vUnknown38(float f_Pan, void *pv_Handle)
{
    m_poStream->fv_vUnknown38(f_Pan, pv_Handle);
}

float usnd::CUnknown00486E80::fv_fUnknown3C(void *pv_Handle)
{
    return m_poStream->fv_fUnknown3C(pv_Handle);
}

void usnd::CUnknown00486E80::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    CUnknown00584760 *po_Dest = &m_oMarkers;

    po_Dest->fv_vUnknown0(po_Source, uiUnknown, 0);
}

void usnd::CUnknown00486E80::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    m_bWaiting = false;
    m_poStream->fv_bUnknown14(m_pvHandle);
}

bool usnd::CUnknown00486E80::fv_bUnknown14(void *pv_Handle)
{
    m_pvHandle = pv_Handle;
    return m_poStream->fv_bUnknown14(pv_Handle);
}

void usnd::CUnknown00486E80::fv_vUnknown18(void *pv_Handle)
{
    if (m_pvHandle)
    {
        m_poStream->fv_vUnknown18(m_pvHandle);
        m_oAhead.FUN_0048EAF0();
    }
    m_pvHandle = NULL;
}

bool usnd::CUnknown00486E80::fv_bUnknown24(void *pv_Handle)
{
    if (!m_pvHandle)
        return false;
    if (m_bWaiting)
        return true;
    return m_poStream->fv_bUnknown24(pv_Handle);
}
