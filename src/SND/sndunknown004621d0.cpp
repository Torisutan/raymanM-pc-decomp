#undef _DLL
#include "SND/sndcunknown0046db60.hpp"
#include "SND/SND.h"
#include "SND/sndfile.h"

using namespace usnd;

static CUnknown0046DB60 gs_oDirectories;

extern "C" SndBool SND_CALL SND_fn_bAddDataDirectory(const char *czDir)
{
    SndBool bResult = 0;

    if (gs_oDirectories.FUN_004622D0(czDir))
        bResult = 1;
    return bResult;
}

extern "C" SndBool SND_CALL SND_fn_bRemoveDataDirectory(const char *czDir)
{
    SndBool bResult = 0;

    if (gs_oDirectories.FUN_004623F0(czDir))
        bResult = 1;
    return bResult;
}

extern "C" SndBool SND_CALL SND_fn_bResolveFileName(const char *szName, char *szPath)
{
    SndBool bResult = 0;

    if (gs_oDirectories.FUN_00462510(szPath, szName))
        bResult = 1;
    return bResult;
}

extern "C" SndBool SND_CALL SND_fn_vResolveFileName(char *RelativeName, char *AbsoluteName)
{
    return SND_fn_bResolveFileName(RelativeName, AbsoluteName);
}

extern "C" void SND_CALL SND_fn_vPurgeDataDirectory(void)
{
    char szDirectory[0x100];

    gs_oDirectories.FUN_0046E000();
    if (SND_fn_bGetCurrentDirectory(szDirectory, sizeof(szDirectory)))
        gs_oDirectories.FUN_004622D0(szDirectory);
}

extern "C" SndBool SND_CALL SND_fn_bGetOneDataDirectory(int id, char *czDir, int iMaxChar)
{
    return 0;
}

extern "C" int SND_CALL SND_fn_iGetNumberOfDataDirectory(void)
{
    return gs_oDirectories.m_oDirectories.size();
}

extern "C" int SND_CALL SND_fn_iGetIdDataDirectory(const char *szDir)
{
    return -1;
}

extern "C" SndBool SND_CALL SND_fn_bIsDataDirectory(const char *szDir)
{
    SndBool bResult = 0;

    if (gs_oDirectories.FUN_004628C0(szDir))
        bResult = 1;
    return bResult;
}

extern "C" SndBool SND_CALL SND_fn_bSetCurrentDirectory(char *czDir)
{
    return 0;
}

extern "C" void SND_CALL SND_fn_vSetSoftDirectory(char *czDir)
{
}

extern "C" char * SND_CALL SND_fn_szGetSoftDirectory(void)
{
    return 0;
}

extern "C" tdhSndFile SND_CALL SND_fn_hOpenFileReadSnd(char *czFileName)
{
    return 0;
}

extern "C" unsigned long SND_CALL SND_fn_dwReadFileSnd(tdhSndFile hSndFile, unsigned long dwNbBytes, void *ptr)
{
    return 0;
}

extern "C" unsigned long SND_CALL SND_fn_dwSeekFileSnd(tdhSndFile hSndFile, unsigned long dwOffset, unsigned long dwOrigin)
{
    return 0;
}

extern "C" void SND_CALL SND_fn_vCloseFileSnd(tdhSndFile hSndFile)
{
}

extern "C" unsigned long SND_CALL SND_fn_dwFileSndLength(tdhSndFile hSndFile)
{
    return 0;
}

extern "C" unsigned long SND_CALL SND_fn_dwWriteFileSnd(tdhSndFile hSndFile, unsigned long dwNbBytes, void *ptr)
{
    return 0;
}
