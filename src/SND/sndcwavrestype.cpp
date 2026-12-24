#include "SND/sndrestype.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CWavResType)

CWavResType &DAT_006272F8 = SND_M_LookupSingleInst(CWavResType);

/* 0x00485870 */
usnd::CWavResType::CWavResType(void) : CResType("CPCWavResData", "Wave")
{
    CCmdInterface *po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Playable");
    m_oCommands.f_vInsertInterface(*po_Interface);
    po_Interface = CStdCmdInterfaces::fs_roGetInst().f_poGetInterface("Res2D");
    m_oCommands.f_vInsertInterface(*po_Interface);
    m_oCommands.f_vAddCommand(1000, "void SetNextWave(Wave)", false);
    m_oCommands.f_vAddCommand(1001, "void SetTransitionCallback(tdfnWaveCallback)", false);
    m_oCommands.f_vAddCommand(1002, "void DoTransition(Wave)", false);
    m_oCommands.f_vAddCommand(1006, "void SetTransMarker(string, tdfnWaveCallback)", false);
    m_oCommands.f_vAddCommand(1007, "void GotoMarker(string)", false);
    m_oCommands.f_vAddCommand(1008, "void SetEndNotif(tdfnWaveCallback)", false);
    m_oCommands.f_vAddCommand(1009, "void GotoStart()", false);
    m_oCommands.f_vAddCommand(1010, "void SetNextTransNotif(tdfnWaveCallback)", false);
    m_oCommands.f_vAddCommand(1011, "void SetNextTransMarker(string, tdfnWaveCallback)", false);
    m_oCommands.f_vAddCommand(1012, "void SetSyncMarker(string, tdfnWaveCallback)", false);
}

/* 0x00485C00 */
CWavResType &usnd::CWavResType::fs_roGetInst(void)
{
    static CWavResType &ro_Inst = SND_M_LookupSingleInst(CWavResType);

    return ro_Inst;
}
