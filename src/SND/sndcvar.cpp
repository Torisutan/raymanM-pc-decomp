#include "SND/sndvar.hpp"

using namespace usnd;

/* 0x00476710 */
void usnd::CVar::f_vValueChanged(void)
{
    for (CVarNotifTargets::iterator it = m_oTargets.begin(); it != m_oTargets.end(); ++it)
        (*it).first->fv_vVarChanged(*this);
}

/* 0x00476770 */
void usnd::CVar::f_vValueAccessed(void)
{
    for (CVarNotifTargets::iterator it = m_oTargets.begin(); it != m_oTargets.end(); ++it)
        (*it).first->fv_vVarAccessed(*this);
}

/* 0x004767D0 */
void usnd::CVar::f_vAddNotifTarget(CVarNotifTarget &ro_Target)
{
    m_oTargets.insert(&ro_Target);
}
