#include "SND/sndresdata.hpp"

using namespace usnd;

const CClassInfo &usnd::CRefIdObj::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0047BFE0 */
const CClassInfo &usnd::CRefIdObj::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CRefIdObj", &CIdObj::fs_roGetPrivateClassInfo(), sizeof(CRefIdObj), 1, 0, 0);

    return *po_Info;
}

/* 0x0047C0E0 */
usnd::CRefIdObj::CRefIdObj(void) : m_bUnknownC(false)
{
    CIdObjPtrMgr::fs_roGetInst().f_vAddIdObj(*this);
}

/* 0x0047C130 */
const CClassInfo &usnd::CRefIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0047C170 */
usnd::CRefIdObj::~CRefIdObj()
{
    CIdObjPtrMgr::fs_roGetInst().f_vRemoveIdObj(*this);
}

/* 0x0047C1D0 */
void usnd::CRefIdObj::fv_vSetId(const CUUID &ro_Id)
{
    CIdObjPtrMgr::fs_roGetInst().f_vRemoveIdObj(*this);
    CIdObj::fv_vSetId(ro_Id);
    CIdObjPtrMgr::fs_roGetInst().f_vAddIdObj(*this);
}

void usnd::CRefIdObj::fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs)
{
}
