#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"
#include <stdio.h>

using namespace usnd;

template <class T> inline void fn_vUnknownInlinedWrite(unsigned char *p_ucBase, unsigned int uiOffset, T oValue)
{
    *(T *)&p_ucBase[uiOffset] = oValue;
}

template <class T> inline void fn_vUnknownInlinedRead(unsigned char *p_ucBase, unsigned int uiOffset, T &ro_Value)
{
    ro_Value = *(T *)&p_ucBase[uiOffset];
}

static inline unsigned short fn_uwUnknownInlinedGetOperand(CProgExecContext &ro_Context)
{
    return *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];
}

const tdpfn_vProgInstr usnd::CProgInstrs::m_saFnLUT[151] =
{
    fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vJmp, fs_vJmpTrue,
    fs_vJmpFalse, fs_vNegInt, fs_vNegFloat, fs_vNegChar, fs_vNotInt,
    fs_vNotChar, fs_vLogNotBool, fs_vLogNotInt, fs_vLogNotFloat, fs_vLogNotChar,
    fs_vErrorFn, fs_vAssignInt, fs_vAssignChar, fs_vAssignFloat, fs_vAssignString,
    fs_vAddInt, fs_vAddFloat, fs_vAddChar, fs_vAddString, fs_vMulInt,
    fs_vMulFloat, fs_vMulChar, fs_vSubInt, fs_vSubFloat, fs_vSubChar,
    fs_vDivInt, fs_vDivFloat, fs_vDivChar, fs_vEqInt, fs_vEqEnum,
    fs_vEqFloat, fs_vEqChar, fs_vEqString, fs_vNeInt, fs_vNeEnum,
    fs_vNeFloat, fs_vNeChar, fs_vNeString, fs_vLtInt, fs_vLtEnum,
    fs_vLtFloat, fs_vLtChar, fs_vLtString, fs_vLeInt, fs_vLeEnum,
    fs_vLeFloat, fs_vLeChar, fs_vLeString, fs_vGtInt, fs_vGtEnum,
    fs_vGtFloat, fs_vGtChar, fs_vGtString, fs_vGeInt, fs_vGeEnum,
    fs_vGeFloat, fs_vGeChar, fs_vGeString, fs_vErrorFn, fs_vErrorFn,
    fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn,
    FUN_0048DA10, fs_vPushInt, fs_vPushEnum, fs_vPushFloat, fs_vPushChar,
    fs_vPushBool, fs_vPushString, FUN_0048D510, fs_vPushObj, fs_vErrorFn,
    fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn,
    fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vOrInt, fs_vOrChar,
    fs_vAndInt, fs_vAndChar, fs_vXorInt, fs_vXorChar, fs_vAssignEnum,
    fs_vAssignObj, fs_vAddSP, fs_vSubSP, fs_vAssignBool, fs_vProgHandlerCall,
    fs_vAssignNullObj, fs_vConstrString, fs_vDestrString, fs_vErrorFn, fs_vErrorFn,
    fs_vErrorFn, fs_vErrorFn, fs_vProcCall, fs_vProcCall, fs_vHandlerCall,
    fs_vMethodCall, fs_vStoreBP, fs_vInt2Float, fs_vInt2String, fs_vChar2String,
    fs_vChar2Int, fs_vChar2Float, fs_vFloat2String, fs_vLibFnCall, fs_vLibProcCall,
    fs_vIncChar, fs_vIncInt, fs_vIncFloat, fs_vIncString, fs_vDecChar,
    fs_vDecInt, fs_vDecFloat, fs_vAllHandlerCall, fs_vRetHdlr, fs_vErrorFn,
    fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn,
    fs_vRetHdlr, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn,
    fs_vAssignHdlrPtr, fs_vErrorFn, fs_vErrorFn, fs_vErrorFn, fs_vBool2String,
    fs_vEqBool, fs_vNeBool, fs_vEqNULLObj, fs_vNeNULLObj, fs_vErrorFn,
    FUN_0048D6F0
};

/* 0x00489700 */
tdpfn_vProgInstr usnd::CProgInstrs::fs_poGetFn(unsigned short uwInstr)
{
    return m_saFnLUT[uwInstr];
}

