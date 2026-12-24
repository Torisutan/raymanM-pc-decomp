#include "NET/netshared.hpp"
#include <stdlib.h>

inline CUnknown005480F0::CUnknown005480F0(unsigned long ulFlag) : m_ulFlag(ulFlag)
{
}

unsigned long CUnknown004A1F30::FUN_004A1F30(void)
{
    unsigned long ulNbBits = 0;

    for (CUnknown004A2060 **p_poVar = m_oVars.begin(), **p_poEnd = m_oVars.end(); p_poVar != p_poEnd; ++p_poVar)
        ulNbBits += (*p_poVar)->fv_iUnknown10();
    return ulNbBits;
}

void CUnknown004A1F30::FUN_004A1F60(CUnknown00544A40 *po_Bits)
{
    for (CUnknown004A2060 **p_poVar = m_oVars.begin(), **p_poEnd = m_oVars.end(); p_poVar != p_poEnd; ++p_poVar)
        (*p_poVar)->fv_vUnknown4(po_Bits);
}

void CUnknown004A1F30::FUN_004A1F90(CUnknown00544800 *po_Bits)
{
    for (CUnknown004A2060 **p_poVar = m_oVars.begin(), **p_poEnd = m_oVars.end(); p_poVar != p_poEnd; ++p_poVar)
    {
        CUnknown004A2060 *po_Var = *p_poVar;

        po_Var->fv_vUnknown8(po_Bits);
        po_Var->m_bUnknown20 = true;
    }
}

void CUnknown004A1F30::FUN_004A1FC0(CUnknown005450F0 *po_Object, unsigned long ulTime)
{
    for (CUnknown004A2060 **p_poVar = m_oVars.begin(); p_poVar != m_oVars.end(); ++p_poVar)
    {
        CUnknown004A2060 *po_Var = *p_poVar;

        if (abs(ulTime - po_Var->m_iUnknown1C) >= po_Var->m_iTimeOut)
        {
            po_Var->m_iUnknown1C = ulTime;
            if (po_Var->fv_bHasChanged())
                po_Object->FUN_005454E0(po_Var->FUN_004A2030());
        }
    }
}

void CUnknown004A1F30::FUN_004A2040(void)
{
    for (CUnknown004A2060 **p_poVar = m_oVars.begin(), **p_poEnd = m_oVars.end(); p_poVar != p_poEnd; ++p_poVar)
        (*p_poVar)->fv_vUnknown14();
}

void CUnknown004A1F30::FUN_004A1DD0(CUnknown004A2060 *po_Var)
{
    tdstUnknown00545740 *p_stType = m_p_stType.get();
    unsigned long        ulIndex = p_stType->FUN_00546390(po_Var->fv_iUnknown10(), po_Var->m_oFlag.m_ulFlag, po_Var->m_iNumber, po_Var->m_iUnknown14);

    po_Var->m_iUnknown4 = ulIndex;
    fn_vUnknownInlined(po_Var->m_ulVarId, ulIndex);
    m_oVars.push_back(po_Var);
}
