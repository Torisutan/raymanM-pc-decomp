#include <math.h>
#include "SND/sndc3dparam.hpp"

/* 0x0047F730 */
float usnd::C3DParam::f_fGetObjectSpace(const V3Ds &ro_Pos) const
{
    V3Ds  o_Dist(ro_Pos);
    float fDist;

    o_Dist -= m_oPos;
    fDist = sqrt(o_Dist.fX * o_Dist.fX + o_Dist.fY * o_Dist.fY + o_Dist.fZ * o_Dist.fZ);
    if (fDist == 0.0)
        return 0.5f;
    return ((o_Dist.fX * m_oDir.m_oFront.fX + o_Dist.fY * m_oDir.m_oFront.fY + o_Dist.fZ * m_oDir.m_oFront.fZ) / fDist + 1.0) * 0.5;
}

/* 0x0048E4B0 */
void usnd::C3DDirection::operator=(const C3DDirection &ro_Dir)
{
    m_oFront = ro_Dir.m_oFront;
    m_oTop = ro_Dir.m_oTop;
}
