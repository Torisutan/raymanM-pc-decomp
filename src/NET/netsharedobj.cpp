#include "NET/netshared.hpp"
#include <stdlib.h>

extern "C"
{
extern void fn_vKillAlwaysByPersonalType(tdObjectType otPersonalType);
extern void FUN_004403d0(const char *szName, const char *szText);
extern long *DAT_0061567C;
extern unsigned long FUN_004e3ee0(MS_tdxHandleToStandardGame h_StandardGame);
extern struct HIE_tdstSuperObject_ *FUN_0043eb50(unsigned long ulType, HIE_tdxHandleToSuperObject hWorld, HIE_tdxHandleToSuperObject hGenerator, long lUnknown2, MAT_tdstTransformation *p_stMatrix);
extern int FUN_0049B730(void);
}

CUnknown004A2C40::CUnknown004A2C40(CUnknown004A1F30 *po_Vars, HIE_tdxHandleToSuperObject hPerso)
    : m_poVars(po_Vars), m_p_stObject(hPerso->hLinkedObject.p_stCharacter), m_bUnknown28(false)
{
}

CUnknown004A2C40::CUnknown004A2C40(unsigned long ulType, unsigned long ulId, CUnknown00544800 *po_Bits)
    : CUnknown005450F0(ulType, ulId), m_poVars(NULL), m_p_stObject(NULL), m_bUnknown28(false)
{
}

CUnknown004A2C40::~CUnknown004A2C40()
{
    if (m_p_stObject && m_p_stObject->h_Unknown_2C)
        m_p_stObject->h_Unknown_2C->hUnknown14 = NULL;
}

void CUnknown004A2C40::fv_vUnknown1C(CUnknown004A1F30 *po_Vars, struct tdstEngineObject_ *p_stObject)
{
    m_p_stObject = p_stObject;
    m_poVars = po_Vars;
}

void CUnknown004A2C40::fv_vUnknown8(CUnknown005480F0 oVar, CUnknown00544800 *po_Bits)
{
    if (m_poVars)
    {
        CUnknown004A2060 *po_Var = m_poVars->m_oVars[oVar.m_ulFlag];

        po_Var->fv_vUnknown8(po_Bits);
        po_Var->m_bUnknown20 = true;
    }
    m_bUnknown28 = true;
}

bool CUnknown004A2C40::FUN_004A2D50(long lVarId)
{
    return m_poVars->fn_poUnknownInlined(lVarId)->fn_bUnknownInlined();
}

void CUnknown004A2C40::FUN_004A2E20(CUnknown00544800 *po_Bits)
{
    if (m_poVars)
        m_poVars->FUN_004A1F90(po_Bits);
    m_bUnknown28 = true;
}

void CUnknown004A2C40::fv_vUnknown14(unsigned long ulTime)
{
    if (m_poVars)
    {
        if (m_iState == 1)
            m_poVars->FUN_004A1FC0(this, ulTime);
        else if (m_p_stObject)
            m_poVars->FUN_004A2040();
    }
}

void CUnknown004A2C40::fv_vUnknown18(CUnknown005480F0 oVar, CUnknown00544A40 *po_Bits)
{
    m_poVars->m_oVars[oVar.m_ulFlag]->fv_vUnknown4(po_Bits);
}

CUnknown004A24D0 *CUnknown004A2C40::FUN_004A2E90(unsigned long ulVarId)
{
    return (CUnknown004A24D0 *)m_poVars->fn_poUnknownInlined(ulVarId);
}

void CUnknown004A2C40::FUN_004A2F20(void)
{
    switch (m_iState)
    {
    case 0:
        FUN_00545160();
        break;
    case 1:
        FUN_00545160();
        break;
    case 4:
        m_p_stObject = NULL;
        delete this;
        break;
    default:
        m_p_stObject = NULL;
        break;
    }
}

struct tdstEngineObject_ *CUnknown004A2C40::FUN_004A30B0(void)
{
    return m_p_stObject;
}

inline void fn_vUnknownInlined(CUnknown00544A40 *po_Bits, bool bValue)
{
    FUN_00544B60(po_Bits, bValue, 1);
}

inline void fn_vUnknownInlined(CUnknown00544A40 *po_Bits, unsigned long ulValue)
{
    do
    {
        FUN_00544B60(po_Bits, ulValue & 63, 6);
        ulValue >>= 6;
        fn_vUnknownInlined(po_Bits, ulValue != 0);
    } while (ulValue);
}

