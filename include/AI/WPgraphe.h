#ifndef RAYMAN2_AI_WPGRAPHE_H
#define RAYMAN2_AI_WPGRAPHE_H

#include "LST/LstDef2.h"
#include "AI/WParc.h"

#include "AI/WP_Handl.h"

LST2_M_DynamicUseListOf(WP_tdhGraphNode);

typedef struct WP_tdstGraph_ {
    LST2_M_DynamicAnchorDeclaration(WP_tdhGraphNode) m_hListOfNode;
} WP_tdstGraph;

typedef struct WP_tdstGraphNode_ {
    LST2_M_DynamicElementDeclaration(WP_tdhGraphNode)
    WP_tdhWayPoint m_hWayPoint;
    long m_lTypeOfWP;
    long m_lTypeOfWPInit;
    WP_tdHandleOfListOfArc m_hListOfArc;
} WP_tdstGraphNode;

typedef struct tdstGraphChainedListNode_ {
    WP_tdHandleOfGraph GraphChainedListNodeInfo;
    struct tdstGraphChainedListNode_ *p_NextGraphChainedListNode;
} tdstGraphChainedListNode;

void __cdecl WPG_fn_vReinitGraph(WP_tdHandleOfGraph hGraph);
void __cdecl WPG_fn_vDestroy(WP_tdHandleOfGraph hGraph);
WP_tdhGraphNode __cdecl WPG_fn_hCreateNode(WP_tdhWayPoint hWayPoint, long lTypeOfWP);
void __cdecl WPG_fn_vDestroyNode(WP_tdhGraphNode hNode);
void __cdecl WPG_fn_vAddArc(WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode,
                            unsigned long ulCapability, long lWeight);
long __cdecl WPG_fn_lAddWayPoint(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hWayPoint,
                                 long lTypeOfWP);
long __cdecl WPG_fn_lAddArcToWayPoint(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint,
                                      WP_tdhWayPoint hDstWayPoint, long lWeight,
                                      unsigned long ulCapability);

long WPG_fn_lChangeLinkCapabilities (WP_tdHandleOfGraph hGraph,
                                     WP_tdhWayPoint hSrcWayPoint,
                                     WP_tdhWayPoint hDstWayPoint,
                                     unsigned long ulCapability, long lValue ) ;
long WPG_fn_lGetLinkCapabilities (WP_tdHandleOfGraph hGraph,
                                  WP_tdhWayPoint hSrcWayPoint,
                                  WP_tdhWayPoint hDstWayPoint,
                                  unsigned long* p_ulCapability ) ;
long WPG_fn_lChangeLinkWeight (WP_tdHandleOfGraph hGraph,
                               WP_tdhWayPoint hSrcWayPoint,
                               WP_tdhWayPoint hDstWayPoint,
                               long lWeight) ;
long WPG_fn_lGetLinkWeight (WP_tdHandleOfGraph hGraph,
                            WP_tdhWayPoint hSrcWayPoint,
                            WP_tdhWayPoint hDstWayPoint,
                            long *p_lWeight ) ;

WP_tdHandleOfGraph  WPG_fn_lShortestPath (WP_tdHandleOfGraph hGraph,
                                          WP_tdhWayPoint hSrcWayPoint,
                                          WP_tdhWayPoint hDstWayPoint,
                                          unsigned long ulCapability) ;

WP_tdHandleOfGraph WPG_fn_lBuildOrderedPath(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hStartWP, long bIsCircular, long lUnknown);
WP_tdHandleOfGraph WPG_fn_lBuildRandomPath(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hStartWP, long bIsCircular);

WP_tdhWayPoint WPG_fn_hGetWaypointOfGraph (WP_tdHandleOfGraph hGraph,
                                           int iIndex, long* _plTypeOfWP) ;

WP_tdHandleOfListOfArc WPG_fn_hGetArcList (WP_tdhGraphNode hSrcNode) ;

#endif
