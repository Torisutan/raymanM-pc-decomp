#include "SND/sndresdata.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CIdObjPtrMgr)

CIdObjPtrMgr &DAT_00626B7C = SND_M_LookupSingleInst(CIdObjPtrMgr);

/* 0x0046B0B0 */
CIdObjPtrMgr &usnd::CIdObjPtrMgr::fs_roGetInst(void)
{
    static CIdObjPtrMgr &ro_Inst = SND_M_LookupSingleInst(CIdObjPtrMgr);

    return ro_Inst;
}

/* 0x0046B0E0 */
void usnd::CIdObjPtrMgr::f_vAddIdObj(CIdObj &ro_Obj)
{
    if (m_bUnknown18)
        f_roFindOrCreateLUTElement(ro_Obj.m_oId).m_poObj = &ro_Obj;
}

/* 0x0046B690 */
CLookupElement &usnd::CIdObjPtrMgr::f_roAddIdObjReference(const CUUID &ro_Id)
{
    CLookupElement &ro_Element = f_roFindOrCreateLUTElement(ro_Id);

    if (!(DAT_00626B8C == ro_Element.m_oId))
        ro_Element.m_uiNbReferences++;
    return ro_Element;
}
