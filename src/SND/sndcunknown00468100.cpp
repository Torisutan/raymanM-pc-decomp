#include "SND/sndcunknown00479b70.hpp"
#include "SND/sndflow.hpp"
#include "SND/sndvar.hpp"

using namespace usnd;

extern const long DAT_00583B40 = 0;

usnd::CUnknown00468100::CUnknown00468100(void)
{
}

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

bool usnd::CUnknown00468100::fv_bUnknown4(const sstring &ro_FileName)
{
    CStdFileSrcFlow o_File;

    if (!o_File.f_bOpen(ro_FileName.c_str()))
        return false;

    unsigned int ui_Size;
    unsigned int ui_Unknown;
    unsigned int ui_Nb;

    ReadFromFlow(o_File, ui_Size);
    o_File.fv_uiSetPos(ui_Size - 4, CFlow::E_Current);
    ReadFromFlow(o_File, ui_Unknown);
    ReadFromFlow(o_File, CUnknown00479B70::ms_uiLoadedVersion);
    ReadFromFlow(o_File, ui_Nb);

    slist<CUnknown00479B70> o_ToLoad(0);

    for (unsigned int ui = 0; ui < ui_Nb; ui++)
    {
        CUnknown00479B70 o_Info(CUUID::ms_NULL, "", 0);

        o_Info.FUN_00479E60(o_File);
        o_Info.m_oFileName = ro_FileName;
        m_oUnknown4.insert(tdoInfos::V(o_Info.m_oId, o_Info));
        if (o_Info.m_bUnknown24)
            o_ToLoad.push_front(o_Info);
    }
    for (slist<CUnknown00479B70>::iterator o_It = o_ToLoad.begin(); o_It != o_ToLoad.end(); ++o_It)
    {
        o_File.fv_uiSetPos((*o_It).m_uiPos, CFlow::E_Begin);

        CConfinedSrcFlow o_Flow(o_File, (*o_It).m_uiSize);
        CFlowContext     o_Context(false, ro_FileName, o_Flow, o_File.fv_uiGetPos());
        sstring          o_Name;

        CSrcFlowHelper::fs_vRead(o_Flow, o_Name);

        CIdObj *po_New = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(sstring((*o_It).m_oClassName.c_str()));

        po_New->fv_vReadFromFlow(o_Flow);
        m_oUnknown10.insert(tdoObjs::V(po_New->m_oId, po_New));
    }
    return true;
}

void usnd::CUnknown00468100::fv_vUnknown8(sset<CUUID, less<CUUID> > &ro_Ids)
{
    tdoSorted o_Infos;
    sset<CUUID, less<CUUID> >::iterator o_Id;

    for (o_Id = ro_Ids.begin(); o_Id != ro_Ids.end(); o_Id++)
    {
        tdoObjs::iterator o_Obj;

        o_Obj = m_oUnknown10.find(*o_Id);
        if (o_Obj == m_oUnknown10.end())
        {
            tdoInfos::iterator o_It;

            o_It = m_oUnknown4.find(*o_Id);

            if (o_It != m_oUnknown4.end())
                o_Infos.insert(tdoSorted::V((*o_It).second.m_oFileName.c_str(), CUnknown00479B70((*o_It).second)));
        }
    }

    sstring         o_FileName("");
    CStdFileSrcFlow o_File;

    for (tdoSorted::iterator o_It = o_Infos.begin(); o_It != o_Infos.end(); o_It++)
    {
        CUnknown00479B70 &ro_Info = (*o_It).second;

        if (o_FileName != ro_Info.m_oFileName)
        {
            o_FileName = ro_Info.m_oFileName;
            o_File.f_vClose();
            if (!o_File.f_bOpen(o_FileName.c_str()))
                return;
        }
        o_File.fv_uiSetPos(ro_Info.m_uiPos, CFlow::E_Begin);

        CConfinedSrcFlow o_Flow(o_File, ro_Info.m_uiSize);
        CFlowContext     o_Context(false, o_FileName, o_Flow, o_File.fv_uiGetPos());
        sstring          o_Name;

        CSrcFlowHelper::fs_vRead(o_Flow, o_Name);

        CIdObj *po_New = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(ro_Info.m_oClassName.c_str());

        po_New->fv_vReadFromFlow(o_Flow);
        m_oUnknown10.insert(tdoObjs::V(po_New->m_oId, po_New));
    }
}

void usnd::CUnknown00468100::FUN_004694A0(void)
{
    m_oUnknown10.clear();
}

void usnd::CUnknown00468100::FUN_004695B0(void)
{
    m_oUnknown4.clear();
}
