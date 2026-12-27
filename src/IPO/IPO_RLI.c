#include "CPA_std.h"
#include "HIE/HieSpObj.h"
#include "IPO/IPOStruc.h"
#include "ISI/Specif/PC_Func.h"

char IPO_g_cBlockingTransitions = 1;
char IPO_g_cChangeMode = 0;
unsigned int IPO_g_ulCurrentTransitionID = 0;
char IPO_g_cTransitionInProgress = 0;
unsigned int IPO_g_ulChangeDuration = 0;
unsigned int IPO_g_ulCurrentTime = 0;
float IPO_g_fCurrentIncrementRatio = 0;
float IPO_g_fCurrentGlobalRatio = 0;
float IPO_g_fPreviousGlobalRatio = 0;
float IPO_g_fIncrementByMilliSecond = 0;
unsigned char IPO_g_ucCurrentRadiosityIndex = 0;
unsigned char IPO_g_ucNextRadiosityIndex = 0;
unsigned char IPO_g_ucRadiosityIndexToReach = 0;
unsigned char IPO_g_ucRadiosityIndexToAdd = 0;
float IPO_g_fAddWantedRatio = 0;
extern void IPO_fn_vReInitIPO(HIE_tdstSuperObject* _hSO);
extern HIE_tdstSuperObject* gp_stActualWorld;

extern ISI_tdstColor* ISI_fn_dGetVertexRLI(void*);

extern void* ISI_fn_hCreateISI(short _xNbISILOD);
extern ISI_tdstColor* ISI_fn_hCreateISILOD(void* _hISI, short _xNumISILOD, short _xNbVertexRLI);
extern float* FUN_005219b0(void* _hISI, short _xNumISILOD, short _xNbVertexRLI);
extern short ISI_fn_xGetNbVertexRLILOD(void*, short);
extern void* HMU_fn_p_vMalloc(unsigned long, unsigned char);
extern unsigned char IPO_g_ucNumberOfRLITables;
extern int ISI_fn_dGetVertexRLILODLightMapU(void*, short);

unsigned char FUN_005202f0(IPO_tdstInstanciatedPhysicalObject* _hIPO, unsigned char _ucIndex)
{

    if (_ucIndex == 0)
    {
        if (_hIPO->a_hRadiosity == NULL)
            _hIPO->a_hRadiosity = (ACP_tdxHandleToRadiosity*)HMU_fn_p_vMalloc(sizeof(ACP_tdxHandleToRadiosity), 0);
        if (_hIPO->a_hRadiosity[0] == NULL)
        {
            _hIPO->a_hRadiosity[0] = (ACP_tdxHandleToRadiosity)ISI_fn_hCreateISI(1);
            ISI_fn_hCreateISILOD(_hIPO->a_hRadiosity[0], 0, ISI_fn_xGetNbVertexRLILOD(_hIPO->hReceivedLightIntensity, 0));
            FUN_005219b0(_hIPO->a_hRadiosity[0], 0, ISI_fn_xGetNbVertexRLILOD(_hIPO->hReceivedLightIntensity, 0));
            if (IPO_g_ucNumberOfRLITables < 1)
                IPO_g_ucNumberOfRLITables = 1;
        }
        memcpy(ISI_fn_dGetVertexRLI(_hIPO->a_hRadiosity[0]), ISI_fn_dGetVertexRLI(_hIPO->hReceivedLightIntensity), ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[0], 0) * sizeof(ISI_tdstColor));
        memcpy((void*)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->a_hRadiosity[0], 0), (void*)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->hReceivedLightIntensity, 0), ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[0], 0) * sizeof(float));
        return 1;
    }
    return 0;
}

/* 0x00520410 */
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
unsigned char IPO_g_ucNumberOfRLITables = 0;
char* IPO_g_a_szAdditionnalRLITables[10];
#include <string.h>
extern void IPO_fn_vUpdateAllIPOAfterTransition(HIE_tdstSuperObject* _hSO);
extern int ISI_fn_dGetVertexRLILODLightMapU(void*, short);
ISI_tdstColor IPO_g_tdstBlack = {0};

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

unsigned char IPO_fn_ucGetRLITableIndex(char* _szRLITableName)
{
    int lI;

    for (lI = 0; lI < IPO_g_ucNumberOfRLITables; lI++)
    {
        if (IPO_g_a_szAdditionnalRLITables[lI] != NULL)
        {
            if (_stricmp(IPO_g_a_szAdditionnalRLITables[lI], _szRLITableName) == 0)
            {
                return (unsigned char)lI;
            }
        }
    }

    return 0xff;
}

