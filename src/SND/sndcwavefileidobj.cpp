#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x0047E830 */
const CClassInfo &usnd::CWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CWaveFileIdObj", &CRefIdObj::fs_roGetPrivateClassInfo(), sizeof(CWaveFileIdObj), 2, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x0047E930 */
CRTTIClass *usnd::CWaveFileIdObj::fs_poCreateObj(void)
{
    return new CWaveFileIdObj;
}

/* 0x0047EA50 */
const CClassInfo &usnd::CWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0047EA80 */
usnd::CWaveFileIdObj::~CWaveFileIdObj()
{
    delete m_poEdiWaveFile;
    m_poEdiWaveFile = NULL;
}

/* 0x0047EB10 */
CEdiWaveFile *usnd::CWaveFileIdObj::f_poGetEdiWaveFile(void)
{
    return m_poEdiWaveFile;
}
