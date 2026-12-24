#include "NET/netgameconfig.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

clSection::clSection(const char *szName, int iId)
{
    strcpy(m_a128_cName, szName);
    m_iId = iId;
    m_iNbElements = 0;
}

void clSection::FUN_00572F60(const char *szKey, const char *szDefault, char *p_cValue, int iSize)
{
    iterator oIt = find(szKey);

    if (oIt != end())
        strncpy(p_cValue, (*oIt).second->m_oValue.c_str(), iSize);
    else
        strncpy(p_cValue, szDefault, iSize);
    p_cValue[iSize] = 0;
}

int clSection::FUN_00573040(const char *szKey, int iDefault)
{
    iterator oIt = find(szKey);

    if (oIt != end() && (*oIt).second->m_oValue.size() != 0)
        return atoi((*oIt).second->m_oValue.c_str());
    return iDefault;
}

void clSection::FUN_00573110(const char *szKey, const char *szValue)
{
    iterator oIt = find(szKey);

    if (oIt == end())
    {
        clElement *po_Element = new clElement(szValue, m_iNbElements);

        m_iNbElements++;
        (*this)[szKey] = po_Element;
    }
    else
        (*oIt).second->m_oValue = szValue;
}

clConfigFile::clConfigFile(const char *szFile)
{
    FILE *p_stFile;
    char  a128_cName[128];
    char  a128_cSection[128];
    char  a128_cKey[128];
    char  a1024_cLine[1024];

    m_iNbSections = 0;
    if (szFile != NULL)
    {
        p_stFile = fopen(szFile, "r");
        if (p_stFile != NULL)
        {
            strcpy(a128_cSection, "");
            while (fgets(a1024_cLine, 1024, p_stFile))
            {
                if (FUN_005739A0(a1024_cLine, a128_cName))
                {
                    clSection *po_Section = new clSection(a128_cName, m_iNbSections);

                    m_iNbSections++;
                    (*this)[a128_cName] = po_Section;
                    strcpy(a128_cSection, a128_cName);
                }
                else if (FUN_00573A60(a1024_cLine, a128_cKey, a128_cName))
                {
                    if (strcmp(a128_cSection, "") != 0)
                        FUN_005737B0(a128_cSection, a128_cKey, a128_cName);
                }
            }
            fclose(p_stFile);
        }
    }
}

void clConfigFile::FUN_005735E0(const char *szSection, const char *szKey, const char *szDefault, char *p_cValue, int iSize)
{
    iterator oIt = find(szSection);

    if (oIt != end())
        (*oIt).second->FUN_00572F60(szKey, szDefault, p_cValue, iSize - 1);
    else
        strncpy(p_cValue, szDefault, iSize - 1);
}

int clConfigFile::FUN_005736E0(const char *szSection, const char *szKey, int iDefault)
{
    iterator oIt = find(szSection);

    if (oIt == end())
        return iDefault;
    return (*oIt).second->FUN_00573040(szKey, iDefault);
}

void clConfigFile::FUN_005737B0(const char *szSection, const char *szKey, const char *szValue)
{
    iterator oIt = find(szSection);

    if (oIt != end())
        (*oIt).second->FUN_00573110(szKey, szValue);
    else
    {
        clSection *po_Section = new clSection(szSection, m_iNbSections);

        m_iNbSections++;
        po_Section->FUN_00573110(szKey, szValue);
        (*this)[szSection] = po_Section;
    }
}

bool clConfigFile::FUN_005739A0(const char *szLine, char *p_cName)
{
    int  iName = 0;
    bool bOpen = false;
    bool bClose = false;
    int  i;

    for (i = 0; i < (int)strlen(szLine); i++)
    {
        switch (szLine[i])
        {
        case '[':
            if (!bClose && !bOpen)
                bOpen = true;
            else
                p_cName[iName++] = szLine[i];
            break;
        case ']':
            if (!bClose && bOpen)
                bClose = true;
            else
                p_cName[iName++] = szLine[i];
            break;
        default:
            p_cName[iName++] = szLine[i];
            break;
        }
        if (bOpen && bClose)
            break;
    }
    p_cName[iName] = 0;
    if (bOpen && bClose)
        return true;
    strcpy(p_cName, "");
    return false;
}

bool clConfigFile::FUN_00573A60(const char *szLine, char *p_cKey, char *p_cValue)
{
    int i = 0;
    int iSize = strlen(szLine);

    while (szLine[i] != '=' && i < iSize)
    {
        p_cKey[i] = szLine[i];
        i++;
    }
    p_cKey[i] = 0;
    if (szLine[i] != '=')
    {
        strcpy(p_cKey, "");
        strcpy(p_cValue, "");
        return false;
    }
    strncpy(p_cValue, &szLine[i + 1], strlen(szLine) - strlen(p_cKey));
    i = strlen(p_cValue) - 1;
    while (p_cValue[i] == '\r' || p_cValue[i] == '\n' || p_cValue[i] == ' ')
    {
        p_cValue[i] = 0;
        i--;
    }
    return true;
}
