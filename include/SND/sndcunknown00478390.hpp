#ifndef SND_SNDCUNKNOWN00478390_HPP
#define SND_SNDCUNKNOWN00478390_HPP

#include <windows.h>
#include "SND/smap.hpp"
#include "SND/sstring.hpp"
#include "SND/sndcflowcontext.hpp"

namespace usnd
{

struct CUnknown00477EA0Base
{
    CUnknown00477EA0Base(const char *szFile) : m_oName(szFile) {}
    sstring m_oName;
};

struct CUnknown00477EA0 : public CUnknown00477EA0Base
{
    SND_M_UsndNewDelete
    CUnknown00477EA0(const char *szFile) : CUnknown00477EA0Base(szFile), m_hFile(INVALID_HANDLE_VALUE)
    {
        if (m_oName.size() != 0)
            m_hFile = CreateFile(m_oName.c_str(), GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_ARCHIVE, NULL);
    }
    ~CUnknown00477EA0()
    {
        if (m_hFile != INVALID_HANDLE_VALUE)
            CloseHandle(m_hFile);
    }
    static bool FUN_00477EA0(CUnknown00477EA0 *poFile, const char *szFormat, ...);
    HANDLE  m_hFile;
    int     m_iUnknown10;
};

struct CUnknown00478390 : public smap<sstring, CUnknown00477EA0 *, less<sstring> >
{
    ~CUnknown00478390();
    static sstring FUN_00477FE0(const char *szPath, const char *szName, const char *szExtension);
    static sstring FUN_004781A0(const char *szPath);
    CUnknown00477EA0 *FUN_00478530(const char *szPath, const char *szName, const char *szExtension);
    CUnknown00477EA0 *FUN_004786F0(const char *szPath, const char *szName, const char *szExtension);
};
}

#endif
