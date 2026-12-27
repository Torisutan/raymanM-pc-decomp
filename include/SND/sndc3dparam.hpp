#ifndef SND_SNDC3DPARAM_HPP
#define SND_SNDC3DPARAM_HPP

#include <math.h>

namespace usnd
{

struct CUnknown004857B0
{
    CUnknown004857B0(void) {}
};

struct V3Ds : public CUnknown004857B0
{
    V3Ds(void) : fX(0.0f), fY(0.0f), fZ(0.0f) {}
    V3Ds(const V3Ds &ro_V) { fX = ro_V.fX; fY = ro_V.fY; fZ = ro_V.fZ; }
    V3Ds(float f_X, float f_Y, float f_Z) : fX(f_X), fY(f_Y), fZ(f_Z) {}
    V3Ds &operator=(const V3Ds &ro_V) { fX = ro_V.fX; fY = ro_V.fY; fZ = ro_V.fZ; return *this; }
    V3Ds &operator-=(const V3Ds &ro_V) { fX -= ro_V.fX; fY -= ro_V.fY; fZ -= ro_V.fZ; return *this; }

    V3Ds operator^(const V3Ds &ro_V) const { return V3Ds((fY * ro_V.fZ) - (fZ * ro_V.fY), (fZ * ro_V.fX) - (fX * ro_V.fZ), (fX * ro_V.fY) - (fY * ro_V.fX)); }
    float operator*(const V3Ds &ro_V) const { return fX * ro_V.fX + fY * ro_V.fY + fZ * ro_V.fZ; }
    float f_fUnknownNorm(void) const { return (float)sqrt(fX * fX + fY * fY + fZ * fZ); }
    float fX;
    float fY;
    float fZ;
};

struct C3DDirection
{
    C3DDirection(void) : m_oFront(0.0f, 0.0f, 1.0f), m_oTop(0.0f, 1.0f, 0.0f) {}
    C3DDirection(const V3Ds &ro_Front, const V3Ds &ro_Top) : m_oFront(ro_Front), m_oTop(ro_Top) {}
    void operator=(const C3DDirection &ro_Dir);
    V3Ds m_oFront;
    V3Ds m_oTop;
};

struct C3DParam
{
    C3DParam(void) : m_oSpeed(0.0f, 0.0f, 0.0f) {}
    float f_fGetObjectPan(const V3Ds &ro_Pos) const;
    float f_fGetObjectSpace(const V3Ds &ro_Pos) const;
    V3Ds         m_oPos;
    V3Ds         m_oSpeed;
    C3DDirection m_oDir;
};
}

#endif
