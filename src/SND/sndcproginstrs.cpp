#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"
#include <stdio.h>

using namespace usnd;

/* 0x004897D0 */
void usnd::CProgInstrs::fs_vAddChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 + ucValue2);
}

/* 0x00489830 */
void usnd::CProgInstrs::fs_vAddFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 + fValue2);
}

/* 0x00489890 */
void usnd::CProgInstrs::fs_vAddInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 + iValue2);
}

/* 0x004898F0 */
void usnd::CProgInstrs::fs_vAddString(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    sstring    oValue1;
    sstring    oValue2;
    sstring    oValue3;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, oValue1);
    fs_vReadString(ro_Context, oValue2);
    if (bAccess)
    {
        oValue3 = oValue1 + oValue2;
        o_Dest.f_vWrite(oValue3);
    }
}

/* 0x00489A80 */
void usnd::CProgInstrs::fs_vAddSP(CProgExecContext &ro_Context)
{
    int iSize;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iSize);
    memset(&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos], 0, iSize);
    ro_Context.m_uiStackPos += iSize;
}

/* 0x00489C40 */
void usnd::CProgInstrs::fs_vAndChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 & ucValue2);
}

/* 0x00489CA0 */
void usnd::CProgInstrs::fs_vAndInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 & iValue2);
}

/* 0x00489D00 */
void usnd::CProgInstrs::fs_vAssignBool(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    if (bAccess)
        o_Dest.f_vWrite(bValue1);
}

/* 0x00489D50 */
void usnd::CProgInstrs::fs_vAssignChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1);
}

/* 0x00489DA0 */
void usnd::CProgInstrs::fs_vAssignEnum(CProgExecContext &ro_Context)
{
    CEnumPtr o_Dest(ro_Context);
    unsigned short uwValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1);
}

/* 0x00489DF0 */
void usnd::CProgInstrs::fs_vAssignFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    if (bAccess)
        o_Dest.f_vWrite(fValue1);
}

/* 0x0048A0A0 */
void usnd::CProgInstrs::fs_vAssignInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite(iValue1);
}

/* 0x0048A0F0 */
void usnd::CProgInstrs::fs_vAssignNullObj(CProgExecContext &ro_Context)
{
    CObjPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite(0);
    else
        fs_vWarning(ro_Context, "Unable to assign ResObj* to NULL!");
}

/* 0x0048A200 */
void usnd::CProgInstrs::fs_vAssignObj(CProgExecContext &ro_Context)
{
    CResObj *poValue = 0;
    CObjPtr  o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    if (o_Dest.f_bWriteAccess())
    {
        fs_vReadObj(ro_Context, poValue);
        o_Dest.f_vWrite(poValue);
    }
    else
    {
        sstring oText("Unable to assign ResObj* !");

        fs_vWarning(ro_Context, oText);
        fs_vReadObj(ro_Context, poValue);
    }
}

/* 0x0048A330 */
void usnd::CProgInstrs::fs_vAssignString(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    sstring    oValue;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, oValue);
    if (bAccess)
        o_Dest.f_vWrite(oValue);
}

/* 0x0048A400 */
void usnd::CProgInstrs::fs_vBool2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    bool       bValue;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue);
    if (bAccess)
    {
        sstring oText;

        if (bValue)
        {
            oText = "true";
            oText.c_str();
        }
        else
            oText = "false";
        o_Dest.f_vWrite(oText);
    }
}

/* 0x0048A5E0 */
void usnd::CProgInstrs::fs_vChar2Float(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1);
}

/* 0x0048A640 */
void usnd::CProgInstrs::fs_vChar2Int(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1);
}

/* 0x0048A6A0 */
void usnd::CProgInstrs::fs_vChar2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    char       szText[2];

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, (unsigned char &)szText[0]);
    if (bAccess)
    {
        if (szText[0] == 0)
            o_Dest.f_vWrite(" ");
        else
        {
            szText[1] = 0;
            o_Dest.f_vWrite(szText);
        }
    }
}

/* 0x0048A7F0 */
void usnd::CProgInstrs::fs_vConstrString(CProgExecContext &ro_Context)
{
    unsigned char *p_ucBase;
    unsigned int   uiOffset;

    ro_Context.m_uiCodePos += 2;
    fs_vWriteString(ro_Context, p_ucBase, uiOffset);
    if (p_ucBase)
    {
        void *pv_String = salloc::allocate(sizeof(sstring));

        *(sstring **)&p_ucBase[uiOffset] = new (pv_String) sstring;
    }
    else
        fs_vWarning(ro_Context, "String constr: Write to NULL Ptr!");
}

