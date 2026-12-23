#include "CPA_std.h"
#include "HIE/HieSpObj.h"
#include "IPO/IPOStruc.h"
#include "ISI/Specif/PC_Func.h"

extern char IPO_g_cBlockingTransitions;
extern char IPO_g_cChangeMode;
extern unsigned int IPO_g_ulCurrentTransitionID;
extern char IPO_g_cTransitionInProgress;
extern unsigned int IPO_g_ulChangeDuration;
extern unsigned int IPO_g_ulCurrentTime;
extern float IPO_g_fCurrentIncrementRatio;
extern float IPO_g_fCurrentGlobalRatio;
extern float IPO_g_fPreviousGlobalRatio;
extern float IPO_g_fIncrementByMilliSecond;
extern unsigned char IPO_g_ucCurrentRadiosityIndex;
extern unsigned char IPO_g_ucNextRadiosityIndex;
extern unsigned char IPO_g_ucRadiosityIndexToReach;
extern unsigned char IPO_g_ucRadiosityIndexToAdd;
extern float IPO_g_fAddWantedRatio;
extern void IPO_fn_vReInitIPO(HIE_tdstSuperObject* _hSO);
extern HIE_tdstSuperObject* gp_stActualWorld;

extern ISI_tdstColor* ISI_fn_dGetVertexRLI(void*);

void IPO_fn_vLevelReInitRLI(void)
{
    IPO_g_cBlockingTransitions = 1;

    IPO_g_cChangeMode = 0;

    IPO_g_ulCurrentTransitionID = 0;

    IPO_g_cTransitionInProgress = 0;

    IPO_g_ulChangeDuration = 0;

    IPO_g_ulCurrentTime = 0;

    IPO_g_fCurrentIncrementRatio = 0.0f;
    IPO_g_fCurrentGlobalRatio = 0.0f;
    IPO_g_fPreviousGlobalRatio = 0.0f;

    IPO_g_fIncrementByMilliSecond = 0.0f;

    IPO_g_ucCurrentRadiosityIndex = 0;
    IPO_g_ucNextRadiosityIndex = 0;
    IPO_g_ucRadiosityIndexToReach = 0;
    IPO_g_ucRadiosityIndexToAdd = 0;

    IPO_g_fAddWantedRatio = 0.0f;

    IPO_fn_vReInitIPO((HIE_tdstSuperObject*)gp_stActualWorld);
}

extern void IPO_fn_vSetRadiosityFromIndex(IPO_tdstInstanciatedPhysicalObject* _hInstanciatedPhysicalObject, char _cRadiosityIndex);
extern long IPO_g_ucNumberOfRLITables;
extern char* IPO_g_a_szAdditionnalRLITables[10];
extern int strcasecmp(const char*, const char*);
extern void IPO_fn_vUpdateAllIPOAfterTransition(HIE_tdstSuperObject* _hSO);
extern int ISI_fn_dGetVertexRLILODLightMapU(void*, short);
extern ISI_tdstColor IPO_g_tdstBlack;

void IPO_fn_vReInitIPO(HIE_tdstSuperObject* _hSO)
{
    IPO_tdstInstanciatedPhysicalObject* hIPO;
    HIE_tdstSuperObject* hChild;

    for (hChild = _hSO->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        IPO_fn_vReInitIPO(hChild);
    }

    if (_hSO->ulTypeOfLinkedObject == 0x20)
    {
        hIPO = _hSO->hLinkedObject.p_stInstanciatedPhysicalObject;

        if (hIPO->hReceivedLightIntensity)
        {
            IPO_fn_vSetRadiosityFromIndex(hIPO, 0);
            hIPO->fLastRatioUsed = 0.0f;
            hIPO->ulLastTransitionID = -1;
        }

        GLI_vResetVertexColorsForIPO(hIPO);
    }
}

char IPO_fn_bRLITransitionInProgress(void)
{
    return IPO_g_cTransitionInProgress;
}

void IPO_fn_vSetRLITransitionsBlocking(char _cBlocking)
{
    IPO_g_cBlockingTransitions = _cBlocking;
}

