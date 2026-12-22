#ifdef WIN32
#include <windows.h>
#endif

#include "ERM/CpaError.h"
#include "ERM/PrivErm.h"
#include "GLI/Init_Gli.h"
#include "GAM/Specif/PC_GameITF.h"

tdstLastErrorInfo g_stErmTheLastErrorInfo[C_ucErmNbOfErrorChannel];

unsigned char g_ucErmNbOfModule = 0;
void (*p_fn_ExitAppliCallBack)() = NULL;

unsigned char g_ucErmModuleId = 0xFF;

/* 0x00402B40 */
void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void))
{
    p_fn_ExitAppliCallBack = _p_fn_ExitAppliCallBack;
}

/* 0x00402B50 */
unsigned char Erm_fn_ucInitErrMsg(void)
{
    unsigned char ucI;

    if (g_ucErmNbOfModule == 0)
    {

        for (ucI = 0; ucI < C_ucErmNbOfErrorChannel; ucI++)
        {
            g_stErmTheLastErrorInfo[ucI].uwLastErr   = C_uwErmNoErr;
            g_stErmTheLastErrorInfo[ucI].ulChannelId = C_ucErmDefaultChannel;
        }
    }

    return (g_ucErmNbOfModule++);
}

/* 0x00402B80 */
unsigned short Erm_fn_uwCheckError(unsigned char ucModuleId, unsigned long ulChannelId)
{
    unsigned char ucI;
    for (ucI = 0;
         (  ucI < C_ucErmNbOfErrorChannel) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId);
         ucI++) {};

    if (ucI >= C_ucErmNbOfErrorChannel)
        return C_uwErmNoErr;
    else
    {
        if ((g_stErmTheLastErrorInfo[ucI].ulChannelId == ulChannelId) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ucLastFailedModuleId != ucModuleId))
        {
            char szTxt[C_ucSizeOfErrTxt];

            Erm_M_CheckLenOfTxt(szTxt);
            Erm_fn_v_PrintErrMsg(szTxt, "");
            Erm_M_PrintInfoWindow(szTxt, "");
        }
        return g_stErmTheLastErrorInfo[ucI].uwLastErr;
    }
}

/* 0x00402C30 */
tdstLastErrorInfo *Erm_fn_p_stFindstMyLastErrorInfo(unsigned long ulChannelId)
{
    unsigned char ucI;
    for (ucI = 0;
         (  ucI < C_ucErmNbOfErrorChannel) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId);
         ucI++) {};

    if (ucI >= C_ucErmNbOfErrorChannel)
    {

        return NULL;
    }
    else
    {

        return g_stErmTheLastErrorInfo + ucI;
    }
}

/* 0x00402C90 */
void Erm_fn_ClearLastError(unsigned long ulChannelId)
{
    unsigned char ucJ;
    unsigned char ucI;

    for (ucI = 0;
         (  ucI < C_ucErmNbOfErrorChannel) &&
            (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr) &&
            (g_stErmTheLastErrorInfo[ucI].ulChannelId != ulChannelId);
         ucI++) {};

    if (ucI < C_ucErmNbOfErrorChannel && (g_stErmTheLastErrorInfo[ucI].uwLastErr != C_uwErmNoErr))
    {
        (g_stErmTheLastErrorInfo + ucI)->uwLastErr = C_uwErmNoErr;
        Erm_M_AffectUlChannelId((g_stErmTheLastErrorInfo + ucI)->ulChannelId, C_ucErmDefaultChannel);
        Erm_fn_v_PrintErrMsg("Explicit request for clear of the last error", "");
        Erm_M_PrintTraceClearWindow();

        ucJ = (unsigned char)(ucI + 1);
        if ((ucJ < C_ucErmNbOfErrorChannel) && (g_stErmTheLastErrorInfo[ucJ].uwLastErr != C_uwErmNoErr))
        {
            for (;
                 (  ucJ < C_ucErmNbOfErrorChannel) &&
                    (g_stErmTheLastErrorInfo[ucJ].uwLastErr != C_uwErmNoErr);
                 ucJ++)
            {
                g_stErmTheLastErrorInfo[ucJ - 1] = g_stErmTheLastErrorInfo[ucJ];
                g_stErmTheLastErrorInfo[ucJ].uwLastErr = C_uwErmNoErr;
                Erm_M_AffectUlChannelId(g_stErmTheLastErrorInfo[ucJ].ulChannelId, C_ucErmDefaultChannel);
            }
        }
    }
    else
    {
        Erm_M_PrintTraceUnUsefullClearWindow();
        Erm_fn_v_PrintErrMsg("Explicit request for clear of the last error.\n But there is no error !", "");

    }
}
