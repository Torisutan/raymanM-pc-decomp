#include "NET/netgamedb.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

clField::clField(const char *szName, int iType, const void *p_vData, int iSize)
{
    strcpy(m_a32_cName, szName);
    m_iType = iType;
    m_p_cData = (char *)FUN_0049CB30(iSize);
    memcpy(m_p_cData, p_vData, iSize);
    m_iSize = iSize;
}

clField::~clField()
{
    if (m_p_cData)
        FUN_0049CB70(m_p_cData);
}

void clField::FUN_00564380(const void *p_vData)
{
    if (p_vData)
    {
        printf("----------> Size = %d\n", m_iSize);
        memset(m_p_cData, 0, m_iSize);
        memcpy(m_p_cData, p_vData, m_iSize);
    }
}

void clField::FUN_005643D0(const void *p_vData, int iSize)
{
    if (p_vData)
    {
        if (iSize > m_iSize)
            iSize = m_iSize;
        memset(m_p_cData, 0, m_iSize);
        memcpy(m_p_cData, p_vData, iSize);
    }
}

clFieldList::clFieldList(const char *szSetProc, const char *szGetProc)
{
    strcpy(m_a30_cSetProc, szSetProc);
    strcpy(m_a30_cGetProc, szGetProc);
}

void clFieldList::FUN_00564560(const char *szName, int iType, const char *szValue, int iSize)
{
    clField *po_Field;

    switch (iType)
    {
    case 1:
    {
        long lValue = atol(szValue);

        po_Field = new clField(szName, iType, &lValue, sizeof(lValue));
        push_back(po_Field);
        break;
    }
    case 2:
    {
        float fValue = atof(szValue);

        po_Field = new clField(szName, iType, &fValue, sizeof(fValue));
        push_back(po_Field);
        break;
    }
    case 3:
        po_Field = new clField(szName, iType, szValue, iSize);
        push_back(po_Field);
        break;
    case 4:
    {
        char *p_cBytes = FUN_00564990((char *)szValue);

        po_Field = new clField(szName, iType, p_cBytes, iSize);
        push_back(po_Field);
        FUN_0049CB70(p_cBytes);
        break;
    }
    }
}

void clFieldList::FUN_005646D0(clDataList *po_Data, char *szName)
{
    clDataBin oData;
    char      szText[32];
    int       iPos = 1;

    po_Data->FUN_00558830(szName, 0, 16);
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        switch ((*oIt)->m_iType)
        {
        case 1:
        {
            long lValue;

            po_Data->FUN_00558830(szText, iPos, sizeof(szText));
            lValue = atol(szText);
            (*oIt)->FUN_00564380(&lValue);
            break;
        }
        case 2:
        {
            float fValue;

            po_Data->FUN_00558830(szText, iPos, sizeof(szText));
            fValue = atof(szText);
            (*oIt)->FUN_00564380(&fValue);
            break;
        }
        case 3:
        {
            po_Data->FUN_005580B0(&oData, iPos);

            char *p_cBytes = (char *)FUN_0049CB30(oData.size());

            _STL::copy(oData.begin(), oData.end(), p_cBytes);
            (*oIt)->FUN_005643D0(p_cBytes, oData.size());
            FUN_0049CB70(p_cBytes);
            break;
        }
        case 4:
        {
            po_Data->FUN_005580B0(&oData, iPos);

            char *p_cBytes = (char *)FUN_0049CB30(oData.size());

            _STL::copy(oData.begin(), oData.end(), p_cBytes);
            (*oIt)->FUN_00564380(p_cBytes);
            FUN_0049CB70(p_cBytes);
            break;
        }
        }
        iPos++;
    }
}

char *clFieldList::FUN_005648D0(int *p_iSize)
{
    int      iSize = 0;
    iterator oIt;

    for (oIt = begin(); oIt != end(); ++oIt)
        iSize += (*oIt)->m_iSize;

    char *p_cData = (char *)FUN_0049CB30(iSize);

    iSize = 0;
    for (oIt = begin(); oIt != end(); ++oIt)
    {
        memcpy(p_cData + iSize, (*oIt)->m_p_cData, (*oIt)->m_iSize);
        iSize += (*oIt)->m_iSize;
    }
    *p_iSize = iSize;
    return p_cData;
}

bool clFieldList::FUN_00564950(const char *p_cData)
{
    int iPos = 0;

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        (*oIt)->FUN_00564380(p_cData + iPos);
        iPos += (*oIt)->m_iSize;
    }
    return true;
}

char *clFieldList::FUN_00564990(char *szBytes)
{
    char *szCopy = (char *)FUN_0049CB30(strlen(szBytes) + 1);
    int   iNb;

    strcpy(szCopy, szBytes);
    iNb = 0;
    strtok(szBytes, "-");
    do
        iNb++;
    while (strtok(NULL, "-"));

    char *p_cPos = (char *)FUN_0049CB30(iNb);
    char *p_cBytes = p_cPos;

    strcpy(szBytes, szCopy);

    char *szPart = strtok(szBytes, "-");

    do
    {
        *p_cPos++ = atoi(szPart);
        szPart = strtok(NULL, "-");
    } while (szPart);
    strcpy(szBytes, szCopy);
    FUN_0049CB70(szCopy);
    return p_cBytes;
}
