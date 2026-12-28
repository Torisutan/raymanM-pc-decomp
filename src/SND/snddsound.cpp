#include "SND/sndcwavresdata.hpp"

using namespace usnd;

static const long DAT_00583F90[128] =
{
    -10000, -4216, -3632, -3284, -3035, -2841, -2682, -2547, -2431, -2327, -2235, -2152,
    -2075, -2005, -1940, -1880, -1823, -1770, -1720, -1672, -1627, -1584, -1543, -1504,
    -1467, -1431, -1396, -1363, -1331, -1300, -1271, -1242, -1214, -1187, -1160, -1135,
    -1110, -1086, -1063, -1040, -1017, -996, -974, -954, -934, -914, -894, -875,
    -857, -839, -821, -804, -786, -770, -753, -737, -721, -706, -690, -675,
    -660, -646, -632, -618, -604, -590, -577, -563, -550, -537, -525, -512,
    -500, -488, -476, -464, -452, -441, -429, -418, -407, -396, -385, -375,
    -364, -354, -343, -333, -323, -313, -303, -294, -284, -274, -265, -256,
    -247, -237, -228, -219, -211, -202, -193, -185, -176, -168, -159, -151,
    -143, -135, -127, -119, -111, -103, -95, -87, -80, -72, -65, -57,
    -50, -43, -35, -28, -21, -14, -7, 0
};
static const long DAT_00584190[129] =
{
    -9999, -8801, -7414, -6603, -6027, -5580, -5214, -4904, -4636, -4398, -4186, -3993,
    -3817, -3654, -3503, -3362, -3230, -3105, -2987, -2875, -2769, -2667, -2569, -2476,
    -2386, -2299, -2215, -2134, -2056, -1979, -1905, -1833, -1763, -1694, -1627, -1562,
    -1497, -1435, -1373, -1312, -1253, -1194, -1137, -1080, -1024, -968, -914, -860,
    -806, -754, -701, -649, -598, -547, -496, -445, -395, -345, -296, -246,
    -197, -147, -98, -49, 0, 49, 98, 147, 197, 246, 296, 345,
    395, 445, 496, 547, 598, 649, 701, 754, 806, 860, 914, 968,
    1024, 1080, 1137, 1194, 1253, 1312, 1373, 1435, 1497, 1562, 1627, 1694,
    1763, 1833, 1905, 1979, 2056, 2134, 2215, 2299, 2386, 2476, 2569, 2667,
    2769, 2875, 2987, 3105, 3230, 3362, 3503, 3654, 3817, 3993, 4186, 4398,
    4636, 4904, 5214, 5580, 6027, 6603, 7414, 8801, 9999
};

static IDirectSound8      *DAT_00626C98 = NULL;
static IDirectSoundBuffer *DAT_00626C9C = NULL;
static DSCAPS              DAT_00626C38;
static HANDLE              DAT_00626CAC;
unsigned int               DAT_005B1DFC = 44100;

long usnd::FUN_0046E4A0(float f_Volume)
{
    return DAT_00583F90[-(int)(f_Volume * -127.0f)];
}

long usnd::FUN_0046E4C0(float f_Pan)
{
    return DAT_00584190[-(int)(f_Pan * -128.0f)];
}

bool usnd::FUN_0046E4E0(HWND hWnd, WAVEFORMATEX *p_stFormat)
{
    DWORD ulCertified;

    if (DAT_00626C98)
    {
        DAT_00626C98->Release();
        DAT_00626C98 = NULL;
    }
    if (DirectSoundCreate8(NULL, &DAT_00626C98, NULL) < 0)
        return false;
    if (DAT_00626C98->VerifyCertification(&ulCertified) < 0)
        return false;
    if (DAT_00626C98->SetCooperativeLevel(hWnd, DSSCL_PRIORITY) < 0)
        return false;
    if (!DAT_00626C9C)
        DAT_00626C9C = FUN_0046E5B0(p_stFormat, DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D);
    DAT_005B1DFC = p_stFormat->nSamplesPerSec;
    DAT_00626C38.dwSize = sizeof(DAT_00626C38);
    DAT_00626C98->GetCaps(&DAT_00626C38);
    return DAT_00626C9C ? true : false;
}

