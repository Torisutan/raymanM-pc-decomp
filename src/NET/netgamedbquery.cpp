#include "NET/netgamedb.hpp"
#include <stdarg.h>
#include <string.h>

CUnknown00562C40::CUnknown00562C40(const CUnknown00562C40 *po_Result)
{
    m_iUnknown10 = po_Result->m_iUnknown10;
    m_iUnknown4 = po_Result->m_iUnknown4;
    m_uiUnknown8 = po_Result->m_uiUnknown8;
    m_iUnknownC = po_Result->m_iUnknownC;
    m_poUnknown18 = new clDataList(po_Result->m_poUnknown18);
    m_poUnknown1C = new clDataList(po_Result->m_poUnknown1C);
}

CUnknown00562C40::~CUnknown00562C40()
{
    delete m_poUnknown18;
    delete m_poUnknown1C;
}

clData *CUnknown00562C40::FUN_00562D60(unsigned int uiIndex)
{
    return m_poUnknown1C->FUN_00558950(uiIndex);
}

int CUnknown00562C40::FUN_00562D70(clDataList *po_Data)
{
    delete m_poUnknown18;
    delete m_poUnknown1C;
    m_poUnknown18 = new clDataList;
    m_poUnknown1C = new clDataList;
    if (!po_Data->FUN_00558410(&m_iUnknown4, 0))
        return 0;
    if (!po_Data->FUN_00558410((int *)&m_uiUnknown8, 1))
        return 0;
    if (!po_Data->FUN_00558410(&m_iUnknownC, 2))
        return 0;
    if (!po_Data->FUN_00558410(&m_iUnknown10, 3))
        return 0;
    if (!po_Data->FUN_00558410(&m_iUnknown14, 4))
        return 0;
    if (!po_Data->FUN_00558140(m_poUnknown18, 5))
        return 0;
    if (!po_Data->FUN_00558140(m_poUnknown1C, 6))
        return 0;
    return 1;
}

CUnknown00562F80::CUnknown00562F80(void)
{
    m_szText = NULL;
    m_poValues = NULL;
    m_iUnknown8 = 0;
}

CUnknown00562F80::~CUnknown00562F80()
{
    if (m_szText)
        FUN_0049CB70(m_szText);
    delete m_poValues;
}

int CUnknown00562F80::FUN_00562FD0(const char *szText, ...)
{
    va_list pArgs;
    int     iSize = strlen(szText);
    int     iOldSize = 0;
    int     iNb;
    int     iPos;

    if (m_szText)
        iOldSize = strlen(m_szText);
    if (iSize == 0)
        return 0;
    if (m_szText)
    {
        char *szOld = (char *)FUN_0049CB30(iOldSize + 1);

        strcpy(szOld, m_szText);
        FUN_0049CB70(m_szText);
        m_szText = (char *)FUN_0049CB30(iSize + iOldSize + 1);
        strcpy(m_szText, szOld);
        FUN_0049CB70(szOld);
    }
    else
        m_szText = (char *)FUN_0049CB30(iSize + iOldSize + 1);
    if (iOldSize == 0)
        m_szText[0] = 0;
    strncat(m_szText, szText, iSize + 1);
    for (iPos = 0, iNb = 0; iPos < iSize; iPos++)
    {
        if (szText[iPos] == '?')
            iNb++;
    }
    va_start(pArgs, szText);
    for (; iNb > 0; iNb--)
    {
        void *p_vData = va_arg(pArgs, void *);
        int   iUnknown1 = va_arg(pArgs, int);
        int   iUnknown2 = va_arg(pArgs, int);
        int   iLength = va_arg(pArgs, int);
        int   iMax = va_arg(pArgs, int);

        if (m_poValues == NULL)
            m_poValues = new clDataList;
        m_poValues->FUN_00557F70(iUnknown1);
        m_poValues->FUN_00557F70(iUnknown2);
        m_poValues->FUN_00557F70(iLength);
        m_poValues->FUN_00557F70(iMax);
        m_poValues->FUN_00557DB0(p_vData, iLength);
    }
    va_end(pArgs);
    return 1;
}

clDataList *CUnknown00562F80::FUN_005631B0(void)
{
    if (m_szText == NULL)
        return NULL;

    int         iSize = strlen(m_szText);
    clDataList *po_List = new clDataList;

    po_List->FUN_00557F70(iSize);
    po_List->FUN_00557F70(m_iUnknown8);
    po_List->FUN_00557DB0(m_szText, iSize);
    if (m_poValues)
        po_List->FUN_00557E90(m_poValues);
    return po_List;
}
