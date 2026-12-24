#include "SND/sndcmicromanager.hpp"

using namespace usnd;

inline usnd::V3Ds::V3Ds(float f_X, float f_Y, float f_Z) : fX(f_X), fY(f_Y), fZ(f_Z) {}
inline usnd::C3DDirection::C3DDirection(void) : m_oFront(0.0f, 0.0f, 1.0f), m_oTop(0.0f, 1.0f, 0.0f) {}

/* 0x004854F0 */
usnd::CMicrophone::CMicrophone(void)
{
}

/* 0x00485580 */
usnd::CMicrophone::~CMicrophone()
{
}

/* 0x00485620 */
void usnd::CMicrophone::fv_vSetPos(float f_X, float f_Y, float f_Z)
{
    V3Ds &ro_V = m_oPos;
    CMicrophoneNotifTargets::iterator o_It;

    ro_V.fX = f_X;
    ro_V.fY = f_Y;
    ro_V.fZ = f_Z;
    for (o_It = m_oNotifTargets.begin(); o_It != m_oNotifTargets.end(); ++o_It)
        (*o_It)->fv_vUnknown0(*this);
}

/* 0x00485690 */
void usnd::CMicrophone::fv_vSetSpeed(float f_X, float f_Y, float f_Z)
{
    V3Ds &ro_V = m_oSpeed;
    CMicrophoneNotifTargets::iterator o_It;

    ro_V.fX = f_X;
    ro_V.fY = f_Y;
    ro_V.fZ = f_Z;
    for (o_It = m_oNotifTargets.begin(); o_It != m_oNotifTargets.end(); ++o_It)
        (*o_It)->fv_vUnknown4(*this);
}

/* 0x00485700 */
void usnd::CMicrophone::fv_vSetOrientation(float f_FrontX, float f_FrontY, float f_FrontZ, float f_TopX, float f_TopY, float f_TopZ)
{
    m_oDir = C3DDirection(V3Ds(f_FrontX, f_FrontY, f_FrontZ), V3Ds(f_TopX, f_TopY, f_TopZ));

    CMicrophoneNotifTargets::iterator o_It;

    for (o_It = m_oNotifTargets.begin(); o_It != m_oNotifTargets.end(); ++o_It)
        (*o_It)->fv_vUnknown8(*this);
}
