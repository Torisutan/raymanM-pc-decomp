#include "SND/sndcunknown00479b70.hpp"
#include "SND/sndflow.hpp"

using namespace usnd;

usnd::CUnknown00468100::~CUnknown00468100()
{
}

CIdObj *usnd::CUnknown00468100::fv_poUnknown0(const CUUID &ro_Id)
{
    smap<CUUID, CIdObj *, less<CUUID> >::iterator o_Obj = m_oUnknown10.find(ro_Id);

    if (o_Obj != m_oUnknown10.end())
    {
        CIdObj *po_Obj = (*o_Obj).second;

        m_oUnknown10.erase(o_Obj);
        return po_Obj;
    }

    smap<CUUID, CUnknown00479B70, less<CUUID> >::iterator o_It = m_oUnknown4.find(ro_Id);

    if (o_It == m_oUnknown4.end())
        return NULL;

    CUnknown00479B70 &ro_Info = (*o_It).second;
    CStdFileSrcFlow   o_File;

    if (!o_File.f_bOpen(ro_Info.m_oFileName.c_str()))
        return NULL;
    o_File.fv_uiSetPos(ro_Info.m_uiPos, CFlow::E_Begin);

    CConfinedSrcFlow o_Flow(o_File, ro_Info.m_uiSize);
    CFlowContext     o_Context(false, ro_Info.m_oFileName, o_Flow, o_File.fv_uiGetPos());
    sstring          o_Name;

    CSrcFlowHelper::fs_vRead(o_Flow, o_Name);

    CIdObj *po_New = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(sstring(ro_Info.m_oClassName.c_str()));

    po_New->fv_vReadFromFlow(o_Flow);
    return po_New;
}

void usnd::CUnknown00468100::FUN_004694A0(void)
{
    m_oUnknown10.clear();
}

void usnd::CUnknown00468100::FUN_004695B0(void)
{
    m_oUnknown4.clear();
}
