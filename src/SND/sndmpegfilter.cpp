#include "SND/sndmpeg.hpp"

using namespace usnd;

static const float gs_a512_fWindow[512] =
{
    0.0f, -0.000442505f, 0.003250122f, -0.007003784f, 0.031082153f, -0.07862854f, 0.10031128f, -0.57203674f,
    1.144989f, 0.57203674f, 0.10031128f, 0.07862854f, 0.031082153f, 0.007003784f, 0.003250122f, 0.000442505f,
    -1.5259e-05f, -0.000473022f, 0.003326416f, -0.007919312f, 0.030517578f, -0.08418274f, 0.090927124f, -0.6002197f,
    1.1442871f, 0.54382324f, 0.1088562f, 0.07305908f, 0.03147888f, 0.006118774f, 0.003173828f, 0.000396729f,
    -1.5259e-05f, -0.000534058f, 0.003387451f, -0.008865356f, 0.029785156f, -0.08970642f, 0.08068848f, -0.6282959f,
    1.1422119f, 0.51560974f, 0.11657715f, 0.06752014f, 0.03173828f, 0.0052948f, 0.003082275f, 0.000366211f,
    -1.5259e-05f, -0.000579834f, 0.003433228f, -0.009841919f, 0.028884888f, -0.09516907f, 0.06959534f, -0.6562195f,
    1.1387634f, 0.48747253f, 0.12347412f, 0.06199646f, 0.031845093f, 0.004486084f, 0.002990723f, 0.000320435f,
    -1.5259e-05f, -0.00062561f, 0.003463745f, -0.010848999f, 0.027801514f, -0.10054016f, 0.057617188f, -0.6839142f,
    1.1339264f, 0.45947266f, 0.12957764f, 0.056533813f, 0.031814575f, 0.003723145f, 0.00289917f, 0.000289917f,
    -1.5259e-05f, -0.000686646f, 0.003479004f, -0.011886597f, 0.026535034f, -0.1058197f, 0.044784546f, -0.71131897f,
    1.1277466f, 0.43165588f, 0.1348877f, 0.051132202f, 0.031661987f, 0.003005981f, 0.002792358f, 0.000259399f,
    -1.5259e-05f, -0.000747681f, 0.003479004f, -0.012939453f, 0.02508545f, -0.110946655f, 0.031082153f, -0.7383728f,
    1.120224f, 0.40408325f, 0.13945007f, 0.045837402f, 0.03138733f, 0.002334595f, 0.002685547f, 0.000244141f,
    -3.0518e-05f, -0.000808716f, 0.003463745f, -0.014022827f, 0.023422241f, -0.11592102f, 0.01651001f, -0.7650299f,
    1.1113739f, 0.37680054f, 0.14326477f, 0.040634155f, 0.03100586f, 0.001693726f, 0.002578735f, 0.000213623f,
    -3.0518e-05f, -0.00088501f, 0.003417969f, -0.01512146f, 0.021575928f, -0.12069702f, 0.001068115f, -0.791214f,
    1.1012115f, 0.34986877f, 0.1463623f, 0.03555298f, 0.030532837f, 0.001098633f, 0.002456665f, 0.000198364f,
    -3.0518e-05f, -0.000961304f, 0.003372192f, -0.016235352f, 0.01953125f, -0.1252594f, -0.015228271f, -0.816864f,
    1.0897827f, 0.32331848f, 0.1487732f, 0.03060913f, 0.029937744f, 0.000549316f, 0.002349854f, 0.000167847f,
    -3.0518e-05f, -0.001037598f, 0.00328064f, -0.017349243f, 0.01725769f, -0.12956238f, -0.03237915f, -0.84194946f,
    1.0771179f, 0.2972107f, 0.15049744f, 0.025817871f, 0.029281616f, 3.0518e-05f, 0.002243042f, 0.000152588f,
    -4.5776e-05f, -0.001113892f, 0.003173828f, -0.018463135f, 0.014801025f, -0.1335907f, -0.050354004f, -0.8663635f,
    1.0632172f, 0.2715912f, 0.15159607f, 0.0211792f, 0.028533936f, -0.000442505f, 0.002120972f, 0.000137329f,
    -4.5776e-05f, -0.001205444f, 0.003051758f, -0.019577026f, 0.012115479f, -0.13729858f, -0.06916809f, -0.89009094f,
    1.0481567f, 0.24650574f, 0.15206909f, 0.016708374f, 0.02772522f, -0.000869751f, 0.00201416f, 0.00012207f,
    -6.1035e-05f, -0.001296997f, 0.002883911f, -0.020690918f, 0.009231567f, -0.14067078f, -0.088775635f, -0.9130554f,
    1.0319366f, 0.22198486f, 0.15196228f, 0.012420654f, 0.02684021f, -0.001266479f, 0.001907349f, 0.000106812f,
    -6.1035e-05f, -0.00138855f, 0.002700806f, -0.02178955f, 0.006134033f, -0.14367676f, -0.10916138f, -0.9351959f,
    1.0146179f, 0.19805908f, 0.15130615f, 0.00831604f, 0.025909424f, -0.001617432f, 0.001785278f, 0.000106812f,
    -7.6294e-05f, -0.001480103f, 0.002487183f, -0.022857666f, 0.002822876f, -0.1462555f, -0.13031006f, -0.95648193f,
    0.99624634f, 0.17478943f, 0.15011597f, 0.004394531f, 0.024932861f, -0.001937866f, 0.001693726f, 9.1553e-05f,
    -7.6294e-05f, -0.001586914f, 0.002227783f, -0.023910522f, -0.000686646f, -0.14842224f, -0.15220642f, -0.9768524f,
    0.9768524f, 0.15220642f, 0.14842224f, 0.000686646f, 0.023910522f, -0.002227783f, 0.001586914f, 7.6294e-05f,
    -9.1553e-05f, -0.001693726f, 0.001937866f, -0.024932861f, -0.004394531f, -0.15011597f, -0.17478943f, -0.99624634f,
    0.95648193f, 0.13031006f, 0.1462555f, -0.002822876f, 0.022857666f, -0.002487183f, 0.001480103f, 7.6294e-05f,
    -0.000106812f, -0.001785278f, 0.001617432f, -0.025909424f, -0.00831604f, -0.15130615f, -0.19805908f, -1.0146179f,
    0.9351959f, 0.10916138f, 0.14367676f, -0.006134033f, 0.02178955f, -0.002700806f, 0.00138855f, 6.1035e-05f,
    -0.000106812f, -0.001907349f, 0.001266479f, -0.02684021f, -0.012420654f, -0.15196228f, -0.22198486f, -1.0319366f,
    0.9130554f, 0.088775635f, 0.14067078f, -0.009231567f, 0.020690918f, -0.002883911f, 0.001296997f, 6.1035e-05f,
    -0.00012207f, -0.00201416f, 0.000869751f, -0.02772522f, -0.016708374f, -0.15206909f, -0.24650574f, -1.0481567f,
    0.89009094f, 0.06916809f, 0.13729858f, -0.012115479f, 0.019577026f, -0.003051758f, 0.001205444f, 4.5776e-05f,
    -0.000137329f, -0.002120972f, 0.000442505f, -0.028533936f, -0.0211792f, -0.15159607f, -0.2715912f, -1.0632172f,
    0.8663635f, 0.050354004f, 0.1335907f, -0.014801025f, 0.018463135f, -0.003173828f, 0.001113892f, 4.5776e-05f,
    -0.000152588f, -0.002243042f, -3.0518e-05f, -0.029281616f, -0.025817871f, -0.15049744f, -0.2972107f, -1.0771179f,
    0.84194946f, 0.03237915f, 0.12956238f, -0.01725769f, 0.017349243f, -0.00328064f, 0.001037598f, 3.0518e-05f,
    -0.000167847f, -0.002349854f, -0.000549316f, -0.029937744f, -0.03060913f, -0.1487732f, -0.32331848f, -1.0897827f,
    0.816864f, 0.015228271f, 0.1252594f, -0.01953125f, 0.016235352f, -0.003372192f, 0.000961304f, 3.0518e-05f,
    -0.000198364f, -0.002456665f, -0.001098633f, -0.030532837f, -0.03555298f, -0.1463623f, -0.34986877f, -1.1012115f,
    0.791214f, -0.001068115f, 0.12069702f, -0.021575928f, 0.01512146f, -0.003417969f, 0.00088501f, 3.0518e-05f,
    -0.000213623f, -0.002578735f, -0.001693726f, -0.03100586f, -0.040634155f, -0.14326477f, -0.37680054f, -1.1113739f,
    0.7650299f, -0.01651001f, 0.11592102f, -0.023422241f, 0.014022827f, -0.003463745f, 0.000808716f, 3.0518e-05f,
    -0.000244141f, -0.002685547f, -0.002334595f, -0.03138733f, -0.045837402f, -0.13945007f, -0.40408325f, -1.120224f,
    0.7383728f, -0.031082153f, 0.110946655f, -0.02508545f, 0.012939453f, -0.003479004f, 0.000747681f, 1.5259e-05f,
    -0.000259399f, -0.002792358f, -0.003005981f, -0.031661987f, -0.051132202f, -0.1348877f, -0.43165588f, -1.1277466f,
    0.71131897f, -0.044784546f, 0.1058197f, -0.026535034f, 0.011886597f, -0.003479004f, 0.000686646f, 1.5259e-05f,
    -0.000289917f, -0.00289917f, -0.003723145f, -0.031814575f, -0.056533813f, -0.12957764f, -0.45947266f, -1.1339264f,
    0.6839142f, -0.057617188f, 0.10054016f, -0.027801514f, 0.010848999f, -0.003463745f, 0.00062561f, 1.5259e-05f,
    -0.000320435f, -0.002990723f, -0.004486084f, -0.031845093f, -0.06199646f, -0.12347412f, -0.48747253f, -1.1387634f,
    0.6562195f, -0.06959534f, 0.09516907f, -0.028884888f, 0.009841919f, -0.003433228f, 0.000579834f, 1.5259e-05f,
    -0.000366211f, -0.003082275f, -0.0052948f, -0.03173828f, -0.06752014f, -0.11657715f, -0.51560974f, -1.1422119f,
    0.6282959f, -0.08068848f, 0.08970642f, -0.029785156f, 0.008865356f, -0.003387451f, 0.000534058f, 1.5259e-05f,
    -0.000396729f, -0.003173828f, -0.006118774f, -0.03147888f, -0.07305908f, -0.1088562f, -0.54382324f, -1.1442871f,
    0.6002197f, -0.090927124f, 0.08418274f, -0.030517578f, 0.007919312f, -0.003326416f, 0.000473022f, 1.5259e-05f,
};

