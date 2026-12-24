#include "SND/sndcrolloffparam.hpp"
#include "SND/sndvar.hpp"

using namespace usnd;

static float gs_a_fUnknown005B1E00[128] =
{
    -1e+02f, -42.16f, -36.32f, -32.84f, -30.35f, -28.41f, -26.82f, -25.47f,
    -24.31f, -23.27f, -22.35f, -21.52f, -20.75f, -20.05f, -19.4f, -18.8f,
    -18.23f, -17.7f, -17.2f, -16.72f, -16.27f, -15.84f, -15.43f, -15.04f,
    -14.67f, -14.31f, -13.96f, -13.63f, -13.31f, -13.0f, -12.71f, -12.42f,
    -12.14f, -11.87f, -11.6f, -11.35f, -11.1f, -10.86f, -10.63f, -10.4f,
    -10.17f, -9.96f, -9.74f, -9.54f, -9.34f, -9.14f, -8.94f, -8.75f,
    -8.57f, -8.39f, -8.21f, -8.04f, -7.86f, -7.7f, -7.53f, -7.37f,
    -7.21f, -7.06f, -6.9f, -6.75f, -6.6f, -6.46f, -6.32f, -6.18f,
    -6.04f, -5.9f, -5.77f, -5.63f, -5.5f, -5.37f, -5.25f, -5.12f,
    -5.0f, -4.88f, -4.76f, -4.64f, -4.52f, -4.41f, -4.29f, -4.18f,
    -4.07f, -3.96f, -3.85f, -3.75f, -3.64f, -3.54f, -3.43f, -3.33f,
    -3.23f, -3.13f, -3.03f, -2.94f, -2.84f, -2.74f, -2.65f, -2.56f,
    -2.47f, -2.37f, -2.28f, -2.19f, -2.11f, -2.02f, -1.93f, -1.85f,
    -1.76f, -1.68f, -1.59f, -1.51f, -1.43f, -1.35f, -1.27f, -1.19f,
    -1.11f, -1.03f, -0.95f, -0.87f, -0.8f, -0.72f, -0.65f, -0.57f,
    -0.5f, -0.43f, -0.35f, -0.28f, -0.21f, -0.14f, -0.07f, 0.0f,
};

float FUN_0046ED90(int iValue)
{
    return gs_a_fUnknown005B1E00[iValue];
}

int FUN_0046EDA0(float fVolume)
{
    int iResult = 127;

    for (int i = 0; i < 127; i++)
    {
        if (fVolume < gs_a_fUnknown005B1E00[i + 1])
        {
            iResult = i;
            break;
        }
    }
    return iResult;
}

CRolloffParam usnd::CRolloffParam::ms_DefaultParams(10.0f, 100.0f, -100.0f);

/* 0x0046EE20 */
float usnd::CRolloffParam::f_fGetVolumeFromDistance(float fDistance)
{
    if (m_fSaturationDistance >= fDistance)
        return 0.0f;
    double fVolume;

    if (m_fStabilisationDistance <= fDistance)
        return m_fStabilisationVolume;
    fVolume = m_fStabilisationVolume;

    int iMin = FUN_0046EDA0(fVolume);

    return FUN_0046ED90((m_fStabilisationDistance - fDistance) / (m_fStabilisationDistance - m_fSaturationDistance) * (127 - iMin) + iMin);
}

/* 0x0046EE90 */
void usnd::CRolloffParam::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, m_fSaturationDistance);
    WriteToFlow(ro_Flow, m_fStabilisationDistance);
    WriteToFlow(ro_Flow, m_fStabilisationVolume);
}

/* 0x0046EFC0 */
void usnd::CRolloffParam::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    ReadFromFlow(ro_Flow, m_fSaturationDistance);
    ReadFromFlow(ro_Flow, m_fStabilisationDistance);
    ReadFromFlow(ro_Flow, m_fStabilisationVolume);
}
