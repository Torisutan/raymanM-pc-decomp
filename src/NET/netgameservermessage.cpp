#include "NET/netgamehost.hpp"
#include <string.h>

clServerMessage::clServerMessage(unsigned short uwPlayer, unsigned char ucType, const char *p_cData, int iSize)
{
    m_p_cData = (char *)FUN_0049CB30(iSize);
    memcpy(m_p_cData, p_cData, iSize);
    m_iSize = iSize;
    m_ucType = ucType;
    m_uwPlayer = uwPlayer;
}

clServerMessage::~clServerMessage()
{
    if (m_p_cData)
        FUN_0049CB70(m_p_cData);
}
