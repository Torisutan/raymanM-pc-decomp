#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

usnd::CObjectVarTypes::CObjectVarTypes(void)
{
}

/* 0x00477280 */
CObjectVarTypes &usnd::CObjectVarTypes::fs_roGetInst(void)
{
    static CObjectVarTypes o_Inst;

    return o_Inst;
}

/* 0x004772D0 */
usnd::CObjectVarTypes::~CObjectVarTypes()
{
}

/* 0x00477370 */
const CObjectVarType &usnd::CObjectVarTypes::f_roGetObjectVarType(const sstring &ro_Name)
{
    spair<CObjectVarTypeMap::iterator, bool> o_Result;

    o_Result = m_oTypes.insert(CObjectVarTypeMap::V(ro_Name, CObjectVarType(ro_Name)));
    return (*o_Result.first).second;
}
