#include "SND/sndcclassinfo.hpp"

using namespace usnd;

/* 0x00477CB0 */
usnd::CClassInfo::CClassInfo(const sstring &ro_Name, unsigned int uiObjectSize, unsigned int uiVersion, const CClassInfo *po_Base, tdfnCreate fn_poCreate, tdfnRead fn_poRead)
    : m_oName(ro_Name), m_uiObjectSize(uiObjectSize), m_uiVersion(uiVersion), m_poBase(po_Base), m_fnpoCreate(fn_poCreate), m_fnpoRead(fn_poRead)
{
}

/* 0x00477E00 */
usnd::CClassInfo::~CClassInfo()
{
}

/* 0x00477E20 */
bool usnd::CClassInfo::f_bIs(const sstring &ro_Name) const
{
    return m_oName == ro_Name;
}

/* 0x00477E50 */
bool usnd::CClassInfo::f_bIsKindOf(const sstring &ro_Name) const
{
    if (f_bIs(ro_Name))
        return true;
    for (const CClassInfo *po_Info = m_poBase; po_Info; po_Info = po_Info->m_poBase)
        if (po_Info->f_bIs(ro_Name))
            return true;
    return false;
}

/* 0x00477E90 */
CRTTIClass *usnd::CClassInfo::f_poCreateObj(void) const
{
    return m_fnpoCreate();
}