CUnknown004A2F40::CUnknown004A2F40(CUnknown004A1F30 *po_Vars, HIE_tdxHandleToSuperObject hPerso)
    : CUnknown004A2C40(po_Vars, hPerso), m_p_ucData(NULL), m_uiNbBytes(0)
{
    tdstEngineObject *p_stObject = m_p_stObject;

    m_lAlways = p_stObject->h_StandardGame->otObjectPersonalType - 0x10000;

    HIE_tdxHandleToSuperObject hGenerator = (HIE_tdxHandleToSuperObject)DAT_0061567C[m_lAlways];
    CUnknown005451A0           oBits(512);
    unsigned long              ulNbBits = po_Vars->FUN_004A1F30();
    MAT_tdstTransformation    *p_stMatrix = hPerso->hLocalMatrix;
    CUnknown00544A40          *po_Bits = FUN_004A2A70(FUN_004A2890(&oBits, *p_stMatrix), hGenerator);

    fn_vUnknownInlined(po_Bits, ulNbBits);
    po_Vars->FUN_004A1F60(&oBits);

    CUnknown0054CEA0 oFlags;

    oFlags.m_ulFlags |= 1;

    int iUnknown = p_stObject->h_Unknown_2C->cUnknown04 == 9;

    FUN_00545340(FUN_004e3ee0(FUN_004A30B0()->h_StandardGame), iUnknown, oFlags, &oBits);
}

CUnknown004A2F40::~CUnknown004A2F40()
{
    if (m_lAlways != -1)
        DAT_0061567C[m_lAlways] = 0;
    if (m_p_ucData)
        HMU_fn_vFree((void **)&m_p_ucData, 1);
}

bool CUnknown004A2F40::fv_bUnknownC(bool bUnknown)
{
    if (m_lAlways != -1)
    {
        DAT_0061567C[m_lAlways] = 0;
        m_lAlways = -1;
    }
    else if (m_p_stObject)
        DAT_0061567C[m_p_stObject->h_StandardGame->otObjectPersonalType - 0x10000] = 0;
    if (!bUnknown && m_p_stObject)
    {
        if (m_p_stObject->h_Unknown_2C->lUnknown00 & 8)
            return false;
        fn_vKillAlwaysByPersonalType(m_p_stObject->h_StandardGame->otObjectPersonalType);
    }
    return true;
}

void CUnknown004A2F40::fv_vUnknown1C(CUnknown004A1F30 *po_Vars, struct tdstEngineObject_ *p_stObject)
{
    CUnknown004A2C40::fv_vUnknown1C(po_Vars, p_stObject);

    CUnknown00544800 oBits(m_p_ucData, m_uiNbBytes);

    FUN_004A2E20(&oBits);
    HMU_fn_vFree((void **)&m_p_ucData, 1);
    m_p_ucData = NULL;
}

CUnknown004A3320::CUnknown004A3320(CUnknown004A1F30 *po_Vars, HIE_tdxHandleToSuperObject hPerso) : CUnknown004A2C40(po_Vars, hPerso)
{
    tdstEngineObject *p_stObject = m_p_stObject;
    int               iUnknown = 0;
    char              szName[16];

    itoa(p_stObject->h_StandardGame->otObjectPersonalType, szName, 10);

    CUnknown0054CEA0 oFlags;

    oFlags.m_ulFlags |= 1;
    if (p_stObject->h_Unknown_2C->cUnknown04 == 9)
        iUnknown = 1;
    else if ((unsigned char)p_stObject->h_Unknown_2C->cUnknown04 == FUN_0049B730())
        iUnknown = 5;
    FUN_00545240(FUN_004e3ee0(p_stObject->h_StandardGame), iUnknown, oFlags, szName);
}

bool CUnknown004A3320::fv_bUnknownC(bool bUnknown)
{
    return true;
}

CUnknown006276B4::CUnknown006276B4(void)
{
    DAT_006276B4 = this;
}

CUnknown006276B4::~CUnknown006276B4()
{
    DAT_006276B4 = NULL;
}

void CUnknown006276B4::fv_vUnknown4(CUnknown00544800 *po_Bits)
{
    char szName[32];
    char szText[256];

    FUN_005449C0(po_Bits, szName, 8);
    FUN_005449C0(po_Bits, szText, 8);
    FUN_004403d0(szName, szText);
}

void CUnknown006276B4::fv_vUnknown10(char *szText)
{
    CUnknown0054D980::fv_vUnknown10(szText);
}
