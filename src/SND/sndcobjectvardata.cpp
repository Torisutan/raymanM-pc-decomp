#include "SND/sndcobjectvartypes.hpp"

using namespace usnd;

/* 0x0048E3F0 */
usnd::CObjectVarData::CObjectVarData(const CSndVarType *po_Type) : CVarData(po_Type), m_oId(CUUID::ms_NULL)
{
}
