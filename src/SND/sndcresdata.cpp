#include "SND/sndresdata.hpp"

using namespace usnd;

const CClassInfo &usnd::CResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0047C220 */
const CClassInfo &usnd::CResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CResData", &CRefIdObj::fs_roGetPrivateClassInfo(), sizeof(CResData), 2, 0, 0);

    return *po_Info;
}

/* 0x0047C320 */
usnd::CResData::CResData(void) : m_uiVersion(0)
{
}

/* 0x0047C3A0 */
const CClassInfo &usnd::CResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0047C3D0 */
usnd::CResData::~CResData()
{
}

/* 0x0047C400 */
void usnd::CResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CRefIdObj::fv_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_uiVersion);
}

/* 0x0047C430 */
void usnd::CResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CRefIdObj::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, fv_roGetClassInfo().m_uiVersion);
}