/* 0x0048A960 */
void usnd::CProgInstrs::fs_vDecChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 - ucValue2);
}

/* 0x0048A9C0 */
void usnd::CProgInstrs::fs_vDecFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 - fValue2);
}

/* 0x0048AA20 */
void usnd::CProgInstrs::fs_vDecInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 - iValue2);
}

/* 0x0048AA80 */
void usnd::CProgInstrs::fs_vDestrString(CProgExecContext &ro_Context)
{
    unsigned char *p_ucBase;
    unsigned int   uiOffset;

    ro_Context.m_uiCodePos += 2;
    fs_vWriteString(ro_Context, p_ucBase, uiOffset);
    if (p_ucBase)
    {
        sstring *poString = *(sstring **)&p_ucBase[uiOffset];

        if (poString)
        {
            delete poString;
            *(sstring **)&p_ucBase[uiOffset] = 0;
        }
    }
}

/* 0x0048AAE0 */
void usnd::CProgInstrs::fs_vDivChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
    {
        if (ucValue2)
        o_Dest.f_vWrite(ucValue1 / ucValue2);
        else
        o_Dest.f_vWrite(0xFF);
    }
}

/* 0x0048AB60 */
void usnd::CProgInstrs::fs_vDivFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
    {
        if (fValue2 != 0.0f)
        o_Dest.f_vWrite(fValue1 / fValue2);
        else
        o_Dest.f_vWrite(1e30f);
    }
}

/* 0x0048ABF0 */
void usnd::CProgInstrs::fs_vDivInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
    {
        if (iValue2)
        o_Dest.f_vWrite(iValue1 / iValue2);
        else
        o_Dest.f_vWrite(0x7FFF7FFF);
    }
}

/* 0x0048AC70 */
void usnd::CProgInstrs::fs_vEqBool(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;
    bool bValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    fs_vReadBool(ro_Context, bValue2);
    if (bAccess)
        o_Dest.f_vWrite(bValue1 == bValue2);
}

/* 0x0048ACE0 */
void usnd::CProgInstrs::fs_vEqChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 == ucValue2);
}

/* 0x0048AD50 */
void usnd::CProgInstrs::fs_vEqEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 == uwValue2);
}

/* 0x0048ADC0 */
void usnd::CProgInstrs::fs_vEqFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 == fValue2);
}

/* 0x0048AE40 */
void usnd::CProgInstrs::fs_vEqInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 == iValue2);
}

/* 0x0048AEB0 */
void usnd::CProgInstrs::fs_vEqNULLObj(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    CResObj *poValue = 0;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadObj(ro_Context, poValue);
    if (bAccess)
        o_Dest.f_vWrite(poValue == 0);
    else
        fs_vWarning(ro_Context, "Illegal bool for test (ResObj!=NULL)");
}

/* 0x0048AFE0 */
void usnd::CProgInstrs::fs_vEqString(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    sstring  oValue1;
    sstring  oValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, oValue1);
    fs_vReadString(ro_Context, oValue2);
    if (bAccess)
        o_Dest.f_vWrite(oValue1 == oValue2);
}

/* 0x0048B120 */
void usnd::CProgInstrs::fs_vFloat2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    float      fValue;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue);
    if (bAccess)
    {
        char szText[10];

        sprintf(szText, "%.3f", fValue);
        o_Dest.f_vWrite(szText);
    }
}

/* 0x0048B240 */
void usnd::CProgInstrs::fs_vGeChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 >= ucValue2);
}

/* 0x0048B2B0 */
void usnd::CProgInstrs::fs_vGeEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 >= uwValue2);
}

/* 0x0048B320 */
void usnd::CProgInstrs::fs_vGeFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 >= fValue2);
}

/* 0x0048B3A0 */
void usnd::CProgInstrs::fs_vGeInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 >= iValue2);
}

/* 0x0048B410 */
void usnd::CProgInstrs::fs_vGeString(CProgExecContext &ro_Context)
{
    sstring  oValue1;
    sstring  oValue2;
    CBoolPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, oValue1);
    fs_vReadString(ro_Context, oValue2);
    if (bAccess)
        o_Dest.f_vWrite(oValue1 >= oValue2);
}

/* 0x0048B570 */
void usnd::CProgInstrs::fs_vGtChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 > ucValue2);
}

