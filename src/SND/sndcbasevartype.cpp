#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CBaseVarType::CBaseVarType(tdeBaseType eBaseType, const sstring &ro_Name) : CSndVarType(CSndVarType::eBaseType, ro_Name), m_eBaseType(eBaseType)
{
}

/* 0x00484E30 */
void usnd::CBaseVarType::fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteVarDataToFlow(ro_Data, ro_Flow);
}

/* 0x00484E40 */
void usnd::CBaseVarType::fv_vWriteToFlow(CDestFlow &ro_Flow) const
{
    CSndVarType::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, (unsigned int)m_eBaseType);
}

usnd::CBaseVarType::tdeBaseType usnd::CBaseVarType::f_eGetBaseType(void) const
{
    return m_eBaseType;
}
