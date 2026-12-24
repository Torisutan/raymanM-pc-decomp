#undef _DLL
#include <stdio.h>
#include "SND/sndclink.hpp"

extern double dB[128];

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
