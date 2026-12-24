#include "SND/sndrestype.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CActorResType)

CActorResType &DAT_00626EF8 = SND_M_LookupSingleInst(CActorResType);

/* 0x00474F00 */
usnd::CActorResType::CActorResType(void) : CResType("CActorResData", "Actor")
{
    CCmdInterface *po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oCommands.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("EventTarget");
    m_oCommands.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oCommands.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res3D");
    m_oCommands.f_vInsertInterface(*po_Interface);
    m_oCommands.f_vAddCommand(1100, "void SetRolloff(float,float,float)", false);
    m_oCommands.f_vAddCommand(1101, "void Kill()", false);
}

/* 0x004753E0 */
CActorResType &usnd::CActorResType::fs_roGetInst(void)
{
    static CActorResType &ro_Inst = SND_M_LookupSingleInst(CActorResType);

    return ro_Inst;
}
