#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

/* 0x00484EB0 */
usnd::CObjectVarType::CObjectVarType(const sstring &ro_ObjectTypeName)
    : CSndVarType((tdeType)3, "Object"), m_oObjectTypeName(ro_ObjectTypeName)
{
}

/* 0x00485060 */
CVarData *usnd::CObjectVarType::fv_poCreateVarData(void) const
{
    return new CObjectVarData(this);
}

/* 0x004850C0 */
void usnd::CObjectVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteVarDataToFlow(ro_Data, ro_Flow);
    ((const CObjectVarData &)ro_Data).m_oId.f_vWriteToFlow(ro_Flow);
}

/* 0x004850E0 */
void usnd::CObjectVarType::fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const
{
    ((CObjectVarData &)ro_Data).m_oId.f_vReadFromFlow(ro_Flow);
}

/* 0x00485100 */
CVar *usnd::CObjectVarType::fv_poCreateVar(const sstring &ro_Name, const CVarData *po_Data) const
{
    CObjectVar *po_Var = new CObjectVar(ro_Name);

    po_Var->m_poType = this;
    if (po_Data)
    {
        CResData *po_ResData = (CResData *)CIdObjPtrMgr::fs_roGetInst().f_poGetIdObj(((const CObjectVarData *)po_Data)->m_oId);

        if (po_ResData)
            po_Var->m_poValue = po_ResData->fv_poCreateResObj();
    }
    return po_Var;
}

/* 0x00485190 */
void usnd::CObjectVarType::fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const
{
    CResObj *const &rpo_Value = ((const CObjectVar &)ro_Var).m_poValue;

    if (rpo_Value == NULL)
        WriteToFlow(ro_Flow, CUUID::ms_NULL);
    else
    {
        CResData &ro_Data = rpo_Value->f_roGetResData();

        WriteToFlow(ro_Flow, ro_Data.m_oId);
    }
    WriteToFlow(ro_Flow, (unsigned int)&rpo_Value);
}

/* 0x00485210 */
void usnd::CObjectVarType::fv_vWriteToFlow(CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_oObjectTypeName);
}
