#include "SND/sndrestype.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

/* 0x0047F7C0 */
usnd::CEventResObj::CEventResObj(CResData &ro_ResData) : CResObj(ro_ResData, CEventResType::fs_roGetInst())
{
}

SND_M_SingleInst(CEventResType)

CEventResType &DAT_00627208 = SND_M_LookupSingleInst(CEventResType);

/* 0x0047F890 */
usnd::CEventResType::CEventResType(void) : CResType("CEventResData", "Event")
{
    m_oCommands.f_vAddCommand(0, "void Trigger()", false);
}

/* 0x0047F9F0 */
CEventResType &usnd::CEventResType::fs_roGetInst(void)
{
    static CEventResType &ro_Inst = SND_M_LookupSingleInst(CEventResType);

    return ro_Inst;
}
