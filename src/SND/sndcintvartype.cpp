#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CIntVarType::CIntVarType(void) : TBaseVarType<int>(eInt, "Int")
{
}

/* 0x00476FE0 */
CIntVarType &usnd::CIntVarType::fs_roGetInst(void)
{
    static CIntVarType o_IntVarType;

    return o_IntVarType;
}

/* 0x00477030 */
CVarData *usnd::CIntVarType::fv_poCreateVarData(void) const
{
    return new TTypedVarData<int>(this);
}
