#include <math.h>
#include "SND/sndcwavresdata.hpp"

using namespace usnd;

usnd::CUnknown0047D480::CUnknown0047D480(CPCWavResData &ro_ResData) : CUnknown00486020(ro_ResData)
{
    m_pvHandle = m_poSample->fv_pvUnknown8();
    FUN_00486DB0(m_o2DParams.m_fVol);
    m_poSample->fv_vUnknown30(ro_ResData.m_fUnknown24, m_pvHandle);
}

void usnd::CUnknown0047D480::fv_vUnknown0(CResObj *po_ResObj, unsigned int uiUnknown)
{
    m_poUnknown28->fv_vUnknown0(this, 0);
}

void usnd::CUnknown0047D480::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    switch (uiCmd)
    {
    case 0x3F0:
        m_poUnknown28 = *(CUnknown00487240 **)pv_Param;
        m_poSample->fv_bUnknown10(m_pvHandle, FUN_00487230(), FUN_00509FC0(this));
        break;
    default:
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
}

usnd::CUnknown0047D610::CUnknown0047D610(CPCWavResData &ro_ResData) : CUnknown00486020(ro_ResData)
{
}

usnd::CUnknown00486020::CUnknown00486020(CPCWavResData &ro_ResData) : CWavResObj(ro_ResData)
{
    m_poSample = ro_ResData.m_poUnknown54;
}

CUnknown00487240::tdfnProc usnd::CUnknown00487240::FUN_00487230(void)
{
    return FUN_00487240;
}

void usnd::CUnknown00487240::FUN_00487240(void *pv_This)
{
    ((CUnknown00487240 *)pv_This)->fv_vUnknown0(NULL, 0);
}
