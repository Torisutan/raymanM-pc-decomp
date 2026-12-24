#include "SND/sndrestype.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CProgramResType)

CProgramResType &DAT_00627290 = SND_M_LookupSingleInst(CProgramResType);

/* 0x00480BC0 */
CProgramResType &usnd::CProgramResType::fs_roGetInst(void)
{
    static CProgramResType &ro_Inst = SND_M_LookupSingleInst(CProgramResType);

    return ro_Inst;
}
