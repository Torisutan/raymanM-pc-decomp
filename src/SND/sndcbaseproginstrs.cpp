#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"

using namespace usnd;

/* 0x004900A0 */
void usnd::CBaseProgInstrs::fs_vErrorFn(CProgExecContext &ro_Context)
{
    ro_Context.m_uiCodePos = ro_Context.m_uiCodeSize + 2;
}

/* 0x004900B0 */
void usnd::CBaseProgInstrs::fs_vError(CProgExecContext &ro_Context, const sstring &ro_Message)
{
    sstring      oText = sstring("Program: ") + ro_Message;
    char         szText[200];
    unsigned int uiSize;

    if (oText.size() > sizeof(szText) - 1)
        uiSize = sizeof(szText) - 1;
    else
        uiSize = oText.size();
    szText[uiSize] = 0;
}

/* 0x004901A0 */
void usnd::CBaseProgInstrs::fs_vWarning(CProgExecContext &ro_Context, const sstring &ro_Message)
{
    sstring      oText = sstring("Program: ") + ro_Message;
    char         szText[200];
    unsigned int uiSize;

    if (oText.size() > sizeof(szText) - 1)
        uiSize = sizeof(szText) - 1;
    else
        uiSize = oText.size();
    szText[uiSize] = 0;
}

/* 0x00490290 */
void usnd::CBaseProgInstrs::fs_vReadInt(CProgExecContext &ro_Context, int &ri_Value)
{
    int iOffset;
    bool bOk;
    CVarAccess *poAccess;
    const char *czName;
    CVar *poVar;
    TTypedVar<int> *poTypedVar;
    int *p_oValue;
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandInt:
    {
        iOffset = ro_Context.m_uiCodePos + 2;
        p_oValue = (int *)&ro_Context.m_p_ucCode[iOffset];
        ri_Value = *p_oValue;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandLocal:
    case 14:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (int *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - iOffset];
        int oValue = *p_oValue;

        ri_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandProgGlobal:
    case 8:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (int *)&ro_Context.m_p_ucGlobals[iOffset];
        int oValue = *p_oValue;

        ri_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandParam:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (int *)&ro_Context.m_p_ucParams[iOffset];
        int oValue = *p_oValue;

        ri_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandOutParam:
    case 18:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
        {
            int oValue = *(int *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            ri_Value = oValue;
            bOk = true;
            break;
        }
        case 2:
        {
            poVar = (CVar *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eInt)
            {
                poTypedVar = (TTypedVar<int> *)poVar;
                ri_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            sstring oText("illegal formal out int parameter");

            fs_vWarning(ro_Context, oText);
            ri_Value = 0;
        }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case 9:
    case 10:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess4C;
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.fn_vUnknownInlinedNextOperand();
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eInt)
            {
                poTypedVar = (TTypedVar<int> *)poVar;
                ri_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("illegal int parameter");

            fs_vWarning(ro_Context, oText);
            ri_Value = 0;
        }
        return;
    }
    case 11:
    case 12:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess50;
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.fn_vUnknownInlinedNextOperand();
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eInt)
            {
                poTypedVar = (TTypedVar<int> *)poVar;
                ri_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("illegal int parameter");

            fs_vWarning(ro_Context, oText);
            ri_Value = 0;
        }
        return;
    }
    default:
    {
        sstring oText("read illegal int parameter");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        ri_Value = 0;
    }
        return;
    }
}

