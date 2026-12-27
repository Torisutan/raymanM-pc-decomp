#include "NET/netshared.hpp"

extern "C"
{
#include "GAM/Actions/StdGame.h"
#include "GAM/Always.h"
}

extern "C" void FUN_00402EA0(HIE_tdstSuperObject *hPerso, int iError);

CUnknown004A1580 *DAT_006276B0 = NULL;

inline CUnknown0049BC00::CUnknown0049BC00(CUnknown00595640 *po_Value, unsigned long ulVarId, CUnknown005480F0 oFlag, unsigned char ucNumber, int iUnknown14, int iTimeOut)
    : CUnknown004A2060(ulVarId, oFlag, ucNumber, iUnknown14, iTimeOut), m_poValue(po_Value)
{
}

CUnknown004A1580::CUnknown004A1580(void) : CUnknown007661E0(0), m_poVars(NULL), m_hPerso(NULL), m_poNew(NULL)
{
    DAT_006276B0 = this;
    FUN_00546200(0, new CUnknown00595734);
}

CUnknown004A1580::~CUnknown004A1580()
{
    DAT_006276B0 = NULL;
}

CUnknown004A2C40 *CUnknown004A1580::FUN_004A16D0(unsigned long ulId)
{
    CUnknownMap<unsigned long, CUnknown005450F0 *>::iterator oIt = m_oObjects.find(ulId);

    if (oIt == m_oObjects.end())
        return NULL;
    return (CUnknown004A2C40 *)(*oIt).second;
}

bool CUnknown004A1580::FUN_004A1720(HIE_tdstSuperObject *hPerso)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Unknown_2C)
    {
        FUN_00402EA0(hPerso, 3);
        return false;
    }

    CUnknown004A2C40 *po_Shared = (CUnknown004A2C40 *)p_stObject->h_Unknown_2C->hUnknown14;

    if (po_Shared && po_Shared->fn_bUnknownInlined())
    {
        FUN_00402EA0(hPerso, 6);
        return false;
    }
    if (m_poVars || m_hPerso)
    {
        FUN_00402EA0(hPerso, 8);
        return false;
    }
    unsigned long ulType = p_stObject->h_StandardGame->otObjectModelType;

    m_poVars = new CUnknown004A1F30(ulType, !fn_ucIsAnAlwaysObject(p_stObject));
    m_hPerso = hPerso;
    if (p_stObject->h_Unknown_2C->cUnknown05 || p_stObject->h_Unknown_2C->cUnknown07)
    {
        int iType;

        if (p_stObject->h_Unknown_2C->cUnknown05)
            iType = p_stObject->h_Unknown_2C->cUnknown07 ? 3 : 1;
        else
            iType = 2;
        FUN_004A1A00(hPerso, new CUnknown004A2280((unsigned long)-1, hPerso, iType));
    }
    if (p_stObject->h_Unknown_2C->lUnknown00 & 2)
        FUN_004A1A00(hPerso, new CUnknown0049BC00(new CUnknown00595690(32, (long *)&p_stObject->h_StandardGame->ulCustomBits), (unsigned long)-2, 0, 0, 0, 0));
    if (p_stObject->h_Unknown_2C->lUnknown00 & 4)
        FUN_004A1A00(hPerso, new CUnknown0049BC00(new CUnknown00595690(32, (long *)&p_stObject->h_StandardGame->ulAICustomBits), (unsigned long)-3, 0, 0, 0, 0));
    return true;
}

void CUnknown004A1580::FUN_004A1A00(HIE_tdstSuperObject *hPerso, CUnknown004A2060 *po_Var)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Unknown_2C)
    {
        FUN_00402EA0(hPerso, 3);
        return;
    }

    CUnknown004A2C40 *po_Shared = (CUnknown004A2C40 *)p_stObject->h_Unknown_2C->hUnknown14;

    if (po_Shared && po_Shared->fn_bUnknownInlined())
    {
        FUN_00402EA0(hPerso, 6);
        return;
    }
    if (m_poVars && m_hPerso == hPerso)
        m_poVars->FUN_004A1DD0(po_Var);
    else
        FUN_00402EA0(hPerso, 7);
}

CUnknown004A2060 *CUnknown004A1580::FUN_004A1A70(HIE_tdstSuperObject *hPerso, unsigned char ucVarId)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Unknown_2C)
    {
        FUN_00402EA0(hPerso, 3);
        return NULL;
    }
    if (m_poVars && m_hPerso == hPerso)
        return m_poVars->fn_poUnknownInlined(ucVarId);
    FUN_00402EA0(hPerso, 7);
    return NULL;
}

void CUnknown004A1580::FUN_004A1B50(HIE_tdstSuperObject *hPerso)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Unknown_2C)
    {
        FUN_00402EA0(hPerso, 3);
        return;
    }

    CUnknown004A2C40 *po_Shared = (CUnknown004A2C40 *)p_stObject->h_Unknown_2C->hUnknown14;

    if (po_Shared && po_Shared->fn_bUnknownInlined())
    {
        FUN_00402EA0(hPerso, 6);
        return;
    }
    if (m_poVars && m_hPerso == hPerso)
    {
        CUnknown004A1F30 *po_Vars = m_poVars;

        if (m_poNew)
        {
            po_Shared = m_poNew;
            m_poNew = NULL;
        }
        if (po_Shared)
            po_Shared->fv_vUnknown1C(po_Vars, p_stObject);
        else
        {
            if (FUN_00546420(po_Vars->m_oType))
                FUN_00546460(po_Vars->m_oType, po_Vars->m_p_stType.release());
            FUN_004A1C20(m_hPerso, m_poVars);
        }
        m_hPerso = NULL;
        m_poVars = NULL;
    }
    else
        FUN_00402EA0(hPerso, 7);
}

void CUnknown004A1580::FUN_004A1C20(HIE_tdstSuperObject *hPerso, CUnknown004A1F30 *po_Vars)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (p_stObject->h_Unknown_2C->hUnknown14)
    {
        FUN_00402EA0(hPerso, 6);
        return;
    }
    try
    {
        CUnknown004A2C40 *po_Shared;

        if (fn_ucIsAnAlwaysObject(p_stObject))
            po_Shared = new CUnknown004A2F40(po_Vars, hPerso);
        else
            po_Shared = new CUnknown004A3320(po_Vars, hPerso);
        p_stObject->h_Unknown_2C->hUnknown14 = po_Shared;
    }
    catch (int iError)
    {
        FUN_00402EA0(hPerso, iError);
    }
}

void CUnknown004A1580::FUN_004A1D00(HIE_tdstSuperObject *hPerso, bool bUnknown)
{
    if ((hPerso->hLinkedObject.p_stCharacter->h_Unknown_2C->lUnknown00 & 1) && FUN_004A1720(hPerso))
        FUN_004A1B50(hPerso);
}

CUnknown005450F0 *CUnknown00595734::fv_poUnknown4(unsigned long ulType, unsigned long ulId, CUnknown00544800 *po_Bits)
{
    return new CUnknown004A2F40(ulType, ulId, po_Bits);
}
