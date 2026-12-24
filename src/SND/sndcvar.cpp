#include "SND/sndvar.hpp"

using namespace usnd;

/* 0x00476710 */
void usnd::CVar::f_vValueChanged(void)
{
    for (CVarNotifTargets::iterator it = m_oTargets.begin(); it != m_oTargets.end(); ++it)
        (*it)->fv_vVarChanged(*this);
}

/* 0x00476770 */
void usnd::CVar::f_vValueAccessed(void)
{
    for (CVarNotifTargets::iterator it = m_oTargets.begin(); it != m_oTargets.end(); ++it)
        (*it)->fv_vVarAccessed(*this);
}

/* 0x004767D0 */
void usnd::CVar::f_vAddNotifTarget(CVarNotifTarget &ro_Target)
{
    m_oTargets.insert(&ro_Target);
}

/* 0x00476430 */
usnd::CVar::CVar(const sstring &ro_Name) : m_oName(ro_Name)
{
}

/* 0x00476620 */
usnd::CVar::~CVar()
{
    for (CVarNotifTargets::iterator it = m_oTargets.begin(); it != m_oTargets.end(); it++)
        (*it)->fv_vVarDestroyed(*this);
}

void usnd::CVar::FUN_00476870(CVarNotifTarget &ro_Target)
{
    m_oTargets.erase(&ro_Target);
}