void IPO_fn_vFrameEndForRLITables(void)
{
    char cMustEndTransition;

    if (IPO_g_cTransitionInProgress)
    {
        cMustEndTransition = 0;
        if (IPO_g_cChangeMode == 1)
        {
            if (IPO_g_fCurrentGlobalRatio >= 1.0f)
            {
                IPO_g_ucCurrentRadiosityIndex = IPO_g_ucNextRadiosityIndex;
                if (IPO_g_ucCurrentRadiosityIndex == IPO_g_ucRadiosityIndexToReach)
                {
                    cMustEndTransition = 1;
                }
                else
                {
                    IPO_g_fCurrentGlobalRatio = 0.0f;
                    IPO_g_fCurrentIncrementRatio = 0.0f;
                    IPO_g_ucNextRadiosityIndex = (unsigned char)((IPO_g_ucCurrentRadiosityIndex + 1) % (unsigned char)IPO_g_ucNumberOfRLITables);
                }
            }
        }
        else if (IPO_g_cChangeMode == 2)
        {
            cMustEndTransition = (IPO_g_fAddWantedRatio > 0.0f && IPO_g_fCurrentGlobalRatio >= IPO_g_fAddWantedRatio) || (IPO_g_fAddWantedRatio < 0.0f && IPO_g_fCurrentGlobalRatio <= IPO_g_fAddWantedRatio);
        }
        else
        {
            cMustEndTransition = 1;
        }
        if (cMustEndTransition)
        {
            IPO_g_fPreviousGlobalRatio = IPO_g_fCurrentGlobalRatio;
            IPO_fn_vUpdateAllIPOAfterTransition(gp_stActualWorld);
            IPO_g_cChangeMode = 0;
            IPO_g_fCurrentIncrementRatio = 0.0f;
            IPO_g_fCurrentGlobalRatio = 0.0f;
            IPO_g_cTransitionInProgress = 0;
        }
    }
}

void IPO_fn_vInternalComputeRLI_Add(IPO_tdstInstanciatedPhysicalObject* _hIPO, float _fRatio, float _fPreviousRatio)
{
    short xNumberOfVerticesToUse;
    short xNumberOfVerticesInSource;
    short xNumberOfVerticesInCurrent;
    short xCurrentVertex;
    ISI_tdstColor* p_tdstColor2;
    ISI_tdstColor* p_tdstColor1;

    if (_hIPO->hReceivedLightIntensity == NULL)
        return;

    if (_hIPO->a_hRadiosity[IPO_g_ucRadiosityIndexToAdd] != NULL)
        p_tdstColor1 = ISI_fn_dGetVertexRLI(_hIPO->a_hRadiosity[IPO_g_ucRadiosityIndexToAdd]);
    else
        return;

    xNumberOfVerticesInCurrent = ISI_fn_xGetNbVertexRLILOD(_hIPO->hReceivedLightIntensity, 0);
    xNumberOfVerticesInSource = ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[IPO_g_ucRadiosityIndexToAdd], 0);

    xNumberOfVerticesToUse = (xNumberOfVerticesInCurrent <= xNumberOfVerticesInSource) ? xNumberOfVerticesInCurrent : xNumberOfVerticesInSource;

    p_tdstColor2 = ISI_fn_dGetVertexRLI(_hIPO->hReceivedLightIntensity);

    for (xCurrentVertex = 0; xCurrentVertex < xNumberOfVerticesToUse; xCurrentVertex++)
    {
        p_tdstColor2[xCurrentVertex].xRed = p_tdstColor2[xCurrentVertex].xRed - (short)(_fPreviousRatio * (float)p_tdstColor1[xCurrentVertex].xRed);
        p_tdstColor2[xCurrentVertex].xRed = p_tdstColor2[xCurrentVertex].xRed + (short)(_fRatio * (float)p_tdstColor1[xCurrentVertex].xRed);

        p_tdstColor2[xCurrentVertex].xGreen = p_tdstColor2[xCurrentVertex].xGreen - (short)(_fPreviousRatio * (float)p_tdstColor1[xCurrentVertex].xGreen);
        p_tdstColor2[xCurrentVertex].xGreen = p_tdstColor2[xCurrentVertex].xGreen + (short)(_fRatio * (float)p_tdstColor1[xCurrentVertex].xGreen);

        p_tdstColor2[xCurrentVertex].xBlue = p_tdstColor2[xCurrentVertex].xBlue - (short)(_fPreviousRatio * (float)p_tdstColor1[xCurrentVertex].xBlue);
        p_tdstColor2[xCurrentVertex].xBlue = p_tdstColor2[xCurrentVertex].xBlue + (short)(_fRatio * (float)p_tdstColor1[xCurrentVertex].xBlue);

        p_tdstColor2[xCurrentVertex].xAlpha = p_tdstColor2[xCurrentVertex].xAlpha - (short)(_fPreviousRatio * (float)p_tdstColor1[xCurrentVertex].xAlpha);
        p_tdstColor2[xCurrentVertex].xAlpha = p_tdstColor2[xCurrentVertex].xAlpha + (short)(_fRatio * (float)p_tdstColor1[xCurrentVertex].xAlpha);
    }
}