/* 0x0048B5E0 */
void usnd::CProgInstrs::fs_vGtEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 > uwValue2);
}

/* 0x0048B650 */
void usnd::CProgInstrs::fs_vGtFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 > fValue2);
}

/* 0x0048B6D0 */
void usnd::CProgInstrs::fs_vGtInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 > iValue2);
}

/* 0x0048B740 */
void usnd::CProgInstrs::fs_vGtString(CProgExecContext &ro_Context)
{
    sstring  oValue1;
    sstring  oValue2;
    CBoolPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, oValue1);
    fs_vReadString(ro_Context, oValue2);
    if (bAccess)
        o_Dest.f_vWrite(oValue1 > oValue2);
}

/* 0x0048BA20 */
void usnd::CProgInstrs::fs_vIncChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 + ucValue2);
}

/* 0x0048BA80 */
void usnd::CProgInstrs::fs_vIncFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 + fValue2);
}

/* 0x0048BAE0 */
void usnd::CProgInstrs::fs_vIncInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 + iValue2);
}

/* 0x0048BB40 */
void usnd::CProgInstrs::fs_vIncString(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    sstring    oValue1;
    sstring    oValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bReadWriteAccess(oValue1);
    fs_vReadString(ro_Context, oValue2);
    if (bAccess)
    {
        sstring oValue3 = oValue1 + oValue2;

        o_Dest.f_vWrite(oValue3);
    }
}

/* 0x0048BC70 */
void usnd::CProgInstrs::fs_vInt2Float(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite((float)iValue1);
}

/* 0x0048BCC0 */
void usnd::CProgInstrs::fs_vInt2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    sstring    oText;
    int        iValue;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue);
    if (bAccess)
    {
        char szText[10];

        sprintf(szText, "%d", iValue);
        oText = szText;
        o_Dest.f_vWrite(oText);
    }
}

/* 0x0048BE30 */
void usnd::CProgInstrs::fs_vJmp(CProgExecContext &ro_Context)
{
    unsigned int uiPos = ro_Context.m_uiCodePos;
    int          iOffset;

    ro_Context.m_uiCodePos = uiPos + 2;
    fs_vReadInt(ro_Context, iOffset);
    ro_Context.m_uiCodePos = uiPos + iOffset;
}

/* 0x0048BE60 */
void usnd::CProgInstrs::fs_vJmpFalse(CProgExecContext &ro_Context)
{
    unsigned int uiPos = ro_Context.m_uiCodePos;
    int          iOffset;
    bool         bValue;

    ro_Context.m_uiCodePos = uiPos + 2;
    fs_vReadInt(ro_Context, iOffset);
    fs_vReadBool(ro_Context, bValue);
    if (!bValue)
        ro_Context.m_uiCodePos = uiPos + iOffset;
}

/* 0x0048BEA0 */
void usnd::CProgInstrs::fs_vJmpTrue(CProgExecContext &ro_Context)
{
    unsigned int uiPos = ro_Context.m_uiCodePos;
    int          iOffset;
    bool         bValue;

    ro_Context.m_uiCodePos = uiPos + 2;
    fs_vReadInt(ro_Context, iOffset);
    fs_vReadBool(ro_Context, bValue);
    if (bValue)
        ro_Context.m_uiCodePos = uiPos + iOffset;
}

/* 0x0048BEE0 */
void usnd::CProgInstrs::fs_vLeChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 <= ucValue2);
}

/* 0x0048BF50 */
void usnd::CProgInstrs::fs_vLeEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 <= uwValue2);
}

/* 0x0048BFC0 */
void usnd::CProgInstrs::fs_vLeFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 <= fValue2);
}

/* 0x0048C040 */
void usnd::CProgInstrs::fs_vLeInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 <= iValue2);
}

/* 0x0048C0B0 */
void usnd::CProgInstrs::fs_vLeString(CProgExecContext &ro_Context)
{
    sstring  oValue1;
    sstring  oValue2;
    CBoolPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, oValue1);
    fs_vReadString(ro_Context, oValue2);
    if (bAccess)
        o_Dest.f_vWrite(oValue1 <= oValue2);
}

/* 0x0048C450 */
void usnd::CProgInstrs::fs_vLogNotInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 == 0);
}

/* 0x0048C4B0 */
void usnd::CProgInstrs::fs_vLogNotBool(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    if (bAccess)
        o_Dest.f_vWrite(!bValue1);
}

/* 0x0048C510 */
void usnd::CProgInstrs::fs_vLogNotChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 != 0);
}

