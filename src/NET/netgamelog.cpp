#include "NET/netgamelog.hpp"

CUnknown0056EDA0::CUnknown0056EDA0(const char *szName, int iLevel, unsigned char ucMode)
{
    m_iTime = time(NULL);
    strcpy(m_a256_cName, szName ? szName : "");
    m_ucMode = ucMode;
    m_p_stFile = NULL;
    if (szName)
        FUN_0056FBF0();
    m_p_iTypes = NULL;
    if (iLevel < 0)
    {
        m_iLevel = -iLevel;
        m_bPrint = true;
    }
    else
    {
        m_iLevel = iLevel;
        m_bPrint = false;
    }
}

CUnknown0056EDA0::~CUnknown0056EDA0()
{
    if (m_p_stFile)
        fclose(m_p_stFile);
    if (m_p_iTypes)
        FUN_0049CB70(m_p_iTypes);
}

bool CUnknown0056EDA0::FUN_0056EEA0(int iLevel, const char *szUnknown1, const char *szUnknown2, const char *szUnknown3, clMessage *po_Message)
{
    short wType;
    _STL::stringstream oStream;
    char  a128_cDate[128];
    char  a128_cName[128];

    FUN_0056FC90();
    if (iLevel <= m_iLevel)
    {
        if (!FUN_0056FBB0(po_Message->m_ucType))
            return true;
        if (po_Message->m_ucType == 0xD1 && po_Message->m_ucUnknown8 == 0)
        {
            if (!((clGSMessage *)po_Message)->m_poData->FUN_00558520(&wType, 0))
            {
                clDataList oList;

                ((clGSMessage *)po_Message)->m_poData->FUN_00558140(&oList, 1);
                oList.FUN_00558520(&wType, 0);
            }
            if (!FUN_0056FBB0((unsigned short)wType))
                return true;
        }
        FUN_0056FB60(a128_cDate);
        if (strcmp(szUnknown1, ""))
            sprintf(a128_cName, "[%s]", szUnknown1);
        else
            sprintf(a128_cName, "[%s]", szUnknown2);
        oStream << a128_cDate << " [" << szUnknown3 << "] " << a128_cName << " ";
        po_Message->fv_vUnknown2(oStream);
        oStream << _STL::ends;
        if (m_p_stFile)
        {
            if (fprintf(m_p_stFile, "%s", oStream.str().c_str()) == 0)
                FUN_0056FBF0();
            else
                fflush(m_p_stFile);
        }
        if (m_bPrint)
            printf("%s", oStream.str().c_str());
        return true;
    }
    return false;
}

bool CUnknown0056EDA0::FUN_0056F230(int iLevel, const char *szUnknown1, const char *szUnknown2, const char *szUnknown3, unsigned char ucType, unsigned char ucUnknownC, unsigned char ucUnknownD, clDataList *po_Data)
{
    _STL::stringstream oStream;
    char  a128_cDate[128];
    char  a128_cName[128];
    char  a128_cOther[128];
    clGSMessage *po_Message;

    FUN_0056FC90();
    if (iLevel <= m_iLevel)
    {
        if (!FUN_0056FBB0(ucType))
            return true;
        if (ucType == 0xD1)
        {
            short wType;

            if (!po_Data->FUN_00558520(&wType, 0))
            {
                clDataList oList;

                po_Data->FUN_00558140(&oList, 1);
                oList.FUN_00558520(&wType, 0);
            }
            if (!FUN_0056FBB0((unsigned short)wType))
                return true;
        }
        FUN_0056FB60(a128_cDate);
        if (strcmp(szUnknown1, ""))
            sprintf(a128_cName, "[%s]", szUnknown1);
        else
            sprintf(a128_cName, "[%s]", szUnknown2);
        if (strcmp(szUnknown3, "SEND"))
        {
            switch (ucUnknownC)
            {
            case 1: strcpy(a128_cOther, "ROUTER"); break;
            case 2: strcpy(a128_cOther, "ARENA"); break;
            case 3: strcpy(a128_cOther, "WAITMOD"); break;
            case 4: strcpy(a128_cOther, "PLAYER"); break;
            case 5: strcpy(a128_cOther, "ALLPLAYERS"); break;
            case 6: strcpy(a128_cOther, "DATABASE"); break;
            case 7: strcpy(a128_cOther, "PLAYERLIST"); break;
            case 9: strcpy(a128_cOther, "GAME"); break;
            case 10: strcpy(a128_cOther, "ADMIN"); break;
            }
        }
        else if (strcmp(szUnknown3, "RCV"))
        {
            switch (ucUnknownD)
            {
            case 1: strcpy(a128_cOther, "ROUTER"); break;
            case 2: strcpy(a128_cOther, "ARENA"); break;
            case 11: strcpy(a128_cOther, "PROXY"); break;
            case 8: strcpy(a128_cOther, "CLIENT"); break;
            case 3: strcpy(a128_cOther, "WAITMOD"); break;
            case 4: strcpy(a128_cOther, "PLAYER"); break;
            case 5: strcpy(a128_cOther, "ALLPLAYERS"); break;
            case 6: strcpy(a128_cOther, "DATABASE"); break;
            case 7: strcpy(a128_cOther, "PLAYERLIST"); break;
            case 9: strcpy(a128_cOther, "GAME"); break;
            case 10: strcpy(a128_cOther, "ADMIN"); break;
            }
        }
        oStream << a128_cDate << " " << "[" << szUnknown3 << "] [" << a128_cOther << "] " << a128_cName << " ";
        po_Message = new clGSMessage(ucType, 0, ucUnknownC, ucUnknownD, po_Data);
        po_Message->fv_vUnknown2(oStream);
        delete po_Message;
        oStream << _STL::ends;
        if (m_p_stFile)
        {
            if (fprintf(m_p_stFile, "%s", oStream.str().c_str()) == 0)
                FUN_0056FBF0();
            else
                fflush(m_p_stFile);
        }
        if (m_bPrint)
            printf("%s", oStream.str().c_str());
        return true;
    }
    else
        return false;
}

