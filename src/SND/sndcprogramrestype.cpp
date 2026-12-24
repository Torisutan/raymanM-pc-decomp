#include "SND/sndrestype.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CProgramResType)

CProgramResType &DAT_00627290 = SND_M_LookupSingleInst(CProgramResType);

/* 0x004809B0 */
usnd::CProgramResType::CProgramResType(void) : CResType("CProgramResData", "Program")
{
    CCmdInterface *po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oCommands.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oCommands.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("EventTarget");
    m_oCommands.f_vInsertInterface(*po_Interface);
    m_oCommands.f_vAddCommand(1005, "int iSetTimer(int,tdfnWaveCallback)", false);
    m_oCommands.f_vAddCommand(1006, "void KillTimer(int)", false);
}

/* 0x00480BC0 */
CProgramResType &usnd::CProgramResType::fs_roGetInst(void)
{
    static CProgramResType &ro_Inst = SND_M_LookupSingleInst(CProgramResType);

    return ro_Inst;
}
