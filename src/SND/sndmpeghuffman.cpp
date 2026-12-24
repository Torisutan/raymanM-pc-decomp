#include "SND/sndmpeg.hpp"

using namespace usnd;

static unsigned int gs_uiMask = 0x80000000;

int usnd::FUN_0049A820(const tdstMpegHuffman *p_stTable, int *p_iX, int *p_iY, int *p_iV, int *p_iW, CUnknown0049A660 *po_Reserve)
{
    unsigned int uiLevel;
    unsigned int uiPoint = 0;
    int iError = 1;

    uiLevel = gs_uiMask;
    if (p_stTable->m_pa2_ucValues == NULL)
        return 2;
    if (p_stTable->m_uiNbValues == 0)
    {
        *p_iX = *p_iY = 0;
        return 0;
    }
    do
    {
        if (p_stTable->m_pa2_ucValues[uiPoint][0] == 0)
        {
            *p_iX = p_stTable->m_pa2_ucValues[uiPoint][1] >> 4;
            *p_iY = p_stTable->m_pa2_ucValues[uiPoint][1] & 0xF;
            iError = 0;
            break;
        }
        if (po_Reserve->FUN_0049A760())
        {
            while (p_stTable->m_pa2_ucValues[uiPoint][1] >= 250)
                uiPoint += p_stTable->m_pa2_ucValues[uiPoint][1];
            uiPoint += p_stTable->m_pa2_ucValues[uiPoint][1];
        }
        else
        {
            while (p_stTable->m_pa2_ucValues[uiPoint][0] >= 250)
                uiPoint += p_stTable->m_pa2_ucValues[uiPoint][0];
            uiPoint += p_stTable->m_pa2_ucValues[uiPoint][0];
        }
        uiLevel >>= 1;
    } while (uiLevel || uiPoint < g_a34_stMpegHuffman[0].m_uiNbValues);
    if (p_stTable->m_a3_cName[0] == '3' && (p_stTable->m_a3_cName[1] == '2' || p_stTable->m_a3_cName[1] == '3'))
    {
        *p_iV = (*p_iY >> 3) & 1;
        *p_iW = (*p_iY >> 2) & 1;
        *p_iX = (*p_iY >> 1) & 1;
        *p_iY = *p_iY & 1;
        if (*p_iV)
            if (po_Reserve->FUN_0049A760())
                *p_iV = -*p_iV;
        if (*p_iW)
            if (po_Reserve->FUN_0049A760())
                *p_iW = -*p_iW;
        if (*p_iX)
            if (po_Reserve->FUN_0049A760())
                *p_iX = -*p_iX;
        if (*p_iY)
            if (po_Reserve->FUN_0049A760())
                *p_iY = -*p_iY;
    }
    else
    {
        if (p_stTable->m_uiNbLinBits)
            if (p_stTable->m_uiNbX - 1 == *p_iX)
                *p_iX += po_Reserve->FUN_0049A6F0(p_stTable->m_uiNbLinBits);
        if (*p_iX)
            if (po_Reserve->FUN_0049A760())
                *p_iX = -*p_iX;
        if (p_stTable->m_uiNbLinBits)
            if (p_stTable->m_uiNbY - 1 == *p_iY)
                *p_iY += po_Reserve->FUN_0049A6F0(p_stTable->m_uiNbLinBits);
        if (*p_iY)
            if (po_Reserve->FUN_0049A760())
                *p_iY = -*p_iY;
    }
    return iError;
}
