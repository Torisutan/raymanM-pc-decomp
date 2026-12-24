#include <math.h>
#include "SND/sndcwavresdata.hpp"
#include "SND/sndclink.hpp"

using namespace usnd;

/* 0x00486A90 */
usnd::CWavResObj::CWavResObj(CWavResData &ro_ResData) : CResObj(ro_ResData, CWavResType::fs_roGetInst()), m_pvHandle(NULL), m_poSample(NULL)
{
    m_o2DParams.m_fVol = 0.0f;
    m_o2DParams.m_fPitch = 1.0f;
    m_o2DParams.m_fPan = 0.5f;
    m_o2DParams.m_fUnknownC = 0.5f;
}

/* 0x00486B30 */
usnd::CWavResObj::~CWavResObj()
{
    if (m_pvHandle)
    {
        m_poSample->fv_vUnknownC(m_pvHandle);
        m_pvHandle = NULL;
    }
}

/* 0x00486BA0 */
void usnd::CWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    CWavResData &ro_ResData = (CWavResData &)f_roGetResData();

    switch (uiCmd)
    {
    case 0:
        fv_vPlay();
        break;
    case 1:
        if (ro_ResData.m_bUnknown48 && m_pvHandle)
        {
            m_poSample->fv_vUnknown18(m_pvHandle);
            m_poSample->fv_vUnknownC(m_pvHandle);
            m_pvHandle = NULL;
        }
        break;
    case 2:
        if (m_pvHandle)
        {
            if (!ro_ResData.m_bUnknown48)
                m_poSample->fv_vUnknown18(m_pvHandle);
            else
                m_poSample->fv_vUnknown1C(m_pvHandle);
        }
        break;
    case 3:
        if (m_pvHandle)
            m_poSample->fv_vUnknown20(m_pvHandle);
        break;
    case 4:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(fv_bIsPlaying());
        break;
    case 6:
    {
        float fValue = *(float *)pv_Param;

        FUN_00486DB0(fValue);
        break;
    }
    case 8:
        *(float *)pv_Param = FUN_00486E10();
        break;
    case 9:
    {
        float fValue = *(float *)pv_Param;

        m_o2DParams.m_fPitch = fValue;
        if (m_pvHandle)
            m_poSample->fv_vUnknown30(fValue, m_pvHandle);
        break;
    }
    case 11:
        *(float *)pv_Param = m_o2DParams.m_fPitch;
        break;
    case 12:
    {
        float fValue = *(float *)pv_Param;

        m_o2DParams.m_fPan = fValue;
        if (m_pvHandle)
            m_poSample->fv_vUnknown38(fValue, m_pvHandle);
        break;
    }
    case 13:
        *(float *)pv_Param = m_o2DParams.m_fPan;
        break;
    case 14:
        f_vSet2DParams(*(C2DParams *)pv_Param);
        break;
    case 23:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(false);
        break;
    case 22:
        ((CBoolRefParam *)pv_Param)->f_vSetValue(ro_ResData.m_bUnknown49);
        break;
    }
}

/* 0x00486D70 */
void usnd::CWavResObj::fv_vPlay(void)
{
    if (m_pvHandle)
        m_poSample->fv_bUnknown14(m_pvHandle);
}

/* 0x00486D90 */
bool usnd::CWavResObj::fv_bIsPlaying(void)
{
    if (!m_pvHandle)
        return false;
    return m_poSample->fv_bUnknown24(m_pvHandle);
}

void usnd::CWavResObj::FUN_00486DB0(float f_Volume)
{
    CWavResData &ro_ResData = (CWavResData &)f_roGetResData();

    m_o2DParams.m_fVol = f_Volume;
    if (m_pvHandle)
    {
        CWaveFileIdObj *po_File = ro_ResData.m_oWaveFile;

        m_poSample->fv_vUnknown28((float)exp((po_File->m_fUnknown10 + ro_ResData.m_fUnknown20 + f_Volume) * 0.15), m_pvHandle);
    }
}

float usnd::CWavResObj::FUN_00486E10(void)
{
    return m_o2DParams.m_fVol;
}

/* 0x00486E20 */
void usnd::CWavResObj::f_vSet2DParams(const C2DParams &ro_Params)
{
    m_o2DParams = ro_Params;
    if (m_pvHandle)
    {
        FUN_00486DB0(ro_Params.m_fVol);
        m_poSample->fv_vUnknown38(ro_Params.m_fPan, m_pvHandle);
        m_poSample->fv_vUnknown30(ro_Params.m_fPitch, m_pvHandle);
    }
}