void usnd::FUN_0046E590(void)
{
    if (DAT_00626C98)
    {
        DAT_00626C98->Release();
        DAT_00626C98 = NULL;
    }
}

IDirectSoundBuffer *usnd::FUN_0046E5B0(WAVEFORMATEX *p_stFormat, unsigned int uiFlags)
{
    IDirectSoundBuffer *p_stBuffer = NULL;
    tdstBufferDesc st_Desc;

    memset(&st_Desc, 0, sizeof(st_Desc));
    st_Desc.dwSize = sizeof(st_Desc);
    st_Desc.dwFlags = uiFlags;
    st_Desc.dwBufferBytes = 0;
    st_Desc.dwReserved = 0;
    st_Desc.lpwfxFormat = NULL;
    if (DAT_00626C98->CreateSoundBuffer((LPCDSBUFFERDESC)&st_Desc, &p_stBuffer, NULL) < 0)
        return NULL;
    return p_stBuffer->SetFormat(p_stFormat) < 0 ? NULL : p_stBuffer;
}

IDirectSoundBuffer *usnd::FUN_0046E630(WAVEFORMATEX *p_stFormat, unsigned int uiFlags, unsigned int uiSize)
{
    IDirectSoundBuffer *p_stBuffer = NULL;
    IDirectSoundBuffer *p_stBuffer8 = NULL;
    tdstBufferDesc st_Desc;

    memset(&st_Desc, 0, sizeof(st_Desc));
    st_Desc.dwSize = sizeof(st_Desc);
    st_Desc.dwFlags = uiFlags | DSBCAPS_LOCSOFTWARE;
    st_Desc.dwBufferBytes = uiSize;
    st_Desc.dwReserved = 0;
    st_Desc.lpwfxFormat = p_stFormat;
    if (uiFlags & DSBCAPS_CTRL3D)
        st_Desc.guid3DAlgorithm = DS3DALG_NO_VIRTUALIZATION;
    else
        st_Desc.guid3DAlgorithm = GUID_NULL;
    if (DAT_00626C98->CreateSoundBuffer((LPCDSBUFFERDESC)&st_Desc, &p_stBuffer, NULL) < 0)
        return NULL;
    p_stBuffer->QueryInterface(IID_IDirectSoundBuffer8, (void **)&p_stBuffer8);
    if (p_stBuffer)
        p_stBuffer->Release();
    return p_stBuffer8;
}

bool usnd::FUN_0046E720(IDirectSoundBuffer *p_stBuffer, unsigned int uiPos, void *pv_Data, unsigned int uiSize)
{
    if (!uiSize)
        return true;

    void *pv_Part1 = NULL;
    void *pv_Part2 = NULL;
    DWORD ulSize1 = 0;
    DWORD ulSize2 = 0;

    if (p_stBuffer->Lock(uiPos, uiSize, &pv_Part1, &ulSize1, &pv_Part2, &ulSize2, 0) < 0)
        return false;
    if (ulSize1)
        FUN_00468070(pv_Part1, pv_Data, ulSize1);
    if (ulSize2)
        FUN_00468070(pv_Part2, (unsigned char *)pv_Data + ulSize1, ulSize2);
    return p_stBuffer->Unlock(pv_Part1, ulSize1, pv_Part2, ulSize2) >= 0 ? true : false;
}

slist_class<CUnknown0047DFF0 *> usnd::CUnknown0047DFF0::ms_oUnknown00626CA0;
CCritSect usnd::CUnknown0047DFF0::ms_oUnknown00626CA8;

const int usnd::CUnknown0047DFF0::ms_iUnknown0058439C = 1;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843A0 = 2;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843A4 = 3;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843A8 = 4;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843AC = 5;
const int usnd::CUnknown0047DFF0::ms_iUnknown005843B0 = 6;

static volatile bool     DAT_00626CB0 = false;
static CUnknown0047DFF0 *DAT_00626CB4 = NULL;
static CUnknown0047DFF0 *DAT_00626CB8 = NULL;
static CUnknown0047DFF0 *DAT_00626CBC = NULL;
static CUnknown0047DFF0 *DAT_00626CC0 = NULL;