bool FUN_00489720(CProgExecContext &ro_New, CProgExecContext &ro_Context, unsigned int uiFn)
{
    tdstHandlerHdr *p_stHdr = &ro_Context.m_p_stFnHdrs[uiFn];

    if (ro_New.m_p_ucStack)
        usnd_free(ro_New.m_p_ucStack);
    ro_New.m_p_ucStack = (unsigned char *)usnd_malloc(p_stHdr->m_uiStackSize);
    ro_New.m_p_ucUnknown44 = ro_New.m_p_ucStack;
    if (!ro_New.m_p_ucStack)
        return false;
    ro_New.m_poHdlrMgr = ro_Context.m_poHdlrMgr;
    ro_New.m_poContext = ro_Context.m_poContext;
    ro_New.m_uiStackSize = p_stHdr->m_uiStackSize;
    ro_New.m_uiCodePos = 0;
    ro_New.m_uiStackPos = 0;
    ro_New.m_uiCodeSize = p_stHdr->m_uiCodeSize;
    ro_New.m_p_ucCode = &ro_Context.m_p_ucProgram[p_stHdr->m_uiCodePos];

    unsigned int uiBase = ro_Context.m_uiBasePos;

    ro_New.m_uiCallerBasePos = uiBase;
    if (uiBase < ro_Context.m_uiStackSize)
        ro_New.m_p_ucParams = &ro_Context.m_p_ucStack[uiBase];
    else
        ro_New.m_p_ucParams = 0;
    ro_New.m_poCaller = &ro_Context;
    ro_New.FUN_0048E090(ro_Context);
    return true;
}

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

