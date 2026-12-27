#include "SND/sndclanguagemng.hpp"
#include "SND/sndsingleinst.hpp"

using namespace usnd;

SND_M_SingleInst(CLanguageMng)

CLanguageMng &DAT_006271AC = SND_M_LookupSingleInst(CLanguageMng);

usnd::CLanguageMng::CLanguageMng(void) : m_uiCurrentLanguage('en  ')
{
}

/* 0x0047A910 */
CLanguageMng &usnd::CLanguageMng::fs_roGetInst(void)
{
    static CLanguageMng &ro_Inst = SND_M_LookupSingleInst(CLanguageMng);

    return ro_Inst;
}

unsigned int usnd::CLanguageMng::f_uiGetCurrentLanguage(void)
{
    return m_uiCurrentLanguage;
}
