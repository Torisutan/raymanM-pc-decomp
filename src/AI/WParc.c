#include "AI/AI_types.h"
#include "AI/AI_Proto.h"
#include "AI/StrIntel.h"
#include "AI/WParc.h"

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
