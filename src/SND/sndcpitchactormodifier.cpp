#include "SND/sndcactormodifiers.hpp"

using namespace usnd;

/* 0x00474E00 */
usnd::CPitchActorModifier::CPitchActorModifier(CActorObj *po_Actor) : CActorModifiers(po_Actor, 1.0f)
{
}

/* 0x00474E20 */
void usnd::CPitchActorModifier::fv_vRecomputeResult(void)
{
    m_fValue = m_fDirectValue;
    for (CModifierMap::iterator it = m_oModifiers.begin(); it != m_oModifiers.end(); ++it)
        m_fValue *= (*it).second.m_fCoeff * (*it).second.m_poVar->f_oGetValue();
    m_bChanged = true;
}
