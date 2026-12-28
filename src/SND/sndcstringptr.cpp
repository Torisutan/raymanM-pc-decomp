#include "SND/sndproginstrs.hpp"

using namespace usnd;

usnd::CStringPtr::CStringPtr(CProgExecContext &ro_Context) : CUnknownPtr(ro_Context), m_ppoValue(0)
{
}

bool usnd::CStringPtr::f_bWriteAccess(void)
{
    int         iOffset;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_ppoValue = (sstring **)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandProgGlobal:
            m_ppoValue = (sstring **)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_ppoValue = (sstring **)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsVar = false;
                    return *m_ppoValue != 0;
                case 2:
                    m_poVar = (TTypedVar<sstring> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eString)
                    {
                        m_bIsVar = true;
                        return true;
                    }
                    return false;
            }
            return false;
        case 9:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess4C;
            int         iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                return false;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
            {
                m_poVar = 0;
                return false;
            }
            return true;
        }
        case 11:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess50;
            int         iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                return false;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
            {
                m_poVar = 0;
                return false;
            }
            return true;
        }
        default:
            m_ppoValue = 0;
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return false;
    }
}

bool usnd::CStringPtr::f_bReadWriteAccess(sstring &ro_Value)
{
    unsigned short uwOperand;

    switch (uwOperand = *(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
    case eOperandLocal:
    {
        int iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

        m_ppoValue = (sstring **)(m_roContext.m_p_ucStack - iOffset + m_roContext.m_uiStackPos);
        if (m_ppoValue)
        {
            if (*m_ppoValue)
                ro_Value = **m_ppoValue;
            else
                ro_Value = "";
        }
        else
            ro_Value = "";
        m_bIsVar = false;
        m_roContext.fn_vUnknownInlinedNextOperand();
        return true;
    }
    case eOperandProgGlobal:
    {
        int iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

        m_ppoValue = (sstring **)&m_roContext.m_p_ucGlobals[iOffset];
        if (m_ppoValue)
        {
            if (*m_ppoValue)
                ro_Value = **m_ppoValue;
            else
                ro_Value = "";
        }
        else
            ro_Value = "";
        m_bIsVar = false;
        m_roContext.fn_vUnknownInlinedNextOperand();
        return true;
    }
    case eOperandOutParam:
    {
        int iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

        switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
            m_ppoValue = (sstring **)&((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
            m_bIsVar = false;
            if (m_ppoValue)
                ro_Value = **m_ppoValue;
            else
                ro_Value = "";
            m_roContext.m_uiCodePos += 6;
            return *m_ppoValue != 0;
        case 2:
            m_poVar = (TTypedVar<sstring> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
            m_roContext.fn_vUnknownInlinedNextOperand();
            m_bIsVar = false;
            m_ppoValue = 0;
            if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eString)
            {
                m_bIsVar = true;
                return true;
            }
            return false;
        }
        return false;
    }
    case 9:
    {
        CVarAccess *poAccess = m_roContext.m_poVarAccess4C;
        int iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

        m_roContext.m_uiCodePos += 6;
        if (!poAccess)
        {
            m_ppoValue = 0;
            return false;
        }
        m_bIsVar = true;

        const char *czName = m_roContext.m_czStrings + iOffset;

        m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
        if (!m_poVar)
            return false;
        if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
        {
            m_poVar = 0;
            return false;
        }
        if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
        {
            m_poVar = 0;
            return false;
        }
        ro_Value = m_poVar->f_oGetValue();
        return true;
    }
    case 11:
    {
        CVarAccess *poAccess = m_roContext.m_poVarAccess50;
        int iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

        m_roContext.m_uiCodePos += 6;
        if (!poAccess)
        {
            m_ppoValue = 0;
            return false;
        }
        m_bIsVar = true;

        const char *czName = m_roContext.m_czStrings + iOffset;

        m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
        if (!m_poVar)
            return false;
        if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
        {
            m_poVar = 0;
            return false;
        }
        if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
        {
            m_poVar = 0;
            return false;
        }
        ro_Value = m_poVar->f_oGetValue();
        return true;
    }
    default:
        m_ppoValue = 0;
        m_bIsVar = false;
        m_roContext.m_uiCodePos += 6;
        ro_Value = "";
        return false;
    }
}

void usnd::CStringPtr::f_vWrite(const sstring &ro_Value)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(ro_Value);
    }
    else if (m_ppoValue && *m_ppoValue)
        **m_ppoValue = ro_Value;
}
