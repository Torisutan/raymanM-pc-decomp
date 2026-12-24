#include "SND/sndvar.hpp"

using namespace usnd;

/* 0x0047FEA0 */
usnd::CVarData::CVarData(const CSndVarType *po_Type) : m_poType(po_Type)
{
}

/* 0x0047FEE0 */
usnd::CVarData::~CVarData()
{
}

/* 0x0047FEF0 */
void usnd::CVarData::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    m_poType->fv_vWriteVarDataToFlow(*this, ro_Flow);
}

/* 0x0047FF10 */
void usnd::CVarData::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    m_poType->fv_vReadVarDataFromFlow(*this, ro_Flow);
}