/* 0x00520520 */
char IPO_fn_bRLITransitionInProgress(void)
{
    return IPO_g_cTransitionInProgress;
}

/* 0x00520530 */
void IPO_fn_vSetRLITransitionsBlocking(char _cBlocking)
{
    IPO_g_cBlockingTransitions = _cBlocking;
}

#include "GAM.h"
void IPO_fn_vSetAddRLITable(char _cIndexToReach, unsigned int _ulChangeDuration, float _fFinalRatio)
{
    if (IPO_g_ucNumberOfRLITables == 0)
        return;

    if ((_cIndexToReach >= IPO_g_ucNumberOfRLITables) || (_cIndexToReach < 0))
        return;

    if (IPO_g_cBlockingTransitions && IPO_g_cTransitionInProgress)
        return;

    if (_fFinalRatio == 0.0f)
        return;

    IPO_g_ucRadiosityIndexToAdd = (unsigned char)_cIndexToReach;
    IPO_g_fAddWantedRatio = _fFinalRatio;
    if (_ulChangeDuration == 0)
    {
        IPO_g_fCurrentGlobalRatio = _fFinalRatio;
        IPO_g_fIncrementByMilliSecond = 0.0f;
    }
    else
    {
        IPO_g_ulChangeDuration = _ulChangeDuration;
        IPO_g_ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - 1;
        IPO_g_fCurrentIncrementRatio = 0.0f;
        IPO_g_fCurrentGlobalRatio = 0.0f;
        IPO_g_fIncrementByMilliSecond = _fFinalRatio / (float)_ulChangeDuration;
        if (IPO_g_fIncrementByMilliSecond == 0.0f)
            IPO_g_fIncrementByMilliSecond = 1e-9f;
    }

    IPO_g_cTransitionInProgress = 1;
    IPO_g_cChangeMode = 2;
    IPO_g_ulCurrentTransitionID++;
}

#include "GAM.h"
void IPO_fn_vFrameInitForRLITables(void)
{
    unsigned long ulCurrentTime;

    if (IPO_g_cTransitionInProgress)
    {
        ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        IPO_g_fCurrentIncrementRatio = IPO_g_fIncrementByMilliSecond * (float)(ulCurrentTime - IPO_g_ulCurrentTime);
        IPO_g_fPreviousGlobalRatio = IPO_g_fCurrentGlobalRatio;
        IPO_g_fCurrentGlobalRatio += IPO_g_fCurrentIncrementRatio;
        if (IPO_g_cChangeMode == 1)
        {
            if (IPO_g_fCurrentGlobalRatio > 1.0f)
                IPO_g_fCurrentGlobalRatio = 1.0f;
        }
        else if (IPO_g_cChangeMode == 2)
        {
            if (IPO_g_fAddWantedRatio >= 0.0f)
            {
                if (IPO_g_fCurrentGlobalRatio > IPO_g_fAddWantedRatio)
                    IPO_g_fCurrentGlobalRatio = IPO_g_fAddWantedRatio;
            }
            else if (IPO_g_fAddWantedRatio <= 0.0f)
            {
                if (IPO_g_fCurrentGlobalRatio < IPO_g_fAddWantedRatio)
                    IPO_g_fCurrentGlobalRatio = IPO_g_fAddWantedRatio;
            }
        }
        else
        {
            IPO_g_cTransitionInProgress = 0;
        }
        IPO_g_ulCurrentTime = ulCurrentTime;
    }
}

