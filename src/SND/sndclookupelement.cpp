#include "SND/sndresdata.hpp"

using namespace usnd;

CLookupElement usnd::CLookupElement::ms_NULL;

/* 0x0047AAD0 */
void usnd::CLookupElement::f_vReset(void)
{
    m_oId = DAT_00626B8C;
    m_poObj = NULL;
    m_iNbReferences = -1;
}
