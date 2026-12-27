#include "SND/sndcactormodifiers.hpp"

using namespace usnd;

/* 0x004757E0 */
usnd::CActorModifiers::CActorModifiers(CActorObj *po_Actor, float fValue) : m_poActor(po_Actor), m_fDirectValue(fValue), m_fValue(fValue), m_bChanged(false)
{
}

/* 0x00475840 */
usnd::CActorModifiers::~CActorModifiers()
{
    for (CModifierMap::iterator it = m_oModifiers.begin(); it != m_oModifiers.end(); ++it)
        (*it).second.m_poVar->FUN_00476870(*this);
}

/* 0x004759D0 */
void usnd::CActorModifiers::fv_vAddModifier(TTypedVar<float> &ro_Var, float fCoeff)
{
    ro_Var.f_vAddNotifTarget(*this);
    m_oModifiers.insert(CModifierMap::V(&ro_Var, CVarModifier(&ro_Var, fCoeff)));
    fv_vRecomputeResult();
}

/* 0x00475B10 */
void usnd::CActorModifiers::fv_vRemoveModifier(TTypedVar<float> &ro_Var)
{
    ro_Var.FUN_00476870(*this);
    m_oModifiers.erase(&ro_Var);
    fv_vRecomputeResult();
}

/* 0x00475C80 */
void usnd::CActorModifiers::fv_vVarChanged(CVar &ro_Var)
{
    fv_vRecomputeResult();
}

/* 0x00475C90 */
void usnd::CActorModifiers::fv_vVarDestroyed(CVar &ro_Var)
{
    m_oModifiers.erase((TTypedVar<float> *)&ro_Var);
    fv_vRecomputeResult();
}

void usnd::CActorModifiers::fv_vVarAccessed(CVar &ro_Var)
{
}

/* 0x00475DF0 */
void usnd::CActorModifiers::f_vSetDirectValue(float fValue)
{
    m_fDirectValue = fValue;
    fv_vRecomputeResult();
}
