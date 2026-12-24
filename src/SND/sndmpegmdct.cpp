#include "SND/sndmpeg.hpp"

using namespace usnd;

static const float gs_a4a36_fWindow[4][36] =
{
    {
        -0.016141215f, -0.05360318f, -0.100707136f, -0.16280818f, -0.5f, -0.38388735f,
        -0.6206114f, -1.1659756f, -3.8720753f, -4.225629f, -1.519529f, -0.97416484f,
        -0.73744076f, -1.2071068f, -0.5163616f, -0.45426053f, -0.40715656f, -0.3696946f,
        -0.3387627f, -0.31242222f, -0.28939587f, -0.26880082f, -0.5f, -0.23251417f,
        -0.21596715f, -0.20004979f, -0.18449493f, -0.16905846f, -0.15350361f, -0.13758625f,
        -0.12103922f, -0.20710678f, -0.084752575f, -0.06415752f, -0.041131172f, -0.014790705f,
    },
    {
        -0.016141215f, -0.05360318f, -0.100707136f, -0.16280818f, -0.5f, -0.38388735f,
        -0.6206114f, -1.1659756f, -3.8720753f, -4.225629f, -1.519529f, -0.97416484f,
        -0.73744076f, -1.2071068f, -0.5163616f, -0.45426053f, -0.40715656f, -0.3696946f,
        -0.33908543f, -0.3151181f, -0.29642227f, -0.28184548f, -0.5411961f, -0.2621323f,
        -0.25387916f, -0.2329629f, -0.19852729f, -0.15233535f, -0.0964964f, -0.03342383f,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    },
    {
        -0.0483008f, -0.15715657f, -0.28325045f, -0.42953748f, -1.2071068f, -0.8242648f,
        -1.1451749f, -1.769529f, -4.5470223f, -3.489053f, -0.7329629f, -0.15076515f,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    },
    {
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -0.15076514f, -0.7329629f, -3.489053f, -4.5470223f, -1.769529f, -1.1451749f,
        -0.8313774f, -1.306563f, -0.54142016f, -0.46528974f, -0.4106699f, -0.3700468f,
        -0.3387627f, -0.31242222f, -0.28939587f, -0.26880082f, -0.5f, -0.23251417f,
        -0.21596715f, -0.20004979f, -0.18449493f, -0.16905846f, -0.15350361f, -0.13758625f,
        -0.12103922f, -0.20710678f, -0.084752575f, -0.06415752f, -0.041131172f, -0.014790705f,
    },
};

