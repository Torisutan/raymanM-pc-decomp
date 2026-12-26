#include "SND/sndclink.hpp"

/* 0x00464480 */
CActorObj::CActorObj(CActorResData &ro_ResData)
    : CResObj(ro_ResData, CActorResType::fs_roGetInst()), m_oPitchModifier(this), m_oRolloff(ro_ResData.m_oRolloff), m_b3DChanged(false),
      m_bPositioned(ro_ResData.m_b3D), m_b2DValid(false), m_oVolModifier(this), m_oContext(this)
{
    for (CVarDataMap::iterator it = ro_ResData.fn_roUnknownInlinedGetVars().begin(); it != ro_ResData.fn_roUnknownInlinedGetVars().end(); it++)
    {
        const sstring &ro_Name = (*it).first;
        CVarData *po_Data = (*it).second;
        const CSndVarType &ro_Type = po_Data->fn_roUnknownInlinedGetType();

        FUN_004649C0().f_poGetVarAccess08()->fv_poCreateVar(ro_Name, ro_Type, po_Data);
    }
}
