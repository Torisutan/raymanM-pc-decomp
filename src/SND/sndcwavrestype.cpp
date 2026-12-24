#include "SND/sndrestype.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CWavResType)

CWavResType &DAT_006272F8 = SND_M_LookupSingleInst(CWavResType);

/* 0x00485C00 */
CWavResType &usnd::CWavResType::fs_roGetInst(void)
{
    static CWavResType &ro_Inst = SND_M_LookupSingleInst(CWavResType);

    return ro_Inst;
}
