#include "CPA_std.h"
#include "GLD/GLD_Pub.h"
#include "GAM/Specif/PC/DspFix.h"
#include "GAM.h"
#include "GAM/ErrGame.h"
#include "ERM/CpaError.h"
#include "GEO/Culling.h"
#include "SPO/HieDraw.h"
#include "GLI/GLI_Defn.h"

unsigned int GAM_g_dwClipping_Top = 0;
unsigned int GAM_g_dwClipping_Left = 0;
unsigned int GAM_g_dwClipping_Right = 0;
unsigned int GAM_g_dwClipping_Bottom = 0;
unsigned int GAM_g_dwOldTop;
unsigned int GAM_g_dwOldLeft;
unsigned int GAM_g_dwOldBottom;
unsigned int GAM_g_dwOldRight;

extern tdstDisplayVignetteDuringPlaying g_stDisplayVignetteDuringPlaying;
extern void VIG_fn_vLoadVignetteInStructure(char *_szName);
extern void VIG_fn_vFreeVignette(void);

extern void FUN_004141A0(void);
extern void GLI_RefreshUiSurfaceUnsynchronized(void);
extern void AGO_vDisplayGAUGES(GLD_tdstViewportAttributes *);
extern void AGO_fn_vDisplayBitmaps(GLD_tdstViewportAttributes *);


void fn_vDisplayFix(unsigned char _ucVPIndex)
{
    int bWriteEnabled;

    if (g_stDisplayVignetteDuringPlaying.bAskToDisplayVignette)
        GLI_RefreshUiSurfaceUnsynchronized();
    FUN_004141A0();
    if (!GLD_bRequestWriteToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex], &bWriteEnabled))
    {
        M_GameFatalError(E_uwGameCantWriteToViewPort);
    }
    GEO_fn_vComputeCameraParametersForCulling(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex], 0.0f);
    HIE_fn_bSendSPOToFixViewport(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex], g_stEngineStructure.ulDisplayMode);
    AGO_vDisplayGAUGES(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex]);
    AGO_fn_vDisplayBitmaps(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex]);
    GLI_xSendListToViewport(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex]);
    if (!GLD_bWriteToViewportFinished(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex]))
    {
        M_GameFatalError(E_uwGameCantWriteToViewPortFinished);
    }
}


void fn_vAskToDisplayVignette(char *_szName)
{
    if (_szName)
    {
        g_stDisplayVignetteDuringPlaying.bAskToDisplayVignette = 1;
        VIG_fn_vLoadVignetteInStructure(_szName);
    }
    else
    {
        g_stDisplayVignetteDuringPlaying.bAskToDisplayVignette = 0;
        VIG_fn_vFreeVignette();
    }
}

/* 0x00436DD0 */
void GAM_fn_vSetFixClippingCoordinates(int _lTop, int _lLeft, int _lBottom, int _lRight)
{
    GAM_g_dwClipping_Top = _lTop;
    GAM_g_dwClipping_Left = _lLeft;
    GAM_g_dwClipping_Right = _lBottom;
    GAM_g_dwClipping_Bottom = _lRight;
}

/* 0x00436E00 */
void GAM_fn_vClipFixObject(GLD_tdstViewportAttributes* _p_stFixViewportAttr)
{
    unsigned int ulClipValue;

    ulClipValue = _p_stFixViewportAttr->dwClipTopInPix;
    GAM_g_dwOldTop = ulClipValue;
    ulClipValue = _p_stFixViewportAttr->dwClipLeftInPix;
    GAM_g_dwOldLeft = ulClipValue;
    ulClipValue = _p_stFixViewportAttr->dwClipBottomInPix;
    GAM_g_dwOldBottom = ulClipValue;
    ulClipValue = _p_stFixViewportAttr->dwClipRightInPix;
    GAM_g_dwOldRight = ulClipValue;
    _p_stFixViewportAttr->dwClipTopInPix = GAM_g_dwClipping_Top;
    _p_stFixViewportAttr->dwClipLeftInPix = GAM_g_dwClipping_Left;
    _p_stFixViewportAttr->dwClipBottomInPix = GAM_g_dwClipping_Right;
    _p_stFixViewportAttr->dwClipRightInPix = GAM_g_dwClipping_Bottom;
    GLI_vSetScissors(_p_stFixViewportAttr);
}


void GLI_vRemoveScissors(void);
void GAM_fn_vResetClipFixObject(GLD_tdstViewportAttributes* _p_stFixViewportAttr)
{
    _p_stFixViewportAttr->dwClipTopInPix = GAM_g_dwOldTop;
    _p_stFixViewportAttr->dwClipLeftInPix = GAM_g_dwOldLeft;
    _p_stFixViewportAttr->dwClipBottomInPix = GAM_g_dwOldBottom;
    _p_stFixViewportAttr->dwClipRightInPix = GAM_g_dwOldRight;
    GLI_vRemoveScissors();
}
