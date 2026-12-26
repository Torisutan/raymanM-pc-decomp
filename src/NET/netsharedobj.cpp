#include "NET/netshared.hpp"
#include <stdlib.h>

extern "C"
{
extern struct tdstEngineObject_ *fn_p_stFindObjectByItsPersonalType(tdObjectType otPersonalType, HIE_tdxHandleToSuperObject p_stSuperObject);
extern void fn_vKillAlwaysByPersonalType(tdObjectType otPersonalType);
extern void FUN_004403d0(const char *szName, const char *szText);
extern long *DAT_0061567C;
extern unsigned long FUN_004e3ee0(MS_tdxHandleToStandardGame h_StandardGame);
extern struct HIE_tdstSuperObject_ *FUN_0043eb50(unsigned long ulType, HIE_tdxHandleToSuperObject hWorld, HIE_tdxHandleToSuperObject hGenerator, long lUnknown2, MAT_tdstTransformation *p_stMatrix);
extern int FUN_0049B730(void);
}

CUnknown00544A40 *FUN_004A2760(CUnknown00544A40 *po_Bits, const MTH4D_tdstVector &r_stVector)
{
    fn_vUnknownInlined(po_Bits, r_stVector.xX, 8, 8);
    fn_vUnknownInlined(po_Bits, r_stVector.xY, 8, 8);
    fn_vUnknownInlined(po_Bits, r_stVector.xZ, 8, 8);
    fn_vUnknownInlined(po_Bits, r_stVector.xW, 8, 8);
    return po_Bits;
}

CUnknown00544A40 *FUN_004A27C0(CUnknown00544A40 *po_Bits, const MTH4D_tdstMatrix &r_stMatrix)
{
    return FUN_004A2760(FUN_004A2760(FUN_004A2760(FUN_004A2760(po_Bits, r_stMatrix.stCol_0), r_stMatrix.stCol_1), r_stMatrix.stCol_2), r_stMatrix.stCol_3);
}

CUnknown00544800 *FUN_004A2800(CUnknown00544800 *po_Bits, MTH4D_tdstVector &r_stVector)
{
    r_stVector.xX = FUN_00544EC0(po_Bits, 8, 8);
    r_stVector.xY = FUN_00544EC0(po_Bits, 8, 8);
    r_stVector.xZ = FUN_00544EC0(po_Bits, 8, 8);
    r_stVector.xW = FUN_00544EC0(po_Bits, 8, 8);
    return po_Bits;
}

CUnknown00544800 *FUN_004A2850(CUnknown00544800 *po_Bits, MTH4D_tdstMatrix &r_stMatrix)
{
    return FUN_004A2800(FUN_004A2800(FUN_004A2800(FUN_004A2800(po_Bits, r_stMatrix.stCol_0), r_stMatrix.stCol_1), r_stMatrix.stCol_2), r_stMatrix.stCol_3);
}

CUnknown00544A40 *FUN_004A2890(CUnknown00544A40 *po_Bits, const MAT_tdstTransformation &r_stMatrix)
{
    FUN_00544B60(po_Bits, r_stMatrix.eType, 4);
    switch (r_stMatrix.eType)
    {
    case MAT_eTransform_Uninitialized:
    case MAT_eTransform_Identity:
        break;
    case MAT_eTransform_Rotation:
        fn_vUnknownInlined(po_Bits, r_stMatrix.stTransformMatrix.stCol_0.xX, 4, 10);
        fn_vUnknownInlined(po_Bits, r_stMatrix.stTransformMatrix.stCol_0.xY, 4, 10);
        fn_vUnknownInlined(po_Bits, r_stMatrix.stTransformMatrix.stCol_1.xX, 4, 10);
        fn_vUnknownInlined(po_Bits, r_stMatrix.stTransformMatrix.stCol_1.xY, 4, 10);
    case MAT_eTransform_Translation:
        fn_vUnknownInlined(po_Bits, r_stMatrix.stTransformMatrix.stCol_3.xX, 12, 4);
        fn_vUnknownInlined(po_Bits, r_stMatrix.stTransformMatrix.stCol_3.xY, 12, 4);
        fn_vUnknownInlined(po_Bits, r_stMatrix.stTransformMatrix.stCol_3.xZ, 12, 4);
        break;
    default:
        FUN_004A2760(FUN_004A27C0(po_Bits, r_stMatrix.stTransformMatrix), r_stMatrix.stScaleVector);
        break;
    }
    return po_Bits;
}

