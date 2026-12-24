#include "SND/sndresdata.hpp"

using namespace usnd;

const CClassInfo &usnd::CIdObj::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0047F480 */
const CClassInfo &usnd::CIdObj::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CIdObj", &CRTTIClass::fs_roGetPrivateClassInfo(), sizeof(CIdObj), 1, 0, 0);

    return *po_Info;
}

/* 0x0047F580 */
usnd::CIdObj::CIdObj(void)
{
    m_oId.f_vGenerate();
}

/* 0x0047F5E0 */
const CClassInfo &usnd::CIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0047F610 */
void usnd::CIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CUUID o_Id;

    o_Id.f_vReadFromFlow(ro_Flow);
    fv_vSetId(o_Id);
}

/* 0x0047F640 */
void usnd::CIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    m_oId.f_vWriteToFlow(ro_Flow);
}

/* 0x0047F650 */
void usnd::CIdObj::fv_vSetId(const CUUID &ro_Id)
{
    m_oId = ro_Id;
}