/* 0x0048C570 */
void usnd::CProgInstrs::fs_vLogNotFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 < -1e-38f || fValue1 > 1e-38f);
}

/* 0x0048C5F0 */
void usnd::CProgInstrs::fs_vLtEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 < uwValue2);
}

/* 0x0048C660 */
void usnd::CProgInstrs::fs_vLtChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 < ucValue2);
}

/* 0x0048C6D0 */
void usnd::CProgInstrs::fs_vLtFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 < fValue2);
}

/* 0x0048C750 */
void usnd::CProgInstrs::fs_vLtInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 < iValue2);
}

/* 0x0048C7C0 */
void usnd::CProgInstrs::fs_vLtString(CProgExecContext &ro_Context)
{
    sstring  oValue1;
    sstring  oValue2;
    CBoolPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, oValue1);
    fs_vReadString(ro_Context, oValue2);
    if (bAccess)
        o_Dest.f_vWrite(oValue1 < oValue2);
}

/* 0x0048C920 */
void usnd::CProgInstrs::fs_vMethodCall(CProgExecContext &ro_Context)
{
    CResObj *poObj = 0;
    int      iCmd;

    ro_Context.m_uiCodePos += 2;
    fs_vReadObj(ro_Context, poObj);
    fs_vReadInt(ro_Context, iCmd);
    if (poObj)
        poObj->fv_vExecCmd(iCmd, &ro_Context.m_p_ucStack[ro_Context.m_uiBasePos]);
    else
        fs_vWarning(ro_Context, "Method call on NULL ResObj Ptr!!!");
}

/* 0x0048CA50 */
void usnd::CProgInstrs::fs_vMulChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 * ucValue2);
}

/* 0x0048CAB0 */
void usnd::CProgInstrs::fs_vMulFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 * fValue2);
}

/* 0x0048CB10 */
void usnd::CProgInstrs::fs_vMulInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 * iValue2);
}

/* 0x0048CB70 */
void usnd::CProgInstrs::fs_vNeBool(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    bool bValue1;
    bool bValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadBool(ro_Context, bValue1);
    fs_vReadBool(ro_Context, bValue2);
    if (bAccess)
        o_Dest.f_vWrite(bValue1 != bValue2);
}

/* 0x0048CBE0 */
void usnd::CProgInstrs::fs_vNeChar(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 != ucValue2);
}

/* 0x0048CC50 */
void usnd::CProgInstrs::fs_vNeEnum(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    unsigned short uwValue1;
    unsigned short uwValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadEnum(ro_Context, uwValue1);
    fs_vReadEnum(ro_Context, uwValue2);
    if (bAccess)
        o_Dest.f_vWrite(uwValue1 != uwValue2);
}

/* 0x0048CCC0 */
void usnd::CProgInstrs::fs_vNeFloat(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 != fValue2);
}

/* 0x0048CD40 */
void usnd::CProgInstrs::fs_vNeInt(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    o_Dest.f_vWrite(iValue1 != iValue2);
}

/* 0x0048CDA0 */
void usnd::CProgInstrs::fs_vNeNULLObj(CProgExecContext &ro_Context)
{
    CBoolPtr o_Dest(ro_Context);
    CResObj *poValue = 0;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadObj(ro_Context, poValue);
    if (bAccess)
        o_Dest.f_vWrite(poValue != 0);
}

/* 0x0048CE00 */
void usnd::CProgInstrs::fs_vNeString(CProgExecContext &ro_Context)
{
    sstring  oValue1;
    sstring  oValue2;
    CBoolPtr o_Dest(ro_Context);

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadString(ro_Context, oValue1);
    fs_vReadString(ro_Context, oValue2);
    if (bAccess)
        o_Dest.f_vWrite(oValue1 != oValue2);
}

/* 0x0048CF40 */
void usnd::CProgInstrs::fs_vNegChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(-ucValue1);
}

/* 0x0048CF90 */
void usnd::CProgInstrs::fs_vNegFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    if (bAccess)
        o_Dest.f_vWrite(-fValue1);
}

/* 0x0048CFF0 */
void usnd::CProgInstrs::fs_vNegInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite(-iValue1);
}

/* 0x0048D040 */
void usnd::CProgInstrs::fs_vNotChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    if (bAccess)
        o_Dest.f_vWrite(~ucValue1);
}

/* 0x0048D090 */
void usnd::CProgInstrs::fs_vNotInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    if (bAccess)
        o_Dest.f_vWrite(~iValue1);
}

