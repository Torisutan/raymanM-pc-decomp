#undef _DLL
#include <stdio.h>
#include <string.h>
#include "SND/sndcunknown00478390.hpp"

using namespace usnd;

bool usnd::CUnknown00477EA0::FUN_00477EA0(CUnknown00477EA0 *poFile, const char *szFormat, ...)
{
    bool bResult = false;

    if (szFormat && poFile->m_hFile != INVALID_HANDLE_VALUE && (int)strlen(szFormat) > 0)
    {
        char         szText[1024];
        char         szPart[1024];
        int          iLength = 0;
        int         *piArgument = (int *)&szFormat;
        const char  *szCurrent = szFormat;

        while (true)
        {
            const char *szNext = strchr(szCurrent + 1, '%');

            if (!szNext)
                szNext = szCurrent + strlen(szCurrent);
            if (*szCurrent == '%')
            {
                const char *szSpace = strchr(szCurrent + 1, ' ');

                if (szSpace && szSpace < szNext)
                    szNext = szSpace;
            }

            int iCount = szNext - szCurrent;

            if (iCount <= 0)
                break;
            if (*szCurrent != '%')
            {
                memcpy(szText + iLength, szCurrent, iCount);
                iLength += iCount;
            }
            else
            {
                memcpy(szPart, szCurrent, iCount);
                szPart[iCount] = 0;
                iLength += sprintf(szText + iLength, szPart, *++piArgument);
            }
            szCurrent = szNext;
        }

        bResult = WriteFile(poFile->m_hFile, szText, iLength, (DWORD *)&piArgument, NULL) != 0;
    }
    return bResult;
}

CUnknown0047E990 usnd::CUnknown00478390::FUN_00477FE0(const char *szPath, const char *szName, const char *szExtension)
{
    sstring o_Name("");

    if (szName)
    {
        o_Name = szName;
        if (szExtension && !strrchr(szName, '.'))
            o_Name.push_back('.');
        o_Name += szExtension;
    }
    else if (szPath)
    {
        const char *szPoint = strrchr(szPath, '.');
        const char *szSlash = strrchr(szPath, '\\');

        if (szPoint && szSlash)
            o_Name += szSlash + 1;
    }
    return o_Name;
}

sstring usnd::CUnknown00478390::FUN_004781A0(const char *szPath)
{
    sstring o_Name("");

    if (szPath)
    {
        const char *szPoint = strrchr(szPath, '.');
        const char *szSlash = strrchr(szPath, '\\');
        const char *szEnd = strrchr(szPath, 0);

        if (szSlash == szEnd)
            o_Name = szPath;
        else if (!szPoint)
        {
            o_Name = szPath;
            o_Name += '\\';
        }
        else
            o_Name.append(szPath, 0, szSlash - szPath + 1);
    }
    return o_Name;
}

usnd::CUnknown00478390::~CUnknown00478390()
{
    for (iterator it = begin(); it != end(); it++)
        delete (*it).second;
}

CUnknown00477EA0 *usnd::CUnknown00478390::FUN_00478530(const char *szPath, const char *szName, const char *szExtension)
{
    CUnknown0047E990  o_Name(FUN_00477FE0(szPath, szName, szExtension));
    sstring           o_Path(FUN_004781A0(szPath));
    CUnknown00477EA0 *poFile = NULL;
    iterator          o_It;

    if (!o_Name.m_oText.empty() && !o_Path.empty())
    {
        o_It = find(o_Name.m_oText);

        if (o_It != end())
            poFile = (*o_It).second;
        else
        {
            poFile = new CUnknown00477EA0((o_Path + o_Name.m_oText).c_str());
            insert(V(o_Name.m_oText, poFile));
        }
    }
    return poFile;
}

CUnknown00477EA0 *usnd::CUnknown00478390::FUN_004786F0(const char *szPath, const char *szName, const char *szExtension)
{
    CUnknown0047E990  o_Name(FUN_00477FE0(szPath, szName, szExtension));
    sstring           o_Path(FUN_004781A0(szPath));
    CUnknown00477EA0 *poFile = NULL;

    if (!o_Name.m_oText.empty() && !o_Path.empty())
    {
        iterator o_It = find(o_Name.m_oText);

        if (o_It != end())
            poFile = (*o_It).second;
    }
    return poFile;
}
