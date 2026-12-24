#include "SND/sndvar.hpp"

using namespace usnd;

/* 0x004795E0 */
void usnd::CSrcFlowHelper::fs_vRead(CSrcFlow &ro_Flow, sstring &ro_String)
{
    static char s_a512_cBuffer[512];
    unsigned int uiSize;

    ReadFromFlow(ro_Flow, uiSize);
    ro_String.reserve(uiSize);
    ro_String = "";
    do
    {
        unsigned int uiPart = uiSize < 511 ? uiSize : 511;

        ro_Flow.fv_uiRead(s_a512_cBuffer, 1, uiPart);
        s_a512_cBuffer[uiPart] = 0;
        ro_String += s_a512_cBuffer;
        uiSize -= uiPart;
    } while (uiSize);
}
