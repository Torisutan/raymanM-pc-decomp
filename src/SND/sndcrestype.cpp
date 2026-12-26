#include "SND/sndrestype.hpp"

using namespace usnd;

/* 0x00484CA0 */
usnd::CResType::CResType(const sstring &ro_DataClassName, const sstring &ro_Name) : m_oCommands(ro_Name), m_oDataClassName(ro_DataClassName)
{
}
