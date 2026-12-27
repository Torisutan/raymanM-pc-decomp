#include "AI.h"
#include "AI/AI_Proto.h"
#include "AI/StrIntel.h"
#include "AI/WParc.h"
#include "AI/WPgraphe.h"
#include "AI/AIMacros.h"
#include "TMP/Tmp_Ext.h"

#include <string.h>
#include "AI/WPWayPt.h"
#include "HMU.h"

long WPG_fn_lGetArcCapabilities(WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, unsigned long *p_ulCapability);

void __cdecl WPG_fn_vDestroy(WP_tdHandleOfGraph hGraph)
{
    WP_tdhGraphNode hElement, hNextElement;
    int i;

    LST2_M_DynamicForEachMovingElementOf(&hGraph->m_hListOfNode, hElement, hNextElement, i)
    {
        LST2_M_DynamicIsolate(hElement);
        WPG_fn_vDestroyNode(hElement);
    }
    HMU_fn_vFree((void **)&hGraph, 1);
}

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

long WPG_fn_lChangeLinkWeight (WP_tdHandleOfGraph hGraph,
																 WP_tdhWayPoint hSrcWayPoint,
																 WP_tdhWayPoint hDstWayPoint,
																 long lWeight) {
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
					return (WPG_fn_lChangeArcWeight ( hSrcNode, hDstNode, lWeight) ) ;
				}
			}
		}

	}
	return (-1) ;

}

long WPG_fn_lGetLinkWeight (WP_tdHandleOfGraph hGraph,
															WP_tdhWayPoint hSrcWayPoint,
															WP_tdhWayPoint hDstWayPoint,
															long *p_lWeight) {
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
					return (WPG_fn_lGetArcWeight ( hSrcNode, hDstNode, p_lWeight) ) ;
				}
			}
		}

	}
	return (-1) ;

}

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

WP_tdHandleOfGraph WPG_fn_hCreate (char* _szName, char* _szReference);

#include "GAM.h"
void WPG_fn_vReinitAllGraphs(void)
{
    tdstGraphChainedListNode *p_stGraphListNode;

    p_stGraphListNode = g_stEngineStructure.p_GraphChainedList;
    while (p_stGraphListNode)
    {
        WPG_fn_vReinitGraph(p_stGraphListNode->GraphChainedListNodeInfo);
        p_stGraphListNode = p_stGraphListNode->p_NextGraphChainedListNode;
    }
}

/* 0x004D9210 */
float WPG_xGetCloserWPDistInGraph(WP_tdstGraph *_hGraph, MTH3D_tdstVector *_p_stPos)
{
	MTH3D_tdstVector stWpPos;
	float xDist, xDistMin;
	long lNbWp, lIndex, lType;
	WP_tdhWayPoint hWP;

	lNbWp = WPG_fn_lNumberOfWaypointOfGraph(_hGraph);
	hWP = WPG_fn_hGetWaypointOfGraph(_hGraph, 0, &lType);
	WP_fnv_WayPoint_ComputeLocation(hWP, &stWpPos);
	MTH3D_M_vSubVector(&stWpPos, &stWpPos, _p_stPos);
	xDistMin = MTH3D_M_xNormVector(&stWpPos);
	for (lIndex = 1; lIndex < lNbWp; lIndex++)
	{
		hWP = WPG_fn_hGetWaypointOfGraph(_hGraph, lIndex, &lType);
		WP_fnv_WayPoint_ComputeLocation(hWP, &stWpPos);
		MTH3D_M_vSubVector(&stWpPos, &stWpPos, _p_stPos);
		xDist = MTH3D_M_xNormVector(&stWpPos);
		if (xDist < xDistMin)
			xDistMin = xDist;
	}
	return xDistMin;
}

