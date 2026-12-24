#include "SND/sndrestype.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CActorResType)

CActorResType &DAT_00626EF8 = SND_M_LookupSingleInst(CActorResType);

/* 0x004753E0 */
CActorResType &usnd::CActorResType::fs_roGetInst(void)
{
    static CActorResType &ro_Inst = SND_M_LookupSingleInst(CActorResType);

    return ro_Inst;
}
