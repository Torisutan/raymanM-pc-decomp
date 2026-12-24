#include "SND/sndclink.hpp"
#include "SND/sndsingleinst.hpp"

SND_M_SingleInst(CIdObjPtrMgr)

CIdObjPtrMgr &DAT_00626B7C = SND_M_LookupSingleInst(CIdObjPtrMgr);

/* 0x0046B0B0 */
CIdObjPtrMgr &CIdObjPtrMgr::fs_roGetInst(void)
{
    static CIdObjPtrMgr &ro_Inst = SND_M_LookupSingleInst(CIdObjPtrMgr);

    return ro_Inst;
}
