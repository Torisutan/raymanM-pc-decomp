#include "SND/sndcunknown00479b70.hpp"

using namespace usnd;

unsigned int usnd::CUnknown00479B70::ms_uiLoadedVersion;

usnd::CUnknown00479B70::CUnknown00479B70(const CUUID &ro_Id, const sstring &ro_ClassName, unsigned int uiPos)
    : m_oClassName(ro_ClassName), m_oId(ro_Id), m_uiPos(uiPos), m_bUnknown24(false), m_bUnknown25(false)
{
}

void usnd::CUnknown00479B70::FUN_00479E60(CSrcFlow &ro_Flow)
{
    int bUnknown;

    CSrcFlowHelper::fs_vRead(ro_Flow, m_oClassName);
    m_oId.f_vReadFromFlow(ro_Flow);
    ro_Flow.fv_uiRead(&m_uiPos, sizeof(unsigned int), 1);
    ro_Flow.fv_uiRead(&m_uiSize, sizeof(unsigned int), 1);
    ro_Flow.fv_uiRead(&bUnknown, sizeof(int), 1);
    m_bUnknown24 = bUnknown != 0;
    if (ms_uiLoadedVersion > 1)
        m_oUnknown2C.FUN_0047A0A0(ro_Flow);
}

usnd::CUnknown0047A030::CUnknown0047A030(void)
{
}