/* 0x0048D0E0 */
void usnd::CProgInstrs::fs_vOrChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 | ucValue2);
}

/* 0x0048D140 */
void usnd::CProgInstrs::fs_vOrInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 | iValue2);
}

/* 0x0048D410 */
void usnd::CProgInstrs::fs_vPushBool(CProgExecContext &ro_Context)
{
    bool bValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadBool(ro_Context, bValue1);
    *(bool *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = bValue1;
    ro_Context.m_uiStackPos += 1;
}

/* 0x0048D450 */
void usnd::CProgInstrs::fs_vPushChar(CProgExecContext &ro_Context)
{
    unsigned char ucValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadChar(ro_Context, ucValue1);
    *(unsigned char *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = ucValue1;
    ro_Context.m_uiStackPos += 1;
}

/* 0x0048D490 */
void usnd::CProgInstrs::fs_vPushEnum(CProgExecContext &ro_Context)
{
    unsigned short uwValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadEnum(ro_Context, uwValue1);
    *(unsigned short *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = uwValue1;
    ro_Context.m_uiStackPos += 2;
}

/* 0x0048D670 */
void usnd::CProgInstrs::fs_vPushInt(CProgExecContext &ro_Context)
{
    int iValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iValue1);
    *(int *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = iValue1;
    ro_Context.m_uiStackPos += 4;
}

/* 0x0048D6B0 */
void usnd::CProgInstrs::fs_vPushObj(CProgExecContext &ro_Context)
{
    CResObj *poValue = 0;

    ro_Context.m_uiCodePos += 2;
    fs_vReadObj(ro_Context, poValue);
    *(CResObj **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = poValue;
    ro_Context.m_uiStackPos += 4;
}

/* 0x0048DA60 */
void usnd::CProgInstrs::fs_vPushString(CProgExecContext &ro_Context)
{
    sstring *poValue;

    ro_Context.m_uiCodePos += 2;
    fs_vReadStringRef(ro_Context, poValue);
    *(sstring **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = poValue;
    ro_Context.m_uiStackPos += 4;
}

/* 0x0048DAA0 */
void usnd::CProgInstrs::fs_vRetHdlr(CProgExecContext &ro_Context)
{
    ro_Context.m_uiCodePos = ro_Context.m_uiCodeSize + 0x100;
}

/* 0x0048DAC0 */
void usnd::CProgInstrs::fs_vSubChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 - ucValue2);
}

/* 0x0048DB20 */
void usnd::CProgInstrs::fs_vSubFloat(CProgExecContext &ro_Context)
{
    CFloatPtr o_Dest(ro_Context);
    float fValue1;
    float fValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadFloat(ro_Context, fValue1);
    fs_vReadFloat(ro_Context, fValue2);
    if (bAccess)
        o_Dest.f_vWrite(fValue1 - fValue2);
}

/* 0x0048DB80 */
void usnd::CProgInstrs::fs_vSubInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 - iValue2);
}

/* 0x0048DBE0 */
void usnd::CProgInstrs::fs_vSubSP(CProgExecContext &ro_Context)
{
    int iSize;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iSize);
    ro_Context.m_uiStackPos -= iSize;
}

/* 0x0048DC10 */
void usnd::CProgInstrs::fs_vStoreBP(CProgExecContext &ro_Context)
{
    int iSize;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iSize);
    ro_Context.m_uiBasePos = ro_Context.m_uiStackPos - iSize;
}

/* 0x0048DC40 */
void usnd::CProgInstrs::fs_vXorChar(CProgExecContext &ro_Context)
{
    CCharPtr o_Dest(ro_Context);
    unsigned char ucValue1;
    unsigned char ucValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadChar(ro_Context, ucValue1);
    fs_vReadChar(ro_Context, ucValue2);
    if (bAccess)
        o_Dest.f_vWrite(ucValue1 ^ ucValue2);
}

/* 0x0048DCA0 */
void usnd::CProgInstrs::fs_vXorInt(CProgExecContext &ro_Context)
{
    CIntPtr o_Dest(ro_Context);
    int iValue1;
    int iValue2;

    ro_Context.m_uiCodePos += 2;
    bool bAccess = o_Dest.f_bWriteAccess();
    fs_vReadInt(ro_Context, iValue1);
    fs_vReadInt(ro_Context, iValue2);
    if (bAccess)
        o_Dest.f_vWrite(iValue1 ^ iValue2);
}