extern float WPG_xGetCloserWPDistInGraph(WP_tdstGraph* _hGraph, MTH3D_tdstVector* _p_stPos);
WP_tdHandleOfGraph WPG_fn_hGetNearestGraph(MTH3D_tdstVector *_p_stPos)
{
    tdstGraphChainedListNode *p_stGraphListNode;
    WP_tdHandleOfGraph hCloserGraph;
    float xDistMin;

    p_stGraphListNode = g_stEngineStructure.p_GraphChainedList;
    if (p_stGraphListNode == NULL)
        return NULL;

    xDistMin = WPG_xGetCloserWPDistInGraph(p_stGraphListNode->GraphChainedListNodeInfo, _p_stPos);
    hCloserGraph = p_stGraphListNode->GraphChainedListNodeInfo;
    p_stGraphListNode = p_stGraphListNode->p_NextGraphChainedListNode;
    while (p_stGraphListNode != NULL)
    {
        if (WPG_xGetCloserWPDistInGraph(p_stGraphListNode->GraphChainedListNodeInfo, _p_stPos) < xDistMin)
            hCloserGraph = p_stGraphListNode->GraphChainedListNodeInfo;
        p_stGraphListNode = p_stGraphListNode->p_NextGraphChainedListNode;
    }
    return hCloserGraph;
}

