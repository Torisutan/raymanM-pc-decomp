#include "SND/sndcunknown00479b70.hpp"

using namespace usnd;

unsigned int usnd::CUnknown00479B70::ms_uiLoadedVersion;

usnd::CUnknown00479B70::CUnknown00479B70(const CUUID &ro_Id, const sstring &ro_ClassName, unsigned int uiPos)
    : m_oClassName(ro_ClassName), m_oId(ro_Id), m_uiPos(uiPos), m_bUnknown24(false), m_bUnknown25(false)
{
}

usnd::CUnknown00479B70::CUnknown00479B70(const CUnknown00479B70 &ro_Info)
    : m_oClassName(ro_Info.m_oClassName), m_oId(ro_Info.m_oId), m_uiPos(ro_Info.m_uiPos), m_oFileName(ro_Info.m_oFileName),
      m_bUnknown24(ro_Info.m_bUnknown24), m_bUnknown25(ro_Info.m_bUnknown25), m_uiSize(ro_Info.m_uiSize), m_oUnknown2C(ro_Info.m_oUnknown2C)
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

usnd::CUnknown0047A030::CUnknown0047A030(const CUnknown0047A030 &ro_Refs)
    : m_oUnknown0(ro_Refs.m_oUnknown0), m_oUnknownC(ro_Refs.m_oUnknownC)
{
}

usnd::CUnknown0047A030::CUnknown0047A030(void)
{
}

void usnd::CUnknown0047A030::FUN_0047A0A0(CSrcFlow &ro_Flow)
{
    unsigned int ui_Nb;
    unsigned int ui_NbKeys;
    unsigned int i;

    ro_Flow.fv_uiRead(&ui_Nb, sizeof(unsigned int), 1);
    for (i = 0; i < ui_Nb; i++)
    {
        CUUID o_Id;

        o_Id.f_vReadFromFlow(ro_Flow);
        m_oUnknownC.insert(o_Id);
    }
    ro_Flow.fv_uiRead(&ui_NbKeys, sizeof(unsigned int), 1);

    smultimap<unsigned int, CUUID, less<unsigned int> >::iterator o_End = m_oUnknown0.end();

    for (i = 0; i < ui_NbKeys; i++)
    {
        unsigned int ui_Key = 0;
        unsigned int j;

        ro_Flow.fv_uiRead(&ui_Key, sizeof(unsigned int), 1);
        ro_Flow.fv_uiRead(&ui_Nb, sizeof(unsigned int), 1);
        for (j = 0; j < ui_Nb; j++)
        {
            CUUID o_Id;

            o_Id.f_vReadFromFlow(ro_Flow);
            m_oUnknown0.insert(o_End, spair<const unsigned int, CUUID>(ui_Key, o_Id));
        }
    }
}
