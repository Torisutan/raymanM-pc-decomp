#include "COL/OctreeGO.h"
#include "COL/Box.h"
#include "COL/Inters.h"
#include "MTH/MTH3D.h"

static ACP_tdxIndex COL_g_xSelectedDepth;

static ACP_tdxIndex COL_g_xDepth;

/* 0x0050C150 */
void __cdecl
COL_fn_vExploreOctreeWithBox(COL_tdpstOctree      p_stOctree,
                             MTH3D_tdstVector    *p_stMinPoint,
                             MTH3D_tdstVector    *p_stMaxPoint,
                             COL_tdpstOctreeNode *d_pstSelectedNode,
                             ACP_tdxIndex        *p_xNumberOfSelectedNodes)
{
    *p_xNumberOfSelectedNodes = 0;
    COL_g_xSelectedDepth = 0;
    COL_g_xDepth = 0;

    if (p_stOctree != NULL)
    {
        COL_fn_vExploreRecursiveOctreeWithBox(p_stOctree->p_stOctreeRoot, p_stMinPoint, p_stMaxPoint,
                                              d_pstSelectedNode, p_xNumberOfSelectedNodes);
    }
}

/* 0x0050C180 */
void COL_fn_vViewAndAddSelectedNode(COL_tdpstOctreeNode p_stNodeToBeExplored,
                                    MTH_tdxReal         xT,
                                    COL_tdpstOctreeNode *d_pstSelectedNode,
                                    MTH_tdxReal         *d_xSelectedT,
                                    ACP_tdxIndex        *p_xNumberOfSelectedNodes)
{
    ACP_tdxIndex xNodeIndex;

    xNodeIndex = *p_xNumberOfSelectedNodes;
    while ((0 < xNodeIndex) && (xT < d_xSelectedT[xNodeIndex-1]))
    {
        if (xNodeIndex < COL_C_xMaxSelectedNodes)
        {

            d_pstSelectedNode[xNodeIndex] = d_pstSelectedNode[xNodeIndex-1];
            d_xSelectedT[xNodeIndex] = d_xSelectedT[xNodeIndex-1];
        }
        xNodeIndex--;
    }

    if (xNodeIndex < COL_C_xMaxSelectedNodes)
    {

        d_pstSelectedNode[xNodeIndex] = p_stNodeToBeExplored;
        d_xSelectedT[xNodeIndex] = xT;
        if (*p_xNumberOfSelectedNodes < COL_C_xMaxSelectedNodes)
        {
            (*p_xNumberOfSelectedNodes)++;
        }
    }
}

/* 0x0050C360 */
void COL_fn_vExploreOctreeWithSegment(COL_tdpstOctree    p_stOctree,
                                      MTH3D_tdstVector   *p_stVertexA,
                                      MTH3D_tdstVector   *p_stVectAB,
                                      COL_tdpstOctreeNode *d_pstSelectedNode,
                                      MTH_tdxReal        *d_xSelectedT,
                                      ACP_tdxIndex       *p_xNumberOfSelectedNodes)
{

    *p_xNumberOfSelectedNodes = 0;
    COL_g_xSelectedDepth = 0;
    COL_g_xDepth = 0;

    if (p_stOctree != NULL)
    {

        COL_fn_vExploreRecursiveOctreeWithSegment(p_stOctree->p_stOctreeRoot, p_stVertexA, p_stVectAB,
                                                  d_pstSelectedNode, d_xSelectedT, p_xNumberOfSelectedNodes);
    }
}
