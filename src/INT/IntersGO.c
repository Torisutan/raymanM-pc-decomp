#include "COL/COL.h"
#include "INT/IntersGO.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "MEC/DNMMth.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "COL/Inters.h"
#include "COL/Box.h"
#include "COL/CollGOCo.h"
#include "POS.h"
#include "GLI.h"
#include "GEO/Element.h"
#include <string.h>

#include "COL/OctreeGO.h"

unsigned long g_xMask = 0;

/* 0x0050A5E0 */
void INT_fn_vViewAndAddFaceElementInList ( ACP_tdxIndex xNbMaxElements,
                                           ACP_tdxIndex *p_xNbElements,
                                           GLI_tdstDataOfElement *d_stDataOfElement,
                                           MTH3D_tdstVector *p_stVertexA,
                                           ACP_tdxBool bBack,
                                           MTH3D_tdstVector *p_stHit,
                                           ACP_tdxIndex xElements,
                                           ACP_tdxIndex xDataElementIndex )
{
  ACP_tdxIndex xFaceIndex;
  MTH_tdxReal xDistance;

  if ( !(bBack) )
  {
    xDistance = MTH3D_M_xVectorGap ( p_stHit, p_stVertexA );

    xFaceIndex = *p_xNbElements;
    while ( ( 0 < xFaceIndex ) && ( xDistance < d_stDataOfElement[xFaceIndex-1].xDistance ) )
    {
      if ( xFaceIndex < xNbMaxElements )
      {

        memcpy ( &(d_stDataOfElement[xFaceIndex]), &(d_stDataOfElement[xFaceIndex-1]), sizeof ( GLI_tdstDataOfElement ) );
      }
      xFaceIndex--;
    }

    if ( xFaceIndex < xNbMaxElements )
    {

      MTH3D_M_vCopyVector ( &(d_stDataOfElement[xFaceIndex].stHit), p_stHit );
      d_stDataOfElement[xFaceIndex].xDistance = xDistance;
      d_stDataOfElement[xFaceIndex].xElements = xElements;
      d_stDataOfElement[xFaceIndex].xIndexOfFace = xDataElementIndex;
      if ( (*p_xNbElements) < xNbMaxElements )
        (*p_xNbElements)++;
    }
  }
}
