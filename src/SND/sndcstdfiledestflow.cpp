#include "SND/sndflow.hpp"

using namespace usnd;

/* 0x00494970 */
usnd::CStdFileDestFlow::CStdFileDestFlow(void) : m_pFile(NULL)
{
}

/* 0x00494A20 */
usnd::CStdFileDestFlow::~CStdFileDestFlow()
{
    f_vClose();
}

/* 0x00494A80 */
unsigned int usnd::CStdFileDestFlow::fv_uiWrite(const void *pv_Data, unsigned int uiSize, unsigned int uiCount)
{
    if (m_pFile && pv_Data)
        return FUN_004854B0(pv_Data, uiSize, uiCount, m_pFile);
    return 0;
}

/* 0x00494AB0 */
unsigned int usnd::CStdFileDestFlow::fv_uiSetPos(int iOffset, ESEEKMODE e_Mode)
{
    if (!m_pFile)
        return 0;
    switch (e_Mode)
    {
    case E_Begin:
        return FUN_00485470(m_pFile, iOffset, SEEK_SET);
    case E_End:
        return FUN_00485470(m_pFile, iOffset, SEEK_END);
    case E_Current:
        return FUN_00485470(m_pFile, iOffset, SEEK_CUR);
    }
    return 0;
}

unsigned int usnd::CStdFileDestFlow::fv_uiGetPos(void)
{
    int iPos;

    if (!m_pFile)
        return 0;
    iPos = FUN_00485490(m_pFile);
    return iPos >= 0 ? iPos : 0;
}
