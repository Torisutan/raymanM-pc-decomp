#include <math.h>
#include "SND/sndc3dparam.hpp"

/* 0x0047F670 */
float usnd::C3DParam::f_fGetObjectPan(const V3Ds &ro_Pos) const
{
    V3Ds  o_Right = m_oDir.m_oFront ^ m_oDir.m_oTop;
    V3Ds  o_Dist(ro_Pos);
    float fDist;

    o_Dist -= m_oPos;
    fDist = o_Dist.f_fUnknownNorm();
    if (fDist == 0.0)
        return 0.5f;
    return (o_Right * o_Dist / fDist + 1.0) * 0.5;
}

/* 0x0047F730 */
float usnd::C3DParam::f_fGetObjectSpace(const V3Ds &ro_Pos) const
{
    V3Ds  o_Dist(ro_Pos);
    float fDist;

    o_Dist -= m_oPos;
    fDist = o_Dist.f_fUnknownNorm();
    if (fDist == 0.0)
        return 0.5f;
    return (m_oDir.m_oFront * o_Dist / fDist + 1.0) * 0.5;
}

/* 0x0048E4B0 */
void usnd::C3DDirection::operator=(const C3DDirection &ro_Dir)
{
    m_oFront = ro_Dir.m_oFront;
    m_oTop = ro_Dir.m_oTop;
}