/* 0x004D93A0 */
WP_tdHandleOfGraph __cdecl WPG_fn_lShortestPath(WP_tdHandleOfGraph hGraph,
                                                WP_tdhWayPoint hSrcWayPoint,
                                                WP_tdhWayPoint hDstWayPoint,
                                                unsigned long ulCapability)
{
    WP_tdhGraphNode hCurrentNode;
    WP_tdhGraphNode hNeighbor;
    WP_tdHandleOfArc hArc;
    WP_tdhGraphNode *d_hExplored;
    WP_tdhGraphNode *d_hReached;
    int *d_iWayOfExplored, *d_iWayOfReached;
    int *d_iValuationOfExplored, *d_iValuationOfReached;
    int iCurrentWayPointInExplored, iNbElementInExplored;
    int iCurrentWayPointInReached, iNbElementInReached;
    int iNbElementInTheGraph;
    int iDone, iIndex, iValuation, i;
    WP_tdHandleOfGraph tdhShortestPath;

    long lWeight;

    iNbElementInTheGraph = LST2_M_DynamicGetNumberOfElements(&hGraph->m_hListOfNode);
    d_hExplored = (WP_tdhGraphNode *)TMP_M_p_Malloc(sizeof(WP_tdhGraphNode) * iNbElementInTheGraph);
    d_hReached = (WP_tdhGraphNode *)TMP_M_p_Malloc(sizeof(WP_tdhGraphNode) * iNbElementInTheGraph);
    d_iWayOfExplored = (int *)TMP_M_p_Malloc(sizeof(int) * iNbElementInTheGraph);
    d_iValuationOfExplored = (int *)TMP_M_p_Malloc(sizeof(int) * iNbElementInTheGraph);
    d_iWayOfReached = (int *)TMP_M_p_Malloc(sizeof(int) * iNbElementInTheGraph);
    d_iValuationOfReached = (int *)TMP_M_p_Malloc(sizeof(int) * iNbElementInTheGraph);

    iCurrentWayPointInExplored = 0;
    iCurrentWayPointInReached = 0;
    iNbElementInExplored = 0;
    iNbElementInReached = 1;
    LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, i) {
        if (hCurrentNode->m_hWayPoint == hSrcWayPoint) {
            d_hReached[0] = hCurrentNode;
            d_iWayOfReached[0] = -1;
            break;
        }
    }

    if (d_hReached[0] == NULL) {
        tdhShortestPath = NULL;

    } else {
        iDone = 0;

        while (iNbElementInReached
               && !iDone) {

            iValuation = 0x7FFFFFFF;
            for (iIndex = 0; iIndex < iNbElementInReached; iIndex++) {
                if (iValuation > d_iValuationOfReached[iIndex]) {
                    iValuation = d_iValuationOfReached[iIndex];
                    iCurrentWayPointInReached = iIndex;
                }
            }

            d_hExplored[iNbElementInExplored] = d_hReached[iCurrentWayPointInReached];
            d_iValuationOfExplored[iNbElementInExplored] = d_iValuationOfReached[iCurrentWayPointInReached];
            d_iWayOfExplored[iNbElementInExplored] = d_iWayOfReached[iCurrentWayPointInReached];
            iCurrentWayPointInExplored = iNbElementInExplored;
            iNbElementInExplored++;

            memmove(d_iValuationOfReached + iCurrentWayPointInReached,
                    d_iValuationOfReached + iCurrentWayPointInReached + 1,
                    sizeof(int) * (iNbElementInReached - iCurrentWayPointInReached));
            memmove(d_iWayOfReached + iCurrentWayPointInReached,
                    d_iWayOfReached + iCurrentWayPointInReached + 1,
                    sizeof(int) * (iNbElementInReached - iCurrentWayPointInReached));
            memmove(d_hReached + iCurrentWayPointInReached,
                    d_hReached + iCurrentWayPointInReached + 1,
                    sizeof(WP_tdhWayPoint *) * (iNbElementInReached - iCurrentWayPointInReached));
            iNbElementInReached--;

            hCurrentNode = d_hExplored[iCurrentWayPointInExplored];
            if (hCurrentNode->m_hWayPoint == hDstWayPoint) {
                iDone = 1;
            }

            LST2_M_DynamicForEachElementOf(&hCurrentNode->m_hListOfArc->m_hArc, hArc, iIndex) {
                hNeighbor = hArc->m_hNode;

                if (!(hArc->m_ulCapability & ulCapability)) {
                    continue;
                }

                for (i = 0; i < iNbElementInExplored; i++) {
                    if (d_hExplored[i] == hNeighbor) {
                        break;
                    }
                }
                if (i == iNbElementInExplored) {

                    for (i = 0; i < iNbElementInReached; i++) {
                        if (d_hReached[i] == hNeighbor) {
                            break;
                        }
                    }
                    if (i == iNbElementInReached) {

                        d_hReached[iNbElementInReached] = hNeighbor;
                        d_iValuationOfReached[iNbElementInReached] =
                            d_iValuationOfExplored[iCurrentWayPointInExplored] + hArc->m_lWeight;
                        d_iWayOfReached[iNbElementInReached] = iCurrentWayPointInExplored;
                        iNbElementInReached++;
                    } else {

                        if (d_iValuationOfReached[i] >
                            (d_iValuationOfExplored[iCurrentWayPointInExplored] + hArc->m_lWeight)) {
                            d_iValuationOfReached[i] =
                                d_iValuationOfExplored[iCurrentWayPointInExplored] + hArc->m_lWeight;
                            d_iWayOfReached[i] = iCurrentWayPointInExplored;
                        }
                    }
                }
            }
        }

        tdhShortestPath = NULL;
        if (iDone) {
            tdhShortestPath = WPG_fn_hCreate("Generated by ShortestPath", "@");
            i = iCurrentWayPointInExplored;

            while (i != -1) {
                WPG_fn_lAddWayPoint(tdhShortestPath,
                                    d_hExplored[i]->m_hWayPoint, d_hExplored[i]->m_lTypeOfWP);
                i = d_iWayOfExplored[i];
            }

            i = iCurrentWayPointInExplored;
            while (i != 0) {
                WPG_fn_lGetLinkCapabilities ( hGraph, d_hExplored[d_iWayOfExplored[i]]->m_hWayPoint, d_hExplored[i]->m_hWayPoint, &ulCapability ) ;
                WPG_fn_lGetLinkWeight ( hGraph, d_hExplored[d_iWayOfExplored[i]]->m_hWayPoint, d_hExplored[i]->m_hWayPoint, &lWeight ) ;
                WPG_fn_lAddArcToWayPoint(tdhShortestPath,
                                         d_hExplored[d_iWayOfExplored[i]]->m_hWayPoint,
                                         d_hExplored[i]->m_hWayPoint,
                                         lWeight, ulCapability);
                i = d_iWayOfExplored[i];
            }
        }
    }

    TMP_M_Free(d_hExplored);
    TMP_M_Free(d_hReached);
    TMP_M_Free(d_iWayOfExplored);
    TMP_M_Free(d_iValuationOfExplored);
    TMP_M_Free(d_iWayOfReached);
    TMP_M_Free(d_iValuationOfReached);

    return (tdhShortestPath);
}

