#include "SND/sndvar.hpp"

using namespace usnd;

usnd::CStringVarType::CStringVarType(void) : TBaseVarType<sstring>(eString, "String")
{
}

/* 0x00488CB0 */
CStringVarType &usnd::CStringVarType::fs_roGetInst(void)
{
    static CStringVarType o_StringVarType;

    return o_StringVarType;
}
