#include "SND/sndvar.hpp"

using namespace usnd;

CSndVarType::tdeType usnd::CSndVarType::f_eGetType(void) const
{
    return m_eType;
}

/* 0x004852A0 */
usnd::CSndVarType::CSndVarType(tdeType eType, const sstring &ro_Name) : m_eType(eType), m_oName(ro_Name)
{
}

/* 0x004853E0 */
void usnd::CSndVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    fv_vWriteToFlow(ro_Flow);
}

void usnd::CSndVarType::fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const
{
}

/* 0x004853F0 */
void usnd::CSndVarType::fv_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, (unsigned int)m_eType);
}
