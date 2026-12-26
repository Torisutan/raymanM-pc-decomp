#include "SND/sndclink.hpp"

/* 0x004646F0 */
CActorObj::~CActorObj()
{
}

/* 0x00464800 */
void CActorObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    switch (uiCmd)
    {
    case 6:
        FUN_00464970(*(float *)pv_Param);
        break;
    case 8:
        *(float *)pv_Param = FUN_004649B0();
        break;
    case 16:
        fv_vSetPos(((V3Ds *)pv_Param)->fX, ((V3Ds *)pv_Param)->fY, ((V3Ds *)pv_Param)->fZ);
        break;
    case 18:
    case 20:
        FUN_004648C0(uiCmd, pv_Param);
        break;
    case 1100:
        m_oRolloff = *(CRolloffParam *)pv_Param;
        break;
    case 1101:
        FUN_00464E60();
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        FUN_004648C0(uiCmd, pv_Param);
        break;
    default:
        FUN_004648C0(uiCmd, pv_Param);
        break;
    }
}

void CActorObj::FUN_004648C0(unsigned int uiCmd, void *pv_Param)
{
    for (CResObjState *po_State = m_oContext.m_oHead.m_poNext; po_State; po_State = po_State->m_poNext)
        po_State->f_vExecCmd(uiCmd, pv_Param);
}

/* 0x00464940 */
C3DParam &CActorObj::f_roGet3DParams(void)
{
    return m_o3DParams;
}

/* 0x00464950 */
void CActorObj::fv_vSetPos(float f_X, float f_Y, float f_Z)
{
    m_o3DParams.m_oPos.fX = f_X;
    m_o3DParams.m_oPos.fY = f_Y;
    m_o3DParams.m_oPos.fZ = f_Z;
    m_b3DChanged = true;
}

void CActorObj::FUN_00464970(float fVolume)
{
    m_oVolModifier.f_vSetDirectValue(fVolume);
    fVolume = m_oVolModifier.f_fTakeValue();
    FUN_004648C0(6, &fVolume);
}

float CActorObj::FUN_004649B0(void)
{
    return m_oVolModifier.m_fDirectValue;
}

CActorProgramContext &CActorObj::FUN_004649C0(void)
{
    return m_oContext;
}

/* 0x004649D0 */
void CActorObj::fv_vCallHandler(const usnd::sstring &ro_Name, void *pv_Data)
{
    tdstHandlerCall stCall;

    stCall.m_poName = &ro_Name;
    stCall.m_pvParams = pv_Data;
    FUN_004648C0(5, &stCall);
}

/* 0x00464A00 */
void CActorObj::f_vRefresh(void)
{
    m_oContext.f_vUpdateRunningObjs();
    if (m_bPositioned || m_oVolModifier.m_bChanged || m_oPitchModifier.m_bChanged)
    {
        m_b2DValid = false;
        m_oContext.f_vRefresh();
        m_oPitchModifier.m_bChanged = false;
        m_oVolModifier.m_bChanged = false;
        m_b3DChanged = false;
    }
}

C2DParams &CActorObj::FUN_00464A50(void)
{
    if (!m_b2DValid)
    {
        CMicroManager::fs_roGetInst().fv_vConvertParams3Dto2D(m_o2DParams, m_o3DParams, m_oRolloff);
        m_o2DParams.m_fVol += m_oVolModifier.f_fTakeValue();
        m_o2DParams.m_fPitch *= m_oPitchModifier.f_fTakeValue();
        m_b2DValid = true;
    }
    return m_o2DParams;
}

/* 0x00464AA0 */
void CActorObj::f_vRefreshObjState(CResObjState &ro_State, bool bForce)
{
    if (!m_bPositioned)
    {
        if (ro_State.m_bRes2D)
        {
            float fValue;

            if (bForce || m_oVolModifier.m_bChanged)
            {
                fValue = m_oVolModifier.f_fGetValue();
                ro_State.f_vExecCmd(6, &fValue);
            }
            if (bForce || m_oPitchModifier.m_bChanged)
            {
                fValue = m_oPitchModifier.f_fGetValue();
                ro_State.f_vExecCmd(9, &fValue);
            }
        }
    }
    else if (ro_State.m_bUnknown16)
    {
        C3DParam &ro_3DParams = m_o3DParams;

        ro_State.f_vExecCmd(16, &ro_3DParams);
    }
    else if (ro_State.m_bRes2D)
    {
        C2DParams &ro_2DParams = FUN_00464A50();

        if (ro_State.m_bUnknown18)
            ro_State.f_vExecCmd(14, &ro_2DParams);
        else
        {
            {
                float *p_fValue = &m_o2DParams.m_fPan;

                ro_State.f_vExecCmd(12, p_fValue);
            }
            {
                float *p_fValue = &m_o2DParams.m_fPitch;

                ro_State.f_vExecCmd(9, p_fValue);
            }
            {
                float *p_fValue = &m_o2DParams.m_fVol;

                ro_State.f_vExecCmd(6, p_fValue);
            }
        }
    }
}

void CActorObj::FUN_00464D80(const usnd::sstring &ro_Info)
{
    m_oInfo = ro_Info;
    if (CActorProgramContext::ms_poNotifTarget)
        CActorProgramContext::ms_poNotifTarget->fv_vUnknown6(this);
}

/* 0x00464E30 */
void CActorObj::f_vInternalCallHandler(const usnd::sstring &ro_Name, void *pv_Data)
{
    tdstHandlerCall stCall;

    stCall.m_poName = &ro_Name;
    stCall.m_pvParams = pv_Data;
    FUN_004648C0(0x3EB, &stCall);
}

void CActorObj::FUN_00464E60(void)
{
    FUN_004649C0().f_vKill();
}
