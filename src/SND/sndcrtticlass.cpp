#include "SND/sndresdata.hpp"

using namespace usnd;

/* 0x00485ED0 */
usnd::CRTTIClass::CRTTIClass(void)
{
}

/* 0x00485F00 */
usnd::CRTTIClass::~CRTTIClass()
{
}

/* 0x00485F10 */
const CClassInfo &usnd::CRTTIClass::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

const CClassInfo &usnd::CRTTIClass::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x00485F20 */
const CClassInfo &usnd::CRTTIClass::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CRTTIClass", 0, sizeof(CRTTIClass), 0, 0, 0);

    return *po_Info;
}