#include "GAM.h"
void IPO_fn_vSetChangeOfRLITable(char _cIndexToReach, unsigned int _ulChangeDuration, char _cIncrementOrJump)
{
    if (IPO_g_ucNumberOfRLITables == 0)
        return;

    if ((_cIndexToReach >= IPO_g_ucNumberOfRLITables) || (_cIndexToReach < 0))
        return;

    if (IPO_g_cBlockingTransitions && IPO_g_cTransitionInProgress)
        return;

    if (_cIncrementOrJump == 0)
        IPO_g_ucRadiosityIndexToReach = (unsigned char)((IPO_g_ucCurrentRadiosityIndex + _cIndexToReach) % IPO_g_ucNumberOfRLITables);
    else
        IPO_g_ucRadiosityIndexToReach = (unsigned char)_cIndexToReach;

    if (_ulChangeDuration == 0)
    {
        IPO_g_ucNextRadiosityIndex = IPO_g_ucRadiosityIndexToReach;
        IPO_g_fCurrentIncrementRatio = 0.0f;
        IPO_g_ucCurrentRadiosityIndex = IPO_g_ucRadiosityIndexToReach;
        IPO_g_fCurrentGlobalRatio = 1.0f;
    }
    else
    {
        IPO_g_ucNextRadiosityIndex = (unsigned char)((IPO_g_ucCurrentRadiosityIndex + 1) % IPO_g_ucNumberOfRLITables);

        IPO_g_ulChangeDuration = _ulChangeDuration;
        IPO_g_ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - 1;

        IPO_g_fCurrentIncrementRatio = 0.0f;
        IPO_g_fCurrentGlobalRatio = 0.0f;

        if (IPO_g_ucRadiosityIndexToReach > IPO_g_ucCurrentRadiosityIndex)
            IPO_g_fIncrementByMilliSecond = (float)(IPO_g_ucRadiosityIndexToReach - IPO_g_ucCurrentRadiosityIndex) / (float)_ulChangeDuration;
        else
            IPO_g_fIncrementByMilliSecond = (float)(IPO_g_ucRadiosityIndexToReach + (IPO_g_ucNumberOfRLITables - IPO_g_ucCurrentRadiosityIndex)) / (float)_ulChangeDuration;

        if (IPO_g_fIncrementByMilliSecond == 0.0f)
            IPO_g_fIncrementByMilliSecond = 1e-9f;
    }

    IPO_g_cTransitionInProgress = 1;
    IPO_g_cChangeMode = 1;
    IPO_g_ulCurrentTransitionID++;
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

unsigned char IPO_fn_bIsUpToDate(IPO_tdstInstanciatedPhysicalObject* _hIPO);
void IPO_fn_vInternalComputeRLI(IPO_tdstInstanciatedPhysicalObject* _hIPO, float _fRatio);
void IPO_fn_vUpdateAllIPOAfterTransition(HIE_tdstSuperObject* _hSO)
{
    IPO_tdstInstanciatedPhysicalObject* hIPO;
    HIE_tdstSuperObject* hChild;

    for (hChild = _hSO->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        IPO_fn_vUpdateAllIPOAfterTransition(hChild);
    }

    if (_hSO->ulTypeOfLinkedObject == 0x20)
    {
        hIPO = _hSO->hLinkedObject.p_stInstanciatedPhysicalObject;

        if (!IPO_fn_bIsUpToDate(hIPO))
            IPO_fn_vInternalComputeRLI(hIPO, IPO_g_fCurrentGlobalRatio);
    }
}

void IPO_fn_vInternalComputeRLI(IPO_tdstInstanciatedPhysicalObject* _hIPO, float _fRatio);
void IPO_fn_vComputeRadiosity(IPO_tdstInstanciatedPhysicalObject* _hIPO)
{
    if (IPO_g_cTransitionInProgress)
    {
        IPO_fn_vInternalComputeRLI(_hIPO, IPO_g_fCurrentGlobalRatio);
    }
}

float IPO_fn_fGetPreviousRatio(IPO_tdstInstanciatedPhysicalObject* _hIPO);
void IPO_fn_vInternalComputeRLI_Normal(IPO_tdstInstanciatedPhysicalObject* _hIPO, float _fRatio);
void IPO_fn_vInternalComputeRLI_Add(IPO_tdstInstanciatedPhysicalObject* _hIPO, float _fRatio, float _fPreviousRatio);
void IPO_fn_vInternalComputeRLI(IPO_tdstInstanciatedPhysicalObject* _hIPO, float _fRatio)
{
    if (IPO_g_cChangeMode == 1)
    {
        IPO_fn_vInternalComputeRLI_Normal(_hIPO, _fRatio);

        _hIPO->fLastRatioUsed = IPO_g_fCurrentGlobalRatio;
        _hIPO->ulLastTransitionID = IPO_g_ulCurrentTransitionID;

        GLI_vResetVertexColorsForIPO(_hIPO);
    }
    else if (IPO_g_cChangeMode == 2)
    {
        IPO_fn_vInternalComputeRLI_Add(_hIPO, _fRatio, IPO_fn_fGetPreviousRatio(_hIPO));

        _hIPO->fLastRatioUsed = IPO_g_fCurrentGlobalRatio;
        _hIPO->ulLastTransitionID = IPO_g_ulCurrentTransitionID;

        GLI_vResetVertexColorsForIPO(_hIPO);
    }
}

void IPO_fn_vInternalComputeRLI_Normal(IPO_tdstInstanciatedPhysicalObject *_hIPO, float _fRatio)
{
    float fOtherRatio;
    short xCurrentVertex;
    short xNumberOfVertices1;
    short xNumberOfVertices2;
    short xNumberOfVerticesInCurrent;
    ISI_tdstColor *p_tdstColor1;
    ISI_tdstColor *p_tdstColor2;
    ISI_tdstColor *p_tdstUsedColor1;
    ISI_tdstColor *p_tdstUsedColor2;
    ISI_tdstColor *p_tdstColorResult;
    float *p_fUsedUV1;
    float *p_fUsedUV2;
    float *p_fUV_LM;
    float *p_fUV_LM1;
    float *p_fUV_LM2;

    fOtherRatio = 1.0f - _fRatio;
    if (_hIPO->hReceivedLightIntensity == NULL)
        return;
    p_tdstColorResult = ISI_fn_dGetVertexRLI(_hIPO->hReceivedLightIntensity);
    if (_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex])
        p_tdstColor1 = ISI_fn_dGetVertexRLI(_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex]);
    else
        p_tdstColor1 = NULL;
    if (_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex])
        p_tdstColor2 = ISI_fn_dGetVertexRLI(_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex]);
    else
        p_tdstColor2 = NULL;
    xNumberOfVerticesInCurrent = ISI_fn_xGetNbVertexRLILOD(_hIPO->hReceivedLightIntensity, 0);
    xNumberOfVertices1 = _hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex] ? ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex], 0) : xNumberOfVerticesInCurrent;
    xNumberOfVertices2 = _hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex] ? ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex], 0) : xNumberOfVerticesInCurrent;
    xNumberOfVertices1 = (xNumberOfVertices1 < xNumberOfVertices2) ? xNumberOfVertices1 : xNumberOfVertices2;
    p_fUV_LM1 = (float *)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex], 0);
    p_fUV_LM2 = (float *)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex], 0);
    p_fUV_LM = (float *)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->hReceivedLightIntensity, 0);
    for (xCurrentVertex = 0; xCurrentVertex < xNumberOfVertices1; xCurrentVertex++)
    {
        p_tdstUsedColor1 = (p_tdstColor1 == NULL) ? &IPO_g_tdstBlack : &p_tdstColor1[xCurrentVertex];
        p_fUsedUV1 = &p_fUV_LM1[xCurrentVertex];
        p_fUsedUV2 = &p_fUV_LM2[xCurrentVertex];
        p_tdstUsedColor2 = (p_tdstColor2 == NULL) ? &IPO_g_tdstBlack : &p_tdstColor2[xCurrentVertex];
        p_tdstColorResult[xCurrentVertex].xRed = (short)(fOtherRatio * (float)p_tdstUsedColor1->xRed + _fRatio * (float)p_tdstUsedColor2->xRed);
        p_tdstColorResult[xCurrentVertex].xGreen = (short)(fOtherRatio * (float)p_tdstUsedColor1->xGreen + _fRatio * (float)p_tdstUsedColor2->xGreen);
        p_tdstColorResult[xCurrentVertex].xBlue = (short)(fOtherRatio * (float)p_tdstUsedColor1->xBlue + _fRatio * (float)p_tdstUsedColor2->xBlue);
        p_tdstColorResult[xCurrentVertex].xAlpha = (short)(fOtherRatio * (float)p_tdstUsedColor1->xAlpha + _fRatio * (float)p_tdstUsedColor2->xAlpha);
        p_fUV_LM[xCurrentVertex] = fOtherRatio * *p_fUsedUV1 + _fRatio * *p_fUsedUV2;
    }
    if (xNumberOfVerticesInCurrent > xNumberOfVertices1)
    {
        for (xCurrentVertex = xNumberOfVertices1; xCurrentVertex < xNumberOfVerticesInCurrent; xCurrentVertex++)
        {
            p_tdstColorResult[xCurrentVertex].xRed = 0;
            p_tdstColorResult[xCurrentVertex].xGreen = 0;
            p_tdstColorResult[xCurrentVertex].xBlue = 0;
            p_tdstColorResult[xCurrentVertex].xAlpha = 0;
            p_fUV_LM[xCurrentVertex] = 0.5f;
        }
    }
}

