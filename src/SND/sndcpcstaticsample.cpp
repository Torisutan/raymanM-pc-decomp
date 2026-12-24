#include "SND/sndcwavresdata.hpp"

using namespace usnd;

void usnd::CUnknown0046FD30::FUN_0047E610(void)
{
    m_bUnknown1C = true;
}

void usnd::CUnknown0047DA30::fv_vUnknown0(void *pv_Data, unsigned int uiSize, int iUnknown)
{
    m_pvUnknown24 = pv_Data;
    m_uiUnknown14 = uiSize;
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

    if (po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown005843A0, CUnknown0047DEA0::ms_iUnknown005843AC) || po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown005843A4, CUnknown0047DEA0::ms_iUnknown005843AC))
        return;
    if (po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown0058439C, CUnknown0047DEA0::ms_iUnknown005843B0))
    {
        if (po_Sound->m_pfn_vProc)
            po_Sound->m_pfn_vProc(po_Sound->m_pvUser);
    }
    else if (po_Sound->FUN_0047DD40(CUnknown0047DEA0::ms_iUnknown005843A8, CUnknown0047DEA0::ms_iUnknown005843B0))
    {
        if (po_Sound->m_pfn_vProc)
            po_Sound->m_pfn_vProc(po_Sound->m_pvUser);
    }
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
