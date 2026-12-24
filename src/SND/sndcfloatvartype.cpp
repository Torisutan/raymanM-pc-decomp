#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CFloatVarType::CFloatVarType(void) : TBaseVarType<float>(eFloat, "Float")
{
}

/* 0x00477A50 */
CFloatVarType &usnd::CFloatVarType::fs_roGetInst(void)
{
    static CFloatVarType o_FloatVarType;

    return o_FloatVarType;
}

/* 0x00477AA0 */
CVarData *usnd::CFloatVarType::fv_poCreateVarData(void) const
{
    return new TTypedVarData<float>(this);
}