/* 0x00490740 */
void usnd::CBaseProgInstrs::fs_vReadFloat(CProgExecContext &ro_Context, float &rf_Value)
{
    int iOffset;
    bool bOk;
    CVarAccess *poAccess;
    const char *czName;
    CVar *poVar;
    TTypedVar<float> *poTypedVar;
    float *p_oValue;
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandFloat:
    {
        iOffset = ro_Context.m_uiCodePos + 2;
        p_oValue = (float *)&ro_Context.m_p_ucCode[iOffset];
        float oValue = *p_oValue;

        rf_Value = oValue;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case eOperandLocal:
    case 14:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (float *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - iOffset];
        float oValue = *p_oValue;

        rf_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandProgGlobal:
    case 8:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (float *)&ro_Context.m_p_ucGlobals[iOffset];
        float oValue = *p_oValue;

        rf_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandParam:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (float *)&ro_Context.m_p_ucParams[iOffset];
        float oValue = *p_oValue;

        rf_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandOutParam:
    case 18:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
        {
            float oValue = *(float *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            rf_Value = oValue;
            bOk = true;
            break;
        }
        case 2:
        {
            poVar = (CVar *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eFloat)
            {
                poTypedVar = (TTypedVar<float> *)poVar;
                rf_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            sstring oText("illegal formal out float parameter");

            fs_vWarning(ro_Context, oText);
            rf_Value = 0.0f;
        }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case 9:
    case 10:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess4C;
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.fn_vUnknownInlinedNextOperand();
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eFloat)
            {
                poTypedVar = (TTypedVar<float> *)poVar;
                rf_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("illegal global float parameter");

            fs_vWarning(ro_Context, oText);
            rf_Value = 0.0f;
        }
        return;
    }
    case 11:
    case 12:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess50;
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.fn_vUnknownInlinedNextOperand();
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eFloat)
            {
                poTypedVar = (TTypedVar<float> *)poVar;
                rf_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("illegal owner float parameter");

            fs_vWarning(ro_Context, oText);
            rf_Value = 0.0f;
        }
        return;
    }
    default:
    {
        sstring oText("illegal float parameter");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        rf_Value = 0.0f;
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vReadString(CProgExecContext &ro_Context, sstring &ro_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandString:
    {
        int         iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        const char *czValue = ro_Context.m_czStrings + iOffset;

        ro_Value = sstring(czValue);
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandLocal:
    case 14:
    {
        int       iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        sstring *poValue = *(sstring **)(ro_Context.m_p_ucStack + ro_Context.m_uiStackPos - iOffset);

        if (!poValue)
        {
            sstring oText("Read NULL local string variable");

            fs_vWarning(ro_Context, oText);
            ro_Value = sstring("");
        }
        else
            ro_Value = *poValue;
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case eOperandProgGlobal:
    case 8:
    {
        int      iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        sstring *poValue = *(sstring **)&ro_Context.m_p_ucGlobals[iOffset];

        if (!poValue)
        {
            sstring oText("Read NULL prog global string variable");

            fs_vWarning(ro_Context, oText);
            (sstring::Base &)ro_Value = sstring("");
        }
        else
            (sstring::Base &)ro_Value = *poValue;
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case eOperandParam:
    {
        int         iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        const char *czValue = (char *)&ro_Context.m_p_ucParams[iOffset];

        (sstring::Base &)ro_Value = sstring(czValue);
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandOutParam:
    case 18:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
            (sstring::Base &)ro_Value = **(sstring **)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;
            bOk = true;
            break;
        case 2:
        {
            TTypedVar<sstring> *poVar = (TTypedVar<sstring> *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eString)
            {
                (sstring::Base &)ro_Value = poVar->f_oGetValue();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            sstring oText("illegal formal out string parameter");

            fs_vWarning(ro_Context, oText);
            (sstring::Base &)ro_Value = sstring("");
        }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case 9:
    case 10:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poVarAccess4C;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<sstring> *poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eString)
            {
                (sstring::Base &)ro_Value = poVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("Read illegal external global string parameter");

            (sstring::Base &)ro_Value = sstring("");
            fs_vWarning(ro_Context, oText);
        }
        return;
    }
    case 11:
    case 12:
    {
        bool bOk = false;
        CVarAccess *poAccess = ro_Context.m_poVarAccess50;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            TTypedVar<sstring> *poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->f_poGetType()->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->f_poGetType())->f_eGetBaseType() == CBaseVarType::eString)
            {
                (sstring::Base &)ro_Value = poVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("Read illegal owner string parameter");

            (sstring::Base &)ro_Value = sstring("");
            fs_vWarning(ro_Context, oText);
        }
        return;
    }
    default:
    {
        sstring oText("Read illegal string parameter");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        (sstring::Base &)ro_Value = sstring("");
    }
        return;
    }
}

/* 0x00491310 */
void usnd::CBaseProgInstrs::fs_vWriteString(CProgExecContext &ro_Context, unsigned char *&rp_ucBase, unsigned int &rui_Offset)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandLocal:
        rui_Offset = ro_Context.m_uiStackPos - ro_Context.f_iGetOperand();
        rp_ucBase = ro_Context.m_p_ucStack;
        ro_Context.m_uiCodePos += 6;
        break;
    case eOperandProgGlobal:
        rui_Offset = ro_Context.f_iGetOperand();
        rp_ucBase = ro_Context.m_p_ucGlobals;
        ro_Context.m_uiCodePos += 6;
        break;
    default:
    {
        sstring oText("Write to illegal string pointer");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        rp_ucBase = 0;
    }
        break;
    }
}

