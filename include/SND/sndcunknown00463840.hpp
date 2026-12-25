#ifndef SND_SNDCUNKNOWN00463840_HPP
#define SND_SNDCUNKNOWN00463840_HPP

#include <windows.h>
#include "SND/sndsampledata.hpp"

struct CUnknown00463840
{
    CUnknown00463840(void);
    void FUN_00402EA0(void);
    HWND                   m_hWnd;
    usnd::sUnknown0047DA30 m_stFormat;
    int                    m_iPeriod;
};

void FUN_00463870(CUnknown00463840 *po_Init);
void FUN_004638F0(void);

#endif