/* 0x00520D70 */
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

unsigned char IPO_fn_bIsUpToDate(IPO_tdstInstanciatedPhysicalObject* _hIPO)
{
    if (_hIPO->ulLastTransitionID != IPO_g_ulCurrentTransitionID)
        return 0;
    if (_hIPO->fLastRatioUsed != IPO_g_fPreviousGlobalRatio)
        return 0;
    return 1;
}

float IPO_fn_fGetPreviousRatio(IPO_tdstInstanciatedPhysicalObject* _hIPO)
{
    if (IPO_g_cChangeMode == 2)
    {
        if (_hIPO->ulLastTransitionID != IPO_g_ulCurrentTransitionID)
            return 0.0f;
        else
            return _hIPO->fLastRatioUsed;
    }
    else if (IPO_g_cChangeMode == 1)
        return 0.0f;
    return 0.0f;
}

/* 0x00520F50 */
void IPO_fn_vSetRadiosityFromIndex(IPO_tdstInstanciatedPhysicalObject *_hInstanciatedPhysicalObject, char _cRadiosityIndex)
{
    ISI_tdstColor *p_tdstColor;
    float *p_fLMU;
    short xCurrentIndex;
    short iNumberOfVerticesInSourceRLI;
    short iNumberOfVerticesInCurrentRLI;

    if ((_cRadiosityIndex < IPO_g_ucNumberOfRLITables) && (_cRadiosityIndex >= 0))
    {
        if (_hInstanciatedPhysicalObject->a_hRadiosity == NULL)
            return;
        if (_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex])
        {
            iNumberOfVerticesInCurrentRLI = ISI_fn_xGetNbVertexRLILOD(_hInstanciatedPhysicalObject->hReceivedLightIntensity, 0);
            iNumberOfVerticesInSourceRLI = ISI_fn_xGetNbVertexRLILOD(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex], 0);
            if (iNumberOfVerticesInCurrentRLI <= iNumberOfVerticesInSourceRLI)
            {
                memcpy(ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->hReceivedLightIntensity), ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex]), iNumberOfVerticesInCurrentRLI * sizeof(ISI_tdstColor));
                memcpy((void *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->hReceivedLightIntensity, 0), (void *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex], 0), iNumberOfVerticesInCurrentRLI * sizeof(float));
            }
            else
            {
                p_tdstColor = ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->hReceivedLightIntensity);
                p_fLMU = (float *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->hReceivedLightIntensity, 0);
                memcpy(ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->hReceivedLightIntensity), ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex]), iNumberOfVerticesInSourceRLI * sizeof(ISI_tdstColor));
                memcpy((void *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->hReceivedLightIntensity, 0), (void *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex], 0), iNumberOfVerticesInSourceRLI * sizeof(float));
                for (xCurrentIndex = iNumberOfVerticesInSourceRLI; xCurrentIndex < iNumberOfVerticesInCurrentRLI; xCurrentIndex++)
                {
                    p_tdstColor[xCurrentIndex].xRed = 0;
                    p_tdstColor[xCurrentIndex].xGreen = 0;
                    p_tdstColor[xCurrentIndex].xBlue = 0;
                    p_tdstColor[xCurrentIndex].xAlpha = 0;
                    p_fLMU[xCurrentIndex] = 0.5f;
                }
            }
        }
        else
        {
            iNumberOfVerticesInCurrentRLI = ISI_fn_xGetNbVertexRLILOD(_hInstanciatedPhysicalObject->hReceivedLightIntensity, 0);
            p_fLMU = (float *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->hReceivedLightIntensity, 0);
            p_tdstColor = ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->hReceivedLightIntensity);
            for (xCurrentIndex = 0; xCurrentIndex < iNumberOfVerticesInCurrentRLI; xCurrentIndex++)
            {
                p_tdstColor[xCurrentIndex].xRed = 0;
                p_tdstColor[xCurrentIndex].xGreen = 0;
                p_tdstColor[xCurrentIndex].xBlue = 0;
                p_tdstColor[xCurrentIndex].xAlpha = 0;
                p_fLMU[xCurrentIndex] = 0.5f;
            }
        }
    }
}