bool CUnknown0056EDA0::FUN_0056F8F0(int iLevel, const char *szUnknown1, const char *szUnknown2, const char *szUnknown3, const char *szText)
{
    _STL::stringstream oStream;
    char        a128_cDate[128];
    const char *szName;

    FUN_0056FC90();
    if (iLevel <= m_iLevel)
    {
        FUN_0056FB60(a128_cDate);
        szName = strcmp(szUnknown1, "") ? szUnknown1 : szUnknown2;
        oStream << a128_cDate << " " << "[" << szUnknown3 << "] [" << szName << "] [" << szText << "]\n" << _STL::ends;
        if (m_p_stFile)
        {
            if (fprintf(m_p_stFile, "%s", oStream.str().c_str()) == 0)
                FUN_0056FBF0();
            else
                fflush(m_p_stFile);
        }
        if (m_bPrint)
            printf("%s", oStream.str().c_str());
        return true;
    }
    else
        return false;
}

void CUnknown0056EDA0::FUN_0056FB60(char *szDate)
{
    time_t     tTime;
    struct tm *p_stTime;

    tTime = time(NULL);
    p_stTime = gmtime(&tTime);
    sprintf(szDate, "[%.2d/%.2d/%.2d, %.2d:%.2d:%.2d]", p_stTime->tm_mday, p_stTime->tm_mon + 1, p_stTime->tm_year + 1900, p_stTime->tm_hour, p_stTime->tm_min, p_stTime->tm_sec);
}

bool CUnknown0056EDA0::FUN_0056FBB0(int iType)
{
    int i;

    if (m_p_iTypes)
    {
        for (i = 0; i < C_iMaxTypes && m_p_iTypes[i]; i++)
        {
            if (m_p_iTypes[i] == iType)
                return true;
        }
        return false;
    }
    return true;
}

void CUnknown0056EDA0::FUN_0056FBF0(void)
{
    if (m_p_stFile)
        fclose(m_p_stFile);
    if (strcmp(m_a256_cName, ""))
    {
        switch (m_ucMode)
        {
        case 0:
            m_p_stFile = fopen(m_a256_cName, "a");
            break;
        case 1:
            m_p_stFile = fopen(m_a256_cName, "w");
            break;
        }
    }
}

void CUnknown0056EDA0::FUN_0056FC90(void)
{
    char a256_cOldName[256];

    if (time(NULL) - m_iTime > 86400)
    {
        if (strcmp(m_a256_cName, ""))
        {
            if (m_p_stFile)
                fclose(m_p_stFile);
            m_p_stFile = NULL;
            sprintf(a256_cOldName, "%s.old", m_a256_cName);
            rename(m_a256_cName, a256_cOldName);
            FUN_0056FBF0();
        }
        m_iTime = time(NULL);
    }
}

void CUnknown0056EDA0::FUN_0056FD50(const char *szText)
{
}
