#undef _DLL
#include <stdio.h>
#include "SND/sndclink.hpp"

double dB[128] =
{
    -100.0, -42.16, -36.32, -32.84, -30.35, -28.41, -26.82, -25.47,
    -24.31, -23.27, -22.35, -21.52, -20.75, -20.05, -19.4, -18.8,
    -18.23, -17.7, -17.2, -16.72, -16.27, -15.84, -15.43, -15.04,
    -14.67, -14.31, -13.96, -13.63, -13.31, -13.0, -12.71, -12.42,
    -12.14, -11.87, -11.6, -11.35, -11.1, -10.86, -10.63, -10.4,
    -10.17, -9.96, -9.74, -9.54, -9.34, -9.14, -8.94, -8.75,
    -8.57, -8.39, -8.21, -8.04, -7.86, -7.7, -7.53, -7.37,
    -7.21, -7.06, -6.9, -6.75, -6.6, -6.46, -6.32, -6.18,
    -6.04, -5.9, -5.77, -5.63, -5.5, -5.37, -5.25, -5.12,
    -5.0, -4.88, -4.76, -4.64, -4.52, -4.41, -4.29, -4.18,
    -4.07, -3.96, -3.85, -3.75, -3.64, -3.54, -3.43, -3.33,
    -3.23, -3.13, -3.03, -2.94, -2.84, -2.74, -2.65, -2.56,
    -2.47, -2.37, -2.28, -2.19, -2.11, -2.02, -1.93, -1.85,
    -1.76, -1.68, -1.59, -1.51, -1.43, -1.35, -1.27, -1.19,
    -1.11, -1.03, -0.95, -0.87, -0.8, -0.72, -0.65, -0.57,
    -0.5, -0.43, -0.35, -0.28, -0.21, -0.14, -0.07, 0.0
};

void FUN_0046CD60(char *sz_Buffer, int s32_Value)
{
    if (s32_Value == 0)
    {
        sz_Buffer[0] = '0';
        sz_Buffer[1] = 0;
    }
    else
    {
        do
        {
            *sz_Buffer = (s32_Value & 15) + '0';
            s32_Value >>= 4;
            sz_Buffer++;
        }
        while (s32_Value);
        *sz_Buffer = 0;
    }
}

/* 0x0046CD90 */
float int2dB(int s32_volume)
{
    if (s32_volume < 0)
        s32_volume = 0;
    if (s32_volume > 127)
        s32_volume = 127;
    return dB[s32_volume];
}

/* 0x0046CDC0 */
int s32FindIndexOfDbValue(float x_Value)
{
    int s32_Index = 0;
    double *pDb = dB;

    while (pDb < &dB[128])
    {
        if (x_Value < pDb[1])
        {
            s32_Index = pDb - dB;
            break;
        }
        pDb++;
    }
    return s32_Index;
}

/* 0x0046CDF0 */
unsigned char fn_bCreateVolumeModifier(const char *sz_Name, float f32x_Volume)
{
    unsigned char b_Answer = 0;
    TTypedVar<float> *po_FloatVar;

    {
        usnd::sstring o_Name(sz_Name);

        po_FloatVar = (TTypedVar<float> *)CGlobalVarAccess::fs_roGetInst().fv_poCreateVar(o_Name, CFloatVarType::fs_roGetInst(), 0);
    }
    if (po_FloatVar)
    {
        b_Answer = 1;
        po_FloatVar->f_vSetValue(f32x_Volume);
    }
    return b_Answer;
}

/* 0x0046CF00 */
int fn_s32GetVolumeModifier(const char *sz_Name)
{
    CGlobalVarAccess &ro_GlobVar = CGlobalVarAccess::fs_roGetInst();
    TTypedVar<float> *po_FloatVar;
    int s32_Answer = -1;

    po_FloatVar = (TTypedVar<float> *)ro_GlobVar.fv_poGetVar(sz_Name);
    if (po_FloatVar)
        s32_Answer = s32FindIndexOfDbValue(po_FloatVar->f_oGetValue());
    return s32_Answer;
}

/* 0x0046CF40 */
unsigned char fn_bSetVolumeModifier(const char *sz_Name, int s32_Value)
{
    CGlobalVarAccess &ro_GlobVar = CGlobalVarAccess::fs_roGetInst();
    TTypedVar<float> *po_FloatVar;
    unsigned char b_Answer = 0;

    po_FloatVar = (TTypedVar<float> *)ro_GlobVar.fv_poGetVar(sz_Name);
    if (po_FloatVar)
    {
        po_FloatVar->f_vSetValue(int2dB(s32_Value));
        b_Answer = 1;
    }
    return b_Answer;
}

unsigned char FUN_0046CF80(const char *sz_Name)
{
    CGlobalVarAccess &ro_GlobVar = CGlobalVarAccess::fs_roGetInst();
    unsigned char b_Answer = ro_GlobVar.fv_poGetVar(sz_Name) != NULL;

    if (b_Answer)
    {
        usnd::sstring o_Name(sz_Name);

        ro_GlobVar.FUN_0046F430(o_Name);
    }
    return b_Answer;
}

/* 0x0046D060 */
unsigned char fn_bGetVolumeLineModifierString(int s32_LineId, char *sz_Buffer, int s32_Size)
{
    char ch_String[26] = "volume line modifier = %d";
    unsigned char bRet;

    bRet = s32_Size >= 46;
    if (bRet)
        sprintf(sz_Buffer, ch_String, s32_LineId);
    return bRet;
}

unsigned char FUN_0046D0B0(int s32_Value, usnd::sstring &ro_Name, const usnd::sstring &ro_Prefix)
{
    char ch_Buffer[256];

    FUN_0046CD60(ch_Buffer, s32_Value);
    ro_Name = ro_Prefix + usnd::sstring(ch_Buffer);
    return 1;
}

unsigned char FUN_0046D310(int s32_Value, usnd::sstring &ro_Name)
{
    static usnd::sstring o_Prefix("sound  modifier = ");

    return FUN_0046D0B0(s32_Value, ro_Name, o_Prefix);
}
