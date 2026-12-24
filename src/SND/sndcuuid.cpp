#include "SND/sndresdata.hpp"

using namespace usnd;

CUUID usnd::CUUID::ms_NULL(0, 0);

/* 0x0046C1B0 */
usnd::CUUID::CUUID(void)
{
}

/* 0x0046C1C0 */
usnd::CUUID::CUUID(const CUUID &ro_Id) : m_uiHighWord(ro_Id.m_uiHighWord), m_uiLowWord(ro_Id.m_uiLowWord)
{
}

/* 0x0046C270 */
void usnd::CUUID::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    ReadFromFlow(ro_Flow, m_uiHighWord);
    ReadFromFlow(ro_Flow, m_uiLowWord);
}

/* 0x0046C2A0 */
void usnd::CUUID::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, m_uiHighWord);
    WriteToFlow(ro_Flow, m_uiLowWord);
}

bool usnd::CUUID::operator<(const CUUID &ro_Id) const
{
    return m_uiHighWord == ro_Id.m_uiHighWord ? m_uiLowWord < ro_Id.m_uiLowWord : m_uiHighWord < ro_Id.m_uiHighWord;
}
