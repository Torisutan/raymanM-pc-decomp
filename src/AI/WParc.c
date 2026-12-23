



















#include "AI.h"
#include "AI/AI_Proto.h"
#include "AI/StrIntel.h"
#include "AI/WParc.h"
#include "AI/AIMacros.h"



WP_tdHandleOfListOfArc WPARCLST_fn_hInit(void)
{
    WP_tdHandleOfListOfArc hListOfArc;

    hListOfArc = (WP_tdHandleOfListOfArc)HMU_fn_p_vMalloc(sizeof(*hListOfArc), 1);
    if (hListOfArc)
        LST2_M_DynamicInitAnchor(&hListOfArc->m_hArc);
    return hListOfArc;
}


void __cdecl WPARCLST_fn_vDestroy(WP_tdHandleOfListOfArc hList)
{
    WP_tdHandleOfArc hElement, hNextElement;
    int i;

    if (hList) {
        LST2_M_DynamicForEachMovingElementOf(&hList->m_hArc, hElement, hNextElement, i)
        {
            LST2_M_DynamicIsolate(hElement);
            WPARC_fn_vDestroyArc(hElement);
        }

#line 93 ".\\AIBase\\WParc.c"
        HMU_fn_vFree((void **)&hList, 1);
    }
}

/* 0x004EDA50 */
void __cdecl WPARCLST_fn_vAdd(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode,
                              long lWeight, unsigned long ulCapability)
{
    WP_tdHandleOfArc hNewArc;
    char bOK = 0;
    int i;
    WP_tdHandleOfArc hElement;

    if (hListOfArc) {
        LST2_M_DynamicForEachElementOf(&hListOfArc->m_hArc, hElement, i)
        {
            if (hElement->m_hNode == hNode) {
                hElement->m_ulCapabilityInit = ulCapability;
                hElement->m_ulCapability = ulCapability;
                hElement->m_lWeightInit = lWeight;
                hElement->m_lWeight = lWeight;
                bOK = 1;
                break;
            }
        }
        if (bOK == 0) {
            hNewArc = WPARC_CreateArc(hNode, lWeight, ulCapability);
            if (hNewArc) {
                LST2_M_DynamicAddTail(&hListOfArc->m_hArc, hNewArc);
            }
        }
    }
}

/* 0x004EDB30 */
long __cdecl WPARCLST_fn_lChangeCapabilities(WP_tdHandleOfListOfArc hListOfArc,
                                             WP_tdhGraphNode hNode,
                                             unsigned long ulCapability, long lValue)
{
    WP_tdHandleOfArc hElement;
    int i;

    if (hListOfArc && hNode) {
        LST2_M_DynamicForEachElementOf(&hListOfArc->m_hArc, hElement, i) {
            if (hElement->m_hNode == hNode) {
                switch (lValue) {
                case 0:
                case 2:
                    hElement->m_ulCapability |= ulCapability;
                    break;
                case 1:
                case 3:
                    hElement->m_ulCapability = ulCapability;
                    break;
                case 4:
                    hElement->m_ulCapability &= ~ulCapability;;
                    break;
                case 5:
                    hElement->m_ulCapability = 0;
                    break;
                }
                return (0);
            }
        }
    }
    return (-1);
}

/* 0x004EDBC0 */
int WPARCLST_fn_lGetCapabilities(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, unsigned int* p_ulCapability)
{
    struct WP_tdstArc_* hElement;

    if (hListOfArc && hNode)
    {
        for (hElement = hListOfArc->m_hArc.hFirstElementDyn; hElement; hElement = hElement->hNextBrotherDyn)
        {
            if (hElement->m_hNode == hNode)
            {
                *p_ulCapability = hElement->m_ulCapability;
                return 0;
            }
        }
    }
    return -1;
}



/* 0x004EDC00 */
int WPARCLST_fn_lChangeWeight(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, int lWeight)
{
    struct WP_tdstArc_* hElement;
    if (hListOfArc && hNode) {
        hElement = hListOfArc->m_hArc.hFirstElementDyn;
        if (hElement) {
            do {
                if (hElement->m_hNode == hNode) {
                    hElement->m_lWeight = lWeight;
                    return 0;
                }
                hElement = hElement->hNextBrotherDyn;
            } while (hElement);
        }
    }
    return -1;
}



/* 0x004EDC30 */
int WPARCLST_fn_lGetWeight(struct WP_tdstListOfArc_* hListOfArc, struct WP_tdstGraphNode_* hNode, int* p_lWeight)
{
    struct WP_tdstArc_* hElement;
    if (hListOfArc && hNode) {
        hElement = hListOfArc->m_hArc.hFirstElementDyn;
        if (hElement) {
            do {
                if (hElement->m_hNode == hNode) {
                    *p_lWeight = hElement->m_lWeight;
                    return 0;
                }
                hElement = hElement->hNextBrotherDyn;
            } while (hElement);
        }
    }
    return -1;
}


WP_tdHandleOfArc __cdecl WPARC_CreateArc(WP_tdhGraphNode hNode, long lWeight,
                                         unsigned long ulCapability)
{
    WP_tdHandleOfArc hNewArc;

#line 284 ".\\AIBase\\WParc.c"
    hNewArc = (WP_tdHandleOfArc)HMU_fn_p_vMalloc(sizeof(WP_tdstWayArc), 1);

    if (hNewArc != NULL) {
        LST2_M_DynamicInitElement(hNewArc);
        hNewArc->m_hNode = hNode;
        hNewArc->m_ulCapabilityInit = ulCapability;
        hNewArc->m_ulCapability = ulCapability;
        hNewArc->m_lWeightInit = lWeight;
        hNewArc->m_lWeight = lWeight;
    }
    return (hNewArc);
}


void __cdecl WPARC_fn_vDestroyArc(WP_tdHandleOfArc hArc)
{
    if (hArc != NULL)
        HMU_fn_vFree(&hArc, 1);
}