void FUN_0046E950(unsigned int uiPeriod)
{
    while (true)
    {
        if (!DAT_00626CB0)
        {
            CUnknown0047DFF0::ms_oUnknown00626CA8.f_vEnter();

            slist<CUnknown0047DFF0 *>::iterator o_It = CUnknown0047DFF0::ms_oUnknown00626CA0.begin();

            while (!CUnknown0047DFF0::ms_oUnknown00626CA0.empty())
            {
                if (o_It == CUnknown0047DFF0::ms_oUnknown00626CA0.end())
                    break;

                CUnknown0047DFF0 *po_Sound = *o_It;

                if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown005843B0, CUnknown0047DFF0::ms_iUnknown005843B0))
                {
                    if (po_Sound->m_bUnknown20)
                    {
                        delete po_Sound;
                        o_It = CUnknown0047DFF0::ms_oUnknown00626CA0.erase(o_It);
                    }
                    else
                        ++o_It;
                }
                else
                {
                    if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown005843A0, CUnknown0047DFF0::ms_iUnknown005843A0))
                    {
                        po_Sound->m_poNext = DAT_00626CC0;
                        DAT_00626CC0 = po_Sound;
                    }
                    else if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown0058439C, CUnknown0047DFF0::ms_iUnknown005843A0))
                    {
                        po_Sound->m_poNext = DAT_00626CB4;
                        DAT_00626CB4 = po_Sound;
                    }
                    else if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown005843AC, CUnknown0047DFF0::ms_iUnknown005843B0))
                    {
                        po_Sound->m_poNext = DAT_00626CB8;
                        DAT_00626CB8 = po_Sound;
                    }
                    else if (po_Sound->FUN_0047DD40(CUnknown0047DFF0::ms_iUnknown005843A4, CUnknown0047DFF0::ms_iUnknown005843A8))
                    {
                        po_Sound->m_poNext = DAT_00626CBC;
                        DAT_00626CBC = po_Sound;
                    }
                    ++o_It;
                }
            }
            CUnknown0047DFF0::ms_oUnknown00626CA8.f_vLeave();
            while (DAT_00626CB8)
            {
                DAT_00626CB8->f_vReleaseBuffer();
                DAT_00626CB8->m_uiPos = 0;
                DAT_00626CB8->f_vCallProc();
                DAT_00626CB8 = DAT_00626CB8->m_poNext;
            }
            while (DAT_00626CBC)
            {
                DAT_00626CBC->f_vReleaseBuffer();
                DAT_00626CBC = DAT_00626CBC->m_poNext;
            }
            while (DAT_00626CB4)
            {
                if (!DAT_00626CB4->fv_bUnknown4())
                {
                    if (DAT_00626CB4->m_p_stBuffer)
                    {
                        InterlockedExchange(&DAT_00626CB4->m_lState, CUnknown0047DFF0::ms_iUnknown005843B0);
                        DAT_00626CB4->f_vReleaseBuffer();
                    }
                    DAT_00626CB4->f_vCallProc();
                }
                DAT_00626CB4 = DAT_00626CB4->m_poNext;
            }
            while (DAT_00626CC0)
            {
                if (!DAT_00626CC0->fv_bUnknown8(false))
                {
                    InterlockedExchange(&DAT_00626CC0->m_lState, CUnknown0047DFF0::ms_iUnknown005843B0);
                    DAT_00626CC0->f_vReleaseBuffer();
                    DAT_00626CC0->f_vCallProc();
                }
                DAT_00626CC0 = DAT_00626CC0->m_poNext;
            }
            Sleep(uiPeriod);
            continue;
        }
        break;
    }
    SetEvent(DAT_00626CAC);
}

DWORD WINAPI FUN_0046E7E0(void *pv_Param)
{
    FUN_0046E950((unsigned int)pv_Param);
    return 0;
}

void usnd::FUN_0046E8D0(int iPeriod)
{
    DWORD ulId;
    HANDLE hThread;

    DAT_00626CAC = CreateEvent(NULL, FALSE, FALSE, NULL);
    hThread = CreateThread(NULL, 4000, FUN_0046E7E0, (void *)4, 0, &ulId);
    SetThreadPriority(hThread, THREAD_PRIORITY_HIGHEST);
    ResumeThread(hThread);
}

void usnd::FUN_0046E920(void)
{
    DAT_00626CB0 = true;
    WaitForSingleObject(DAT_00626CAC, INFINITE);
    CloseHandle(DAT_00626CAC);
}
