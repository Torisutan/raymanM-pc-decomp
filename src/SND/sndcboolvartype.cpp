#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CBoolVarType::CBoolVarType(void) : TBaseVarType<bool>(eBool, "Bool")
{
}

/* 0x00476C80 */
CBoolVarType &usnd::CBoolVarType::fs_roGetInst(void)
{
    static CBoolVarType o_BoolVarType;

    return o_BoolVarType;
}

/* 0x00476CF0 */
CVarData *usnd::CBoolVarType::fv_poCreateVarData(void) const
{
    return new TTypedVarData<bool>(this);
}