usnd::CUnknown00497730::CUnknown00497730(unsigned int uiChannel, float fScale)
{
    m_uiChannel = uiChannel;
    m_fScale = fScale;
    FUN_00497760();
}

void usnd::CUnknown00497730::FUN_00497760(void)
{
    float *p_f1;
    float *p_f2;

    for (p_f1 = m_a512_fV1 + 512, p_f2 = m_a512_fV2 + 512; p_f1 > m_a512_fV1;)
        *--p_f1 = *--p_f2 = 0.0f;
    for (p_f1 = m_a32_fSamples + 32; p_f1 > m_a32_fSamples;)
        *--p_f1 = 0.0f;
    m_p_fV = m_a512_fV1;
    m_uiPos = 15;
}

void usnd::CUnknown00497730::FUN_004977C0(void)
{
    float a16_fP[16];
    float a16_fQ[16];
    float a32_fNew[32];
    float fTmp1;
    float fTmp2;
    float *p_fDest;

    a16_fP[0] = (double)m_a32_fSamples[0] + m_a32_fSamples[31];
    a16_fP[1] = (double)m_a32_fSamples[1] + m_a32_fSamples[30];
    a16_fP[2] = (double)m_a32_fSamples[2] + m_a32_fSamples[29];
    a16_fP[3] = (double)m_a32_fSamples[3] + m_a32_fSamples[28];
    a16_fP[4] = (double)m_a32_fSamples[4] + m_a32_fSamples[27];
    a16_fP[5] = (double)m_a32_fSamples[5] + m_a32_fSamples[26];
    a16_fP[6] = (double)m_a32_fSamples[6] + m_a32_fSamples[25];
    a16_fP[7] = (double)m_a32_fSamples[7] + m_a32_fSamples[24];
    a16_fP[8] = (double)m_a32_fSamples[8] + m_a32_fSamples[23];
    a16_fP[9] = (double)m_a32_fSamples[9] + m_a32_fSamples[22];
    a16_fP[10] = (double)m_a32_fSamples[10] + m_a32_fSamples[21];
    a16_fP[11] = (double)m_a32_fSamples[11] + m_a32_fSamples[20];
    a16_fP[12] = (double)m_a32_fSamples[12] + m_a32_fSamples[19];
    a16_fP[13] = (double)m_a32_fSamples[13] + m_a32_fSamples[18];
    a16_fP[14] = (double)m_a32_fSamples[14] + m_a32_fSamples[17];
    a16_fP[15] = (double)m_a32_fSamples[15] + m_a32_fSamples[16];
    a16_fQ[0] = a16_fP[0] + a16_fP[15];
    a16_fQ[1] = a16_fP[1] + a16_fP[14];
    a16_fQ[2] = a16_fP[2] + a16_fP[13];
    a16_fQ[3] = a16_fP[3] + a16_fP[12];
    a16_fQ[4] = a16_fP[4] + a16_fP[11];
    a16_fQ[5] = a16_fP[5] + a16_fP[10];
    a16_fQ[6] = a16_fP[6] + a16_fP[9];
    a16_fQ[7] = a16_fP[7] + a16_fP[8];
    a16_fQ[8] = (a16_fP[0] - a16_fP[15]) * 0.502419f;
    a16_fQ[9] = (a16_fP[1] - a16_fP[14]) * 0.522499f;
    a16_fQ[10] = (a16_fP[2] - a16_fP[13]) * 0.566944f;
    a16_fQ[11] = (a16_fP[3] - a16_fP[12]) * 0.646822f;
    a16_fQ[12] = (a16_fP[4] - a16_fP[11]) * 0.788155f;
    a16_fQ[13] = (a16_fP[5] - a16_fP[10]) * 1.060678f;
    a16_fQ[14] = (a16_fP[6] - a16_fP[9]) * 1.722447f;
    a16_fQ[15] = (a16_fP[7] - a16_fP[8]) * 5.101149f;
    a16_fP[0] = a16_fQ[0] + a16_fQ[7];
    a16_fP[1] = a16_fQ[1] + a16_fQ[6];
    a16_fP[2] = a16_fQ[2] + a16_fQ[5];
    a16_fP[3] = a16_fQ[3] + a16_fQ[4];
    a16_fP[4] = (a16_fQ[0] - a16_fQ[7]) * 0.509796f;
    a16_fP[5] = (a16_fQ[1] - a16_fQ[6]) * 0.601345f;
    a16_fP[6] = (a16_fQ[2] - a16_fQ[5]) * 0.899976f;
    a16_fP[7] = (a16_fQ[3] - a16_fQ[4]) * 2.562915f;
    a16_fP[8] = a16_fQ[8] + a16_fQ[15];
    a16_fP[9] = a16_fQ[9] + a16_fQ[14];
    a16_fP[10] = a16_fQ[10] + a16_fQ[13];
    a16_fP[11] = a16_fQ[11] + a16_fQ[12];
    a16_fP[12] = (a16_fQ[8] - a16_fQ[15]) * 0.509796f;
    a16_fP[13] = (a16_fQ[9] - a16_fQ[14]) * 0.601345f;
    a16_fP[14] = (a16_fQ[10] - a16_fQ[13]) * 0.899976f;
    a16_fP[15] = (a16_fQ[11] - a16_fQ[12]) * 2.562915f;
    a16_fQ[0] = a16_fP[0] + a16_fP[3];
    a16_fQ[1] = a16_fP[1] + a16_fP[2];
    a16_fQ[2] = (a16_fP[0] - a16_fP[3]) * 0.541196f;
    a16_fQ[3] = (a16_fP[1] - a16_fP[2]) * 1.306563f;
    a16_fQ[4] = a16_fP[4] + a16_fP[7];
    a16_fQ[5] = a16_fP[5] + a16_fP[6];
    a16_fQ[6] = (a16_fP[4] - a16_fP[7]) * 0.541196f;
    a16_fQ[7] = (a16_fP[5] - a16_fP[6]) * 1.306563f;
    a16_fQ[8] = a16_fP[8] + a16_fP[11];
    a16_fQ[9] = a16_fP[9] + a16_fP[10];
    a16_fQ[10] = (a16_fP[8] - a16_fP[11]) * 0.541196f;
    a16_fQ[11] = (a16_fP[9] - a16_fP[10]) * 1.306563f;
    a16_fQ[12] = a16_fP[12] + a16_fP[15];
    a16_fQ[13] = a16_fP[13] + a16_fP[14];
    a16_fQ[14] = (a16_fP[12] - a16_fP[15]) * 0.541196f;
    a16_fQ[15] = (a16_fP[13] - a16_fP[14]) * 1.306563f;
    a16_fP[0] = a16_fQ[0] + a16_fQ[1];
    a16_fP[1] = (a16_fQ[0] - a16_fQ[1]) * 0.707107f;
    a16_fP[2] = a16_fQ[2] + a16_fQ[3];
    a16_fP[3] = (a16_fQ[2] - a16_fQ[3]) * 0.707107f;
    a16_fP[4] = a16_fQ[4] + a16_fQ[5];
    a16_fP[5] = (a16_fQ[4] - a16_fQ[5]) * 0.707107f;
    a16_fP[6] = a16_fQ[6] + a16_fQ[7];
    a16_fP[7] = (a16_fQ[6] - a16_fQ[7]) * 0.707107f;
    a16_fP[8] = a16_fQ[8] + a16_fQ[9];
    a16_fP[9] = (a16_fQ[8] - a16_fQ[9]) * 0.707107f;
    a16_fP[10] = a16_fQ[10] + a16_fQ[11];
    a16_fP[11] = (a16_fQ[10] - a16_fQ[11]) * 0.707107f;
    a16_fP[12] = a16_fQ[12] + a16_fQ[13];
    a16_fP[13] = (a16_fQ[12] - a16_fQ[13]) * 0.707107f;
    a16_fP[14] = a16_fQ[14] + a16_fQ[15];
    a16_fP[15] = (a16_fQ[14] - a16_fQ[15]) * 0.707107f;

    a32_fNew[19] = -(a32_fNew[4] = (a32_fNew[12] = a16_fP[7]) + a16_fP[5]) - a16_fP[6];
    a32_fNew[27] = -a16_fP[6] - a16_fP[7] - a16_fP[4];
    a32_fNew[6] = (a32_fNew[10] = (a32_fNew[14] = a16_fP[15]) + a16_fP[11]) + a16_fP[13];
    a32_fNew[17] = -(a32_fNew[2] = a16_fP[15] + a16_fP[13] + a16_fP[9]) - a16_fP[14];
    a32_fNew[21] = (fTmp1 = -a16_fP[14] - a16_fP[15] - a16_fP[10] - a16_fP[11]) - a16_fP[13];
    a32_fNew[29] = -a16_fP[14] - a16_fP[15] - a16_fP[12] - a16_fP[8];
    a32_fNew[25] = fTmp1 - a16_fP[12];
    a32_fNew[31] = -a16_fP[0];
    a32_fNew[0] = a16_fP[1];
    a32_fNew[23] = -(a32_fNew[8] = a16_fP[3]) - a16_fP[2];

    a16_fP[0] = (m_a32_fSamples[0] - m_a32_fSamples[31]) * 0.500603f;
    a16_fP[1] = (m_a32_fSamples[1] - m_a32_fSamples[30]) * 0.505471f;
    a16_fP[2] = (m_a32_fSamples[2] - m_a32_fSamples[29]) * 0.515447f;
    a16_fP[3] = (m_a32_fSamples[3] - m_a32_fSamples[28]) * 0.531043f;
    a16_fP[4] = (m_a32_fSamples[4] - m_a32_fSamples[27]) * 0.553104f;
    a16_fP[5] = (m_a32_fSamples[5] - m_a32_fSamples[26]) * 0.582935f;
    a16_fP[6] = (m_a32_fSamples[6] - m_a32_fSamples[25]) * 0.622504f;
    a16_fP[7] = (m_a32_fSamples[7] - m_a32_fSamples[24]) * 0.674808f;
    a16_fP[8] = (m_a32_fSamples[8] - m_a32_fSamples[23]) * 0.744536f;
    a16_fP[9] = (m_a32_fSamples[9] - m_a32_fSamples[22]) * 0.839350f;
    a16_fP[10] = (m_a32_fSamples[10] - m_a32_fSamples[21]) * 0.972568f;
    a16_fP[11] = (m_a32_fSamples[11] - m_a32_fSamples[20]) * 1.169440f;
    a16_fP[12] = (m_a32_fSamples[12] - m_a32_fSamples[19]) * 1.484165f;
    a16_fP[13] = (m_a32_fSamples[13] - m_a32_fSamples[18]) * 2.057781f;
    a16_fP[14] = (m_a32_fSamples[14] - m_a32_fSamples[17]) * 3.407608f;
    a16_fP[15] = (m_a32_fSamples[15] - m_a32_fSamples[16]) * 10.190008f;
    a16_fQ[0] = a16_fP[0] + a16_fP[15];
    a16_fQ[1] = a16_fP[1] + a16_fP[14];
    a16_fQ[2] = a16_fP[2] + a16_fP[13];
    a16_fQ[3] = a16_fP[3] + a16_fP[12];
    a16_fQ[4] = a16_fP[4] + a16_fP[11];
    a16_fQ[5] = a16_fP[5] + a16_fP[10];
    a16_fQ[6] = a16_fP[6] + a16_fP[9];
    a16_fQ[7] = a16_fP[7] + a16_fP[8];
    a16_fQ[8] = (a16_fP[0] - a16_fP[15]) * 0.502419f;
    a16_fQ[9] = (a16_fP[1] - a16_fP[14]) * 0.522499f;
    a16_fQ[10] = (a16_fP[2] - a16_fP[13]) * 0.566944f;
    a16_fQ[11] = (a16_fP[3] - a16_fP[12]) * 0.646822f;
    a16_fQ[12] = (a16_fP[4] - a16_fP[11]) * 0.788155f;
    a16_fQ[13] = (a16_fP[5] - a16_fP[10]) * 1.060678f;
    a16_fQ[14] = (a16_fP[6] - a16_fP[9]) * 1.722447f;
    a16_fQ[15] = (a16_fP[7] - a16_fP[8]) * 5.101149f;
    a16_fP[0] = a16_fQ[0] + a16_fQ[7];
    a16_fP[1] = a16_fQ[1] + a16_fQ[6];
    a16_fP[2] = a16_fQ[2] + a16_fQ[5];
    a16_fP[3] = a16_fQ[3] + a16_fQ[4];
    a16_fP[4] = (a16_fQ[0] - a16_fQ[7]) * 0.509796f;
    a16_fP[5] = (a16_fQ[1] - a16_fQ[6]) * 0.601345f;
    a16_fP[6] = (a16_fQ[2] - a16_fQ[5]) * 0.899976f;
    a16_fP[7] = (a16_fQ[3] - a16_fQ[4]) * 2.562915f;
    a16_fP[8] = a16_fQ[8] + a16_fQ[15];
    a16_fP[9] = a16_fQ[9] + a16_fQ[14];
    a16_fP[10] = a16_fQ[10] + a16_fQ[13];
    a16_fP[11] = a16_fQ[11] + a16_fQ[12];
    a16_fP[12] = (a16_fQ[8] - a16_fQ[15]) * 0.509796f;
    a16_fP[13] = (a16_fQ[9] - a16_fQ[14]) * 0.601345f;
    a16_fP[14] = (a16_fQ[10] - a16_fQ[13]) * 0.899976f;
    a16_fP[15] = (a16_fQ[11] - a16_fQ[12]) * 2.562915f;
    a16_fQ[0] = a16_fP[0] + a16_fP[3];
    a16_fQ[1] = a16_fP[1] + a16_fP[2];
    a16_fQ[2] = (a16_fP[0] - a16_fP[3]) * 0.541196f;
    a16_fQ[3] = (a16_fP[1] - a16_fP[2]) * 1.306563f;
    a16_fQ[4] = a16_fP[4] + a16_fP[7];
    a16_fQ[5] = a16_fP[5] + a16_fP[6];
    a16_fQ[6] = (a16_fP[4] - a16_fP[7]) * 0.541196f;
    a16_fQ[7] = (a16_fP[5] - a16_fP[6]) * 1.306563f;
    a16_fQ[8] = a16_fP[8] + a16_fP[11];
    a16_fQ[9] = a16_fP[9] + a16_fP[10];
    a16_fQ[10] = (a16_fP[8] - a16_fP[11]) * 0.541196f;
    a16_fQ[11] = (a16_fP[9] - a16_fP[10]) * 1.306563f;
    a16_fQ[12] = a16_fP[12] + a16_fP[15];
    a16_fQ[13] = a16_fP[13] + a16_fP[14];
    a16_fQ[14] = (a16_fP[12] - a16_fP[15]) * 0.541196f;
    a16_fQ[15] = (a16_fP[13] - a16_fP[14]) * 1.306563f;
    a16_fP[0] = a16_fQ[0] + a16_fQ[1];
    a16_fP[1] = (a16_fQ[0] - a16_fQ[1]) * 0.707107f;
    a16_fP[2] = a16_fQ[2] + a16_fQ[3];
    a16_fP[3] = (a16_fQ[2] - a16_fQ[3]) * 0.707107f;
    a16_fP[4] = a16_fQ[4] + a16_fQ[5];
    a16_fP[5] = (a16_fQ[4] - a16_fQ[5]) * 0.707107f;
    a16_fP[6] = a16_fQ[6] + a16_fQ[7];
    a16_fP[7] = (a16_fQ[6] - a16_fQ[7]) * 0.707107f;
    a16_fP[8] = a16_fQ[8] + a16_fQ[9];
    a16_fP[9] = (a16_fQ[8] - a16_fQ[9]) * 0.707107f;
    a16_fP[10] = a16_fQ[10] + a16_fQ[11];
    a16_fP[11] = (a16_fQ[10] - a16_fQ[11]) * 0.707107f;
    a16_fP[12] = a16_fQ[12] + a16_fQ[13];
    a16_fP[13] = (a16_fQ[12] - a16_fQ[13]) * 0.707107f;
    a16_fP[14] = a16_fQ[14] + a16_fQ[15];
    a16_fP[15] = (a16_fQ[14] - a16_fQ[15]) * 0.707107f;

    a32_fNew[5] = (a32_fNew[11] = (a32_fNew[13] = (a32_fNew[15] = a16_fP[15]) + a16_fP[7]) + a16_fP[11]) + a16_fP[5] + a16_fP[13];
    a32_fNew[7] = (a32_fNew[9] = a16_fP[15] + a16_fP[11] + a16_fP[3]) + a16_fP[13];
    a32_fNew[16] = -(a32_fNew[1] = (fTmp1 = a16_fP[13] + a16_fP[15] + a16_fP[9]) + a16_fP[1]) - a16_fP[14];
    a32_fNew[18] = -(a32_fNew[3] = fTmp1 + a16_fP[5] + a16_fP[7]) - a16_fP[6] - a16_fP[14];
    a32_fNew[22] = (fTmp1 = -a16_fP[10] - a16_fP[11] - a16_fP[14] - a16_fP[15]) - a16_fP[13] - a16_fP[2] - a16_fP[3];
    a32_fNew[20] = fTmp1 - a16_fP[13] - a16_fP[5] - a16_fP[6] - a16_fP[7];
    a32_fNew[24] = fTmp1 - a16_fP[12] - a16_fP[2] - a16_fP[3];
    a32_fNew[26] = fTmp1 - a16_fP[12] - (fTmp2 = a16_fP[4] + a16_fP[6] + a16_fP[7]);
    a32_fNew[30] = (fTmp1 = -a16_fP[8] - a16_fP[12] - a16_fP[14] - a16_fP[15]) - a16_fP[0];
    a32_fNew[28] = fTmp1 - fTmp2;

    p_fDest = m_p_fV + m_uiPos;
    p_fDest[0] = a32_fNew[0];
    p_fDest[16] = a32_fNew[1];
    p_fDest[32] = a32_fNew[2];
    p_fDest[48] = a32_fNew[3];
    p_fDest[64] = a32_fNew[4];
    p_fDest[80] = a32_fNew[5];
    p_fDest[96] = a32_fNew[6];
    p_fDest[112] = a32_fNew[7];
    p_fDest[128] = a32_fNew[8];
    p_fDest[144] = a32_fNew[9];
    p_fDest[160] = a32_fNew[10];
    p_fDest[176] = a32_fNew[11];
    p_fDest[192] = a32_fNew[12];
    p_fDest[208] = a32_fNew[13];
    p_fDest[224] = a32_fNew[14];
    p_fDest[240] = a32_fNew[15];
    p_fDest[256] = 0.0f;
    p_fDest[272] = -a32_fNew[15];
    p_fDest[288] = -a32_fNew[14];
    p_fDest[304] = -a32_fNew[13];
    p_fDest[320] = -a32_fNew[12];
    p_fDest[336] = -a32_fNew[11];
    p_fDest[352] = -a32_fNew[10];
    p_fDest[368] = -a32_fNew[9];
    p_fDest[384] = -a32_fNew[8];
    p_fDest[400] = -a32_fNew[7];
    p_fDest[416] = -a32_fNew[6];
    p_fDest[432] = -a32_fNew[5];
    p_fDest[448] = -a32_fNew[4];
    p_fDest[464] = -a32_fNew[3];
    p_fDest[480] = -a32_fNew[2];
    p_fDest[496] = -a32_fNew[1];

    p_fDest = ((m_p_fV == m_a512_fV1) ? m_a512_fV2 : m_a512_fV1) + m_uiPos;
    p_fDest[0] = -a32_fNew[0];
    p_fDest[16] = a32_fNew[16];
    p_fDest[32] = a32_fNew[17];
    p_fDest[48] = a32_fNew[18];
    p_fDest[64] = a32_fNew[19];
    p_fDest[80] = a32_fNew[20];
    p_fDest[96] = a32_fNew[21];
    p_fDest[112] = a32_fNew[22];
    p_fDest[128] = a32_fNew[23];
    p_fDest[144] = a32_fNew[24];
    p_fDest[160] = a32_fNew[25];
    p_fDest[176] = a32_fNew[26];
    p_fDest[192] = a32_fNew[27];
    p_fDest[208] = a32_fNew[28];
    p_fDest[224] = a32_fNew[29];
    p_fDest[240] = a32_fNew[30];
    p_fDest[256] = a32_fNew[31];
    p_fDest[272] = a32_fNew[30];
    p_fDest[288] = a32_fNew[29];
    p_fDest[304] = a32_fNew[28];
    p_fDest[320] = a32_fNew[27];
    p_fDest[336] = a32_fNew[26];
    p_fDest[352] = a32_fNew[25];
    p_fDest[368] = a32_fNew[24];
    p_fDest[384] = a32_fNew[23];
    p_fDest[400] = a32_fNew[22];
    p_fDest[416] = a32_fNew[21];
    p_fDest[432] = a32_fNew[20];
    p_fDest[448] = a32_fNew[19];
    p_fDest[464] = a32_fNew[18];
    p_fDest[480] = a32_fNew[17];
    p_fDest[496] = a32_fNew[16];
}

