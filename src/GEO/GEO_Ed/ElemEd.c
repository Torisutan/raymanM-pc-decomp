#include "CPA_std.h"
#include "GEO/GeoObj.h"

/* 0x0050CCE0 */
void GEO_vGetFaceOfIndexedTriangles(GEO_tdstGeometricObject* hObject, short hElement, short xIndexOfFace, short* p_xPoint1, short* p_xPoint2, short* p_xPoint3)
{
    GEO_tdstElementIndexedTriangles* p_stElementIndexedTriangles;
    p_stElementIndexedTriangles = hObject->d_stListOfElements[hElement];
    *p_xPoint1 = ((GEO_tdstTripledIndex*)(p_stElementIndexedTriangles->d_stListOfFacesTripled->a3_xIndex + 0))[xIndexOfFace].a3_xIndex[0];
    *p_xPoint2 = ((GEO_tdstTripledIndex*)(p_stElementIndexedTriangles->d_stListOfFacesTripled->a3_xIndex + 1))[xIndexOfFace].a3_xIndex[0];
    *p_xPoint3 = ((GEO_tdstTripledIndex*)(p_stElementIndexedTriangles->d_stListOfFacesTripled->a3_xIndex + 2))[xIndexOfFace].a3_xIndex[0];
}
