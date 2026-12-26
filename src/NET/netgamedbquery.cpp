#include "NET/netgamedb.hpp"
#include "NET/netgamehostlists.hpp"
#include "NET/netgamelog.hpp"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <iostream>

extern CUnknown0056EDA0 *g_poUnknown0076621C;

clExpectedPlayer::clExpectedPlayer(const char *szName)
{
    strcpy(m_a16_cName, szName);
    m_iUnknown14 = 0;
}

bool clExpectedPlayers::FUN_00562BE0(const char *szName)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (strcmp((*oIt)->m_a16_cName, szName) == 0)
            return true;
    }
    return false;
}

CUnknown00562C40::CUnknown00562C40(void)
{
    m_iUnknown10 = 0;
    m_iUnknown4 = 0;
    m_uiUnknown8 = 0;
    m_iUnknownC = 0;
    m_poUnknown18 = NULL;
    m_poUnknown1C = NULL;
}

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

void CUnknown00562F80::FUN_00563270(int iId)
{
    char    a16_cDigits[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f' };
    tString oText;
    char    a20_cId[20];

    sprintf(a20_cId, "%d : ", iId);
    oText = tString(a20_cId) + tString(m_szText) + " - Params = ";
    if (m_poValues == NULL)
        oText += "NONE";
    else
    {
        int iType = 0;
        int iSize = 0;
        int iNb = m_poValues->fv_iGetNbElements() / 5U;

        for (int iValue = 0; iValue < iNb; iValue++)
        {
            m_poValues->FUN_00558410(&iSize, iValue * 5 + 2);
            m_poValues->FUN_00558410(&iType, iValue * 5);

            unsigned char *p_ucData = (unsigned char *)FUN_0049CB30(iSize + 1);
            char          *szValue;

            memset(p_ucData, 0, iSize + 1);
            m_poValues->FUN_00558740(p_ucData, iSize, iValue * 5 + 4);
            switch (iType)
            {
            case 4:
                szValue = (char *)FUN_0049CB30(11);
                sprintf(szValue, "%d", *(int *)p_ucData);
                break;
            case 7:
                szValue = (char *)FUN_0049CB30(65);
                sprintf(szValue, "%f", *(float *)p_ucData);
                break;
            case -2:
            {
                int iByte;

                szValue = (char *)FUN_0049CB30(iSize * 2 + 3);
                strcpy(szValue, "0x");
                szValue[2] = a16_cDigits[p_ucData[0] >> 4];
                szValue[3] = a16_cDigits[p_ucData[0] % 16];
                for (iByte = 1; iByte < iSize; iByte++)
                {
                    szValue[iByte * 2 + 2] = a16_cDigits[p_ucData[iByte] >> 4];
                    szValue[iByte * 2 + 3] = a16_cDigits[p_ucData[iByte] % 16];
                }
                szValue[iByte * 2 + 2] = 0;
                break;
            }
            default:
                szValue = (char *)FUN_0049CB30(iSize + 1);
                memset(szValue, 0, iSize + 1);
                memcpy(szValue, p_ucData, iSize);
                break;
            }
            oText += " [" + tString(szValue) + "] ";
            FUN_0049CB70(szValue);
            FUN_0049CB70(p_ucData);
        }
    }
    g_poUnknown0076621C->FUN_0056F8F0(0, "printQuery()", "PLAYER", "DEBUG", oText.c_str());
}
