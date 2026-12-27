#include "SND/sndcunknown00463840.hpp"
#include "SND/snddsound.hpp"
#include <string.h>

using namespace usnd;

CUnknown00463840::CUnknown00463840(void) : m_stFormat(sUnknown0047DA30::ms_iUnknown00583F74, 2, 44100, 16, 4), m_iPeriod(20)
{
}

void FUN_00463870(CUnknown00463840 *po_Init)
{
    WAVEFORMATEX stFormat;

    memset(&stFormat, 0, sizeof(stFormat));
    stFormat.wFormatTag = WAVE_FORMAT_PCM;
    stFormat.nChannels = (WORD)po_Init->m_stFormat.m_uiNbChannels;
    stFormat.nSamplesPerSec = po_Init->m_stFormat.m_uiFrequency;
    stFormat.wBitsPerSample = po_Init->m_stFormat.m_ucNbBits;
    stFormat.nBlockAlign = stFormat.nChannels * (stFormat.wBitsPerSample / 8);
    stFormat.nAvgBytesPerSec = stFormat.nSamplesPerSec * stFormat.nBlockAlign;
    FUN_0046E8D0(po_Init->m_iPeriod);
    FUN_0046E4E0(po_Init->m_hWnd, &stFormat);
}

void FUN_004638F0(void)
{
    FUN_0046E920();
    FUN_0046E590();
}

void CUnknown00463840::FUN_00402EA0(void)
{
}
