#include "SND/sndvar.hpp"

using namespace usnd;

/* 0x0048E490 */
CResObj *usnd::CObjectVar::f_poGetValue(void)
{
    f_vValueAccessed();
    return m_poValue;
}

/* 0x0048E4A0 */
void usnd::CObjectVar::f_vSetValue(CResObj *poValue)
{
    m_poValue = poValue;
    f_vValueChanged();
}
