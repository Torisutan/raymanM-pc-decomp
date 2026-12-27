#include "SND/sndclink.hpp"

using namespace usnd;

const CClassInfo &usnd::CActorResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x00471A90 */
const CClassInfo &usnd::CActorResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CActorResData", &CResData::fs_roGetPrivateClassInfo(), sizeof(CActorResData), 2, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x00471B90 */
CRTTIClass *usnd::CActorResData::fs_poCreateObj(void)
{
    return new CActorResData;
}

/* 0x00471CD0 */
const CClassInfo &usnd::CActorResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x00471F70 */
CResType &usnd::CActorResData::fv_roGetResType(void)
{
    return CActorResType::fs_roGetInst();
}

/* 0x00471BF0 */
usnd::CActorResData::CActorResData(void) : m_b3D(true), m_oRolloff(CRolloffParam::ms_DefaultParams), m_poVarAccess(NULL)
{
    FUN_004A5F20(&CGlobalVarAccess::fs_roGetInst());
}

/* 0x00471E40 */
usnd::CActorResData::~CActorResData()
{
    FUN_004723D0();
}

/* 0x00471F80 */
CResObj *usnd::CActorResData::fv_poCreateResObj(void)
{
    CActorObj            *po_Obj = new CActorObj(*this);
    CProgramSet::iterator it;

    if (DAT_006271E4)
        DAT_006271E4->fv_vUnknown0(*this, po_Obj);
    for (it = m_oPrograms.begin(); it != m_oPrograms.end(); it++)
    {
        CResObj *po_Program = (*it)->fv_poCreateResObj();
        CActorProgramContext &ro_Context = po_Obj->FUN_004649C0();

        ro_Context.fv_vAddRunningObj(*po_Program, "Program", true, po_Obj);
    }
    return po_Obj;
}

void usnd::CActorResData::FUN_00472110(const CUUID &ro_Id)
{
    m_oPrograms.insert(CIdObjPtr<CProgramResData>(ro_Id));
}

void usnd::CActorResData::FUN_00472250(CVarData *po_Data, const sstring &ro_Name)
{
    m_oVars.insert(CVarDataMap::V(ro_Name, po_Data));
}

void usnd::CActorResData::FUN_004723D0(void)
{
    for (CVarDataMap::iterator it = m_oVars.begin(); it != m_oVars.end(); ++it)
        delete (*it).second;
    m_oVars.clear();
}

/* 0x00472480 */
void usnd::CActorResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    unsigned int uiNb;
    unsigned int uiVersion;

    CResData::fv_vReadFromFlow(ro_Flow);
    uiVersion = m_uiVersion;
    if (uiVersion > 1)
    {
        sstring o_Unknown;

        ReadFromFlow(ro_Flow, o_Unknown);
        m_oUnknown14 = o_Unknown;
    }
    ReadFromFlow(ro_Flow, uiNb);
    for (unsigned int ui = 0; ui < uiNb; ui++)
    {
        CUUID o_Id;

        o_Id.f_vReadFromFlow(ro_Flow);
        FUN_00472110(o_Id);
    }
    ReadFromFlow(ro_Flow, uiNb);
    for (unsigned int uiVar = 0; uiVar < uiNb; uiVar++)
    {
        sstring o_Name;

        CSrcFlowHelper::fs_vRead(ro_Flow, o_Name);

        CVarData *po_Data = CVarFactory::fs_roGetInst().f_poReadVarDataFromFlow(ro_Flow);

        FUN_00472250(po_Data, o_Name);
    }
    m_oRolloff.f_vReadFromFlow(ro_Flow);

    bool b3D;

    ReadFromFlow(ro_Flow, b3D);
    m_b3D = b3D;
}

/* 0x00472660 */
void usnd::CActorResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);
    if (fv_roGetClassInfo().m_uiVersion > 1)
        WriteToFlow(ro_Flow, m_oUnknown14);
    WriteToFlow(ro_Flow, m_oPrograms.size());
    for (CProgramSet::iterator it = m_oPrograms.begin(); it != m_oPrograms.end(); it++)
        (*it).f_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_oVars.size());
    for (CVarDataMap::iterator itVar = m_oVars.begin(); itVar != m_oVars.end(); itVar++)
    {
        CVarData *po_Data = (*itVar).second;

        WriteToFlow(ro_Flow, (*itVar).first);
        po_Data->f_vWriteToFlow(ro_Flow);
    }
    m_oRolloff.f_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_b3D);
}

/* 0x004728E0 */
void usnd::CActorResData::fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs)
{
    for (CProgramSet::iterator it = m_oPrograms.begin(); it != m_oPrograms.end(); ++it)
    {
        CProgramResData *po_Obj = *it;

        if (po_Obj)
            ro_Objs.push_back(po_Obj);
    }
}

void usnd::CActorResData::FUN_004A5F20(CVarAccess *po_VarAccess)
{
    m_poVarAccess = po_VarAccess;
}
