#include "SND/sndproginstrs.hpp"
#include "SND/sndresdata.hpp"
#include <math.h>
#include <stdlib.h>

using namespace usnd;

/* 0x00493F60 */
void usnd::CProgExecLib::fs_vRandom(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr      o_Dest(ro_Context);
    bool         bAccess = o_Dest.f_bWriteAccess();
    unsigned int uiMax = *(unsigned int *)p_ucParams;
    int          iValue = (int)((float)rand() * uiMax * (1.0f / 32767.0f));

    if (bAccess)
        o_Dest.f_vWrite(iValue);
}

/* 0x00493FD0 */
void usnd::CProgExecLib::fs_vfRandom(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fMin = ((float *)p_ucParams)[0];
        float fMax = ((float *)p_ucParams)[1];

        float fValue = rand() * (fMax - fMin) * (1.0f / 32767.0f) + fMin;

        o_Dest.f_vWrite(fValue);
    }
}

/* 0x00494230 */
void usnd::CProgExecLib::fs_vfAbs(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fSrc = *(float *)p_ucParams;
        float fValue = fSrc < 0.0f ? -fSrc : fSrc;

        o_Dest.f_vWrite(fValue);
    }
}

/* 0x00494280 */
void usnd::CProgExecLib::fs_viAbs(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        int iValue = *(int *)p_ucParams;

        if (iValue < 0)
            iValue = -iValue;
        o_Dest.f_vWrite(iValue);
    }
}

/* 0x004942C0 */
void usnd::CProgExecLib::fs_vfMod(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fValue = ((float *)p_ucParams)[0];
        float fDiv = ((float *)p_ucParams)[1];

        if (fDiv == 0.0f)
            o_Dest.f_vWrite(0.0f);
        else
            o_Dest.f_vWrite((float)fmod(fValue, fDiv));
    }
}

/* 0x00494330 */
void usnd::CProgExecLib::fs_viMod(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        int iValue = ((int *)p_ucParams)[0];
        int iDiv = ((int *)p_ucParams)[1];

        if (iDiv == 0)
            o_Dest.f_vWrite(0);
        else
            o_Dest.f_vWrite(iValue % iDiv);
    }
}

/* 0x00494380 */
void usnd::CProgExecLib::fs_vfInt2Float(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)*(int *)p_ucParams);
}

/* 0x00494580 */
void usnd::CProgExecLib::fs_vfFloor(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fValue = (float)floor(*(float *)p_ucParams);

        o_Dest.f_vWrite(fValue);
    }
}

/* 0x004945D0 */
void usnd::CProgExecLib::fs_viFloor(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CIntPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((int)floor(*(float *)p_ucParams));
}

/* 0x00494620 */
void usnd::CProgExecLib::fs_vfCos(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)cos(*(float *)p_ucParams));
}

/* 0x00494660 */
void usnd::CProgExecLib::fs_vfSin(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)sin(*(float *)p_ucParams));
}

/* 0x004946A0 */
void usnd::CProgExecLib::fs_vfLog10(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fValue = *(float *)p_ucParams;

        if (fValue <= 0.0f)
            fValue = 0.0f;
        else
            fValue = (float)log10(fValue);
        o_Dest.f_vWrite(fValue);
    }
}

/* 0x00494710 */
void usnd::CProgExecLib::fs_vfLog(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
    {
        float fValue = *(float *)p_ucParams;

        if (fValue <= 0.0f)
            fValue = 0.0f;
        else
            fValue = (float)log(fValue);
        o_Dest.f_vWrite(fValue);
    }
}

/* 0x00494780 */
void usnd::CProgExecLib::fs_vfExp(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CFloatPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite((float)exp(*(float *)p_ucParams));
}

/* 0x004947D0 */
void usnd::CProgExecLib::fs_vroGetThis(CProgExecContext &ro_Context, unsigned char *p_ucParams)
{
    CObjPtr o_Dest(ro_Context);

    if (o_Dest.f_bWriteAccess())
        o_Dest.f_vWrite(0);
}

/* 0x00493E80 */
tdpfn_vLibFn usnd::CProgExecLib::fs_poGetFn(unsigned int uiFn)
{
    switch (uiFn)
    {
        case 1:
            return fs_vRandom;
        case 2:
            return fs_vfRandom;
        case 3:
            return fs_vOutputDebugString;
        case 4:
            return fs_vCreateRes;
        case 5:
            return fs_vfAbs;
        case 6:
            return fs_viAbs;
        case 7:
            return fs_vfMod;
        case 8:
            return fs_viMod;
        case 9:
            return fs_vfInt2Float;
        case 10:
            return fs_vfPitchFromHalfTone;
        case 11:
            return fs_viSetTimer;
        case 12:
            return fs_vKillTimer;
        case 13:
            return fs_vfFloor;
        case 14:
            return fs_viFloor;
        case 15:
            return fs_vfCos;
        case 16:
            return fs_vfSin;
        case 17:
            return fs_vfLog10;
        case 18:
            return fs_vfLog;
        case 19:
            return fs_vfExp;
        case 20:
            return fs_vroGetThis;
    }
    return 0;
}