extern unsigned char fn_bScriptTransitionDeallocationCondition(void);
extern void GAM_fn_vPushAllocMode(int eMode);
extern void WPG_fn_vDestroyGraphNode(WP_tdstGraphNode* hNode);
extern void GAM_fn_vPopAllocMode(void);
extern int WPG_fn_lGetArcCapabilities(WP_tdstGraphNode* hSrcNode, WP_tdstGraphNode* hDstNode, unsigned int* p_ulCapability);
extern int WPG_fn_lGetArcWeight(WP_tdstGraphNode* hSrcNode, WP_tdstGraphNode* hDstNode, int* p_lWeight);

int WPG_fn_hRecursiveBuildBestOrderedPathFromAtoB(WP_tdstGraphNode* _hStartingNode, WP_tdstGraphNode* _hEndingNode, WP_tdstGraphNode** _p_hListOfUsefulNodes, int _iNbOfElementInTheGraph, WP_tdstGraphNode** _p_hListOfResultNodes, int bIsRandom)
{
    WP_tdstWayArc* hElement;
    int lBestWeight;
    int lSizeOfResultForNextNode;
    int lSizeOfResult;
    int lTmpPonderation;
    unsigned int ulCapability;
    int lWeight;
    WP_tdstGraphNode** ap_hListOfTmpResultNodes;
    int i;
    int lOffset;

    lSizeOfResult = 0;
    lBestWeight = 0x7FFFFFFF;
    ap_hListOfTmpResultNodes = (WP_tdstGraphNode**)HMU_fn_p_vMalloc(_iNbOfElementInTheGraph * sizeof(WP_tdstGraphNode*), 1);

    for (i = 0; i < _iNbOfElementInTheGraph; i++)
    {
        if ((_p_hListOfUsefulNodes[i] != NULL) && (_hStartingNode->m_hWayPoint == _p_hListOfUsefulNodes[i]->m_hWayPoint))
        {
            _p_hListOfUsefulNodes[i] = NULL;
            break;
        }
    }

    if ((WPG_fn_lGetArcCapabilities(_hStartingNode, _hEndingNode, &ulCapability) != -1) && (WPG_fn_lGetArcWeight(_hStartingNode, _hEndingNode, &lWeight) != -1))
    {
        lSizeOfResult = 1;
    }
    else
    {
        for (i = 0; i < _iNbOfElementInTheGraph; i++)
        {
            if (_p_hListOfUsefulNodes[i] != NULL)
            {
                if (_hStartingNode->m_hListOfArc != NULL)
                {
                    hElement = _hStartingNode->m_hListOfArc->m_hArc.hFirstElementDyn;
                    while (hElement != NULL)
                    {
                        if (hElement->m_hNode == _p_hListOfUsefulNodes[i])
                        {
                            ulCapability = hElement->m_ulCapability;
                            lWeight = hElement->m_lWeight;
                            lSizeOfResultForNextNode = WPG_fn_hRecursiveBuildBestOrderedPathFromAtoB(_p_hListOfUsefulNodes[i], _hEndingNode, _p_hListOfUsefulNodes, _iNbOfElementInTheGraph, ap_hListOfTmpResultNodes, bIsRandom);
                            if (lSizeOfResultForNextNode)
                            {
                                if (bIsRandom)
                                    lTmpPonderation = rand() % 0x7FFFFFFF;
                                else
                                    lTmpPonderation = lWeight;
                                if (lTmpPonderation < lBestWeight)
                                {
                                    lSizeOfResult = lSizeOfResultForNextNode + 1;
                                    lBestWeight = lTmpPonderation;
                                    memcpy(_p_hListOfResultNodes, ap_hListOfTmpResultNodes, (lSizeOfResult - 1) * sizeof(WP_tdstGraphNode*));
                                }
                            }
                            break;
                        }
                        hElement = hElement->hNextBrotherDyn;
                    }
                }
            }
        }
    }

    if (lSizeOfResult == 1)
        _p_hListOfResultNodes[0] = _hStartingNode;
    else if (lSizeOfResult > 1)

        *(WP_tdstGraphNode**)((int)_p_hListOfResultNodes - 4 + (lOffset = lSizeOfResult * 4)) = _hStartingNode;

    HMU_fn_vFree((void**)&ap_hListOfTmpResultNodes, 1);
    return lSizeOfResult;
}

