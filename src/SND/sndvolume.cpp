#undef _DLL
#include <stdio.h>
#include "SND/sndclink.hpp"

extern double dB[128];

template <class T> class TTypedVar
{
public:
    void f_vValueChanged(void);
    void FUN_00476770(void);
    void f_vSetValue(T oValue) { m_oValue = oValue; f_vValueChanged(); }
    T f_oGetValue(void) { FUN_00476770(); return m_oValue; }
    char  a32_cUnknown[32];
    T     m_oValue;
};

class CGlobalVarAccess
{
public:
    static CGlobalVarAccess &fs_roGetInst(void);
    virtual TTypedVar<float> *fv_poGetVar(const char *sz_Name);
};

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

/* 0x0046CF00 */
int fn_s32GetVolumeModifier(const char *sz_Name)
{
    CGlobalVarAccess &ro_GlobVar = CGlobalVarAccess::fs_roGetInst();
    TTypedVar<float> *po_FloatVar;
    int s32_Answer = -1;

    po_FloatVar = ro_GlobVar.fv_poGetVar(sz_Name);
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

    po_FloatVar = ro_GlobVar.fv_poGetVar(sz_Name);
    if (po_FloatVar)
    {
        po_FloatVar->f_vSetValue(int2dB(s32_Value));
        b_Answer = 1;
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