/* 0x00491450 */
void usnd::CBaseProgInstrs::fs_vReadObj(CProgExecContext &ro_Context, CResObj *&rpo_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandLocal:
    case 14:
        rpo_Value = *(CResObj **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandProgGlobal:
    case 8:
        rpo_Value = *(CResObj **)&ro_Context.m_p_ucGlobals[*(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2]];
        ro_Context.m_uiCodePos += 6;
        return;
    case eOperandOutParam:
    case 18:
    {
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bNull = true;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
            rpo_Value = *(CResObj **)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;
            bNull = rpo_Value == 0;
            break;
        case 2:
            rpo_Value = ((CObjectVar *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue)->f_poGetValue();
            bNull = false;
            break;
        }
        if (bNull)
        rpo_Value = 0;
        ro_Context.m_uiCodePos += 6;
        return;
    }
    case 9:
    case 10:
    {
        CVarAccess *poAccess = ro_Context.m_poVarAccess4C;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            CObjectVar *poVar = (CObjectVar *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == 3)
            {
                rpo_Value = poVar->f_poGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        rpo_Value = 0;
        return;
    }
    case 11:
    case 12:
    {
        CVarAccess *poAccess = ro_Context.m_poVarAccess50;
        int iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bool bOk = false;

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            const char *czName = ro_Context.m_czStrings + iOffset;
            CObjectVar *poVar = (CObjectVar *)poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == 3)
            {
                rpo_Value = poVar->f_poGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        rpo_Value = 0;
        return;
    }
    default:
    {
        sstring oText("Read illegal ResObj parameter");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        rpo_Value = 0;
    }
        return;
    }
}

/* 0x00491700 */
void usnd::CBaseProgInstrs::fs_vReadChar(CProgExecContext &ro_Context, unsigned char &ruc_Value)
{
    int iOffset;
    bool bOk;
    CVarAccess *poAccess;
    const char *czName;
    CVar *poVar;
    TTypedVar<char> *poTypedVar;
    unsigned char *p_oValue;
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandChar:
    {
        iOffset = ro_Context.m_uiCodePos + 2;
        p_oValue = (unsigned char *)&ro_Context.m_p_ucCode[iOffset];
        unsigned char oValue = *p_oValue;

        ruc_Value = oValue;
        ro_Context.m_uiCodePos += 3;
        return;
    }
    case eOperandLocal:
    case 14:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (unsigned char *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - iOffset];
        unsigned char oValue = *p_oValue;

        ruc_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandProgGlobal:
    case 8:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (unsigned char *)&ro_Context.m_p_ucGlobals[iOffset];
        unsigned char oValue = *p_oValue;

        ruc_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandParam:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (unsigned char *)&ro_Context.m_p_ucParams[iOffset];
        unsigned char oValue = *p_oValue;

        ruc_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandOutParam:
    case 18:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
        {
            p_oValue = (unsigned char *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;
            ruc_Value = *p_oValue;
            bOk = true;
            break;
        }
        case 2:
        {
            poVar = (CVar *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eChar)
            {
                poTypedVar = (TTypedVar<char> *)poVar;
                ruc_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            sstring oText("illegal formal out char parameter");

            fs_vWarning(ro_Context, oText);
            ruc_Value = ' ';
        }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case 9:
    case 10:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess4C;
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.fn_vUnknownInlinedNextOperand();
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eChar)
            {
                poTypedVar = (TTypedVar<char> *)poVar;
                ruc_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("read illegal external global char parameter");

            fs_vWarning(ro_Context, oText);
            ruc_Value = ' ';
        }
        return;
    }
    case 11:
    case 12:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess50;
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.fn_vUnknownInlinedNextOperand();
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eChar)
            {
                poTypedVar = (TTypedVar<char> *)poVar;
                ruc_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("read illegal owner char parameter");

            fs_vWarning(ro_Context, oText);
            ruc_Value = ' ';
        }
        return;
    }
    default:
    {
        sstring oText("read illegal char parameter");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        ruc_Value = ' ';
    }
        return;
    }
}

