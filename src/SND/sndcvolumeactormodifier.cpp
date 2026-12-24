#include "SND/sndcactormodifiers.hpp"

using namespace usnd;

/* 0x00474D50 */
usnd::CVolumeActorModifier::CVolumeActorModifier(CActorObj *po_Actor) : CActorModifiers(po_Actor, 0.0f)
{
}

/* 0x00474D70 */
void usnd::CVolumeActorModifier::fv_vRecomputeResult(void)
{
    m_fValue = m_fDirectValue;
    for (CModifierMap::iterator it = m_oModifiers.begin(); it != m_oModifiers.end(); ++it)
        m_fValue += (*it).second.m_fCoeff * (*it).second.m_poVar->f_oGetValue();
    m_bChanged = true;
}
