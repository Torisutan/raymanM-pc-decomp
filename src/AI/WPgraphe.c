#include "AI.h"
#include "AI/AI_Proto.h"
#include "AI/StrIntel.h"
#include "AI/WParc.h"
#include "AI/WPgraphe.h"
#include "AI/AIMacros.h"
#include "TMP/Tmp_Ext.h"

#include <string.h>
#include "AI/WPWayPt.h"

long WPG_fn_lGetArcCapabilities(WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, unsigned long *p_ulCapability);

/* 0x004D8F20 */
long __cdecl WPG_fn_lAddWayPoint(WP_tdHandleOfGraph _hGraph, WP_tdhWayPoint _hWayPoint, long _lTypeOfWP)
{
    WP_tdhGraphNode hNewNode;

    if (_hGraph && _hWayPoint) {
        hNewNode = WPG_fn_hCreateNode(_hWayPoint, _lTypeOfWP);
        LST2_M_DynamicAddTail(&_hGraph->m_hListOfNode, hNewNode);
        return (0);
    }
    return (-1);
}

/* 0x004D8FD0 */
long __cdecl WPG_fn_lAddArcToWayPoint(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint,
                                      WP_tdhWayPoint hDstWayPoint, long lWeight,
                                      unsigned long ulCapability)
{
    int i;
    WP_tdhGraphNode hSrcNode, hDstNode;

    if (hGraph && hSrcWayPoint && hDstWayPoint) {

        LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hDstNode, i) {
            if (hDstNode->m_hWayPoint == hDstWayPoint) {
                break;
            }
        }
        if (hDstNode) {
            LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hSrcNode, i) {
                if (hSrcNode->m_hWayPoint == hSrcWayPoint) {
                    WPG_fn_vAddArc(hSrcNode, hDstNode, ulCapability, lWeight);
                    return (0);
                }
            }
        }
    }
    return (-1);
}

long WPG_fn_lChangeArcCapabilities (WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, unsigned long ulCapability, long lValue);

/* 0x004D9030 */
long WPG_fn_lChangeLinkCapabilities (WP_tdHandleOfGraph hGraph,
																     WP_tdhWayPoint hSrcWayPoint,
																     WP_tdhWayPoint hDstWayPoint,
																     unsigned long ulCapability, long lValue ) {
	int i;
	WP_tdhGraphNode hSrcNode, hDstNode;

	if ( hGraph && hSrcWayPoint && hDstWayPoint ) {

		LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hDstNode, i ) {
			if ( hDstNode->m_hWayPoint == hDstWayPoint ) {
				break ;
			}
		}
		if ( hDstNode ) {
			LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hSrcNode, i ) {
				if ( hSrcNode->m_hWayPoint == hSrcWayPoint ) {
					return (WPG_fn_lChangeArcCapabilities ( hSrcNode, hDstNode, ulCapability, lValue) ) ;
				}
			}
		}

	}
	return (-1) ;
}

/* 0x004D9090 */
long WPG_fn_lGetLinkCapabilities (WP_tdHandleOfGraph hGraph,
															WP_tdhWayPoint hSrcWayPoint,
															WP_tdhWayPoint hDstWayPoint,
															unsigned long* p_ulCapability) {
	int i;
	WP_tdhGraphNode hSrcNode, hDstNode;

	if ( hGraph && hSrcWayPoint && hDstWayPoint ) {

		LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hDstNode, i ) {
			if ( hDstNode->m_hWayPoint == hDstWayPoint ) {
				break ;
			}
		}
		if ( hDstNode ) {
			LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hSrcNode, i ) {
				if ( hSrcNode->m_hWayPoint == hSrcWayPoint ) {
					return (WPG_fn_lGetArcCapabilities ( hSrcNode, hDstNode, p_ulCapability) ) ;
				}
			}
		}

	}
	return (-1) ;

}

long WPG_fn_lChangeArcWeight (WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, long lWeight);

long WPG_fn_lGetArcWeight (WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, long *p_lWeight);

/* 0x004D91B0 */
void WPG_fn_vReinitGraph (WP_tdHandleOfGraph hGraph) {
	int i, j;
	WP_tdhGraphNode hNode;
	WP_tdHandleOfArc hElement ;

	if ( hGraph) {
		LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hNode, i ) {
      hNode->m_lTypeOfWP = hNode->m_lTypeOfWPInit;
  		LST2_M_DynamicForEachElementOf(&hNode->m_hListOfArc->m_hArc, hElement, j) {
        hElement->m_ulCapability = hElement->m_ulCapabilityInit;
        hElement->m_lWeight      = hElement->m_lWeightInit;
      }
    }
  }
}

/* 0x004D9F50 */
WP_tdhWayPoint WPG_fn_hGetWaypointOfGraph (WP_tdHandleOfGraph hGraph, int iIndex, long* _plTypeOfWP)
{
	WP_tdhGraphNode hElement ;
	int i ;

	LST2_M_DynamicGetElementNumber(&hGraph->m_hListOfNode, hElement,
																 iIndex, i) ;
  *_plTypeOfWP = hElement->m_lTypeOfWP;
	return (hElement->m_hWayPoint) ;
}

/* 0x004D9FF0 */
void __cdecl WPG_fn_vAddArc(WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode,
                            unsigned long ulCapability, long lWeight)
{
    if (hSrcNode && hDstNode) {
        WPARCLST_fn_vAdd(hSrcNode->m_hListOfArc, hDstNode, lWeight, ulCapability);
    }
}

/* 0x004D9A90 */
long WPG_fn_lGetArcCapabilities (WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, unsigned long* p_ulCapability)
{
	if ( hSrcNode && hDstNode )
		return (WPARCLST_fn_lGetCapabilities ( hSrcNode->m_hListOfArc, hDstNode, p_ulCapability ) ) ;
	return (-1) ;
}

WP_tdstListOfArc* WPG_fn_hGetArcList(WP_tdstGraphNode* hSrcNode)
{
    if (hSrcNode != NULL) {
        return hSrcNode->m_hListOfArc;
    }

    return NULL;
}
