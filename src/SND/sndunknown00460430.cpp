#undef _DLL
#include <stdio.h>
#include <string.h>
#include "SND/sndcunknown0046bf00.hpp"
#include "SND/sndcunknown0046bc90.hpp"

using namespace usnd;

struct CUnknown004609B0
{
    bool operator()(const CUUID &ro_Left, const CUUID &ro_Right) const
    {
        if (ro_Left.fn_uiUnknownInlinedGetLowWord() == ro_Right.fn_uiUnknownInlinedGetLowWord())
            return ro_Left.fn_uiUnknownInlinedGetHighWord() < ro_Right.fn_uiUnknownInlinedGetHighWord();
        else
            return ro_Left.fn_uiUnknownInlinedGetLowWord() < ro_Right.fn_uiUnknownInlinedGetLowWord();
    }
};

struct tdoIds : public sset<CUUID, CUnknown004609B0>
{
};

static CUnknown0046A600 &gs_roBanks = CUnknown0046A600::fs_roGetInst();
static CUnknown00468100 &gs_roSource = gs_roBanks.m_oUnknownC;
static CIdObjPtrMgr     &gs_roIdObjPtrMgr = CIdObjPtrMgr::fs_roGetInst();
static tdoIds            DAT_00626500;
static char              gs_szUnknown00626510[0x400];
static char              gs_szUnknown00626910[0x100];

extern "C" int __stdcall SND_fn_bResolveFileName(const char *szFileName, char *szPath);

extern "C" int __stdcall SND_fn_bInitDataLoadSnd(const char *szName)
{
    char szPath[0x400];

    strcpy(gs_szUnknown00626910, szName);
    sprintf(szPath, "%s.def", szName);
    if (SND_fn_bResolveFileName(szPath, gs_szUnknown00626510))
    {
        CUnknown0046BC90 o_File(gs_szUnknown00626510);

        *strrchr(gs_szUnknown00626510, '\\') = 0;

        sstring o_Line("");

        while (o_File.FUN_0046BDE0(o_Line) && SND_fn_bResolveFileName(o_Line.c_str(), szPath) && gs_roSource.fv_bUnknown4(szPath))
            ;
    }
    return 0;
}

inline unsigned char fn_ucUnknownHexDigit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    else if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    else if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    return 0;
}

unsigned int FUN_00460560(const sstring &ro_Text)
{
    const char   *szText = ro_Text.c_str();
    unsigned char c0 = fn_ucUnknownHexDigit(szText[0]);
    unsigned char c1 = fn_ucUnknownHexDigit(szText[1]);
    unsigned char c2 = fn_ucUnknownHexDigit(szText[2]);
    unsigned char c3 = fn_ucUnknownHexDigit(szText[3]);
    unsigned char c4 = fn_ucUnknownHexDigit(szText[4]);
    unsigned char c5 = fn_ucUnknownHexDigit(szText[5]);
    unsigned char c6 = fn_ucUnknownHexDigit(szText[6]);
    unsigned char c7 = fn_ucUnknownHexDigit(szText[7]);

    return ((((((((((((((unsigned int)c0 << 4) | c1) << 4) | c2) << 4) | c3) << 4) | c4) << 4) | c5) << 4) | c6) << 4) | c7;
}

extern "C" int __stdcall SND_fn_bLoadBank(const char *szName)
{
    char szFile[0x400];
    char szPath[0x400];

    sprintf(szFile, "%s.bnh", szName);
    if (SND_fn_bResolveFileName(szFile, szPath))
    {
        CUnknown0046BC90 o_File(szPath);
        sstring          o_Line("");

        while (true)
        {
            if (!o_File.FUN_0046BDE0(o_Line))
                break;

            const char *szLine = o_Line.c_str();
            sstring     o_Low(szLine + 21);
            sstring     o_High(szLine + 9);

            DAT_00626500.insert(CUUID(FUN_00460560(o_High), FUN_00460560(o_Low)));
        }
    }
    return 0;
}

extern "C" int __stdcall SND_fn_bUnloadBank(const char *szName)
{
    int bAnswer = 0;

    if (gs_roBanks.FUN_0046A800(szName))
        bAnswer = 1;
    gs_roSource.FUN_004694A0();
    gs_roSource.FUN_004695B0();
    return bAnswer;
}

extern "C" void __stdcall SND_fn_vFinishLoad(const char *szName)
{
    CUnknown0046BF00 *po_Bank = gs_roBanks.FUN_0046A6C0(szName);

    if (po_Bank)
    {
        for (tdoIds::iterator o_It = DAT_00626500.begin(); o_It != DAT_00626500.end(); o_It++)
            po_Bank->FUN_0046BF00(*o_It);
        DAT_00626500.clear();
        gs_roSource.FUN_004694A0();
        gs_roSource.FUN_004695B0();
    }
}

extern "C" const char *__stdcall SND_fn_czGetProjectTitle(void)
{
    return gs_szUnknown00626910;
}

extern "C" char *FUN_00460B20(void)
{
    return gs_szUnknown00626510;
}

extern "C" CIdObj *__stdcall SND_fn_pstGetBlockEventFromId(unsigned int uiId)
{
    return gs_roIdObjPtrMgr.f_poGetIdObj(CUUID(1, uiId));
}

extern "C" int __stdcall SND_fn_bLoadBinaryBank(int _iBankNum)
{
    return 0;
}

extern "C" int __stdcall SND_fn_bUnLoadBinaryBank(int _iBankNum)
{
    return 0;
}

extern "C" int __stdcall SND_fn_iGetNumberOfEventInBank(int bank)
{
    return 0;
}

extern "C" int __stdcall SND_fn_iGetNumberOfBanks(void)
{
    return 0;
}

extern "C" int __stdcall SND_fn_bDesInitDataLoadSnd(void)
{
    return 1;
}
