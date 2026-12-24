#include "NET/netshared.hpp"

extern "C"
{
extern struct tdstEngineObject_ *fn_p_stFindObjectByItsPersonalType(tdObjectType otPersonalType, HIE_tdxHandleToSuperObject p_stSuperObject);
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