/* 0x00491BB0 */
void usnd::CBaseProgInstrs::fs_vReadBool(CProgExecContext &ro_Context, bool &rb_Value)
{
    int iOffset;
    bool bOk;
    CVarAccess *poAccess;
    const char *czName;
    CVar *poVar;
    TTypedVar<bool> *poTypedVar;
    unsigned char *p_oValue;
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandBool:
    {
        iOffset = ro_Context.m_uiCodePos + 2;
        p_oValue = (unsigned char *)&ro_Context.m_p_ucCode[iOffset];
        bool oValue = *p_oValue != 0;

        rb_Value = oValue;
        ro_Context.m_uiCodePos += 3;
        return;
    }
    case eOperandLocal:
    case 14:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (unsigned char *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - iOffset];
        bool oValue = *p_oValue != 0;

        rb_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandProgGlobal:
    case 8:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (unsigned char *)&ro_Context.m_p_ucGlobals[iOffset];
        bool oValue = *p_oValue != 0;

        rb_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandParam:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_oValue = (unsigned char *)&ro_Context.m_p_ucParams[iOffset];
        bool oValue = *p_oValue != 0;

        rb_Value = oValue;
    }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandOutParam:
    case 18:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
        {
            p_oValue = (unsigned char *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;
            rb_Value = *p_oValue != 0;
            bOk = true;
            break;
        }
        case 2:
        {
            poVar = (CVar *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eBool)
            {
                poTypedVar = (TTypedVar<bool> *)poVar;
                rb_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
            break;
        }
        }
        if (!bOk)
        {
            sstring oText("illegal formal out bool parameter");

            fs_vWarning(ro_Context, oText);
            rb_Value = false;
        }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case 9:
    case 10:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess4C;
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eBool)
            {
                poTypedVar = (TTypedVar<bool> *)poVar;
                rb_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("read illegal external global bool parameter");

            fs_vWarning(ro_Context, oText);
            rb_Value = false;
        }
        return;
    }
    case 11:
    case 12:
    {
        bOk = false;
        poAccess = ro_Context.m_poVarAccess50;
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];

        ro_Context.m_uiCodePos += 6;
        if (poAccess)
        {
            czName = ro_Context.m_czStrings + iOffset;
            poVar = poAccess->fv_poGetVar(czName);

            if (poVar && poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eBool)
            {
                poTypedVar = (TTypedVar<bool> *)poVar;
                rb_Value = poTypedVar->f_oGetValue();
                bOk = true;
            }
        }
        if (!bOk)
        {
            sstring oText("read illegal owner bool parameter");

            fs_vWarning(ro_Context, oText);
            rb_Value = false;
        }
        return;
    }
    default:
    {
        sstring oText("read illegal bool parameter");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        rb_Value = false;
    }
        return;
    }
}

void usnd::CBaseProgInstrs::fs_vReadStringRef(CProgExecContext &ro_Context, sstring *&rpo_Value)
{
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandLocal:
    case 14:
        rpo_Value = *(sstring **)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - ro_Context.f_iGetOperand()];
        if (!rpo_Value)
        {
            sstring oText("Read NULL local string variable");

            fs_vWarning(ro_Context, oText);
        }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandProgGlobal:
    case 8:
        rpo_Value = **(sstring ***)&ro_Context.m_p_ucGlobals[ro_Context.f_iGetOperand()];
        if (!rpo_Value)
        {
            sstring oText("Read NULL prog global string variable");

            fs_vWarning(ro_Context, oText);
        }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    case eOperandParam:
    {
        sstring **ppo_Value = *(sstring ***)&ro_Context.m_p_ucParams[ro_Context.f_iGetOperand()];

        rpo_Value = *ppo_Value;
        ro_Context.m_uiCodePos += 6;
    }
        return;
    default:
    {
        sstring oText("read illegal string reference");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        rpo_Value = 0;
    }
        return;
    }
}

/* 0x004922D0 */
void usnd::CBaseProgInstrs::fs_vReadEnum(CProgExecContext &ro_Context, unsigned short &ruw_Value)
{
    int iOffset;
    bool bOk;
    unsigned short *p_uwValue;
    unsigned short uwOperand = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];

    switch (uwOperand)
    {
    case eOperandEnum:
    {
        iOffset = ro_Context.m_uiCodePos + 2;
        p_uwValue = (unsigned short *)&ro_Context.m_p_ucCode[iOffset];
        ruw_Value = *p_uwValue;
        ro_Context.m_uiCodePos += 4;
        return;
    }
    case eOperandLocal:
    case 14:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_uwValue = (unsigned short *)&ro_Context.m_p_ucStack[ro_Context.m_uiStackPos - iOffset];
        ruw_Value = *p_uwValue;
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case eOperandProgGlobal:
    case 8:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_uwValue = (unsigned short *)&ro_Context.m_p_ucGlobals[iOffset];
        ruw_Value = *p_uwValue;
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case eOperandParam:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        p_uwValue = (unsigned short *)&ro_Context.m_p_ucParams[iOffset];
        ruw_Value = *p_uwValue;
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    case eOperandOutParam:
    case 18:
    {
        iOffset = *(int *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos + 2];
        bOk = false;

        switch (((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
        {
            unsigned short uwValue = *(unsigned short *)((tdstOutParam *)&ro_Context.m_p_ucParams[iOffset])->m_pvValue;

            ruw_Value = uwValue;
            bOk = true;
            break;
        }
        }
        if (!bOk)
        {
            sstring oText("illegal formal out enum parameter");

            fs_vWarning(ro_Context, oText);
            ruw_Value = 0;
        }
        ro_Context.fn_vUnknownInlinedNextOperand();
        return;
    }
    default:
    {
        sstring oText("read illegal enum parameter");

        fs_vError(ro_Context, oText);
        ro_Context.m_uiCodePos += 6;
        ruw_Value = 0;
    }
        return;
    }
}
