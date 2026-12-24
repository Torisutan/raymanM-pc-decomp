#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

usnd::CTimer::CTimer(void) : m_pvParam(0), m_p_stTimer(0), m_bRepeat(true)
{
}

/* 0x004894D0 */
usnd::CTimer::~CTimer()
{
    f_vKill();
}

/* 0x004894E0 */
void usnd::CTimer::fs_vLowLevelCallBack(unsigned int uiId, void *pv_Param)
{
    CTimer *po_Timer = (CTimer *)pv_Param;

    if (!po_Timer->m_bRepeat)
    {
        FUN_0047B570(po_Timer->m_p_stTimer);
        po_Timer->m_p_stTimer = 0;
    }
    po_Timer->m_poTarget->fv_vNotify(po_Timer, po_Timer->m_pvParam);
}

/* 0x00489510 */
bool usnd::CTimer::f_bSet(unsigned int uiDelay, unsigned int uiResolution, CNotifTarget *po_Target, void *pv_Param, bool bRepeat)
{
    if (!m_p_stTimer)
    {
        tdstTimer *p_stTimer = FUN_0047B520(uiDelay, uiResolution, fs_vLowLevelCallBack, this);

        m_pvParam = pv_Param;
        m_poTarget = po_Target;
        m_bRepeat = bRepeat;
        m_p_stTimer = p_stTimer;
        return m_p_stTimer != 0;
    }
    return false;
}

/* 0x00489560 */
void usnd::CTimer::f_vKill(void)
{
    if (m_p_stTimer)
    {
        FUN_0047B570(m_p_stTimer);
        m_p_stTimer = 0;
    }
}
