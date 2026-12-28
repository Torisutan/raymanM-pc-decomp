#include "SND/sndproginstrs.hpp"

using namespace usnd;

usnd::CObjPtr::CObjPtr(CProgExecContext &ro_Context) : CUnknownPtr(ro_Context), m_ppoValue(0)
{
}

bool usnd::CObjPtr::f_bWriteAccess(void)
{
    int  iOffset;
    bool bResult;

    switch (*(unsigned short *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos])
    {
        case eOperandLocal:
            m_ppoValue = (CResObj **)(m_roContext.m_p_ucStack - *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2] + m_roContext.m_uiStackPos);
            m_bIsObjVar = false;
            m_roContext.m_uiCodePos += 6;
            bResult = true;
            break;
        case eOperandProgGlobal:
            m_ppoValue = (CResObj **)&m_roContext.m_p_ucGlobals[*(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2]];
            m_bIsObjVar = false;
            m_roContext.m_uiCodePos += 6;
            bResult = true;
            break;
        case eOperandOutParam:
            iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];
            m_roContext.m_uiCodePos += 6;
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_ppoValue = (CResObj **)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    m_bIsObjVar = false;
                    bResult = m_ppoValue != 0;
                    if (!bResult)
                    {
                        m_ppoValue = 0;
                        m_bIsObjVar = false;
                    }
                    break;
                case 2:
                    m_poVar = (CVar *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_pvValue;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == 3)
                    {
                        m_bIsObjVar = true;
                        bResult = true;
                        break;
                    }
                    m_ppoValue = 0;
                    m_bIsObjVar = false;
                    bResult = false;
                    break;
                default:
                    m_ppoValue = 0;
                    m_bIsObjVar = false;
                    bResult = false;
                    break;
            }
            break;
        case 9:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess4C;
            int         iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                m_bIsObjVar = false;
                bResult = false;
                break;
            }
            m_bIsObjVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = poAccess->fv_poGetVar(czName);
            if (!m_poVar)
            {
                m_ppoValue = 0;
                m_bIsObjVar = false;
                bResult = false;
                break;
            }
            if (m_poVar->m_poType->f_eGetType() != 3)
            {
                m_ppoValue = 0;
                m_bIsObjVar = false;
                bResult = false;
                break;
            }
            bResult = true;
            break;
        }
        case 11:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess50;
            int         iOffset = *(int *)&m_roContext.m_p_ucCode[m_roContext.m_uiCodePos + 2];

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                m_bIsObjVar = false;
                bResult = false;
                break;
            }

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = poAccess->fv_poGetVar(czName);
            if (!m_poVar)
            {
                m_ppoValue = 0;
                m_bIsObjVar = false;
                bResult = false;
                break;
            }
            if (m_poVar->m_poType->f_eGetType() != 3)
            {
                m_ppoValue = 0;
                m_bIsObjVar = false;
                bResult = false;
                break;
            }
            m_bIsObjVar = true;
            bResult = true;
            break;
        }
        default:
            m_ppoValue = 0;
            m_bIsObjVar = false;
            bResult = false;
            break;
    }
    return bResult;
}

void usnd::CObjPtr::f_vWrite(CResObj *poValue)
{
    if (m_bIsObjVar)
    {
        if (m_poVar)
        {
            if (m_roContext.m_poContext)
            {
                if (poValue)
                    m_roContext.m_poContext->fv_vAddRunningObjRef(*poValue);
                if (((CObjectVar *)m_poVar)->f_poGetValue())
                    m_roContext.m_poContext->fv_vReleaseRunningObjRef(*((CObjectVar *)m_poVar)->f_poGetValue());
            }
            ((CObjectVar *)m_poVar)->f_vSetValue(poValue);
        }
    }
    else if (m_ppoValue)
    {
        if (poValue)
            m_roContext.m_poContext->fv_vAddRunningObjRef(*poValue);
        if (*m_ppoValue)
            m_roContext.m_poContext->fv_vReleaseRunningObjRef(**m_ppoValue);
        *m_ppoValue = poValue;
    }
}
