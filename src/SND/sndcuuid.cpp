#include <windows.h>
#include <stdlib.h>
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

void usnd::CUUID::f_vGenerate(void)
{
    static bool  bFirst = true;
    unsigned int uiCounter;
    FILETIME     stTime;

    __asm
    {
        rdtsc
        mov  uiCounter, eax
    }
    m_uiLowWord = uiCounter;
    if (bFirst)
    {
        __asm
        {
            rdtsc
            mov  uiCounter, edx
        }
        srand(uiCounter);
        bFirst = false;
    }

    int iRandom = rand();

    GetSystemTimeAsFileTime(&stTime);
    m_uiHighWord = (stTime.dwHighDateTime << 13) | ((stTime.dwLowDateTime >> 19) & 0x1F0) | (iRandom & 0xF);
    if (m_uiHighWord == 0)
        m_uiHighWord = 1;
    if (m_uiLowWord == 0)
        m_uiLowWord = 1;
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
