#ifndef SND_SNDFLOW_HPP
#define SND_SNDFLOW_HPP

#include <stdio.h>
#include "SND/sndcflowcontext.hpp"

extern "C" FILE *FUN_00485450(const char *czName, const char *czMode);
extern "C" int FUN_00485460(FILE *p_File);
extern "C" int FUN_00485470(FILE *p_File, long lOffset, int iFrom);
extern "C" int FUN_00485490(FILE *p_File);
extern "C" unsigned int FUN_004854A0(void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File);
extern "C" unsigned int FUN_004854B0(const void *pv_Data, unsigned int uiSize, unsigned int uiCount, FILE *p_File);
extern "C" int FUN_004854C0(FILE *p_File);
extern "C" void FUN_00468070(void *pv_Dest, const void *pv_Src, unsigned int uiSize);
extern "C" void FUN_004680A0(void *pv_Dest, int iValue, unsigned int uiSize);

namespace usnd
{

class CFlow
{
public:
    enum ESEEKMODE
    {
        E_Begin = 0,
        E_End = 1,
        E_Current = 2
    };
    virtual ~CFlow();
    virtual unsigned int fv_uiGetPos(void) = 0;
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode) = 0;
};

class CDestFlow : public virtual CFlow
{
public:
    virtual unsigned int fv_uiWrite(const void *pv_Data, unsigned int uiSize, unsigned int uiCount) = 0;
};

class CSrcFlow : public virtual CFlow
{
public:
    virtual bool fv_bIsEnd(void) = 0;
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount) = 0;
};

class CStdFileSrcFlow : public virtual CSrcFlow
{
public:
    SND_M_UsndNewDelete
    CStdFileSrcFlow(void);
    virtual ~CStdFileSrcFlow();
    bool f_bOpen(const char *czName);
    void f_vClose(void);
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual bool fv_bIsEnd(void);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    FILE *m_pFile;
};

class CStdFileDestFlow : public virtual CDestFlow
{
public:
    SND_M_UsndNewDelete
    CStdFileDestFlow(void);
    virtual ~CStdFileDestFlow();
    void f_vClose(void)
    {
        if (m_pFile)
        {
            FUN_00485460(m_pFile);
            m_pFile = NULL;
        }
    }
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual unsigned int fv_uiWrite(const void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    FILE *m_pFile;
};

class CConfinedSrcFlow : public CSrcFlow
{
public:
    SND_M_UsndNewDelete
    CConfinedSrcFlow(CSrcFlow &ro_Flow, unsigned int uiSize);
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual bool fv_bIsEnd(void);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    CSrcFlow    &m_roFlow;
    unsigned int m_uiSize;
    unsigned int m_uiPos;
    unsigned int m_uiBegin;
};

class CUnknown0047E660 : public CSrcFlow
{
public:
    SND_M_UsndNewDelete
    CUnknown0047E660(const void *pv_Data, unsigned int uiSize);
    virtual unsigned int fv_uiGetPos(void);
    virtual unsigned int fv_uiSetPos(int iOffset, ESEEKMODE e_Mode);
    virtual bool fv_bIsEnd(void);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize, unsigned int uiCount);
    unsigned int m_uiPos;
    unsigned int m_uiSize;
    const char  *m_pcData;
};
}

#endif
