#include "SND/sndproginstrs.hpp"

using namespace usnd;

usnd::CHandler::CHandler(CResObj *po_ResObj) : m_poResObj(po_ResObj)
{
}

/* 0x0048E160 */
usnd::CHandler::~CHandler()
{
}

usnd::CResObj *usnd::CHandler::f_poGetResObj(void) const
{
    return m_poResObj;
}