long WPG_fn_lChangeArcWeight (WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, long lWeight)
{
	if ( hSrcNode && hDstNode )
		return (WPARCLST_fn_lChangeWeight ( hSrcNode->m_hListOfArc, hDstNode, lWeight ) ) ;
	return (-1) ;
}

long WPG_fn_lGetArcWeight (WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, long *p_lWeight)
{
	if ( hSrcNode && hDstNode )
		return (WPARCLST_fn_lGetWeight ( hSrcNode->m_hListOfArc, hDstNode, p_lWeight ) ) ;
	return (-1) ;
}

extern WP_tdHandleOfGraph WPG_fn_hCreate(char *_szName, char *_szOwner);
WP_tdstGraph* WPG_fn_hBuildOrderedPathFromAtoB(WP_tdstGraph* _hGraph, WP_tdstGraphNode* _hStartingNode, WP_tdstGraphNode* _hEndingNode, int bIsRandom);

WP_tdstGraph* FUN_004d9a70(WP_tdstGraph* _hGraph, WP_tdstGraphNode* _hStartingNode, int bIsRandom)
{
    return WPG_fn_hBuildOrderedPathFromAtoB(_hGraph, _hStartingNode, _hStartingNode, bIsRandom);
}

WP_tdstGraph* WPG_fn_hBuildOrderedPathFromAtoB(WP_tdstGraph* _hGraph, WP_tdstGraphNode* _hStartingNode, WP_tdstGraphNode* _hEndingNode, int bIsRandom)
{
    int lSizeOfResult;
    WP_tdstGraphNode* param0;
    int lIndex;
    int i;
    int j;
    int iNbElementInTheGraph;
    WP_tdstGraphNode** p_hListOfUsefulNodes;
    WP_tdstGraphNode** p_hListOfResultNodes;

    iNbElementInTheGraph = _hGraph->m_hListOfNode.lNumberOfElementsDyn;
    p_hListOfUsefulNodes = (WP_tdstGraphNode**)HMU_fn_p_vMalloc(iNbElementInTheGraph * sizeof(WP_tdstGraphNode*), 1);
    p_hListOfResultNodes = (WP_tdstGraphNode**)HMU_fn_p_vMalloc(iNbElementInTheGraph * sizeof(WP_tdstGraphNode*), 1);

    for (i = 0; i < iNbElementInTheGraph; i++)
    {
        for (j = 0, param0 = _hGraph->m_hListOfNode.hFirstElementDyn; j < i; j++, param0 = param0->hNextBrotherDyn);
        p_hListOfUsefulNodes[i] = param0;
        p_hListOfResultNodes[i] = NULL;
    }

    _hGraph = WPG_fn_hCreate("Generated by BuildOrderedCircularPath", "@");

    lSizeOfResult = WPG_fn_hRecursiveBuildBestOrderedPathFromAtoB(_hStartingNode, _hEndingNode, p_hListOfUsefulNodes, iNbElementInTheGraph, p_hListOfResultNodes, bIsRandom);

    if (lSizeOfResult)
    {
        unsigned long ulCapability;
        long lWeight;

        lIndex = 0;
        WPG_fn_lAddWayPoint(_hGraph, p_hListOfResultNodes[lIndex]->m_hWayPoint, p_hListOfResultNodes[lIndex]->m_lTypeOfWP);
        for (lIndex++; lIndex < lSizeOfResult; lIndex++)
        {
            WPG_fn_lAddWayPoint(_hGraph, p_hListOfResultNodes[lIndex]->m_hWayPoint, p_hListOfResultNodes[lIndex]->m_lTypeOfWP);
            WPG_fn_lGetArcCapabilities(p_hListOfResultNodes[lIndex], p_hListOfResultNodes[lIndex - 1], &ulCapability);
            WPG_fn_lGetArcWeight(p_hListOfResultNodes[lIndex], p_hListOfResultNodes[lIndex - 1], &lWeight);
            WPG_fn_lAddArcToWayPoint(_hGraph, p_hListOfResultNodes[lIndex]->m_hWayPoint, p_hListOfResultNodes[lIndex - 1]->m_hWayPoint, lWeight, ulCapability);
        }
        WPG_fn_lGetArcCapabilities(p_hListOfResultNodes[0], p_hListOfResultNodes[lSizeOfResult - 1], &ulCapability);
        WPG_fn_lGetArcWeight(p_hListOfResultNodes[0], p_hListOfResultNodes[lSizeOfResult - 1], &lWeight);
        WPG_fn_lAddArcToWayPoint(_hGraph, p_hListOfResultNodes[0]->m_hWayPoint, p_hListOfResultNodes[lSizeOfResult - 1]->m_hWayPoint, lWeight, ulCapability);
    }

    HMU_fn_vFree((void**)&p_hListOfUsefulNodes, 1);
    HMU_fn_vFree((void**)&p_hListOfResultNodes, 1);
    return _hGraph;
}

