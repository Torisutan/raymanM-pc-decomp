#include "SND/sndcunknown0046bf00.hpp"

using namespace usnd;

static CIdObjPtrMgr &gs_roIdObjPtrMgr = CIdObjPtrMgr::fs_roGetInst();

CIdObj *usnd::CUnknown0046BF00::FUN_0046BF00(const CUUID &ro_Id)
{
    if (m_oIds.find(ro_Id) == m_oIds.end())
        m_oIds.insert(ro_Id);

    CIdObj *po_Obj = gs_roIdObjPtrMgr.f_poGetIdObj(ro_Id);

    if (po_Obj)
        return po_Obj;
    po_Obj = m_roUnknownC.fv_poUnknown0(ro_Id);
    if (po_Obj)
    {
        for (int i = 0; i < 10; i++)
        {
            tdoIds o_Ids;

            gs_roIdObjPtrMgr.FUN_0046B2B0(o_Ids);
            m_roUnknownC.fv_vUnknown8(o_Ids);
            if (o_Ids.size() == 0)
                break;
        }
    }
    return po_Obj;
}

usnd::CUnknown0046BF00::~CUnknown0046BF00()
{
    for (tdoIds::iterator o_It = m_oIds.begin(); o_It != m_oIds.end(); o_It++)
        delete gs_roIdObjPtrMgr.f_poGetIdObj(*o_It);
}