/* 0x00489AD0 */
void usnd::CProgInstrs::fs_vAllHandlerCall(CProgExecContext &ro_Context)
{
    sstring oName;
    int iOffset = ro_Context.f_iGetOperand();

    ro_Context.m_uiCodePos += 6;
    oName = sstring(ro_Context.m_czStrings + iOffset);

    void *pv_Params = ro_Context.m_uiBasePos < ro_Context.m_uiStackSize ? &ro_Context.m_p_ucStack[ro_Context.m_uiBasePos] : 0;

    if (ro_Context.m_poContext)
        ro_Context.m_poContext->fv_vCallHandler(oName, pv_Params);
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

/* 0x00489E40 */
void usnd::CProgInstrs::fs_vAssignHdlrPtr(CProgExecContext &ro_Context)
{
    unsigned char *p_ucBase;
    unsigned int   uiOffset;
    CHandler      *poHdlr;

    ro_Context.m_uiCodePos += 2;
    switch (fn_uwUnknownInlinedGetOperand(ro_Context))
    {
    case eOperandLocal:
        uiOffset = ro_Context.m_uiStackPos - ro_Context.f_iGetOperand();
        p_ucBase = ro_Context.m_p_ucStack;
        ro_Context.m_uiCodePos += 6;
        break;
    case eOperandProgGlobal:
        uiOffset = ro_Context.f_iGetOperand();
        p_ucBase = ro_Context.m_p_ucGlobals;
        ro_Context.m_uiCodePos += 6;
        break;
    default:
        fs_vError(ro_Context, "Internal error: invalid Hdlr var pointer!");
        ro_Context.m_uiCodePos += 12;
        return;
    }

    switch (fn_uwUnknownInlinedGetOperand(ro_Context))
    {
    case eOperandHdlr:
    {
        int iOffset = ro_Context.f_iGetOperand();

        ro_Context.m_uiCodePos += 6;

        sstring oName(ro_Context.m_czStrings + iOffset);

        poHdlr = ro_Context.m_poHdlrMgr->fv_poGetHdlr(oName);
        fn_vUnknownInlinedWrite(p_ucBase, uiOffset, poHdlr);
        break;
    }
    case eOperandLocal:
    case eOperandUnknown14:
        poHdlr = *(CHandler **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - ro_Context.f_iGetOperand()];
        fn_vUnknownInlinedWrite(p_ucBase, uiOffset, poHdlr);
        ro_Context.m_uiCodePos += 6;
        break;
    case eOperandProgGlobal:
    case eOperandUnknown8:
        poHdlr = *(CHandler **)&ro_Context.m_p_ucGlobals[ro_Context.f_iGetOperand()];
        fn_vUnknownInlinedWrite(p_ucBase, uiOffset, poHdlr);
        ro_Context.m_uiCodePos += 6;
        break;
    default:
    {
        sstring oText("Internal error: Hdlr pointer expected!");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        break;
    }
    }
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
    {
        bool bAccess = o_Dest.f_bWriteAccess();
        fs_vReadString(ro_Context, oValue);
        if (bAccess)
            o_Dest.f_vWrite(oValue);
    }
}

void usnd::CProgInstrs::fs_vBool2String(CProgExecContext &ro_Context)
{
    CStringPtr o_Dest(ro_Context);
    bool       bValue;

    ro_Context.m_uiCodePos += 2;
    {
        bool bAccess = o_Dest.f_bWriteAccess();
        fs_vReadBool(ro_Context, bValue);
        if (bAccess)
        {
            sstring oText;

            if (bValue)
                oText = "true";
            else
                oText = "false";
            o_Dest.f_vWrite(oText);
        }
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
    {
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

        fn_vUnknownInlinedWrite(p_ucBase, uiOffset, new (pv_String) sstring);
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
            poString->~sstring();
            salloc::deallocate(poString, sizeof(sstring));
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
    {
        bool bAccess = o_Dest.f_bWriteAccess();
        fs_vReadString(ro_Context, oValue1);
        fs_vReadString(ro_Context, oValue2);
        if (bAccess)
            o_Dest.f_vWrite(oValue1 == oValue2);
    }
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
    {
        bool bAccess = o_Dest.f_bWriteAccess();
        fs_vReadString(ro_Context, oValue1);
        fs_vReadString(ro_Context, oValue2);
        if (bAccess)
            o_Dest.f_vWrite(oValue1 >= oValue2);
    }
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
    {
        bool bAccess = o_Dest.f_bWriteAccess();
        fs_vReadString(ro_Context, oValue1);
        fs_vReadString(ro_Context, oValue2);
        if (bAccess)
            o_Dest.f_vWrite(oValue1 > oValue2);
    }
}

/* 0x0048B8A0 */
void usnd::CProgInstrs::fs_vHandlerCall(CProgExecContext &ro_Context)
{
    sstring oName;
    int iOffset = ro_Context.f_iGetOperand();

    ro_Context.m_uiCodePos += 6;
    oName = sstring(ro_Context.m_czStrings + iOffset);

    void *pv_Params = ro_Context.m_uiBasePos < ro_Context.m_uiStackSize ? &ro_Context.m_p_ucStack[ro_Context.m_uiBasePos] : 0;
    tdstHandlerCall stCall;

    stCall.m_poName = &oName;
    stCall.m_pvParams = pv_Params;
    ro_Context.m_poResObj->fv_vExecCmd(0x3EB, &stCall);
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
    {
        bool bAccess = o_Dest.f_bWriteAccess();
        fs_vReadString(ro_Context, oValue1);
        fs_vReadString(ro_Context, oValue2);
        if (bAccess)
            o_Dest.f_vWrite(oValue1 <= oValue2);
    }
}

/* 0x0048C210 */
void usnd::CProgInstrs::fs_vLibFnCall(CProgExecContext &ro_Context)
{
    int iFn;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iFn);
    tdpfn_vLibFn pfn = CProgExecLib::fs_poGetFn(iFn);

    if (!pfn)
        fs_vError(ro_Context, "Unable to get Lib function!");
    else
    {
        unsigned char *p_ucParams = ro_Context.m_uiBasePos < ro_Context.m_uiStackSize ? &ro_Context.m_p_ucStack[ro_Context.m_uiBasePos] : 0;

        pfn(ro_Context, p_ucParams);
    }
}

/* 0x0048C330 */
void usnd::CProgInstrs::fs_vLibProcCall(CProgExecContext &ro_Context)
{
    int iFn;

    ro_Context.m_uiCodePos += 2;
    fs_vReadInt(ro_Context, iFn);
    tdpfn_vLibFn pfn = CProgExecLib::fs_poGetFn(iFn);

    if (!pfn)
        fs_vError(ro_Context, "Unable to get Lib procedure!");
    else
    {
        unsigned char *p_ucParams = ro_Context.m_uiBasePos < ro_Context.m_uiStackSize ? &ro_Context.m_p_ucStack[ro_Context.m_uiBasePos] : 0;

        pfn(ro_Context, p_ucParams);
    }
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
    {
        bool bAccess = o_Dest.f_bWriteAccess();
        fs_vReadString(ro_Context, oValue1);
        fs_vReadString(ro_Context, oValue2);
        if (bAccess)
            o_Dest.f_vWrite(oValue1 < oValue2);
    }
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
    {
        bool bAccess = o_Dest.f_bWriteAccess();
        fs_vReadString(ro_Context, oValue1);
        fs_vReadString(ro_Context, oValue2);
        if (bAccess)
            o_Dest.f_vWrite(oValue1 != oValue2);
    }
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

/* 0x0048D1A0 */
void usnd::CProgInstrs::fs_vProcCall(CProgExecContext &ro_Context)
{
    CProgExecContext oContext(*ro_Context.m_poResObj, ro_Context.m_ro_pfnGetFn);
    unsigned int uiFn = *(unsigned int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

    ro_Context.m_uiCodePos += 6;
    if (FUN_00489720(oContext, ro_Context, uiFn))
    {
        while (true)
        {
            if (oContext.m_uiCodePos >= oContext.m_uiCodeSize)
                break;

            unsigned short uwInstr = *(unsigned short *)&oContext.m_p_ucCode[oContext.m_uiCodePos];
            tdpfn_vProgInstr pfn_vInstr = oContext.m_ro_pfnGetFn(uwInstr);

            pfn_vInstr(oContext);
        }
    }
}

/* 0x0048D240 */
void usnd::CProgInstrs::fs_vProgHandlerCall(CProgExecContext &ro_Context)
{
    sstring oName;
    CResObj *poObj = 0;

    ro_Context.m_uiCodePos += 2;
    fs_vReadObj(ro_Context, poObj);

    int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    ro_Context.m_uiCodePos += 4;
    if (poObj)
    {
        oName = sstring(ro_Context.m_czStrings + iOffset);

        tdstHandlerCall stCall;

        stCall.m_pvParams = ro_Context.f_p_ucGetParams();
        stCall.m_poName = &oName;
        if (poObj != ro_Context.m_poResObj)
            poObj->fv_vExecCmd(5, &stCall);
        else
            poObj->fv_vExecCmd(0x3EB, &stCall);
    }
    else
    {
        sstring oText("Handler call on NULL ResObj Ptr!!!");

        fs_vWarning(ro_Context, oText);
    }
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

void usnd::CProgInstrs::FUN_0048D510(CProgExecContext &ro_Context)
{
    ro_Context.m_uiCodePos += 2;
    if (fn_uwUnknownInlinedGetOperand(ro_Context) == eOperandHdlr)
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;

        sstring oName(ro_Context.m_czStrings + iOffset);
        CHandler *poHdlr = ro_Context.m_poHdlrMgr->fv_poGetHdlr(oName);

        ro_Context.m_poContext->fv_vAddRunningObjRef(*ro_Context.m_poResObj);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, poHdlr);
        ro_Context.m_uiStackPos += 8;
    }
    else
    {
        sstring oText("Internal error: Hdlr pointer expected!");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
    }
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

/* 0x0048D4D0 */
void usnd::CProgInstrs::fs_vPushFloat(CProgExecContext &ro_Context)
{
    float fValue1;

    ro_Context.m_uiCodePos += 2;
    fs_vReadFloat(ro_Context, fValue1);

    float fValue = fValue1;

    *(float *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos] = fValue;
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

void usnd::CProgInstrs::FUN_0048D6F0(CProgExecContext &ro_Context)
{
    int iOffset;
    bool bOk;
    CVarAccess *poAccess;
    const char *czName;
    CVar *poVar;
    void *pvValue;

    ro_Context.m_uiCodePos += 2;
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandLocal:
    {
        iOffset = ro_Context.f_iGetOperand();
        pvValue = &ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - iOffset];
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, pvValue);
        ro_Context.m_uiStackPos += 8;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandProgGlobal:
    {
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
        iOffset = ro_Context.f_iGetOperand();
        fn_vUnknownInlinedRead(ro_Context.m_p_ucGlobals, iOffset, pvValue);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, pvValue);
        ro_Context.m_uiStackPos += 8;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandOutParam:
    {
        int iType;

        iOffset = ro_Context.f_iGetOperand();
        fn_vUnknownInlinedRead(ro_Context.m_p_ucParams, iOffset, iType);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, iType);
        fn_vUnknownInlinedRead(ro_Context.m_p_ucParams, iOffset + 4, pvValue);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, pvValue);
        ro_Context.m_uiStackPos += 8;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case 9:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess4C;
        iOffset = ro_Context.f_iGetOperand();
        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar)
            {
                fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 2);
                fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, poVar);
                ro_Context.m_uiStackPos += 8;
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("formal param: illegal global reference");

            fs_vWarning(ro_Context, oText);
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, (void *)0);
            ro_Context.m_uiStackPos += 8;
        }
        return;
    }
    case 11:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess50;
        iOffset = ro_Context.f_iGetOperand();
        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar)
            {
                fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 2);
                fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, poVar);
                ro_Context.m_uiStackPos += 8;
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("illegal owner reference");

            fs_vWarning(ro_Context, oText);
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
            fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, (void *)0);
            ro_Context.m_uiStackPos += 8;
        }
        return;
    }
    default:
    {
        sstring oText("formal parameter: illegal reference");

        fs_vError(ro_Context, oText);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, 1);
        fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, (void *)0);
        ro_Context.m_uiStackPos += 8;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    }
}

void usnd::CProgInstrs::FUN_0048DA10(CProgExecContext &ro_Context)
{
    int iValue1;
    int iValue2;

    fn_vUnknownInlinedRead(ro_Context.m_p_ucCode, ro_Context.m_uiCodePos + 2, iValue1);
    fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos, iValue1);
    fn_vUnknownInlinedRead(ro_Context.m_p_ucCode, ro_Context.m_uiCodePos + 6, iValue2);
    fn_vUnknownInlinedWrite(ro_Context.m_p_ucStack, ro_Context.m_uiStackPos + 4, iValue2);
    ro_Context.m_uiStackPos += 8;
    ro_Context.m_uiCodePos += 10;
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