WP_tdHandleOfGraph __cdecl WPG_fn_lBuildOrderedPath(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hStartWP, int bIsCircular, int bIsRandom)
{
    WP_tdHandleOfGraph tdhNewPath;
    WP_tdhGraphNode hCurrentNode;

    WP_tdhGraphNode *d_hListOfWPNode;
    WP_tdhGraphNode hFirstNode;
    int iNbElementInTheGraph;
    int iCount, iStartingIndex, iCurrentIndex;
    unsigned long ulCapability;
    long lWeight;
    long lBestWeight;
    long lPonderation, lBestPonderation;
    unsigned long ulCapsOfBestNode = 0;
    int iIndexOfBestNode;

    WP_tdhWayPoint *d_hListOfDestWP;
    long *d_hListOfTypeOfWP;
    unsigned long *d_hListOfDestCaps;
    long *d_hListOfDestWeight;
    int iIndex;

    iNbElementInTheGraph = LST2_M_DynamicGetNumberOfElements(&hGraph->m_hListOfNode);
    if (iNbElementInTheGraph == 0) {
        return NULL;
    }

    d_hListOfWPNode = (WP_tdhGraphNode *)TMP_M_p_Malloc(sizeof(WP_tdhGraphNode) * iNbElementInTheGraph);
    d_hListOfDestWP = (WP_tdhWayPoint *)TMP_M_p_Malloc(sizeof(WP_tdhWayPoint) * iNbElementInTheGraph);
    d_hListOfTypeOfWP = (long *)TMP_M_p_Malloc(sizeof(long) * iNbElementInTheGraph);
    d_hListOfDestCaps = (unsigned long *)TMP_M_p_Malloc(sizeof(unsigned long) * iNbElementInTheGraph);
    d_hListOfDestWeight = (long *)TMP_M_p_Malloc(sizeof(long) * iNbElementInTheGraph);

    iStartingIndex = -1;

    LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, iCount)
    {
        if (hCurrentNode->m_hWayPoint == hStartWP) {
            d_hListOfWPNode[0] = hCurrentNode;
            iStartingIndex = iCount;
            break;
        }
    }

    tdhNewPath = NULL;
    if (iStartingIndex != -1)
    {

        iCount = iStartingIndex + 1;

        while (iCount != -1) {
            int i;
            LST2_M_DynamicGetElementNumber(&hGraph->m_hListOfNode, hCurrentNode,
                                           (iCount % iNbElementInTheGraph), i);
            d_hListOfWPNode[(iCount - iStartingIndex) % iNbElementInTheGraph] = hCurrentNode;
            if (++iCount % iNbElementInTheGraph == iStartingIndex) {
                iCount = -1;
            }
        }

        hFirstNode = d_hListOfWPNode[0];
        iIndex = 0;
        d_hListOfDestWP[0] = d_hListOfWPNode[0]->m_hWayPoint;
        d_hListOfTypeOfWP[0] = d_hListOfWPNode[0]->m_lTypeOfWP;

        iCurrentIndex = 0;

        do {
            iIndexOfBestNode = -1;
            lBestWeight = lBestPonderation = (long)(((unsigned long)(1 << 31)) - 1);
            for (iCount = 1; iCount < iNbElementInTheGraph; iCount++) {
                if (iCount != iCurrentIndex) {
                    if ((WPG_fn_lGetArcCapabilities(d_hListOfWPNode[iCurrentIndex], d_hListOfWPNode[iCount], &ulCapability) != -1)
                        && (WPG_fn_lGetArcWeight      (d_hListOfWPNode[iCurrentIndex], d_hListOfWPNode[iCount], &lWeight ) != -1)) {
                        lPonderation = bIsRandom ? rand() % 0x7FFFFFFF : lWeight;
                        if (lPonderation < lBestPonderation) {
                            lBestPonderation = lPonderation;
                            lBestWeight = lWeight;
                            iIndexOfBestNode = iCount;
                            ulCapsOfBestNode = ulCapability;
                        }
                    }
                }
            }
            if (bIsRandom) {
                if ((WPG_fn_lGetArcCapabilities(d_hListOfWPNode[iCurrentIndex], hFirstNode, &ulCapability) != -1)
                    && (WPG_fn_lGetArcWeight(d_hListOfWPNode[iCurrentIndex], hFirstNode, &lWeight) != -1)) {
                    if (rand() % 0x7FFFFFFF < lBestPonderation)
                        iIndexOfBestNode = -1;
                }
            }
            if (iIndexOfBestNode != -1) {
                iIndex++;
                d_hListOfDestWP[iIndex] = d_hListOfWPNode[iIndexOfBestNode]->m_hWayPoint;
                d_hListOfTypeOfWP[iIndex] = d_hListOfWPNode[iIndexOfBestNode]->m_lTypeOfWP;
                d_hListOfDestCaps[iIndex] = ulCapsOfBestNode;
                d_hListOfDestWeight[iIndex] = lBestWeight;

                d_hListOfWPNode[iCurrentIndex] = NULL;
                iCurrentIndex = iIndexOfBestNode;
            }
        } while (iIndexOfBestNode != -1);

        d_hListOfDestCaps[0] = (unsigned long)0;
        d_hListOfDestWeight[0] = (long)0;

        if ((WPG_fn_lGetArcCapabilities(d_hListOfWPNode[iCurrentIndex], hFirstNode, &ulCapability) != -1)
            && (WPG_fn_lGetArcWeight(d_hListOfWPNode[iCurrentIndex], hFirstNode, &lWeight) != -1)) {

            d_hListOfDestCaps[0] = ulCapability;
            d_hListOfDestWeight[0] = lWeight;
        }
        else if (bIsCircular) {
            HMU_fn_vFree((void **)&d_hListOfWPNode, 1);
            HMU_fn_vFree((void **)&d_hListOfDestWP, 1);
            HMU_fn_vFree((void **)&d_hListOfTypeOfWP, 1);
            HMU_fn_vFree((void **)&d_hListOfDestCaps, 1);
            HMU_fn_vFree((void **)&d_hListOfDestWeight, 1);
            return FUN_004d9a70(hGraph, hFirstNode, bIsRandom);
        }

        tdhNewPath = WPG_fn_hCreate("Generated by BuildOrderedPath", "@");
        WPG_fn_lAddWayPoint(tdhNewPath, d_hListOfDestWP[iIndex], d_hListOfTypeOfWP[iIndex]);
        iIndex--;
        while (iIndex >= 0) {

            WPG_fn_lAddWayPoint(tdhNewPath, d_hListOfDestWP[iIndex], d_hListOfTypeOfWP[iIndex]);

            WPG_fn_lAddArcToWayPoint(tdhNewPath,
                                     d_hListOfDestWP[iIndex],
                                     d_hListOfDestWP[iIndex + 1],
                                     d_hListOfDestWeight[iIndex + 1], d_hListOfDestCaps[iIndex + 1]);
            iIndex--;
        }
        WPG_fn_lAddArcToWayPoint(tdhNewPath,
                                 d_hListOfWPNode[iCurrentIndex]->m_hWayPoint,
                                 d_hListOfDestWP[0],
                                 d_hListOfDestWeight[0], d_hListOfDestCaps[0]);

    }

    HMU_fn_vFree((void **)&d_hListOfWPNode, 1);
    HMU_fn_vFree((void **)&d_hListOfDestWP, 1);
    HMU_fn_vFree((void **)&d_hListOfTypeOfWP, 1);
    HMU_fn_vFree((void **)&d_hListOfDestCaps, 1);
    HMU_fn_vFree((void **)&d_hListOfDestWeight, 1);

    return (tdhNewPath);
}