void usnd::CUnknown00497730::FUN_00498620(CUnknown004975B0 *po_Buffer)
{
    const float *p_fV = m_p_fV;

    switch (m_uiPos)
    {
    case 0:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[0] * p_fD[0]) + (p_fV[15] * p_fD[1]) + (p_fV[14] * p_fD[2]) + (p_fV[13] * p_fD[3]) +
                (p_fV[12] * p_fD[4]) + (p_fV[11] * p_fD[5]) + (p_fV[10] * p_fD[6]) + (p_fV[9] * p_fD[7]) +
                (p_fV[8] * p_fD[8]) + (p_fV[7] * p_fD[9]) + (p_fV[6] * p_fD[10]) + (p_fV[5] * p_fD[11]) +
                (p_fV[4] * p_fD[12]) + (p_fV[3] * p_fD[13]) + (p_fV[2] * p_fD[14]) + (p_fV[1] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 1:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[1] * p_fD[0]) + (p_fV[0] * p_fD[1]) + (p_fV[15] * p_fD[2]) + (p_fV[14] * p_fD[3]) +
                (p_fV[13] * p_fD[4]) + (p_fV[12] * p_fD[5]) + (p_fV[11] * p_fD[6]) + (p_fV[10] * p_fD[7]) +
                (p_fV[9] * p_fD[8]) + (p_fV[8] * p_fD[9]) + (p_fV[7] * p_fD[10]) + (p_fV[6] * p_fD[11]) +
                (p_fV[5] * p_fD[12]) + (p_fV[4] * p_fD[13]) + (p_fV[3] * p_fD[14]) + (p_fV[2] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 2:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[2] * p_fD[0]) + (p_fV[1] * p_fD[1]) + (p_fV[0] * p_fD[2]) + (p_fV[15] * p_fD[3]) +
                (p_fV[14] * p_fD[4]) + (p_fV[13] * p_fD[5]) + (p_fV[12] * p_fD[6]) + (p_fV[11] * p_fD[7]) +
                (p_fV[10] * p_fD[8]) + (p_fV[9] * p_fD[9]) + (p_fV[8] * p_fD[10]) + (p_fV[7] * p_fD[11]) +
                (p_fV[6] * p_fD[12]) + (p_fV[5] * p_fD[13]) + (p_fV[4] * p_fD[14]) + (p_fV[3] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 3:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[3] * p_fD[0]) + (p_fV[2] * p_fD[1]) + (p_fV[1] * p_fD[2]) + (p_fV[0] * p_fD[3]) +
                (p_fV[15] * p_fD[4]) + (p_fV[14] * p_fD[5]) + (p_fV[13] * p_fD[6]) + (p_fV[12] * p_fD[7]) +
                (p_fV[11] * p_fD[8]) + (p_fV[10] * p_fD[9]) + (p_fV[9] * p_fD[10]) + (p_fV[8] * p_fD[11]) +
                (p_fV[7] * p_fD[12]) + (p_fV[6] * p_fD[13]) + (p_fV[5] * p_fD[14]) + (p_fV[4] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 4:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[4] * p_fD[0]) + (p_fV[3] * p_fD[1]) + (p_fV[2] * p_fD[2]) + (p_fV[1] * p_fD[3]) +
                (p_fV[0] * p_fD[4]) + (p_fV[15] * p_fD[5]) + (p_fV[14] * p_fD[6]) + (p_fV[13] * p_fD[7]) +
                (p_fV[12] * p_fD[8]) + (p_fV[11] * p_fD[9]) + (p_fV[10] * p_fD[10]) + (p_fV[9] * p_fD[11]) +
                (p_fV[8] * p_fD[12]) + (p_fV[7] * p_fD[13]) + (p_fV[6] * p_fD[14]) + (p_fV[5] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 5:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[5] * p_fD[0]) + (p_fV[4] * p_fD[1]) + (p_fV[3] * p_fD[2]) + (p_fV[2] * p_fD[3]) +
                (p_fV[1] * p_fD[4]) + (p_fV[0] * p_fD[5]) + (p_fV[15] * p_fD[6]) + (p_fV[14] * p_fD[7]) +
                (p_fV[13] * p_fD[8]) + (p_fV[12] * p_fD[9]) + (p_fV[11] * p_fD[10]) + (p_fV[10] * p_fD[11]) +
                (p_fV[9] * p_fD[12]) + (p_fV[8] * p_fD[13]) + (p_fV[7] * p_fD[14]) + (p_fV[6] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 6:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[6] * p_fD[0]) + (p_fV[5] * p_fD[1]) + (p_fV[4] * p_fD[2]) + (p_fV[3] * p_fD[3]) +
                (p_fV[2] * p_fD[4]) + (p_fV[1] * p_fD[5]) + (p_fV[0] * p_fD[6]) + (p_fV[15] * p_fD[7]) +
                (p_fV[14] * p_fD[8]) + (p_fV[13] * p_fD[9]) + (p_fV[12] * p_fD[10]) + (p_fV[11] * p_fD[11]) +
                (p_fV[10] * p_fD[12]) + (p_fV[9] * p_fD[13]) + (p_fV[8] * p_fD[14]) + (p_fV[7] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 7:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[7] * p_fD[0]) + (p_fV[6] * p_fD[1]) + (p_fV[5] * p_fD[2]) + (p_fV[4] * p_fD[3]) +
                (p_fV[3] * p_fD[4]) + (p_fV[2] * p_fD[5]) + (p_fV[1] * p_fD[6]) + (p_fV[0] * p_fD[7]) +
                (p_fV[15] * p_fD[8]) + (p_fV[14] * p_fD[9]) + (p_fV[13] * p_fD[10]) + (p_fV[12] * p_fD[11]) +
                (p_fV[11] * p_fD[12]) + (p_fV[10] * p_fD[13]) + (p_fV[9] * p_fD[14]) + (p_fV[8] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 8:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[8] * p_fD[0]) + (p_fV[7] * p_fD[1]) + (p_fV[6] * p_fD[2]) + (p_fV[5] * p_fD[3]) +
                (p_fV[4] * p_fD[4]) + (p_fV[3] * p_fD[5]) + (p_fV[2] * p_fD[6]) + (p_fV[1] * p_fD[7]) +
                (p_fV[0] * p_fD[8]) + (p_fV[15] * p_fD[9]) + (p_fV[14] * p_fD[10]) + (p_fV[13] * p_fD[11]) +
                (p_fV[12] * p_fD[12]) + (p_fV[11] * p_fD[13]) + (p_fV[10] * p_fD[14]) + (p_fV[9] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 9:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[9] * p_fD[0]) + (p_fV[8] * p_fD[1]) + (p_fV[7] * p_fD[2]) + (p_fV[6] * p_fD[3]) +
                (p_fV[5] * p_fD[4]) + (p_fV[4] * p_fD[5]) + (p_fV[3] * p_fD[6]) + (p_fV[2] * p_fD[7]) +
                (p_fV[1] * p_fD[8]) + (p_fV[0] * p_fD[9]) + (p_fV[15] * p_fD[10]) + (p_fV[14] * p_fD[11]) +
                (p_fV[13] * p_fD[12]) + (p_fV[12] * p_fD[13]) + (p_fV[11] * p_fD[14]) + (p_fV[10] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 10:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[10] * p_fD[0]) + (p_fV[9] * p_fD[1]) + (p_fV[8] * p_fD[2]) + (p_fV[7] * p_fD[3]) +
                (p_fV[6] * p_fD[4]) + (p_fV[5] * p_fD[5]) + (p_fV[4] * p_fD[6]) + (p_fV[3] * p_fD[7]) +
                (p_fV[2] * p_fD[8]) + (p_fV[1] * p_fD[9]) + (p_fV[0] * p_fD[10]) + (p_fV[15] * p_fD[11]) +
                (p_fV[14] * p_fD[12]) + (p_fV[13] * p_fD[13]) + (p_fV[12] * p_fD[14]) + (p_fV[11] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 11:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[11] * p_fD[0]) + (p_fV[10] * p_fD[1]) + (p_fV[9] * p_fD[2]) + (p_fV[8] * p_fD[3]) +
                (p_fV[7] * p_fD[4]) + (p_fV[6] * p_fD[5]) + (p_fV[5] * p_fD[6]) + (p_fV[4] * p_fD[7]) +
                (p_fV[3] * p_fD[8]) + (p_fV[2] * p_fD[9]) + (p_fV[1] * p_fD[10]) + (p_fV[0] * p_fD[11]) +
                (p_fV[15] * p_fD[12]) + (p_fV[14] * p_fD[13]) + (p_fV[13] * p_fD[14]) + (p_fV[12] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 12:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[12] * p_fD[0]) + (p_fV[11] * p_fD[1]) + (p_fV[10] * p_fD[2]) + (p_fV[9] * p_fD[3]) +
                (p_fV[8] * p_fD[4]) + (p_fV[7] * p_fD[5]) + (p_fV[6] * p_fD[6]) + (p_fV[5] * p_fD[7]) +
                (p_fV[4] * p_fD[8]) + (p_fV[3] * p_fD[9]) + (p_fV[2] * p_fD[10]) + (p_fV[1] * p_fD[11]) +
                (p_fV[0] * p_fD[12]) + (p_fV[15] * p_fD[13]) + (p_fV[14] * p_fD[14]) + (p_fV[13] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 13:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[13] * p_fD[0]) + (p_fV[12] * p_fD[1]) + (p_fV[11] * p_fD[2]) + (p_fV[10] * p_fD[3]) +
                (p_fV[9] * p_fD[4]) + (p_fV[8] * p_fD[5]) + (p_fV[7] * p_fD[6]) + (p_fV[6] * p_fD[7]) +
                (p_fV[5] * p_fD[8]) + (p_fV[4] * p_fD[9]) + (p_fV[3] * p_fD[10]) + (p_fV[2] * p_fD[11]) +
                (p_fV[1] * p_fD[12]) + (p_fV[0] * p_fD[13]) + (p_fV[15] * p_fD[14]) + (p_fV[14] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 14:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[14] * p_fD[0]) + (p_fV[13] * p_fD[1]) + (p_fV[12] * p_fD[2]) + (p_fV[11] * p_fD[3]) +
                (p_fV[10] * p_fD[4]) + (p_fV[9] * p_fD[5]) + (p_fV[8] * p_fD[6]) + (p_fV[7] * p_fD[7]) +
                (p_fV[6] * p_fD[8]) + (p_fV[5] * p_fD[9]) + (p_fV[4] * p_fD[10]) + (p_fV[3] * p_fD[11]) +
                (p_fV[2] * p_fD[12]) + (p_fV[1] * p_fD[13]) + (p_fV[0] * p_fD[14]) + (p_fV[15] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    case 15:
    {
        const float *p_fD = gs_a512_fWindow;

        while (p_fD < gs_a512_fWindow + 512)
        {
            double fSample = (p_fV[15] * p_fD[0]) + (p_fV[14] * p_fD[1]) + (p_fV[13] * p_fD[2]) + (p_fV[12] * p_fD[3]) +
                (p_fV[11] * p_fD[4]) + (p_fV[10] * p_fD[5]) + (p_fV[9] * p_fD[6]) + (p_fV[8] * p_fD[7]) +
                (p_fV[7] * p_fD[8]) + (p_fV[6] * p_fD[9]) + (p_fV[5] * p_fD[10]) + (p_fV[4] * p_fD[11]) +
                (p_fV[3] * p_fD[12]) + (p_fV[2] * p_fD[13]) + (p_fV[1] * p_fD[14]) + (p_fV[0] * p_fD[15]);

            po_Buffer->f_vAppend(m_uiChannel, fSample);
            p_fD += 16;
            p_fV += 16;
        }
        break;
    }
    }
}

void usnd::CUnknown00497730::FUN_00499280(CUnknown004975B0 *po_Buffer)
{
    FUN_004977C0();
    FUN_00498620(po_Buffer);
    m_uiPos = (m_uiPos + 1) & 0xF;
    m_p_fV = (m_p_fV == m_a512_fV1) ? m_a512_fV2 : m_a512_fV1;
    for (float *p_f = m_a32_fSamples + 32; p_f > m_a32_fSamples;)
        *--p_f = 0.0f;
}
