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
