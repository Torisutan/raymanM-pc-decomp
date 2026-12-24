#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x00470080 */
const CClassInfo &usnd::CPCWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CPCWaveFileIdObj", &CWaveFileIdObj::fs_roGetPrivateClassInfo(), sizeof(CPCWaveFileIdObj), 1, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x00470180 */
CRTTIClass *usnd::CPCWaveFileIdObj::fs_poCreateObj(void)
{
    return new CPCWaveFileIdObj;
}

/* 0x004701E0 */
usnd::CPCWaveFileIdObj::CPCWaveFileIdObj(void) : m_pvUnknown40(NULL)
{
    m_poEdiWaveFile = new CEdiWaveFile;
}

/* 0x00470250 */
const CClassInfo &usnd::CPCWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x004704D0 */
void usnd::CPCWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vWriteToFlow(ro_Flow);
}
