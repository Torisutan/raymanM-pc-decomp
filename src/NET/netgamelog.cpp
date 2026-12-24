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
    p_stTime = localtime(&tTime);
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
