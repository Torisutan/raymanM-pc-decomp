#include "SND/sndcactormodifiers.hpp"

/* 0x004757C0 */
usnd::CActorModifiers::CVarModifier::CVarModifier(TTypedVar<float> *poVar, float fCoeff) : m_fCoeff(fCoeff), m_poVar(poVar)
{
}