/* 0x004D9F30 */
WP_tdHandleOfGraph WPG_fn_lBuildRandomPath(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hStartWP, long bIsCircular)
{
    return WPG_fn_lBuildOrderedPath(hGraph, hStartWP, bIsCircular, 1);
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

WP_tdhGraphNode __cdecl WPG_fn_hCreateNode(WP_tdhWayPoint _hWayPoint, long _lTypeOfWP)
{
    WP_tdhGraphNode hNewNode = NULL;

    if (_hWayPoint) {
        hNewNode = (WP_tdhGraphNode)HMU_fn_p_vMalloc(sizeof(WP_tdstGraphNode), 1);

        if (hNewNode) {
            LST2_M_DynamicInitElement(hNewNode);
            hNewNode->m_hWayPoint = _hWayPoint;
            hNewNode->m_lTypeOfWP = _lTypeOfWP;
            hNewNode->m_lTypeOfWPInit = _lTypeOfWP;
            hNewNode->m_hListOfArc = WPARCLST_fn_hInit();
        }
    }
    return (hNewNode);
}

void __cdecl WPG_fn_vDestroyNode(WP_tdhGraphNode hNode)
{
    if (hNode) {
        WPARCLST_fn_vDestroy(hNode->m_hListOfArc);
        HMU_fn_vFree((void **)&hNode, 1);
    }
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

/* 0x004DA020 */
WP_tdstListOfArc* WPG_fn_hGetArcList(WP_tdstGraphNode* hSrcNode)
{
    if (hSrcNode != NULL) {
        return hSrcNode->m_hListOfArc;
    }

    return NULL;
}

long WPG_fn_lChangeArcCapabilities (WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode, unsigned long ulCapability, long lValue)
{
	if ( hSrcNode && hDstNode )
		return (WPARCLST_fn_lChangeCapabilities ( hSrcNode->m_hListOfArc, hDstNode, ulCapability, lValue ) ) ;
	return (-1) ;
}

long WPG_fn_lNumberOfWaypointOfGraph(WP_tdHandleOfGraph hGraph)
{
    return LST2_M_DynamicGetNumberOfElements(&hGraph->m_hListOfNode);
}

WP_tdHandleOfGraph WPG_fn_hCreate(char *_szName, char *_szReference)
{
    WP_tdHandleOfGraph hNewGraph;

    hNewGraph = (WP_tdHandleOfGraph)HMU_fn_p_vMalloc(sizeof(WP_tdstGraph), 1);
    if (hNewGraph)
    {
        LST2_M_DynamicInitAnchor(&hNewGraph->m_hListOfNode);
    }
    return hNewGraph;
}
