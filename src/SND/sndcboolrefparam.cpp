#include "SND/sndclink.hpp"

CBoolRefParam::CBoolRefParam(void)
{
    uiRefType = 1;
    m_uValue.p_iValue = &m_uiValue;
    m_uiValue = 0;
}

CBoolRefParam::CBoolRefParam(int *p_iValue) : uiRefType(1)
{
    m_uValue.p_iValue = p_iValue;
}

void CBoolRefParam::f_vSetValue(char bValue)
{
    switch (uiRefType)
    {
    case 1:
        *m_uValue.p_iValue = bValue;
        break;
    case 2:
        m_uValue.poVar->f_vSetValue(bValue);
        break;
    }
}

char CBoolRefParam::f_bGetValue(void)
{
    switch (uiRefType)
    {
    case 1:
        return *m_uValue.p_iValue ? 1 : 0;
    case 2:
        return m_uValue.poVar->f_oGetValue();
    }
    return 0;
}