void usnd::FUN_0049AA50(float *p_fIn, float *p_fOut, int iBlockType)
{
    float a18_f[18];
    float fSave;
    float fP1;
    float fP2;
    float fSum;
    int   i;
    int   j;

    if (iBlockType == 2)
    {
        for (i = 0; i < 36; i += 9)
        {
            p_fOut[i] = p_fOut[i + 1] = p_fOut[i + 2] = p_fOut[i + 3] = p_fOut[i + 4] = p_fOut[i + 5] = p_fOut[i + 6] = p_fOut[i + 7] = p_fOut[i + 8] = 0.0f;
        }
        j = 0;
        for (i = 0; i < 3; i++)
        {
            p_fIn[15 + i] += p_fIn[12 + i];
            p_fIn[12 + i] += p_fIn[9 + i];
            p_fIn[9 + i] += p_fIn[6 + i];
            p_fIn[6 + i] += p_fIn[3 + i];
            p_fIn[3 + i] += p_fIn[i];
            p_fIn[15 + i] += p_fIn[9 + i];
            p_fIn[9 + i] += p_fIn[3 + i];

            fP2 = p_fIn[12 + i] * 0.5f;
            fP1 = p_fIn[6 + i] * 0.866025403f;
            fSum = p_fIn[i] + fP2;
            a18_f[1] = p_fIn[i] - p_fIn[12 + i];
            a18_f[0] = fSum + fP1;
            a18_f[2] = fSum - fP1;

            fP2 = p_fIn[15 + i] * 0.5f;
            fP1 = p_fIn[9 + i] * 0.866025403f;
            fSum = p_fIn[3 + i] + fP2;
            a18_f[4] = p_fIn[3 + i] - p_fIn[15 + i];
            a18_f[5] = fSum + fP1;
            a18_f[3] = fSum - fP1;

            a18_f[3] *= 1.931851653f;
            a18_f[4] *= 0.707106781f;
            a18_f[5] *= 0.517638090f;

            fSave = a18_f[0];
            a18_f[0] += a18_f[5];
            a18_f[5] = fSave - a18_f[5];
            fSave = a18_f[1];
            a18_f[1] += a18_f[4];
            a18_f[4] = fSave - a18_f[4];
            fSave = a18_f[2];
            a18_f[2] += a18_f[3];
            a18_f[3] = fSave - a18_f[3];

            a18_f[0] *= 0.504314480f;
            a18_f[1] *= 0.541196100f;
            a18_f[2] *= 0.630236207f;
            a18_f[3] *= 0.821339815f;
            a18_f[4] *= 1.306562965f;
            a18_f[5] *= 3.830648788f;

            a18_f[8] = -a18_f[0] * 0.793353340f;
            a18_f[9] = -a18_f[0] * 0.608761429f;
            a18_f[7] = -a18_f[1] * 0.923879532f;
            a18_f[10] = -a18_f[1] * 0.382683432f;
            a18_f[6] = -a18_f[2] * 0.991444861f;
            a18_f[11] = -a18_f[2] * 0.130526192f;
            a18_f[0] = a18_f[3];
            a18_f[1] = a18_f[4] * 0.382683432f;
            a18_f[2] = a18_f[5] * 0.608761429f;
            a18_f[3] = -a18_f[5] * 0.793353340f;
            a18_f[4] = -a18_f[4] * 0.923879532f;
            a18_f[5] = -a18_f[0] * 0.991444861f;
            a18_f[0] *= 0.130526192f;

            p_fOut[j + 6] += a18_f[0];
            p_fOut[j + 7] += a18_f[1];
            p_fOut[j + 8] += a18_f[2];
            p_fOut[j + 9] += a18_f[3];
            p_fOut[j + 10] += a18_f[4];
            p_fOut[j + 11] += a18_f[5];
            p_fOut[j + 12] += a18_f[6];
            p_fOut[j + 13] += a18_f[7];
            p_fOut[j + 14] += a18_f[8];
            p_fOut[j + 15] += a18_f[9];
            p_fOut[j + 16] += a18_f[10];
            p_fOut[j + 17] += a18_f[11];
            j += 6;
        }
    }
    else
    {
        const float *p_fWindow;
        float fI00;
        float fIip12;
        float fI66;
        float fE;
        float fO;
        float fA0;
        float fA1;
        float fA2;
        float fA3;
        float fA4;
        float fB0;
        float fB1;
        float fB2;
        float fB3;
        float fC0;
        float fC1;
        float fC2;
        float fC3;
        float fC4;
        float fD0;
        float fD1;
        float fD2;
        float fD3;

        p_fIn[17] = p_fIn[17] + (p_fIn[16]);
        p_fIn[16] += p_fIn[15];
        p_fIn[15] += p_fIn[14];
        p_fIn[14] += p_fIn[13];
        p_fIn[13] += p_fIn[12];
        p_fIn[12] += p_fIn[11];
        p_fIn[11] += p_fIn[10];
        p_fIn[10] += p_fIn[9];
        p_fIn[9] += p_fIn[8];
        p_fIn[8] += p_fIn[7];
        p_fIn[7] += p_fIn[6];
        p_fIn[6] += p_fIn[5];
        p_fIn[5] += p_fIn[4];
        p_fIn[4] += p_fIn[3];
        p_fIn[3] += p_fIn[2];
        p_fIn[2] = p_fIn[2] + (double)p_fIn[1];
        p_fIn[1] = p_fIn[1] + (double)p_fIn[0];

        p_fIn[17] += p_fIn[15];
        p_fIn[15] += p_fIn[13];
        p_fIn[13] += p_fIn[11];
        p_fIn[11] += p_fIn[9];
        p_fIn[9] += p_fIn[7];
        p_fIn[7] += p_fIn[5];
        p_fIn[5] = p_fIn[5] + (double)p_fIn[3];
        p_fIn[3] = p_fIn[3] + (p_fIn[1]);

        fI00 = p_fIn[0] + p_fIn[0];
        fIip12 = fI00 + p_fIn[12];
        fA0 = fIip12 + p_fIn[4] * 1.8793852415718f + p_fIn[8] * 1.532088886238f + p_fIn[16] * 0.34729635533386f;
        fA1 = fI00 + p_fIn[4] - p_fIn[8] - p_fIn[12] - p_fIn[12] - p_fIn[16];
        fA2 = fIip12 - p_fIn[4] * 0.34729635533386f - p_fIn[8] * 1.8793852415718f + p_fIn[16] * 1.532088886238f;
        fA3 = fIip12 - p_fIn[4] * 1.532088886238f + p_fIn[8] * 0.34729635533386f - p_fIn[16] * 1.8793852415718f;
        fA4 = p_fIn[0] - p_fIn[4] + p_fIn[8] - p_fIn[12] + p_fIn[16];
        fI66 = p_fIn[6] * 1.732050808f;
        fB0 = p_fIn[2] * 1.9696155060244f + fI66 + p_fIn[10] * 1.2855752193731f + p_fIn[14] * 0.68404028665134f;
        fB1 = (p_fIn[2] - p_fIn[10] - p_fIn[14]) * 1.732050808f;
        fB2 = p_fIn[2] * 1.2855752193731f - fI66 - p_fIn[10] * 0.68404028665134f + p_fIn[14] * 1.9696155060244f;
        fB3 = p_fIn[2] * 0.68404028665134f - fI66 + p_fIn[10] * 1.9696155060244f - p_fIn[14] * 1.2855752193731f;

        fI00 = p_fIn[1] + p_fIn[1];
        fIip12 = fI00 + p_fIn[13];
        fC0 = fIip12 + p_fIn[5] * 1.8793852415718f + p_fIn[9] * 1.532088886238f + p_fIn[17] * 0.34729635533386f;
        fC1 = fI00 + p_fIn[5] - p_fIn[9] - p_fIn[13] - p_fIn[13] - p_fIn[17];
        fC2 = fIip12 - p_fIn[5] * 0.34729635533386f - p_fIn[9] * 1.8793852415718f + p_fIn[17] * 1.532088886238f;
        fC3 = fIip12 - p_fIn[5] * 1.532088886238f + p_fIn[9] * 0.34729635533386f - p_fIn[17] * 1.8793852415718f;
        fC4 = (p_fIn[1] - p_fIn[5] + p_fIn[9] - p_fIn[13] + p_fIn[17]) * 0.707106781f;
        fI66 = p_fIn[7] * 1.732050808f;
        fD0 = p_fIn[3] * 1.9696155060244f + fI66 + p_fIn[11] * 1.2855752193731f + p_fIn[15] * 0.68404028665134f;
        fD1 = (p_fIn[3] - p_fIn[11] - p_fIn[15]) * 1.732050808f;
        fD2 = p_fIn[3] * 1.2855752193731f - fI66 - p_fIn[11] * 0.68404028665134f + p_fIn[15] * 1.9696155060244f;
        fD3 = p_fIn[3] * 0.68404028665134f - fI66 + p_fIn[11] * 1.9696155060244f - p_fIn[15] * 1.2855752193731f;

        fE = fA0 + fB0;
        fO = (fC0 + fD0) * 0.501909918f;
        a18_f[0] = fE + fO;
        a18_f[17] = fE - fO;
        fE = fA1 + fB1;
        fO = (fC1 + fD1) * 0.517638090f;
        a18_f[1] = fE + fO;
        a18_f[16] = fE - fO;
        fE = fA2 + fB2;
        fO = (fC2 + fD2) * 0.551688959f;
        a18_f[2] = fE + fO;
        a18_f[15] = fE - fO;
        fE = fA3 + fB3;
        fO = (fC3 + fD3) * 0.610387294f;
        a18_f[3] = fE + fO;
        a18_f[14] = fE - fO;
        a18_f[4] = fA4 + fC4;
        a18_f[13] = fA4 - fC4;
        fE = fA3 - fB3;
        fO = (fC3 - fD3) * 0.871723397f;
        a18_f[5] = fE + fO;
        a18_f[12] = fE - fO;
        fE = fA2 - fB2;
        fO = (fC2 - fD2) * 1.183100792f;
        a18_f[6] = fE + fO;
        a18_f[11] = fE - fO;
        fE = fA1 - fB1;
        fO = (fC1 - fD1) * 1.931851653f;
        a18_f[7] = fE + fO;
        a18_f[10] = fE - fO;
        fE = fA0 - fB0;
        fO = (fC0 - fD0) * 5.736856623f;
        a18_f[8] = fE + fO;
        a18_f[9] = fE - fO;

        p_fWindow = gs_a4a36_fWindow[iBlockType];
        p_fOut[0] = -a18_f[9] * p_fWindow[0];
        p_fOut[1] = -a18_f[10] * p_fWindow[1];
        p_fOut[2] = -a18_f[11] * p_fWindow[2];
        p_fOut[3] = -a18_f[12] * p_fWindow[3];
        p_fOut[4] = -a18_f[13] * p_fWindow[4];
        p_fOut[5] = -a18_f[14] * p_fWindow[5];
        p_fOut[6] = -a18_f[15] * p_fWindow[6];
        p_fOut[7] = -a18_f[16] * p_fWindow[7];
        p_fOut[8] = -a18_f[17] * p_fWindow[8];
        p_fOut[9] = a18_f[17] * p_fWindow[9];
        p_fOut[10] = a18_f[16] * p_fWindow[10];
        p_fOut[11] = a18_f[15] * p_fWindow[11];
        p_fOut[12] = a18_f[14] * p_fWindow[12];
        p_fOut[13] = a18_f[13] * p_fWindow[13];
        p_fOut[14] = a18_f[12] * p_fWindow[14];
        p_fOut[15] = a18_f[11] * p_fWindow[15];
        p_fOut[16] = a18_f[10] * p_fWindow[16];
        p_fOut[17] = a18_f[9] * p_fWindow[17];
        p_fOut[18] = a18_f[8] * p_fWindow[18];
        p_fOut[19] = a18_f[7] * p_fWindow[19];
        p_fOut[20] = a18_f[6] * p_fWindow[20];
        p_fOut[21] = a18_f[5] * p_fWindow[21];
        p_fOut[22] = a18_f[4] * p_fWindow[22];
        p_fOut[23] = a18_f[3] * p_fWindow[23];
        p_fOut[24] = a18_f[2] * p_fWindow[24];
        p_fOut[25] = a18_f[1] * p_fWindow[25];
        p_fOut[26] = a18_f[0] * p_fWindow[26];
        p_fOut[27] = a18_f[0] * p_fWindow[27];
        p_fOut[28] = a18_f[1] * p_fWindow[28];
        p_fOut[29] = a18_f[2] * p_fWindow[29];
        p_fOut[30] = a18_f[3] * p_fWindow[30];
        p_fOut[31] = a18_f[4] * p_fWindow[31];
        p_fOut[32] = a18_f[5] * p_fWindow[32];
        p_fOut[33] = a18_f[6] * p_fWindow[33];
        p_fOut[34] = a18_f[7] * p_fWindow[34];
        p_fOut[35] = a18_f[8] * p_fWindow[35];
    }
}
