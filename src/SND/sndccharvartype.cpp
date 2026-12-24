#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CCharVarType::CCharVarType(void) : TBaseVarType<char>(eChar, "Char")
{
}

/* 0x00488A20 */
CCharVarType &usnd::CCharVarType::fs_roGetInst(void)
{
    static CCharVarType o_CharVarType;

    return o_CharVarType;
}

/* 0x00488A70 */
CVarData *usnd::CCharVarType::fv_poCreateVarData(void) const
{
    return new TTypedVarData<char>(this);
}
