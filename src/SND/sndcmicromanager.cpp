#include "SND/sndclink.hpp"
#include "SND/sndsingleinst.hpp"

SND_M_SingleInst(CMicroManager)

CMicroManager &DAT_00626CFC = SND_M_LookupSingleInst(CMicroManager);

/* 0x004706A0 */
CMicroManager &CMicroManager::fs_roGetInst(void)
{
    static CMicroManager &ro_Inst = SND_M_LookupSingleInst(CMicroManager);

    return ro_Inst;
}