CUnknown00544800 *FUN_004A2990(CUnknown00544800 *po_Bits, MAT_tdstTransformation &r_stMatrix)
{
    static const MAT_tdstTransformation s_stIdentity =
    {
        MAT_eTransform_Identity,
        { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } },
        { 1.0f, 1.0f, 1.0f, 1.0f }
    };
    MAT_tdeTranformationType eType = (MAT_tdeTranformationType)FUN_005448A0(po_Bits, 4);

    r_stMatrix = s_stIdentity;
    r_stMatrix.eType = eType;
    switch (eType)
    {
    case MAT_eTransform_Uninitialized:
    case MAT_eTransform_Identity:
        break;
    case MAT_eTransform_Rotation:
        r_stMatrix.stTransformMatrix.stCol_0.xX = FUN_00544EC0(po_Bits, 4, 10);
        r_stMatrix.stTransformMatrix.stCol_0.xY = FUN_00544EC0(po_Bits, 4, 10);
        r_stMatrix.stTransformMatrix.stCol_1.xX = FUN_00544EC0(po_Bits, 4, 10);
        r_stMatrix.stTransformMatrix.stCol_1.xY = FUN_00544EC0(po_Bits, 4, 10);
    case MAT_eTransform_Translation:
        r_stMatrix.stTransformMatrix.stCol_3.xX = FUN_00544EC0(po_Bits, 12, 4);
        r_stMatrix.stTransformMatrix.stCol_3.xY = FUN_00544EC0(po_Bits, 12, 4);
        r_stMatrix.stTransformMatrix.stCol_3.xZ = FUN_00544EC0(po_Bits, 12, 4);
        break;
    default:
        FUN_004A2800(FUN_004A2850(po_Bits, r_stMatrix.stTransformMatrix), r_stMatrix.stScaleVector);
        break;
    }
    return po_Bits;
}

CUnknown00544A40 *FUN_004A2A70(CUnknown00544A40 *po_Bits, HIE_tdxHandleToSuperObject hSuperObject)
{
    if (!hSuperObject)
    {
        FUN_00544B60(po_Bits, 0, 1);
        FUN_00544B60(po_Bits, 0, 16);
        return po_Bits;
    }

    tdstEngineObject *p_stObject = hSuperObject->hLinkedObject.p_stCharacter;
    long              lId = p_stObject->h_StandardGame->otObjectPersonalType;

    if (lId < 0x10000)
    {
        FUN_00544B60(po_Bits, 1, 1);
        FUN_00544B60(po_Bits, lId, 16);
    }
    else
    {
        CUnknown004A2C40 *po_Shared = (CUnknown004A2C40 *)p_stObject->h_Unknown_2C->hUnknown14;

        if (!po_Shared)
            throw NetserException(9);
        lId = po_Shared->m_ulId;
        FUN_00544B60(po_Bits, 0, 1);
        FUN_00544B60(po_Bits, lId, 16);
    }
    return po_Bits;
}

extern "C" void FUN_00402EA0(unsigned short uwError);

void NetserException::fv_vUnknown4(void)
{
    FUN_00402EA0((unsigned short)m_iError);
}

CUnknown00544800 *FUN_004A2BB0(CUnknown00544800 *po_Bits, HIE_tdxHandleToSuperObject *p_hSuperObject)
{
    bool          bPersonalType = FUN_005448A0(po_Bits, 1) != 0;
    unsigned long ulId = FUN_005448A0(po_Bits, 16);

    if (bPersonalType)
        *p_hSuperObject = fn_h_StandardGameGetSuperObject(fn_p_stFindObjectByItsPersonalType(ulId, gp_stDynamicWorld)->h_StandardGame);
    else if (ulId == 0)
        *p_hSuperObject = NULL;
    else
    {
        CUnknown004A2C40 *po_Shared = DAT_006276B0->FUN_004A16D0(ulId);

        if (po_Shared == NULL)
            *p_hSuperObject = NULL;
        else
        {
            tdstEngineObject *p_stObject = po_Shared->m_p_stObject;

            *p_hSuperObject = fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame);
        }
    }
    return po_Bits;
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

CUnknown004A2F40::CUnknown004A2F40(unsigned long ulType, unsigned long ulId, CUnknown00544800 *po_Bits)
    : CUnknown004A2C40(ulType, ulId, po_Bits), m_p_ucData(NULL), m_uiNbBytes(0)
{
    MAT_tdstTransformation    stMatrix;
    HIE_tdxHandleToSuperObject hGenerator;
    unsigned long              ulNbBits = fn_ulUnknownInlinedPiecesOf(FUN_004A2BB0(FUN_004A2990(po_Bits, stMatrix), &hGenerator), 6);

    m_uiNbBytes = (ulNbBits + 7) >> 3;
    m_p_ucData = (unsigned char *)HMU_fn_p_vMalloc(m_uiNbBytes, 1);
    po_Bits->FUN_00544F60(m_p_ucData, 0, ulNbBits);
    DAT_006276B0->m_poNew = this;

    HIE_tdxHandleToSuperObject hObject = fn_p_stAllocateAlways(ulType, gp_stDynamicWorld, hGenerator, 0, &stMatrix);

    hObject->hLinkedObject.p_stCharacter->h_Unknown_2C->hUnknown14 = this;
    CUnknown004A2C40::fv_vUnknown1C(NULL, hObject->hLinkedObject.p_stCharacter);

    DAT_006276B0->m_poNew = NULL;
    m_lAlways = -1;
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
