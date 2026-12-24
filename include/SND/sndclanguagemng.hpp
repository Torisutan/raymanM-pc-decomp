#ifndef SND_SNDCLANGUAGEMNG_HPP
#define SND_SNDCLANGUAGEMNG_HPP

namespace usnd
{
class CLanguageMng
{
public:
    CLanguageMng(void);
    static CLanguageMng &fs_roGetInst(void);
    unsigned int f_uiGetCurrentLanguage(void);
    unsigned int m_uiCurrentLanguage;
};
}

#endif
